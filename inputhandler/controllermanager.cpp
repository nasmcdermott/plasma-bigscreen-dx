/*
 *   SPDX-FileCopyrightText: 2022 Bart Ribbers <bribbers@disroot.org>
 *
 *   SPDX-License-Identifier: GPL-2.0-only OR GPL-3.0-only OR LicenseRef-KDE-Accepted-GPL
 */

#include "controllermanager.h"
#include "inputhandlersettings.h"
#include "xdgremotedesktopsystem.h"

#include <QDateTime>
#include <QDir>
#include <QFileInfo>
#include <QFile>
#include <QStandardPaths>
#include <QTimer>

#include <linux/input-event-codes.h>


namespace {
// The rc file is shared with the KCM and other daemons, whose stale KConfig
// views can rewrite the whole file (including pointerNavigationEnabled) on
// their next save. Persist the daemon-side intent to a file only this
// daemon writes, and treat it as the authority at startup.
QString pointerNavIntentPath()
{
    const QString base = QStandardPaths::writableLocation(QStandardPaths::GenericStateLocation);
    return base + QStringLiteral("/dx/cursor-nav-intent");
}

void writePointerNavIntent(bool enabled)
{
    const QString path = pointerNavIntentPath();
    QDir().mkpath(QFileInfo(path).absolutePath());
    QFile f(path);
    if (f.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        f.write(enabled ? "true" : "false");
    }
}

// Returns false when no intent file exists (nothing to heal from).
bool readPointerNavIntent(bool *value)
{
    QFile f(pointerNavIntentPath());
    if (!f.open(QIODevice::ReadOnly)) {
        return false;
    }
    const QByteArray v = f.readAll().trimmed();
    if (v == "true") {
        *value = true;
        return true;
    }
    if (v == "false") {
        *value = false;
        return true;
    }
    return false;
}
}

static constexpr int POINTER_MOTION_INTERVAL_MS = 25;

// Returns true if the key was consumed for pointer navigation.
bool ControllerManager::processPointerNavigation(Device *device, int key, bool pressed)
{
    switch (key) {
    case KEY_UP:
    case KEY_DOWN:
    case KEY_LEFT:
    case KEY_RIGHT:
        if (pressed) {
            m_pointerNavHeldKeys.insert(key);
        } else {
            m_pointerNavHeldKeys.remove(key);
        }

        if (m_pointerNavHeldKeys.isEmpty()) {
            m_pointerMotionTimer->stop();
        } else {
            m_pointerMotionTimer->start();
        }
        return true;
    case KEY_ENTER:
    case KEY_KPENTER:
    case KEY_OK:
        if (pressed) {
            m_enterHoldDevice = device;
            if (m_enterTapTimer->isActive()) {
                // Second press inside the double-press window. Held past the
                // hold threshold => click-and-hold (drag); released early =>
                // double click. See m_enterHoldTimer / release below.
                m_enterTapTimer->stop();
                m_enterSecondPress = true;
            }
            // First press held past the timer => right click (context menu).
            m_enterHoldTimer->start();
        } else if (m_enterDragging) {
            m_enterDragging = false;
            emitPointerButton(m_enterHoldDevice, BTN_LEFT, false);
        } else if (m_enterHoldTimer->isActive()) {
            m_enterHoldTimer->stop();
            if (m_enterSecondPress) {
                // Quick second press: double click.
                m_enterSecondPress = false;
                emitPointerButton(m_enterHoldDevice, BTN_LEFT, true);
                emitPointerButton(m_enterHoldDevice, BTN_LEFT, false);
                emitPointerButton(m_enterHoldDevice, BTN_LEFT, true);
                emitPointerButton(m_enterHoldDevice, BTN_LEFT, false);
            } else {
                // Single tap: wait out the double-press window.
                m_enterTapTimer->start();
            }
        }
        return true;
    default:
        return false;
    }
}

