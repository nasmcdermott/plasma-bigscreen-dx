/*
    SPDX-FileCopyrightText: 2016 Aditya Mehra <aix.m@outlook.com>
    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#include "biglauncher_dbus.h"
#include "biglauncheradaptor.h"
#include <QByteArray>
#include <QDBusMessage>
#include <QList>
#include <QMap>
#include <QMetaObject>
#include <QString>
#include <QVariant>

/*
 * Implementation of adaptor class BigLauncherDbusAdapterInterface
 */

BigLauncherDbusAdapterInterface *BigLauncherDbusAdapterInterface::instance()
{
    static BigLauncherDbusAdapterInterface *s_self = nullptr;
    if (!s_self) {
        s_self = new BigLauncherDbusAdapterInterface;
    }
    return s_self;
}

BigLauncherDbusAdapterInterface::BigLauncherDbusAdapterInterface(QObject *parent)
    : QObject(parent)
    , m_shortcuts{Shortcuts::instance()}
{
}

BigLauncherDbusAdapterInterface::~BigLauncherDbusAdapterInterface()
{
}

void BigLauncherDbusAdapterInterface::init(const KConfigGroup &config)
{
    if (!m_initialized) {
        m_config = config;

        new BiglauncherAdaptor{this};

        QDBusConnection dbus = QDBusConnection::sessionBus();
        dbus.registerObject(QStringLiteral("/BigLauncher"), this);
        dbus.registerService("org.kde.biglauncher");

        m_initialized = true;
    }
}

void BigLauncherDbusAdapterInterface::useColoredTiles(const bool &coloredTiles)
{
    m_config.writeEntry("coloredTiles", coloredTiles);
    m_config.sync();
    Q_EMIT useColoredTilesChanged(coloredTiles);
}

bool BigLauncherDbusAdapterInterface::coloredTilesActive()
{
    return m_config.readEntry("coloredTiles", true);
}

void BigLauncherDbusAdapterInterface::useWallpaperBlur(const bool &wallpaperBlur)
{
    m_config.writeEntry("wallpaperBlur", wallpaperBlur);
    m_config.sync();
    Q_EMIT useWallpaperBlurChanged(wallpaperBlur);
}

bool BigLauncherDbusAdapterInterface::wallpaperBlurActive()
{
    return m_config.readEntry("wallpaperBlur", false);
}

void BigLauncherDbusAdapterInterface::setShowWatchNext(const bool &showWatchNext)
{
    m_config.writeEntry("showWatchNext", showWatchNext);
    m_config.sync();
    Q_EMIT showWatchNextChanged(showWatchNext);
}

bool BigLauncherDbusAdapterInterface::showWatchNextActive()
{
    return m_config.readEntry("showWatchNext", true);
}

void BigLauncherDbusAdapterInterface::setShowWeather(const bool &showWeather)
{
    m_config.writeEntry("showWeather", showWeather);
    m_config.sync();
    Q_EMIT showWeatherChanged(showWeather);
}

bool BigLauncherDbusAdapterInterface::showWeatherActive()
{
    return m_config.readEntry("showWeather", true);
}

void BigLauncherDbusAdapterInterface::setWeatherLocation(const QString &weatherLocation)
{
    m_config.writeEntry("weatherLocation", weatherLocation);
    m_config.sync();
    Q_EMIT weatherLocationChanged(weatherLocation);
}

QString BigLauncherDbusAdapterInterface::weatherLocationActive()
{
    return m_config.readEntry("weatherLocation", QString());
}

void BigLauncherDbusAdapterInterface::setWeatherUnits(const QString &weatherUnits)
{
    m_config.writeEntry("weatherUnits", weatherUnits);
    m_config.sync();
    Q_EMIT weatherUnitsChanged(weatherUnits);
}

QString BigLauncherDbusAdapterInterface::weatherUnitsActive()
{
    return m_config.readEntry("weatherUnits", QStringLiteral("celsius"));
}

void BigLauncherDbusAdapterInterface::setShowWeatherLocation(const bool &showWeatherLocation)
{
    m_config.writeEntry("showWeatherLocation", showWeatherLocation);
    m_config.sync();
    Q_EMIT showWeatherLocationChanged(showWeatherLocation);
}

bool BigLauncherDbusAdapterInterface::showWeatherLocationActive()
{
    return m_config.readEntry("showWeatherLocation", true);
}

void BigLauncherDbusAdapterInterface::setShowHero(const bool &showHero)
{
    m_config.writeEntry("showHero", showHero);
    m_config.sync();
    Q_EMIT showHeroChanged(showHero);
}

bool BigLauncherDbusAdapterInterface::showHeroActive()
{
    return m_config.readEntry("showHero", true);
}

void BigLauncherDbusAdapterInterface::setSteamGridDbApiKey(const QString &steamGridDbApiKey)
{
    m_config.writeEntry("steamGridDbApiKey", steamGridDbApiKey);
    m_config.sync();
    Q_EMIT steamGridDbApiKeyChanged(steamGridDbApiKey);
}

QString BigLauncherDbusAdapterInterface::steamGridDbApiKeyActive()
{
    return m_config.readEntry("steamGridDbApiKey", QString());
}

