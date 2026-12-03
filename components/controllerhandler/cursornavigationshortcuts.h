/*
 * SPDX-FileCopyrightText: 2026 na
 * SPDX-License-Identifier: GPL-2.0-or-later
 */
#pragma once

#include <QObject>
#include <QQmlEngine>
#include <QSet>

class QAction;

/**
 * Consumes directional keyboard input globally (via KGlobalAccel) while cursor
 * navigation is active, and forwards it as pointer motion / clicks to the
 * inputhandler daemon's DBus interface.
 *
 * This is what lets arrow keys and OK/Enter from a keyboard - or any uinput
 * keyboard bridge (e.g. Apple TV Remote Bridge, ydotool) - move the cursor in
 * whatever app is focused.
 */
class CursorNavigationShortcuts : public QObject
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(bool active READ active WRITE setActive NOTIFY activeChanged)

public:
    explicit CursorNavigationShortcuts(QObject *parent = nullptr);

    bool active() const;
    void setActive(bool active);

Q_SIGNALS:
    void activeChanged();

private:
    void createActions();
    void registerActions();
    void unregisterActions();

private Q_SLOTS:
    void processShortcutPressed(const QString &component, const QString &name, qlonglong timestamp);

private:
    void move(int dx, int dy);
    void click(int button);

    bool m_active = false;
    bool m_actionsCreated = false;

    QAction *m_left = nullptr;
    QAction *m_right = nullptr;
    QAction *m_up = nullptr;
    QAction *m_down = nullptr;
    QAction *m_click = nullptr;
    QAction *m_off = nullptr;
};