void ControllerManager::movePointerFromHeldKeys()
{
    double deltaX = 0.0;
    double deltaY = 0.0;

    if (m_pointerNavHeldKeys.contains(KEY_LEFT)) {
        deltaX -= m_pointerStep;
    }
    if (m_pointerNavHeldKeys.contains(KEY_RIGHT)) {
        deltaX += m_pointerStep;
    }
    if (m_pointerNavHeldKeys.contains(KEY_UP)) {
        deltaY -= m_pointerStep;
    }
    if (m_pointerNavHeldKeys.contains(KEY_DOWN)) {
        deltaY += m_pointerStep;
    }

    emitPointerMotion(deltaX, deltaY);
}

ControllerManager::ControllerManager(QObject *parent)
    : QObject(parent)
{
    auto *settings = InputHandlerSettings::self();
    m_enabled = settings->enabled();
    m_gameControllerEnabled = settings->gameControllerEnabled();
    m_cecEnabled = settings->cecEnabled();
    QStringList disabledControllers = settings->disabledControllers();
    m_disabledControllers = QSet<QString>(disabledControllers.cbegin(), disabledControllers.cend());
    QStringList startButtonDisabledWhenSuppressedControllers = settings->startButtonDisabledWhenSuppressedControllers();
    m_startButtonDisabledWhenSuppressedControllers =
        QSet<QString>(startButtonDisabledWhenSuppressedControllers.cbegin(), startButtonDisabledWhenSuppressedControllers.cend());
    m_pointerNavigationEnabled = settings->pointerNavigationEnabled();
    m_pointerStep = qBound(1.0, settings->pointerStep(), 15.0);
    // Heal a KConfig race: another process (KCM, dead daemon) may have
    // rewritten the rc file with a stale pointerNavigationEnabled after the
    // user's last toggle. The intent file is written on every daemon-side
    // change, so it is the durable user intent.
    bool intent = m_pointerNavigationEnabled;
    if (readPointerNavIntent(&intent) && intent != m_pointerNavigationEnabled) {
        m_pointerNavigationEnabled = intent;
        settings->setPointerNavigationEnabled(intent);
        settings->save();
        qInfo() << "Restored pointerNavigationEnabled from intent file:" << intent;
    }
    writePointerNavIntent(m_pointerNavigationEnabled);
    m_gamepadPointerNavigation = settings->gamepadPointerNavigation();

    m_pointerMotionTimer = new QTimer(this);
    m_pointerMotionTimer->setInterval(POINTER_MOTION_INTERVAL_MS);
    connect(m_pointerMotionTimer, &QTimer::timeout, this, &ControllerManager::movePointerFromHeldKeys);

    m_enterHoldTimer = new QTimer(this);
    m_enterHoldTimer->setSingleShot(true);
    m_enterHoldTimer->setInterval(400);
    connect(m_enterHoldTimer, &QTimer::timeout, this, [this]() {
        Device *device = m_enterHoldDevice;
        if (!device) {
            return;
        }
        if (m_enterSecondPress) {
            // Second press held: left button goes down and stays down until
            // Select is released (drag).
            m_enterSecondPress = false;
            m_enterDragging = true;
            emitPointerButton(device, BTN_LEFT, true);
            return;
        }
        // Hold: left press becomes a single right click (context menu)
        emitPointerButton(device, BTN_LEFT, false);
        emitPointerButton(device, BTN_RIGHT, true);
        emitPointerButton(device, BTN_RIGHT, false);
    });

    // Single Select tap: wait out the double-press window before clicking, so
    // a second press can turn the pair into a click-and-hold instead.
    m_enterTapTimer = new QTimer(this);
    m_enterTapTimer->setSingleShot(true);
    m_enterTapTimer->setInterval(500);
    connect(m_enterTapTimer, &QTimer::timeout, this, [this]() {
        Device *device = m_enterHoldDevice;
        if (!device) {
            return;
        }
        emitPointerButton(device, BTN_LEFT, true);
        emitPointerButton(device, BTN_LEFT, false);
    });


    resetInputSystem();
}

