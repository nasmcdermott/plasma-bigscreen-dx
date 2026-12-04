// SPDX-FileCopyrightText: 2026 Devin Lin <devin@kde.org>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "controllerhandlerstatus.h"

#include <QDBusConnection>
#include <QDBusConnectionInterface>
#include <QDBusReply>

static const QString SERVICE = QStringLiteral("org.kde.plasma.bigscreen.inputhandler");
static const QString PATH = QStringLiteral("/InputHandler");
static const QString IFACE = QStringLiteral("org.kde.plasma.bigscreen.inputhandler");

ControllerHandlerStatus::ControllerHandlerStatus(QObject *parent)
    : QObject(parent)
    , m_serviceWatcher(new QDBusServiceWatcher(SERVICE,
                                               QDBusConnection::sessionBus(),
                                               QDBusServiceWatcher::WatchForRegistration | QDBusServiceWatcher::WatchForUnregistration,
                                               this))
{
    connect(m_serviceWatcher, &QDBusServiceWatcher::serviceRegistered, this, &ControllerHandlerStatus::connectToService);
    connect(m_serviceWatcher, &QDBusServiceWatcher::serviceUnregistered, this, &ControllerHandlerStatus::disconnectFromService);

    // Reconciliation: DBus signals can be missed (daemon restart races,
    // dropped connections). Poll the daemon's properties periodically so
    // cached state cannot stay stale; every callback is change-guarded, so
    // no-ops are cheap.
    m_reconcileTimer = new QTimer(this);
    m_reconcileTimer->setInterval(10 * 1000);
    connect(m_reconcileTimer, &QTimer::timeout, this, &ControllerHandlerStatus::updateConnectionStatus);
    m_reconcileTimer->start();

    if (QDBusConnection::sessionBus().interface()->isServiceRegistered(SERVICE)) {
        connectToService();
    }
}

ControllerHandlerStatus::~ControllerHandlerStatus()
{
    disconnectFromService();
}