void BigLauncherDbusAdapterInterface::setBoldRowTitles(const bool &boldRowTitles)
{
    m_config.writeEntry("boldRowTitles", boldRowTitles);
    m_config.sync();
    Q_EMIT boldRowTitlesChanged(boldRowTitles);
}

bool BigLauncherDbusAdapterInterface::boldRowTitlesActive()
{
    return m_config.readEntry("boldRowTitles", false);
}

void BigLauncherDbusAdapterInterface::setShowRecent(const bool &showRecent)
{
    m_config.writeEntry("showRecent", showRecent);
    m_config.sync();
    Q_EMIT showRecentChanged(showRecent);
}

bool BigLauncherDbusAdapterInterface::showRecentActive()
{
    return m_config.readEntry("showRecent", true);
}

void BigLauncherDbusAdapterInterface::setShowApplications(const bool &showApplications)
{
    m_config.writeEntry("showApplications", showApplications);
    m_config.sync();
    Q_EMIT showApplicationsChanged(showApplications);
}

bool BigLauncherDbusAdapterInterface::showApplicationsActive()
{
    return m_config.readEntry("showApplications", true);
}

void BigLauncherDbusAdapterInterface::setShowGames(const bool &showGames)
{
    m_config.writeEntry("showGames", showGames);
    m_config.sync();
    Q_EMIT showGamesChanged(showGames);
}

bool BigLauncherDbusAdapterInterface::showGamesActive()
{
    return m_config.readEntry("showGames", true);
}

void BigLauncherDbusAdapterInterface::activateWallpaperSelector()
{
    Q_EMIT activateWallpaperSelectorRequested();
}

QString BigLauncherDbusAdapterInterface::activateSettingsShortcut()
{
    QStringList qs;
    for (const QKeySequence &seq : m_shortcuts->activateSettingsShortcut()) {
        qs += seq.toString();
    }
    return qs.join(", ");
}

QString BigLauncherDbusAdapterInterface::activateTasksShortcut()
{
    QStringList qs;
    for (const QKeySequence &seq : m_shortcuts->activateTasksShortcut()) {
        qs += seq.toString();
    }
    return qs.join(", ");
}

QString BigLauncherDbusAdapterInterface::displayHomeScreenShortcut()
{
    QStringList qs;
    for (const QKeySequence &seq : m_shortcuts->displayHomeScreenShortcut()) {
        qs += seq.toString();
    }
    return qs.join(", ");
}

QString BigLauncherDbusAdapterInterface::displayHomeOverlayShortcut()
{
    QStringList qs;
    for (const QKeySequence &seq : m_shortcuts->displayHomeOverlayShortcut()) {
        qs += seq.toString();
    }
    return qs.join(", ");
}

QString BigLauncherDbusAdapterInterface::displaySearchShortcut()
{
    QStringList qs;
    for (const QKeySequence &seq : m_shortcuts->displaySearchShortcut()) {
        qs += seq.toString();
    }
    return qs.join(", ");
}


bool BigLauncherDbusAdapterInterface::setActivateSettingsShortcut(const QString &shortcut)
{
    QKeySequence seq = QKeySequence::fromString(shortcut);
    return m_shortcuts->setActivateSettingsShortcut(seq);
}

bool BigLauncherDbusAdapterInterface::setActivateTasksShortcut(const QString &shortcut)
{
    QKeySequence seq = QKeySequence::fromString(shortcut);
    return m_shortcuts->setActivateTasksShortcut(seq);
}

bool BigLauncherDbusAdapterInterface::setDisplayHomeScreenShortcut(const QString &shortcut)
{
    QKeySequence seq = QKeySequence::fromString(shortcut);
    return m_shortcuts->setDisplayHomeScreenShortcut(seq);
}

bool BigLauncherDbusAdapterInterface::setDisplayHomeOverlayShortcut(const QString &shortcut)
{
    QKeySequence seq = QKeySequence::fromString(shortcut);
    return m_shortcuts->setDisplayHomeOverlayShortcut(seq);
}

bool BigLauncherDbusAdapterInterface::setDisplaySearchShortcut(const QString &shortcut)
{
    QKeySequence seq = QKeySequence::fromString(shortcut);
    return m_shortcuts->setDisplaySearchShortcut(seq);
}

void BigLauncherDbusAdapterInterface::resetActivateSettingsShortcut()
{
    m_shortcuts->resetActivateSettingsShortcut();
}

void BigLauncherDbusAdapterInterface::resetActivateTasksShortcut()
{
    m_shortcuts->resetActivateTasksShortcut();
}

void BigLauncherDbusAdapterInterface::resetDisplayHomeScreenShortcut()
{
    m_shortcuts->resetDisplayHomeScreenShortcut();
}

void BigLauncherDbusAdapterInterface::resetDisplayHomeOverlayShortcut()
{
    m_shortcuts->resetDisplayHomeOverlayShortcut();
}

void BigLauncherDbusAdapterInterface::resetDisplaySearchShortcut()
{
    m_shortcuts->resetDisplaySearchShortcut();
}

Q_INVOKABLE QString BigLauncherDbusAdapterInterface::getMethod(const QString &method)
{
    QString str = method;
    return str;
}