ControllerManager &ControllerManager::instance()
{
    static ControllerManager _instance;
    return _instance;
}

void ControllerManager::newDevice(Device *device)
{
    qInfo() << "New device connected:" << device->getName();

    device->setIndex(m_connectedDevices.size());

    connect(device, &Device::deviceDisconnected, this, &ControllerManager::removeDevice);

    m_connectedDevices.append(device);
    Q_EMIT connectedControllersChanged();

    // Don't send notifications for CEC devices, since we expect them to always be available
    if (device->getDeviceType() != DeviceCEC) {
        Q_EMIT deviceConnected(device);
    }
}

void ControllerManager::deviceRemoved(Device *device)
{
    qInfo() << "Device disconnected:" << device->getName();
    Q_EMIT deviceDisconnected(device);
    releasePressedInput(device);
    m_connectedDevices.removeOne(device);
    for (int i = 0; i < m_connectedDevices.size(); i++) {
        m_connectedDevices[i]->setIndex(i);
    }
    Q_EMIT connectedControllersChanged();
}

void ControllerManager::removeDevice(int deviceIndex)
{
    Device *removedDevice = m_connectedDevices.at(deviceIndex);
    m_connectedDevices.remove(deviceIndex);

    qInfo() << "Device disconnected:" << removedDevice->getName();

    Q_EMIT deviceDisconnected(removedDevice);
    releasePressedInput(removedDevice);
    delete removedDevice;

    // Reset indexes
    for (int i = 0; i < m_connectedDevices.size(); i++)
        m_connectedDevices.at(i)->setIndex(i);

    Q_EMIT connectedControllersChanged();
}

bool ControllerManager::isConnected(const QString &uniqueIdentifier) const
{
    if (m_connectedDevices.size() < 1)
        return false;

    return std::find_if(m_connectedDevices.begin(),
                        m_connectedDevices.end(),
                        [&uniqueIdentifier](Device *other) {
                            return other->getUniqueIdentifier() == uniqueIdentifier;
                        })
        != m_connectedDevices.end();
}

void ControllerManager::emitKey(int key, bool pressed)
{
    if (!m_inputSystem) {
        return;
    }

    if (pressed) {
        if (!m_enabled || m_pressedKeysWithoutDevice.contains(key)) {
            return;
        }
        m_pressedKeysWithoutDevice.insert(key);
    } else {
        if (!m_pressedKeysWithoutDevice.remove(key)) {
            return;
        }
    }

    m_inputSystem->emitKey(key, pressed);
}

void ControllerManager::emitPointerMotion(double deltaX, double deltaY)
{
    if (!m_enabled || !m_inputSystem) {
        return;
    }

    m_inputSystem->emitPointerMotion(deltaX, deltaY);
}

void ControllerManager::emitPointerButton(int button, bool pressed)
{
    if (!m_inputSystem) {
        return;
    }

    if (pressed) {
        if (!m_enabled || m_pressedPointerButtonsWithoutDevice.contains(button)) {
            return;
        }
        m_pressedPointerButtonsWithoutDevice.insert(button);
    } else {
        if (!m_pressedPointerButtonsWithoutDevice.remove(button)) {
            return;
        }
    }

    m_inputSystem->emitPointerButton(button, pressed);
}

bool ControllerManager::pointerNavigationEnabled() const
{
    return m_pointerNavigationEnabled;
}

