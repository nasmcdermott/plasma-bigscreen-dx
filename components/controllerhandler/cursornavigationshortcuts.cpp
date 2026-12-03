/*
 * SPDX-FileCopyrightText: 2026 na
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#include "cursornavigationshortcuts.h"

#include <QDebug>
#include <QAction>
#include <QDBusConnection>
#include <QDBusInterface>
#include <QVariant>
#include <QKeySequence>
#include <QLoggingCategory>

#include <KGlobalAccel>
#include <KLocalizedString>

#include <linux/input-event-codes.h>

Q_LOGGING_CATEGORY(m_log, "plasma.bigscreen.cursornav", QtDebugMsg)

// Distance moved per (repeated) key press, in pixels
static constexpr int MOVE_STEP_PX = 12;

CursorNavigationShortcuts::CursorNavigationShortcuts(QObject *parent)
    : QObject(parent)
{
}

bool CursorNavigationShortcuts::active() const
{
    return m_active;
}

void CursorNavigationShortcuts::setActive(bool active)
{
    if (m_active == active) {
        return;
    }

    qCDebug(m_log) << "setActive:" << active;
    m_active = active;
    if (m_active) {
        createActions();
        registerActions();
    } else {
        unregisterActions();
    }

    Q_EMIT activeChanged();
}

void CursorNavigationShortcuts::createActions()
{
    if (m_actionsCreated) {
        return;
    }
    m_actionsCreated = true;

    auto makeAction = [this](QAction *&ptr, const QString &name, const QString &text) {
        if (!ptr) {
            ptr = new QAction(this);
            ptr->setObjectName(name);
            ptr->setText(text);
        }
    };

    makeAction(m_up, QStringLiteral("cursor-up"), i18n("Move cursor up"));
    makeAction(m_down, QStringLiteral("cursor-down"), i18n("Move cursor down"));
    makeAction(m_left, QStringLiteral("cursor-left"), i18n("Move cursor left"));
    makeAction(m_right, QStringLiteral("cursor-right"), i18n("Move cursor right"));
    makeAction(m_click, QStringLiteral("cursor-click"), i18n("Click at cursor position"));
    makeAction(m_off, QStringLiteral("cursor-off"), i18n("Turn off cursor navigation"));

    // KGlobalAccel registers the actions and grabs the keys; we subscribe to
    // the resulting broadcast ourselves because the in-process QAction trigger
    // dispatch is not reliable across plasmashell restarts.
    auto bus = QDBusConnection::sessionBus();
    const auto signal = QStringLiteral("globalShortcutPressed");
    const auto sig = QStringLiteral("globalShortcutRepeated");
    QDBusConnection::sessionBus().connect(QStringLiteral("org.kde.kglobalaccel"),
                                          QStringLiteral("/component/plasmashell"),
                                          QStringLiteral("org.kde.kglobalaccel.Component"),
                                          signal,
                                          this,
                                          SLOT(processShortcutPressed(QString, QString, qlonglong)));
    QDBusConnection::sessionBus().connect(QStringLiteral("org.kde.kglobalaccel"),
                                          QStringLiteral("/component/plasmashell"),
                                          QStringLiteral("org.kde.kglobalaccel.Component"),
                                          sig,
                                          this,
                                          SLOT(processShortcutPressed(QString, QString, qlonglong)));
}

void CursorNavigationShortcuts::registerActions()
{
    qCDebug(m_log) << "registering shortcuts";
    auto *accel = KGlobalAccel::self();
    accel->setShortcut(m_up, {QKeySequence(Qt::Key_Up)});
    accel->setShortcut(m_down, {QKeySequence(Qt::Key_Down)});
    accel->setShortcut(m_left, {QKeySequence(Qt::Key_Left)});
    accel->setShortcut(m_right, {QKeySequence(Qt::Key_Right)});
    accel->setShortcut(m_click, {QKeySequence(Qt::Key_Return), QKeySequence(Qt::Key_Enter)});
    // Back/Escape is the emergency exit while cursor mode captures arrows
    accel->setShortcut(m_off, {QKeySequence(Qt::Key_Back), QKeySequence(Qt::Key_Escape)});
}

void CursorNavigationShortcuts::unregisterActions()
{
    auto *accel = KGlobalAccel::self();
    const QList<QAction *> actions{m_up, m_down, m_left, m_right, m_click, m_off};
    for (QAction *a : actions) {
        if (a) {
            accel->setShortcut(a, QList<QKeySequence>());
        }
    }
}

void CursorNavigationShortcuts::processShortcutPressed(const QString &component, const QString &name, qlonglong)
{
    qCDebug(m_log) << "shortcut pressed:" << component << name << "active=" << m_active;
    if (!m_active || component != QLatin1String("plasmashell")) {
        return;
    }
    if (name == QLatin1String("cursor-up")) {
        move(0, -MOVE_STEP_PX);
    } else if (name == QLatin1String("cursor-down")) {
        move(0, MOVE_STEP_PX);
    } else if (name == QLatin1String("cursor-left")) {
        move(-MOVE_STEP_PX, 0);
    } else if (name == QLatin1String("cursor-right")) {
        move(MOVE_STEP_PX, 0);
    } else if (name == QLatin1String("cursor-click")) {
        click(BTN_LEFT);
    } else if (name == QLatin1String("cursor-off")) {
        setActive(false);
        // Tell the daemon so gamepad/CEC paths stop routing to the pointer too
        QDBusInterface iface(QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                             QStringLiteral("/InputHandler"),
                             QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                             QDBusConnection::sessionBus(), this);
        iface.setProperty("pointerNavigationEnabled", QVariant(false));
    }
}

void CursorNavigationShortcuts::move(int dx, int dy)
{
    qCDebug(m_log) << "move(" << dx << "," << dy << ")";
    QDBusInterface iface(QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                         QStringLiteral("/InputHandler"),
                         QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                         QDBusConnection::sessionBus(), this);
    iface.asyncCall(QStringLiteral("emitPointerDelta"), (double)dx, (double)dy);
}

void CursorNavigationShortcuts::click(int button)
{
    qCDebug(m_log) << "click(" << button << ")";
    QDBusInterface iface(QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                         QStringLiteral("/InputHandler"),
                         QStringLiteral("org.kde.plasma.bigscreen.inputhandler"),
                         QDBusConnection::sessionBus(), this);
    iface.asyncCall(QStringLiteral("emitPointerClick"), button);
}
