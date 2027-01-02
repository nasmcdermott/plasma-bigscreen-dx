/*
    SPDX-FileCopyrightText: 2016 Aditya Mehra <aix.m@outlook.com>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "shortcuts.h"
#include <KConfigGroup>
#include <QDBusAbstractAdaptor>
#include <QDBusConnection>
#include <QObject>
#include <QStringList>
#include <QVariantMap>

/*
 * Adaptor class for interface org.kde.biglauncher
 */
class BigLauncherDbusAdapterInterface : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.biglauncher")

public:
    BigLauncherDbusAdapterInterface(QObject *parent = nullptr);
    virtual ~BigLauncherDbusAdapterInterface();

    static BigLauncherDbusAdapterInterface *instance();

    void init(const KConfigGroup &config);
    Q_INVOKABLE QString getMethod(const QString &method);

public: // PROPERTIES
public Q_SLOTS: // METHODS
    Q_SCRIPTABLE void useColoredTiles(const bool &coloredTiles);
    Q_SCRIPTABLE bool coloredTilesActive();

    Q_SCRIPTABLE void useWallpaperBlur(const bool &wallpaperBlur);
    Q_SCRIPTABLE bool wallpaperBlurActive();

    Q_SCRIPTABLE void setShowWatchNext(const bool &showWatchNext);
    Q_SCRIPTABLE bool showWatchNextActive();

    Q_SCRIPTABLE void setShowWeather(const bool &showWeather);
    Q_SCRIPTABLE bool showWeatherActive();

    Q_SCRIPTABLE void setWeatherLocation(const QString &weatherLocation);
    Q_SCRIPTABLE QString weatherLocationActive();

    Q_SCRIPTABLE void setWeatherUnits(const QString &weatherUnits);
    Q_SCRIPTABLE QString weatherUnitsActive();

    Q_SCRIPTABLE void setShowWeatherLocation(const bool &showWeatherLocation);
    Q_SCRIPTABLE bool showWeatherLocationActive();

    Q_SCRIPTABLE void setShowHero(const bool &showHero);
    Q_SCRIPTABLE bool showHeroActive();

    Q_SCRIPTABLE void setHeroGradients(const bool &heroGradients);
    Q_SCRIPTABLE bool heroGradientsActive();

    Q_SCRIPTABLE void setSteamGridDbApiKey(const QString &steamGridDbApiKey);
    Q_SCRIPTABLE QString steamGridDbApiKeyActive();

    Q_SCRIPTABLE void setBoldRowTitles(const bool &boldRowTitles);
    Q_SCRIPTABLE bool boldRowTitlesActive();

    Q_SCRIPTABLE void setShowRecent(const bool &showRecent);
    Q_SCRIPTABLE bool showRecentActive();

    Q_SCRIPTABLE void setShowApplications(const bool &showApplications);
    Q_SCRIPTABLE bool showApplicationsActive();

    Q_SCRIPTABLE void setShowGames(const bool &showGames);
    Q_SCRIPTABLE bool showGamesActive();

    Q_SCRIPTABLE void setClockScale(const int &clockScale);
    Q_SCRIPTABLE int clockScaleActive();

    Q_SCRIPTABLE void setClockWeight(const int &clockWeight);
    Q_SCRIPTABLE int clockWeightActive();

    Q_SCRIPTABLE void setClockLetterSpacing(const int &clockLetterSpacing);
    Q_SCRIPTABLE int clockLetterSpacingActive();

    Q_SCRIPTABLE void setClockShowSeconds(const bool &clockShowSeconds);
    Q_SCRIPTABLE bool clockShowSecondsActive();

    Q_SCRIPTABLE void setClockShowClock(const bool &clockShowClock);
    Q_SCRIPTABLE bool clockShowClockActive();

    Q_SCRIPTABLE void setClockShowDate(const bool &clockShowDate);
    Q_SCRIPTABLE bool clockShowDateActive();

    Q_SCRIPTABLE void setSearchLauncherApp(const QString &searchLauncherApp);
    Q_SCRIPTABLE QString searchLauncherAppActive();

    Q_SCRIPTABLE void setAppArtwork(const QString &appId, const QVariantMap &artwork);
    Q_SCRIPTABLE void clearAppArtwork(const QString &appId);
    Q_SCRIPTABLE QVariantMap appArtwork(const QString &appId);

    Q_SCRIPTABLE void activateWallpaperSelector();
    Q_SCRIPTABLE QString activateSettingsShortcut();
    Q_SCRIPTABLE QString activateTasksShortcut();
    Q_SCRIPTABLE QString displayHomeScreenShortcut();
    Q_SCRIPTABLE QString displayHomeOverlayShortcut();
    Q_SCRIPTABLE QString displaySearchShortcut();

    Q_SCRIPTABLE bool setActivateSettingsShortcut(const QString &shortcut);
    Q_SCRIPTABLE bool setActivateTasksShortcut(const QString &shortcut);
    Q_SCRIPTABLE bool setDisplayHomeScreenShortcut(const QString &shortcut);
    Q_SCRIPTABLE bool setDisplayHomeOverlayShortcut(const QString &shortcut);
    Q_SCRIPTABLE bool setDisplaySearchShortcut(const QString &shortcut);

    Q_SCRIPTABLE void resetActivateSettingsShortcut();
    Q_SCRIPTABLE void resetActivateTasksShortcut();
    Q_SCRIPTABLE void resetDisplayHomeScreenShortcut();
    Q_SCRIPTABLE void resetDisplayHomeOverlayShortcut();
    Q_SCRIPTABLE void resetDisplaySearchShortcut();