void ControllerManager::setPointerNavigationEnabled(bool enabled)
{
    if (m_pointerNavigationEnabled == enabled) {
        return;
    }

    writePointerNavIntent(enabled);

    m_pointerNavigationEnabled = enabled;

    // Drop any held pointer navigation state so bindings don't get stuck
    m_pointerNavHeldKeys.clear();
    m_pointerMotionTimer->stop();
    m_enterHoldTimer->stop();
    m_enterTapTimer->stop();
    m_enterDragging = false;
    m_enterSecondPress = false;
    releaseAllPressedInput();

    auto *settings = InputHandlerSettings::self();
    settings->setPointerNavigationEnabled(enabled);
    settings->save();
    Q_EMIT pointerNavigationEnabledChanged(enabled);
}

bool ControllerManager::gamepadPointerNavigation() const
{
    return m_gamepadPointerNavigation;
}

void ControllerManager::setGamepadPointerNavigation(bool enabled)
{
    if (m_gamepadPointerNavigation == enabled) {
        return;
    }

    m_gamepadPointerNavigation = enabled;

    auto *settings = InputHandlerSettings::self();
    settings->setGamepadPointerNavigation(enabled);
    settings->save();

    if (!enabled) {
        // Left stick and D-pad go back to normal navigation; drop any held
        // cursor state so the pointer doesn't keep drifting.
        m_pointerNavHeldKeys.clear();
        m_pointerMotionTimer->stop();
        releaseAllPressedInput();
    }

    Q_EMIT gamepadPointerNavigationChanged(enabled);
}

double ControllerManager::pointerStep() const
{
    return m_pointerStep;
}

void ControllerManager::setPointerStep(double step)
{
    const double clamped = qBound(1.0, step, 15.0);
    if (m_pointerStep == clamped) {
        return;
    }

    m_pointerStep = clamped;

    auto *settings = InputHandlerSettings::self();
    settings->setPointerStep(clamped);
    settings->save();
    Q_EMIT pointerStepChanged(clamped);
}

void ControllerManager::holdPointerArrow(int dx, int dy)
{
    if (!m_pointerNavigationEnabled || m_overlayVisible) {
        return;
    }
    int key = -1;
    if (dx < 0) key = KEY_LEFT;
    else if (dx > 0) key = KEY_RIGHT;
    else if (dy < 0) key = KEY_UP;
    else if (dy > 0) key = KEY_DOWN;
    if (key < 0 || m_pointerNavHeldKeys.contains(key)) {
        return;
    }
    m_pointerNavHeldKeys.insert(key);
    m_pointerMotionTimer->start();
}

void ControllerManager::releasePointerArrow(int dx, int dy)
{
    int key = -1;
    if (dx < 0) key = KEY_LEFT;
    else if (dx > 0) key = KEY_RIGHT;
    else if (dy < 0) key = KEY_UP;
    else if (dy > 0) key = KEY_DOWN;
    if (key < 0) {
        return;
    }
    if (!m_pointerNavHeldKeys.remove(key)) {
        return;
    }
    if (m_pointerNavHeldKeys.isEmpty()) {
        m_pointerMotionTimer->stop();
    }
}

bool ControllerManager::overlayVisible() const
{
    return m_overlayVisible;
}

void ControllerManager::setOverlayVisible(bool visible)
{
    if (m_overlayVisible == visible) {
        return;
    }
    m_overlayVisible = visible;
    // When a shell surface (quick settings overlay etc.) is up, gamepad/CEC
    // arrows must navigate the shell instead of driving the cursor; drop held
    // cursor state so nothing sticks.
    m_pointerNavHeldKeys.clear();
    m_pointerMotionTimer->stop();
    releaseAllPressedInput();
}

