// SPDX-FileCopyrightText: 2024 Aditya Mehra <aix.m@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

#include "shortcuts.h"

#include <KLocalizedString>
#include <QAction>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QLoggingCategory>
#include <QTimer>

#include <linux/input-event-codes.h>

// Cursor navigation action set; registered/unregistered with KGlobalAccel on
// demand. Key bindings are intentionally identical to the D-pad cursor mode
// keys (arrows,Enter/OK) so keyboards and keyboard-input remote bridges
// behave like the gamepad cursor.
static const int MOVE_STEP_PX = 12;

struct CursorAction
{
    const char *objectName;
    const char *friendlyName;
    QList<QKeySequence> shortcuts;
    int dx;
    int dy;
    int button;
};

static const CursorAction cursorActions[] = {
    {"cursor-up", "Move cursor up", {QKeySequence(Qt::Key_Up)}, 0, -MOVE_STEP_PX, 0},
    {"cursor-down", "Move cursor down", {QKeySequence(Qt::Key_Down)}, 0, MOVE_STEP_PX, 0},
    {"cursor-left", "Move cursor left", {QKeySequence(Qt::Key_Left)}, -MOVE_STEP_PX, 0, 0},
    {"cursor-right", "Move cursor right", {QKeySequence(Qt::Key_Right)}, MOVE_STEP_PX, 0, 0},
    {"cursor-click", "Click at cursor position", {QKeySequence(Qt::Key_Return), QKeySequence(Qt::Key_Enter)}, 0, 0, BTN_LEFT},
    {"cursor-off", "Turn off cursor navigation", {QKeySequence(Qt::Key_Back), QKeySequence(Qt::Key_Escape)}, 0, 0, 0},
};
static const int cursorActionCount = sizeof(cursorActions) / sizeof(cursorActions[0]);


Shortcuts::Shortcuts(QObject *parent)
    : QObject(parent)
{
    initializeShortcuts();
}