Q_SIGNALS: // SIGNALS
    Q_SCRIPTABLE void useColoredTilesChanged(const bool &msgUseColoredTiles);
    Q_SCRIPTABLE void useWallpaperBlurChanged(const bool &msgUseWallpaperBlur);
    Q_SCRIPTABLE void showWatchNextChanged(const bool &msgShowWatchNext);
    Q_SCRIPTABLE void showWeatherChanged(const bool &msgShowWeather);
    Q_SCRIPTABLE void weatherLocationChanged(const QString &msgWeatherLocation);
    Q_SCRIPTABLE void weatherUnitsChanged(const QString &msgWeatherUnits);
    Q_SCRIPTABLE void showWeatherLocationChanged(const bool &msgShowWeatherLocation);
    Q_SCRIPTABLE void showHeroChanged(const bool &msgShowHero);
    Q_SCRIPTABLE void heroGradientsChanged(const bool &msgHeroGradients);
    Q_SCRIPTABLE void steamGridDbApiKeyChanged(const QString &msgSteamGridDbApiKey);
    Q_SCRIPTABLE void boldRowTitlesChanged(const bool &msgBoldRowTitles);
    Q_SCRIPTABLE void showRecentChanged(const bool &msgShowRecent);
    Q_SCRIPTABLE void showApplicationsChanged(const bool &msgShowApplications);
    Q_SCRIPTABLE void showGamesChanged(const bool &msgShowGames);
    Q_SCRIPTABLE void clockScaleChanged(const int &msgClockScale);
    Q_SCRIPTABLE void clockWeightChanged(const int &msgClockWeight);
    Q_SCRIPTABLE void clockLetterSpacingChanged(const int &msgClockLetterSpacing);
    Q_SCRIPTABLE void clockShowSecondsChanged(const bool &msgClockShowSeconds);
    Q_SCRIPTABLE void clockShowClockChanged(const bool &msgClockShowClock);
    Q_SCRIPTABLE void clockShowDateChanged(const bool &msgClockShowDate);
    Q_SCRIPTABLE void searchLauncherAppChanged(const QString &msgSearchLauncherApp);
    void activateWallpaperSelectorRequested();

private:
    KConfigGroup m_config;
    Shortcuts *m_shortcuts;

    bool m_initialized{false};
};