void ControllerManager::emitKey(Device *device, int key, bool pressed)
{
    if (!m_inputSystem || !device) {
        return;
    }

    // Gamepad D-pad/left-stick arrows steer the cursor only when the user
    // enabled gamepad cursor control; real keyboard arrows always steer it.
    // When the gamepad gate is off we must swallow the key instead of letting
    // it reach the compositor keyboard: with cursor navigation on, KGlobalAccel
    // holds grabs on the plain arrows, so a portal-emitted gamepad arrow is
    // bounced back into holdPointerArrow and drives the cursor anyway — the
    // very behavior the toggle promises to disable. Inside a shell surface
    // (overlay/search visible) the grabs are unregistered, so pass the key
    // through for normal navigation.
    const bool gamepadDirection = device->getDeviceType() == DeviceGamepad
        && (key == KEY_UP || key == KEY_DOWN || key == KEY_LEFT || key == KEY_RIGHT);

    if (gamepadDirection && !m_gamepadPointerNavigation && m_pointerNavigationEnabled && !m_overlayVisible) {
        if (!pressed && m_pointerNavHeldKeys.contains(key)) {
            // A gate flip could land between press and release; release cleanly
            // so a held cursor motion does not stick.
            m_pointerNavHeldKeys.remove(key);
            if (m_pointerNavHeldKeys.isEmpty()) {
                m_pointerMotionTimer->stop();
            }
        }
        return;
    }
    const bool dpadToCursor = !gamepadDirection || m_gamepadPointerNavigation;

    if (m_pointerNavigationEnabled && !m_overlayVisible && dpadToCursor
        && processPointerNavigation(device, key, pressed)) {
        return;
    }

    QSet<int> &pressedKeys = m_pressedKeys[device];
    if (pressed) {
        if (!deviceAllowed(device) || pressedKeys.contains(key)) {
            return;
        }
        pressedKeys.insert(key);
    } else {
        if (!pressedKeys.remove(key)) {
            return;
        }
    }

    if (device->getDeviceType() == DeviceGamepad) {
        restartGamepadInputTimer();
    }

    m_inputSystem->emitKey(key, pressed);
}

void ControllerManager::emitPointerMotion(Device *device, double deltaX, double deltaY)
{
    if (!deviceAllowed(device) || !m_inputSystem) {
        return;
    }

    if (device->getDeviceType() == DeviceGamepad) {
        restartGamepadInputTimer();
    }

    m_inputSystem->emitPointerMotion(deltaX, deltaY);
}

void ControllerManager::emitPointerButton(Device *device, int button, bool pressed)
{
    if (!m_inputSystem || !device) {
        return;
    }

    QSet<int> &pressedButtons = m_pressedPointerButtons[device];
    if (pressed) {
        if (!deviceAllowed(device) || pressedButtons.contains(button)) {
            return;
        }
        pressedButtons.insert(button);
    } else {
        if (!pressedButtons.remove(button)) {
            return;
        }
    }

    if (device->getDeviceType() == DeviceGamepad) {
        restartGamepadInputTimer();
    }

    m_inputSystem->emitPointerButton(button, pressed);
}

void ControllerManager::emitHomeAction()
{
    qDebug() << "Home action invoked";
    Q_EMIT homeActionRequested();
}

void ControllerManager::emitHomeAction(Device *device)
{
    if (!deviceAllowed(device)) {
        return;
    }

    if (device->getDeviceType() == DeviceGamepad) {
        restartGamepadInputTimer();
    }

    emitHomeAction();
}

ControllerManager::~ControllerManager()
{
    releaseAllPressedInput();
    m_connectedDevices.clear();
}

void ControllerManager::resetInputSystem()
{
    m_inputSystem.reset();

    std::unique_ptr<XdgRemoteDesktopSystem> inputSystem(new XdgRemoteDesktopSystem);
    if (inputSystem->init()) {
        m_inputSystem.reset(inputSystem.release());
        return;
    }

    // No input system available
    m_inputSystem.reset();
    qWarning() << "Could not setup input system, plasma-bigscreen-inputhandler will not be able to send events";
}

bool ControllerManager::enabled() const
{
    return m_enabled;
}

void ControllerManager::setEnabled(bool enabled)
{
    if (m_enabled == enabled) {
        return;
    }

    if (!enabled) {
        releaseAllPressedInput();
    }

    m_enabled = enabled;
    auto *settings = InputHandlerSettings::self();
    settings->setEnabled(enabled);
    settings->save();
    Q_EMIT enabledChanged(enabled);
}