Shortcuts* Shortcuts::instance()
{
    static Shortcuts* s_self = nullptr;
    if (!s_self) {
        s_self = new Shortcuts;
    }
    return s_self;
}
void Shortcuts::initializeShortcuts()
{


    toggleActivateSettingsAction = new QAction(this);
    toggleActivateSettingsAction->setObjectName(QStringLiteral("Toggle Bigscreen Settings"));
    toggleActivateSettingsAction->setText(i18n("Toggle Bigscreen Settings"));
    KGlobalAccel::self()->setGlobalShortcut(toggleActivateSettingsAction, Qt::Key_Settings);

    toggleActivateTasksAction = new QAction(this);
    toggleActivateTasksAction->setObjectName(QStringLiteral("Toggle Bigscreen Tasks Overview"));
    toggleActivateTasksAction->setText(i18n("Toggle Bigscreen Tasks Overview"));
    KGlobalAccel::self()->setGlobalShortcut(toggleActivateTasksAction, Qt::Key_Menu);

    toggleDisplayHomeScreenAction = new QAction(this);
    toggleDisplayHomeScreenAction->setObjectName(QStringLiteral("Toggle Bigscreen Home Screen"));
    toggleDisplayHomeScreenAction->setText(i18n("Toggle Bigscreen Home Screen"));
    KGlobalAccel::self()->setGlobalShortcut(toggleDisplayHomeScreenAction, Qt::Key_HomePage);

    toggleDisplayHomeOverlayAction = new QAction(this);
    toggleDisplayHomeOverlayAction->setObjectName(QStringLiteral("Toggle Bigscreen Home Overlay"));
    toggleDisplayHomeOverlayAction->setText(i18n("Toggle Bigscreen Home Overlay"));
    KGlobalAccel::self()->setGlobalShortcut(toggleDisplayHomeOverlayAction, Qt::META | Qt::Key_O);

    toggleDisplaySearchAction = new QAction(this);
    toggleDisplaySearchAction->setObjectName(QStringLiteral("Toggle Bigscreen Search"));
    toggleDisplaySearchAction->setText(i18n("Toggle Bigscreen Search"));
    KGlobalAccel::self()->setGlobalShortcut(toggleDisplaySearchAction, Qt::META | Qt::Key_S);

    connect(toggleActivateSettingsAction, &QAction::triggered, this, [this]() {
        Q_EMIT toggleSettingsOverlay();
    });

    connect(toggleActivateTasksAction, &QAction::triggered, this, [this]() {
        Q_EMIT toggleTasksOverlay();
    });

    connect(toggleDisplayHomeScreenAction, &QAction::triggered, this, [this]() {
        Q_EMIT toggleHomeScreen();
    });

    connect(toggleDisplayHomeOverlayAction, &QAction::triggered, this, [this]() {
        Q_EMIT toggleHomeOverlay();
    });

    connect(toggleDisplaySearchAction, &QAction::triggered, this, [this]() {
        Q_EMIT toggleSearch();
    });

    QTimer *clickHoldTimer = m_clickHoldTimer = new QTimer(this);
    m_clickHoldTimer->setSingleShot(true);
    m_clickHoldTimer->setInterval(300);
    connect(clickHoldTimer, &QTimer::timeout, this, [this]() {
        // Held long enough: one right click, no left click at all
        m_clickConversionDone = true;
        cursorDBusInterface()->asyncCall(QStringLiteral("clickPointerButton"), BTN_RIGHT);
    });

    auto bus = QDBusConnection::sessionBus();
    bus.connect(QStringLiteral("org.kde.kglobalaccel"),
                QStringLiteral("/component/plasmashell"),
                QStringLiteral("org.kde.kglobalaccel.Component"),
                QStringLiteral("globalShortcutPressed"),
                this, SLOT(cursorShortcutPressed(QString, QString, qlonglong)));
    bus.connect(QStringLiteral("org.kde.kglobalaccel"),
                QStringLiteral("/component/plasmashell"),
                QStringLiteral("org.kde.kglobalaccel.Component"),
                QStringLiteral("globalShortcutRepeated"),
                this, SLOT(cursorShortcutRepeated(QString, QString, qlonglong)));
    bus.connect(QStringLiteral("org.kde.kglobalaccel"),
                QStringLiteral("/component/plasmashell"),
                QStringLiteral("org.kde.kglobalaccel.Component"),
                QStringLiteral("globalShortcutReleased"),
                this, SLOT(cursorShortcutReleased(QString, QString, qlonglong)));
}

QList<QKeySequence> Shortcuts::activateSettingsShortcut() const
{
    return KGlobalAccel::self()->shortcut(toggleActivateSettingsAction);
}

QList<QKeySequence> Shortcuts::activateTasksShortcut() const
{
    return KGlobalAccel::self()->shortcut(toggleActivateTasksAction);
}

QList<QKeySequence> Shortcuts::displayHomeScreenShortcut() const
{
    return KGlobalAccel::self()->shortcut(toggleDisplayHomeScreenAction);
}

QList<QKeySequence> Shortcuts::displayHomeOverlayShortcut() const
{
    return KGlobalAccel::self()->shortcut(toggleDisplayHomeOverlayAction);
}

QList<QKeySequence> Shortcuts::displaySearchShortcut() const
{
    return KGlobalAccel::self()->shortcut(toggleDisplaySearchAction);
}

bool Shortcuts::setActivateSettingsShortcut(const QKeySequence &shortcut)
{
    return KGlobalAccel::self()->setShortcut(toggleActivateSettingsAction, {shortcut}, KGlobalAccel::NoAutoloading);
}

bool Shortcuts::setActivateTasksShortcut(const QKeySequence &shortcut)
{
    return KGlobalAccel::self()->setShortcut(toggleActivateTasksAction, {shortcut}, KGlobalAccel::NoAutoloading);
}

