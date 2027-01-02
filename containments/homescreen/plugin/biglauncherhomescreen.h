/*
    SPDX-FileCopyrightText: 2021 Aditya Mehra <aix.m@outlook.com>
    SPDX-FileCopyrightText: 2015 Marco Martin <mart@kde.org>

    SPDX-License-Identifier: GPL-2.0-or-later
 */

#pragma once

#include <Plasma/Containment>
#include <QSet>
#include "biglauncher_dbus.h"

class ApplicationListModel;
class ApplicationListSearchModel;
class FavsManager;
class FavsListModel;
class QProcess;
class SessionManagement;
class Shortcuts;
class BigLauncherDbusAdapterInterface;
class WatchNextFeedModel;
class WatchNextKindFilterModel;

class HomeScreen : public Plasma::Containment
{
    Q_OBJECT
    Q_PROPERTY(ApplicationListSearchModel *applicationListModel READ applicationListModel CONSTANT)
    Q_PROPERTY(FavsListModel *favsListModel READ favsListModel CONSTANT)
    Q_PROPERTY(WatchNextFeedModel *watchNextModel READ watchNextModel CONSTANT)
    // Kind-split views of watchNextModel (see WatchNextKindFilterModel):
    // the Watch Next row without "next" cards, and the "Next up for you"
    // row with only "next" cards.
    Q_PROPERTY(WatchNextKindFilterModel *watchNextRowModel READ watchNextRowModel CONSTANT)
    Q_PROPERTY(WatchNextKindFilterModel *nextUpModel READ nextUpModel CONSTANT)
    // True while an out-of-process launcher plasmoid (search launcher) is
    // running. The home surface must not steal focus from its window.
    Q_PROPERTY(bool launchpadActive READ launchpadActive NOTIFY launchpadActiveChanged)

public:
    HomeScreen(QObject *parent, const KPluginMetaData &data, const QVariantList &args);
    ~HomeScreen() override;

    ApplicationListSearchModel *applicationListModel() const;
    BigLauncherDbusAdapterInterface *bigLauncherDbusAdapterInterface() const;
    FavsListModel *favsListModel() const;
    Shortcuts *shortcuts() const;
    WatchNextFeedModel *watchNextModel() const;
    WatchNextKindFilterModel *watchNextRowModel() const;
    WatchNextKindFilterModel *nextUpModel() const;
    bool launchpadActive() const;

    Q_INVOKABLE void openSettings(QString module = QString{});
    Q_INVOKABLE void openSearch();
    Q_INVOKABLE bool openLaunchpad(const QString &pluginId);
    Q_INVOKABLE void closeLaunchpad();
    Q_INVOKABLE void openTasks();
    Q_INVOKABLE void openHomeOverlay();
    Q_INVOKABLE void toggleLauncherGrid();
    Q_INVOKABLE void showOSD(const QString &text, const QString &iconName);
    Q_INVOKABLE void showAppLaunchScreen(const QString &appName, const QString &icon);
    Q_INVOKABLE void emitHomeOverlayOpenedSignal();

Q_SIGNALS:
    void minimizeAllTasksRequested();
    void openSearchRequested();
    void openTasksRequested();
    void openHomeOverlayRequested();
    void toggleLauncherGridRequested();
    void showAppLaunchScreenRequested(const QString &appName, const QString &icon);
    void homeOverlayOpened();
    void launchpadActiveChanged();

public Q_SLOTS:
    void executeCommand(const QString &command);

private:
    ApplicationListSearchModel *m_applicationListModel;
    SessionManagement *m_session;
    FavsListModel *m_favsListModel;
    WatchNextFeedModel *m_watchNextModel;
    WatchNextKindFilterModel *m_watchNextRowModel;
    WatchNextKindFilterModel *m_nextUpModel;
    QProcess *m_launchpadProcess = nullptr;
    QString m_launchpadPluginId;
    QSet<QString> m_validatedLaunchpads;
};