bool ControllerManager::gameControllerEnabled() const
{
    return m_gameControllerEnabled;
}

void ControllerManager::setGameControllerEnabled(bool enabled)
{
    if (m_gameControllerEnabled == enabled) {
        return;
    }

    if (!enabled) {
        releasePressedInput(DeviceGamepad);
    }

    m_gameControllerEnabled = enabled;
    auto *settings = InputHandlerSettings::self();
    settings->setGameControllerEnabled(enabled);
    settings->save();
    Q_EMIT gameControllerEnabledChanged(enabled);
    Q_EMIT connectedControllersChanged();
}

bool ControllerManager::cecEnabled() const
{
    return m_cecEnabled;
}

void ControllerManager::setCecEnabled(bool enabled)
{
    if (m_cecEnabled == enabled) {
        return;
    }

    if (!enabled) {
        releasePressedInput(DeviceCEC);
    }

    m_disabledControllers.remove(QStringLiteral("cec"));
    m_cecEnabled = enabled;
    auto *settings = InputHandlerSettings::self();
    settings->setCecEnabled(enabled);
    settings->setDisabledControllers(QStringList(m_disabledControllers.values()));
    settings->save();
    Q_EMIT cecEnabledChanged(enabled);
    Q_EMIT connectedControllersChanged();
}

bool ControllerManager::controllerEnabled(const QString &uniqueIdentifier) const
{
    if (uniqueIdentifier == QStringLiteral("cec")) {
        return m_cecEnabled;
    }

    return !m_disabledControllers.contains(uniqueIdentifier);
}

void ControllerManager::setControllerEnabled(const QString &uniqueIdentifier, bool enabled)
{
    if (uniqueIdentifier.isEmpty() || controllerEnabled(uniqueIdentifier) == enabled) {
        return;
    }

    if (uniqueIdentifier == QStringLiteral("cec")) {
        setCecEnabled(enabled);
        return;
    }

    if (enabled) {
        m_disabledControllers.remove(uniqueIdentifier);
    } else {
        releasePressedInput(deviceForUniqueIdentifier(uniqueIdentifier));
        m_disabledControllers.insert(uniqueIdentifier);
    }

    auto *settings = InputHandlerSettings::self();
    settings->setDisabledControllers(QStringList(m_disabledControllers.values()));
    settings->save();
    Q_EMIT connectedControllersChanged();
}

bool ControllerManager::startButtonEnabledWhenSuppressed(const QString &uniqueIdentifier) const
{
    return !m_startButtonDisabledWhenSuppressedControllers.contains(uniqueIdentifier);
}

void ControllerManager::setStartButtonEnabledWhenSuppressed(const QString &uniqueIdentifier, bool enabled)
{
    if (uniqueIdentifier.isEmpty() || startButtonEnabledWhenSuppressed(uniqueIdentifier) == enabled) {
        return;
    }

    if (enabled) {
        m_startButtonDisabledWhenSuppressedControllers.remove(uniqueIdentifier);
    } else {
        releasePressedInput(deviceForUniqueIdentifier(uniqueIdentifier));
        m_startButtonDisabledWhenSuppressedControllers.insert(uniqueIdentifier);
    }

    auto *settings = InputHandlerSettings::self();
    settings->setStartButtonDisabledWhenSuppressedControllers(QStringList(m_startButtonDisabledWhenSuppressedControllers.values()));
    settings->save();
    Q_EMIT connectedControllersChanged();
}