bool Shortcuts::setDisplayHomeScreenShortcut(const QKeySequence &shortcut)
{
    return KGlobalAccel::self()->setShortcut(toggleDisplayHomeScreenAction, {shortcut}, KGlobalAccel::NoAutoloading);
}

bool Shortcuts::setDisplayHomeOverlayShortcut(const QKeySequence &shortcut)
{
    return KGlobalAccel::self()->setShortcut(toggleDisplayHomeOverlayAction, {shortcut}, KGlobalAccel::NoAutoloading);
}

bool Shortcuts::setDisplaySearchShortcut(const QKeySequence &shortcut)
{
    return KGlobalAccel::self()->setShortcut(toggleDisplaySearchAction, {shortcut}, KGlobalAccel::NoAutoloading);
}

void Shortcuts::resetActivateSettingsShortcut()
{
    auto defaultShortcuts = KGlobalAccel::self()->defaultShortcut(toggleActivateSettingsAction);
    for (const auto &shortcut : defaultShortcuts) {
        setActivateSettingsShortcut(shortcut);
    }
}

void Shortcuts::resetActivateTasksShortcut()
{
    auto defaultShortcuts = KGlobalAccel::self()->defaultShortcut(toggleActivateTasksAction);
    for (const auto &shortcut : defaultShortcuts) {
        setActivateTasksShortcut(shortcut);
    }
}

void Shortcuts::resetDisplayHomeScreenShortcut()
{
    auto defaultShortcuts = KGlobalAccel::self()->defaultShortcut(toggleDisplayHomeScreenAction);
    for (const auto &shortcut : defaultShortcuts) {
        setDisplayHomeScreenShortcut(shortcut);
    }
}

void Shortcuts::resetDisplayHomeOverlayShortcut()
{
    auto defaultShortcuts = KGlobalAccel::self()->defaultShortcut(toggleDisplayHomeOverlayAction);
    for (const auto &shortcut : defaultShortcuts) {
        setDisplayHomeOverlayShortcut(shortcut);
    }
}

void Shortcuts::setCursorShortcuts(bool active)
{
    // Only short-circuit when going active while already active. When going
    // inactive, always unregister: the in-memory flag can disagree with
    // reality (missed daemon signals, plasmashell restarts while the
    // bindings were still registered), and KGlobalAccel calls are cheap and
    // idempotent. A stale registered binding would keep eating arrow keys
    // and steering the cursor with cursor navigation off.
    if (m_cursorShortcutsActive == active && active) {
        return;
    }
    m_cursorShortcutsActive = active;

    for (int i = 0; i < cursorActionCount; i++) {
        const auto &spec = cursorActions[i];
        const QString name = QString::fromLatin1(spec.objectName);
        QAction *cursorAction = m_cursorActions.value(name, nullptr);
        if (!cursorAction) {
            cursorAction = new QAction(this);
            cursorAction->setObjectName(name);
            cursorAction->setText(QString::fromLatin1(spec.friendlyName));
            m_cursorActions.insert(name, cursorAction);

            const int sx = spec.dx;
            const int sy = spec.dy;
            const int sb = spec.button;
            connect(cursorAction, &QAction::triggered, cursorAction, [this, name, sx, sy, sb]() {   //Qt.Key pressed
                if (!m_cursorShortcutsActive) {
                    return;
                }
                if (name == QLatin1String("cursor-off")) {
                    Q_EMIT cursorOff();
                }
                // clicks/arrows all ride the broadcast hold/release path
            });
        }
    }

    if (active) {
        for (int i = 0; i < cursorActionCount; i++) {
            const auto &spec = cursorActions[i];
            auto *action = m_cursorActions.value(QString::fromLatin1(spec.objectName));
            KGlobalAccel::self()->setShortcut(action, spec.shortcuts);
        }
    } else {
        for (int i = 0; i < cursorActionCount; i++) {
            const auto &spec = cursorActions[i];
            auto *action = m_cursorActions.value(QString::fromLatin1(spec.objectName));
            // Fully unregister: an empty setShortcut keeps the action laid on
            // the keyboard and eating keys in apps while inactive.
            KGlobalAccel::self()->setShortcut(action, {});
            KGlobalAccel::self()->removeAllShortcuts(action);
        }
    }
}

