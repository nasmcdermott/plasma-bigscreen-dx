// SPDX-FileCopyrightText: 2024 Aditya Mehra <aix.m@outlook.com>
// SPDX-License-Identifier: GPL-2.0-or-later

// Create a singleton class instance for managing all bigscreen qactions and shortcuts.

#ifndef SHORTCUTS_H
#define SHORTCUTS_H

#include <QAction>
#include <QDBusInterface>
#include <QHash>
#include <QObject>
#include <KGlobalAccel>
#include <QKeySequence>

class Shortcuts : public QObject
{
    Q_OBJECT

public:
    static Shortcuts* instance();

    void initializeShortcuts();

    QList<QKeySequence> activateSettingsShortcut() const;
    QList<QKeySequence> activateTasksShortcut() const;
    QList<QKeySequence> displayHomeScreenShortcut() const;
    QList<QKeySequence> displayHomeOverlayShortcut() const;
    QList<QKeySequence> displaySearchShortcut() const;

    bool setActivateSettingsShortcut(const QKeySequence &shortcut);
    bool setActivateTasksShortcut(const QKeySequence &shortcut);
    bool setDisplayHomeScreenShortcut(const QKeySequence &shortcut);
    bool setDisplayHomeOverlayShortcut(const QKeySequence &shortcut);
    bool setDisplaySearchShortcut(const QKeySequence &shortcut);

    void resetActivateSettingsShortcut();
    void resetActivateTasksShortcut();
    void resetDisplayHomeScreenShortcut();
    void resetDisplayHomeOverlayShortcut();
    void resetDisplaySearchShortcut();

    // Cursor navigation: while active, Arrow/Return/Back keys are captured
    // globally (KGlobalAccel) and forwarded to the inputhandler daemon as
    // pointer deltas / clicks so keyboards and keyboard-input remote bridges
    // behave like the gamepad cursor. While inactive the keys are released
    // back to normal app navigation.
    Q_INVOKABLE void setCursorShortcuts(bool active);

private Q_SLOTS:
    void cursorShortcutPressed(const QString &component, const QString &name, qlonglong timestamp);
    void cursorShortcutRepeated(const QString &component, const QString &name, qlonglong timestamp);
    void cursorShortcutReleased(const QString &component, const QString &name, qlonglong timestamp);


Q_SIGNALS:
    void toggleSettingsOverlay();
    void toggleTasksOverlay();
    void toggleHomeScreen();
    void toggleHomeOverlay();
    void toggleSearch();

    void cursorNudge(int dx, int dy);
    void cursorClick(int button);
    void cursorOff();

private:
    explicit Shortcuts(QObject *parent = nullptr);

    QAction* toggleActivateSettingsAction;
    QAction* toggleActivateTasksAction;
    QAction* toggleDisplayHomeScreenAction;
    QAction *toggleDisplayHomeOverlayAction;
    QAction *toggleDisplaySearchAction;

    bool m_cursorShortcutsActive = false;
    bool m_clickConversionDone = false;
    QTimer *m_clickHoldTimer = nullptr;
    QHash<QString, QAction *> m_cursorActions;
    QDBusInterface *m_cursorIface = nullptr;

    QDBusInterface *cursorDBusInterface();
};

#endif // SHORTCUTS_H