QVariantList ControllerManager::connectedControllers() const
{
    QVariantList controllers;
    for (Device *device : m_connectedDevices) {
        QVariantMap controller;
        controller.insert(QStringLiteral("name"), device->getName());
        controller.insert(QStringLiteral("uniqueIdentifier"), device->getUniqueIdentifier());
        controller.insert(QStringLiteral("iconName"), device->iconName());
        controller.insert(QStringLiteral("controllerEnabled"), controllerEnabled(device->getUniqueIdentifier()));
        controller.insert(QStringLiteral("startButtonEnabledWhenSuppressed"), startButtonEnabledWhenSuppressed(device->getUniqueIdentifier()));

        switch (device->getDeviceType()) {
        case DeviceCEC:
            controller.insert(QStringLiteral("type"), QStringLiteral("cec"));
            controller.insert(QStringLiteral("enabled"), m_cecEnabled);
            break;
        case DeviceGamepad:
            controller.insert(QStringLiteral("type"), QStringLiteral("gameController"));
            controller.insert(QStringLiteral("enabled"), m_gameControllerEnabled);
            break;
        }

        controllers.append(std::move(controller));
    }
    return controllers;
}

bool ControllerManager::deviceAllowed(Device *device) const
{
    if (!m_enabled || !device) {
        return false;
    }

    if (!controllerEnabled(device->getUniqueIdentifier())) {
        return false;
    }

    switch (device->getDeviceType()) {
    case DeviceCEC:
        return m_cecEnabled;
    case DeviceGamepad:
        return m_gameControllerEnabled;
    }

    return false;
}

Device *ControllerManager::deviceForUniqueIdentifier(const QString &uniqueIdentifier) const
{
    for (Device *device : m_connectedDevices) {
        if (device && device->getUniqueIdentifier() == uniqueIdentifier) {
            return device;
        }
    }
    return nullptr;
}

void ControllerManager::releaseAllPressedInput()
{
    if (!m_inputSystem) {
        m_pressedKeys.clear();
        m_pressedPointerButtons.clear();
        m_pressedKeysWithoutDevice.clear();
        m_pressedPointerButtonsWithoutDevice.clear();
        return;
    }

    for (auto it = m_pressedKeys.begin(); it != m_pressedKeys.end(); ++it) {
        for (int key : std::as_const(it.value())) {
            m_inputSystem->emitKey(key, false);
        }
    }
    m_pressedKeys.clear();

    for (auto it = m_pressedPointerButtons.begin(); it != m_pressedPointerButtons.end(); ++it) {
        for (int button : std::as_const(it.value())) {
            m_inputSystem->emitPointerButton(button, false);
        }
    }
    m_pressedPointerButtons.clear();

    for (int key : std::as_const(m_pressedKeysWithoutDevice)) {
        m_inputSystem->emitKey(key, false);
    }
    m_pressedKeysWithoutDevice.clear();

    for (int button : std::as_const(m_pressedPointerButtonsWithoutDevice)) {
        m_inputSystem->emitPointerButton(button, false);
    }
    m_pressedPointerButtonsWithoutDevice.clear();
}

void ControllerManager::releasePressedInput(Device *device)
{
    if (!device) {
        return;
    }

    QSet<int> pressedKeys = m_pressedKeys.take(device);
    QSet<int> pressedButtons = m_pressedPointerButtons.take(device);
    if (!m_inputSystem) {
        return;
    }

    for (int key : pressedKeys) {
        m_inputSystem->emitKey(key, false);
    }
    for (int button : pressedButtons) {
        m_inputSystem->emitPointerButton(button, false);
    }
}

void ControllerManager::releasePressedInput(DeviceType type)
{
    QVector<Device *> devices = m_connectedDevices;
    for (Device *device : devices) {
        if (device && device->getDeviceType() == type) {
            releasePressedInput(device);
        }
    }
}

qint64 ControllerManager::msSinceLastGamepadInput() const
{
    if (!m_lastGamepadInputTimer.isValid()) {
        return std::numeric_limits<qint64>::max();
    }
    return m_lastGamepadInputTimer.elapsed();
}

void ControllerManager::restartGamepadInputTimer()
{
    m_lastGamepadInputTimer.start();
}

#include "moc_controllermanager.cpp"