void ControllerHandlerStatus::connectToService()
{
    if (m_dbusInterface) {
        return;
    }

    m_dbusInterface = new QDBusInterface(SERVICE, PATH, IFACE, QDBusConnection::sessionBus(), this);

    if (!m_dbusInterface->isValid()) {
        qWarning() << "Failed to connect to InputHandler DBus interface:" << m_dbusInterface->lastError().message();
        delete m_dbusInterface;
        m_dbusInterface = nullptr;
        return;
    }

    auto bus = QDBusConnection::sessionBus();
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("sdlControllerAdded"), this, SLOT(onSdlControllerAdded(QString)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("sdlControllerRemoved"), this, SLOT(onSdlControllerRemoved(QString)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("cecControllerAdded"), this, SLOT(onCecControllerAdded(QString)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("cecControllerRemoved"), this, SLOT(onCecControllerRemoved(QString)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("inputSuppressedChanged"), this, SLOT(onInputSuppressedChanged(bool, bool)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("enabledChanged"), this, SLOT(onEnabledChanged(bool)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("gameControllerEnabledChanged"), this, SLOT(onGameControllerEnabledChanged(bool)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("pointerNavigationEnabledChanged"), this, SLOT(onPointerNavigationEnabledChanged(bool)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("pointerStepChanged"), this, SLOT(onPointerStepChanged(double)));
    bus.connect(SERVICE, PATH, IFACE, QStringLiteral("homeActionRequested"), this, SIGNAL(homeActionRequested()));

    m_serviceAvailable = true;
    Q_EMIT serviceAvailableChanged();

    updateConnectionStatus();
}

void ControllerHandlerStatus::disconnectFromService()
{
    if (m_dbusInterface) {
        auto bus = QDBusConnection::sessionBus();
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("sdlControllerAdded"), this, SLOT(onSdlControllerAdded(QString)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("sdlControllerRemoved"), this, SLOT(onSdlControllerRemoved(QString)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("cecControllerAdded"), this, SLOT(onCecControllerAdded(QString)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("cecControllerRemoved"), this, SLOT(onCecControllerRemoved(QString)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("inputSuppressedChanged"), this, SLOT(onInputSuppressedChanged(bool, bool)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("enabledChanged"), this, SLOT(onEnabledChanged(bool)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("gameControllerEnabledChanged"), this, SLOT(onGameControllerEnabledChanged(bool)));
    bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("pointerNavigationEnabledChanged"), this, SLOT(onPointerNavigationEnabledChanged(bool)));
    bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("pointerStepChanged"), this, SLOT(onPointerStepChanged(double)));
        bus.disconnect(SERVICE, PATH, IFACE, QStringLiteral("homeActionRequested"), this, SIGNAL(homeActionRequested()));

        delete m_dbusInterface;
        m_dbusInterface = nullptr;
    }

    if (m_serviceAvailable) {
        m_serviceAvailable = false;
        Q_EMIT serviceAvailableChanged();
    }
}

void ControllerHandlerStatus::updateConnectionStatus()
{
    if (!m_dbusInterface || !m_dbusInterface->isValid()) {
        return;
    }

    bool newSdlConnected = isSdlControllerConnected();
    bool newCecConnected = isCecControllerConnected();
    bool newInputSuppressed = m_dbusInterface->property("inputSuppressed").toBool();
    bool newInputManuallySuppressed = m_dbusInterface->property("inputManuallySuppressed").toBool();
    bool newEnabled = m_dbusInterface->property("enabled").toBool();
    bool newGameControllerEnabled = m_dbusInterface->property("gameControllerEnabled").toBool();
    bool newPointerNavigationEnabled = m_dbusInterface->property("pointerNavigationEnabled").toBool();
    double newPointerStep = m_dbusInterface->property("pointerStep").toDouble();

    if (newSdlConnected != m_sdlControllerConnected) {
        m_sdlControllerConnected = newSdlConnected;
        Q_EMIT sdlControllerConnectedChanged();
    }

    if (newCecConnected != m_cecControllerConnected) {
        m_cecControllerConnected = newCecConnected;
        Q_EMIT cecControllerConnectedChanged();
    }

    if (newInputSuppressed != m_inputSuppressed || newInputManuallySuppressed != m_inputManuallySuppressed) {
        m_inputSuppressed = newInputSuppressed;
        m_inputManuallySuppressed = newInputManuallySuppressed;
        Q_EMIT inputSuppressedChanged(newInputSuppressed, !newInputManuallySuppressed);
    }

    if (newEnabled != m_enabled) {
        m_enabled = newEnabled;
        Q_EMIT enabledChanged();
    }

    if (newGameControllerEnabled != m_gameControllerEnabled) {
        m_gameControllerEnabled = newGameControllerEnabled;
        Q_EMIT gameControllerEnabledChanged();
    }

    if (newPointerNavigationEnabled != m_pointerNavigationEnabled) {
        m_pointerNavigationEnabled = newPointerNavigationEnabled;
        Q_EMIT pointerNavigationEnabledChanged();
    }

    if (newPointerStep != m_pointerStep) {
        m_pointerStep = newPointerStep;
        Q_EMIT pointerStepChanged();
    }
}

bool ControllerHandlerStatus::sdlControllerConnected() const
{
    return m_sdlControllerConnected;
}
bool ControllerHandlerStatus::cecControllerConnected() const
{
    return m_cecControllerConnected;
}
bool ControllerHandlerStatus::serviceAvailable() const
{
    return m_serviceAvailable;
}
bool ControllerHandlerStatus::inputSuppressed() const
{
    return m_inputSuppressed;
}

bool ControllerHandlerStatus::inputManuallySuppressed() const
{
    return m_inputManuallySuppressed;
}

bool ControllerHandlerStatus::enabled() const
{
    return m_enabled;
}

bool ControllerHandlerStatus::gameControllerEnabled() const
{
    return m_gameControllerEnabled;
}

bool ControllerHandlerStatus::pointerNavigationEnabled() const
{
    return m_pointerNavigationEnabled;
}

double ControllerHandlerStatus::pointerStep() const
{
    return m_pointerStep;
}

void ControllerHandlerStatus::setPointerStep(double step)
{
    if (!m_dbusInterface) {
        return;
    }
    m_dbusInterface->setProperty("pointerStep", qBound(1.0, step, 15.0));
}

void ControllerHandlerStatus::setPointerNavigationEnabled(bool enabled)
{
    if (!m_dbusInterface) {
        return;
    }

    // Truth is owned by the inputhandler service; the change notification
    // updates this property when the service emits pointerNavigationEnabledChanged.
    m_dbusInterface->setProperty("pointerNavigationEnabled", enabled);
}

void ControllerHandlerStatus::setOverlayVisibility(bool visible)
{
    if (!m_dbusInterface) {
        return;
    }
    m_dbusInterface->setProperty("overlayVisible", visible);
}

void ControllerHandlerStatus::nudgeCursor(double dx, double dy)
{
    if (!m_dbusInterface) {
        return;
    }

    m_dbusInterface->asyncCall(QStringLiteral("emitPointerDelta"), dx, dy);
}

void ControllerHandlerStatus::clickCursor(int button)
{
    if (!m_dbusInterface) {
        return;
    }

    m_dbusInterface->asyncCall(QStringLiteral("emitPointerClick"), button);
}

void ControllerHandlerStatus::setInputSuppressed(bool suppress)
{
    if (m_dbusInterface) {
        m_dbusInterface->setProperty("inputSuppressed", suppress);
    }
}

void ControllerHandlerStatus::beginIgnoreSuppression()
{
    if (m_dbusInterface) {
        m_dbusInterface->asyncCall(QStringLiteral("beginIgnoreSuppression"));
    }
}

void ControllerHandlerStatus::endIgnoreSuppression()
{
    if (m_dbusInterface) {
        m_dbusInterface->asyncCall(QStringLiteral("endIgnoreSuppression"));
    }
}

bool ControllerHandlerStatus::isSdlControllerConnected()
{
    if (!m_dbusInterface)
        return false;
    QDBusReply<bool> reply = m_dbusInterface->call(QStringLiteral("isSdlControllerConnected"));
    return reply.isValid() ? reply.value() : false;
}

bool ControllerHandlerStatus::isCecControllerConnected()
{
    if (!m_dbusInterface)
        return false;
    QDBusReply<bool> reply = m_dbusInterface->call(QStringLiteral("isCecControllerConnected"));
    return reply.isValid() ? reply.value() : false;
}

void ControllerHandlerStatus::onSdlControllerAdded(const QString &name)
{
    m_sdlControllerConnected = true;
    Q_EMIT sdlControllerConnectedChanged();
    Q_EMIT sdlControllerAdded(name);
}

void ControllerHandlerStatus::onSdlControllerRemoved(const QString &name)
{
    m_sdlControllerConnected = isSdlControllerConnected();
    Q_EMIT sdlControllerConnectedChanged();
    Q_EMIT sdlControllerRemoved(name);
}

void ControllerHandlerStatus::onCecControllerAdded(const QString &name)
{
    m_cecControllerConnected = true;
    Q_EMIT cecControllerConnectedChanged();
    Q_EMIT cecControllerAdded(name);
}

void ControllerHandlerStatus::onCecControllerRemoved(const QString &name)
{
    m_cecControllerConnected = isCecControllerConnected();
    Q_EMIT cecControllerConnectedChanged();
    Q_EMIT cecControllerRemoved(name);
}

void ControllerHandlerStatus::onInputSuppressedChanged(bool suppressed, bool automatic)
{
    // Fetch the current manual suppression state from DBus
    bool newManuallySuppressed = m_inputManuallySuppressed;
    if (m_dbusInterface) {
        newManuallySuppressed = m_dbusInterface->property("inputManuallySuppressed").toBool();
    }

    if (m_inputSuppressed != suppressed || m_inputManuallySuppressed != newManuallySuppressed) {
        m_inputSuppressed = suppressed;
        m_inputManuallySuppressed = newManuallySuppressed;
        Q_EMIT inputSuppressedChanged(suppressed, automatic);
    }
}

void ControllerHandlerStatus::onEnabledChanged(bool enabled)
{
    if (m_enabled != enabled) {
        m_enabled = enabled;
        Q_EMIT enabledChanged();
    }
}

void ControllerHandlerStatus::onGameControllerEnabledChanged(bool enabled)
{
    if (m_gameControllerEnabled != enabled) {
        m_gameControllerEnabled = enabled;
        Q_EMIT gameControllerEnabledChanged();
    }
}

void ControllerHandlerStatus::onPointerStepChanged(double step)
{
    if (step != m_pointerStep) {
        m_pointerStep = step;
        Q_EMIT pointerStepChanged();
    }
}

void ControllerHandlerStatus::onPointerNavigationEnabledChanged(bool enabled)
{
    if (m_pointerNavigationEnabled != enabled) {
        m_pointerNavigationEnabled = enabled;
        Q_EMIT pointerNavigationEnabledChanged();
    }
}

#include "moc_controllerhandlerstatus.cpp"