QDBusInterface *Shortcuts::cursorDBusInterface()
{
    if (!m_cursorIface) {
        m_cursorIface = new QDBusInterface(QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                                           QStringLiteral("/InputHandler"),
                                           QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                                           QDBusConnection::sessionBus(), this);
    }
    return m_cursorIface;
}



static int cursorDirDelta(const QString &name, bool &isDir)
{
    isDir = true;
    if (name == QLatin1String("cursor-up")) return -1;     // will become dy
    if (name == QLatin1String("cursor-down")) return 1;
    if (name == QLatin1String("cursor-left")) return -1;   // dx
    if (name == QLatin1String("cursor-right")) return 1;
    isDir = false;
    return 0;
}

void Shortcuts::cursorShortcutPressed(const QString &component, const QString &name, qlonglong)
{
    if (!m_cursorShortcutsActive || component != QLatin1String("plasmashell")) {
        return;
    }
    bool isDir = false;
    const int d = cursorDirDelta(name, isDir);
    if (isDir) {
        const bool vertical = name == QLatin1String("cursor-up") || name == QLatin1String("cursor-down");
        QDBusInterface *iface = cursorDBusInterface();
        if (vertical) {
            iface->asyncCall(QStringLiteral("holdPointerArrow"), 0, d);
        } else {
            iface->asyncCall(QStringLiteral("holdPointerArrow"), d, 0);
        }
    } else if (name == QLatin1String("cursor-click")) {
        // Wait for release: released within 300 ms => left click; held past
        // the timer => single right click (timeout above). No left press is
        // ever sent for a hold.
        m_clickConversionDone = false;
        m_clickHoldTimer->start();
    } else if (name == QLatin1String("cursor-off")) {
        Q_EMIT cursorOff();
    }
}

void Shortcuts::cursorShortcutRepeated(const QString &component, const QString &name, qlonglong)
{
    if (!m_cursorShortcutsActive || component != QLatin1String("plasmashell")) {
        return;
    }
    bool isDir = false;
    const int d = cursorDirDelta(name, isDir);
    if (isDir) {
        cursorShortcutPressed(component, name, 0);
    }
}

void Shortcuts::cursorShortcutReleased(const QString &component, const QString &name, qlonglong)
{
    if (!m_cursorShortcutsActive || component != QLatin1String("plasmashell")) {
        return;
    }
    bool isDir = false;
    const int d = cursorDirDelta(name, isDir);
    if (!isDir) {
        if (name == QLatin1String("cursor-click") && m_clickHoldTimer->isActive()) {
            // released quickly: this was a tap => left click
            m_clickHoldTimer->stop();
            cursorDBusInterface()->asyncCall(QStringLiteral("clickPointerButton"), BTN_LEFT);
        }
        m_clickConversionDone = false;
        return;
    }
    const bool vertical = name == QLatin1String("cursor-up") || name == QLatin1String("cursor-down");
    QDBusInterface *iface = cursorDBusInterface();
    if (vertical) {
        iface->asyncCall(QStringLiteral("releasePointerArrow"), 0, d);
    } else {
        iface->asyncCall(QStringLiteral("releasePointerArrow"), d, 0);
    }
}

void Shortcuts::resetDisplaySearchShortcut()
{
    auto defaultShortcuts = KGlobalAccel::self()->defaultShortcut(toggleDisplaySearchAction);
    for (const auto &shortcut : defaultShortcuts) {
        setDisplaySearchShortcut(shortcut);
    }
}