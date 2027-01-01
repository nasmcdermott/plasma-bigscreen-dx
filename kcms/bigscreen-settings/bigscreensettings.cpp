/***************************************************************************
 *                                                                         *
 *   SPDX-FileCopyrightText: 2021 Aditya Mehra <aix.m@outlook.com>         *
 *   SPDX-FileCopyrightText: 2015 Sebastian Kügler <sebas@kde.org>         *
 *                                                                         *
 *   SPDX-License-Identifier: GPL-2.0-or-later                             *
 ***************************************************************************/

#include "bigscreensettings.h"
#include "appearancethemelistmodel.h"
#include "colorschemelistmodel.h"
#include "webbrowseroptionmodel.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QColor>
#include <QDir>
#include <QFileInfo>
#include <QQuickItem>
#include <QStandardPaths>

#include <KAboutData>
#include <KConfigGroup>
#include <KLocalizedString>
#include <KPluginFactory>

#include "timedated_interface.h"

BigscreenSettings::BigscreenSettings(QObject *parent, const KPluginMetaData &data)
    : KQuickConfigModule(parent, data)
    , m_config(KSharedConfig::openConfig(QStringLiteral("kdeglobals")))
    , m_colorSchemeListModel(new ColorSchemeListModel(this))
    , m_iconThemeListModel(new ThemeListModel(ThemeListModel::IconThemes, this))
    , m_plasmaStyleListModel(new ThemeListModel(ThemeListModel::PlasmaStyles, this))
    , m_cursorThemeListModel(new ThemeListModel(ThemeListModel::CursorThemes, this))
    , m_webBrowserOptionModel(new WebBrowserOptionModel(this))
{
    const QString settingsAppConfigPath = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
        + QStringLiteral("/plasma-bigscreen-dx/settingsapprc");
    QDir().mkpath(QFileInfo(settingsAppConfigPath).absolutePath());
    m_settingsAppConfig = KSharedConfig::openConfig(settingsAppConfigPath, KConfig::SimpleConfig);

    setButtons(Apply);

    qmlRegisterAnonymousType<ColorSchemeListModel>("ColorSchemeListModel", 1);
    qmlRegisterAnonymousType<ThemeListModel>("ThemeListModel", 1);
    loadColorSchemeName();
    KConfigGroup generalGroup(m_config, QStringLiteral("General"));
    m_accentColor = generalGroup.readEntry("AccentColor", QString());
    connect(m_colorSchemeListModel, &ColorSchemeListModel::colorSchemeChanged, this, [this]() {
        loadColorSchemeName();
        if (!m_accentColor.isEmpty()) {
            setAccentColor(m_accentColor);
        }
    });

    OrgFreedesktopTimedate1Interface timedateIface(QStringLiteral("org.freedesktop.timedate1"),
                                                   QStringLiteral("/org/freedesktop/timedate1"),
                                                   QDBusConnection::systemBus());
    m_useNtp = timedateIface.nTP();
}

void BigscreenSettings::load()
{
    loadColorSchemeName();
    m_config->reparseConfiguration();
    const QString accent = KConfigGroup(m_config, QStringLiteral("General")).readEntry("AccentColor", QString());
    if (accent != m_accentColor) {
        m_accentColor = accent;
        Q_EMIT accentColorChanged();
    }
    m_iconThemeListModel->reload();
    m_plasmaStyleListModel->reload();
    m_cursorThemeListModel->reload();
}

BigscreenSettings::~BigscreenSettings() = default;

void BigscreenSettings::loadColorSchemeName()
{
    m_config->reparseConfiguration();
    KConfigGroup generalGroup(m_config, QStringLiteral("General"));
    const QString colorSchemeName = generalGroup.readEntry("ColorScheme", QStringLiteral("BreezeLight"));

    if (colorSchemeName != m_colorSchemeName) {
        m_colorSchemeName = colorSchemeName;
        Q_EMIT colorSchemeNameChanged();
    }
}

QString BigscreenSettings::colorSchemeName() const
{
    return m_colorSchemeName;
}

QString BigscreenSettings::accentColor() const
{
    return m_accentColor;
}

void BigscreenSettings::setAccentColor(const QString &color)
{
    m_config->reparseConfiguration();
    KConfigGroup generalGroup(m_config, QStringLiteral("General"));
    KConfigGroup selectionGroup(m_config, QStringLiteral("Colors:Selection"));
    if (color.isEmpty()) {
        generalGroup.deleteEntry("AccentColor");
        const QString scheme = generalGroup.readEntry("ColorScheme", QStringLiteral("BreezeLight"));
        const QString schemeFile = QStandardPaths::locate(QStandardPaths::GenericDataLocation,
            QStringLiteral("color-schemes/%1.colors").arg(scheme));
        if (!schemeFile.isEmpty()) {
            KSharedConfigPtr schemeConfig = KSharedConfig::openConfig(schemeFile, KConfig::SimpleConfig);
            KConfigGroup schemeSelection(schemeConfig, QStringLiteral("Colors:Selection"));
            static const QStringList keys = {
                QStringLiteral("BackgroundNormal"), QStringLiteral("BackgroundAlternate"),
                QStringLiteral("ForegroundNormal"), QStringLiteral("ForegroundActive"),
                QStringLiteral("ForegroundInactive"), QStringLiteral("ForegroundLink"),
                QStringLiteral("ForegroundNegative"), QStringLiteral("ForegroundNeutral"),
                QStringLiteral("ForegroundPositive"), QStringLiteral("ForegroundVisited"),
                QStringLiteral("DecorationFocus"), QStringLiteral("DecorationHover"),
            };
            for (const QString &key : keys) {
                if (schemeSelection.hasKey(key)) {
                    selectionGroup.writeEntry(key, schemeSelection.readEntry(key, QString()), KConfigGroup::Notify);
                }
            }
        }
    } else {
        const QColor accent(color);
        if (!accent.isValid()) {
            return;
        }
        const QString rgb = QStringLiteral("%1,%2,%3").arg(accent.red()).arg(accent.green()).arg(accent.blue());
        generalGroup.writeEntry("AccentColor", color, KConfigGroup::Notify);
        selectionGroup.writeEntry("BackgroundNormal", rgb, KConfigGroup::Notify);
        selectionGroup.writeEntry("BackgroundAlternate", rgb, KConfigGroup::Notify);
        const bool light = accent.lightness() > 170;
        const QString foreground = light ? QStringLiteral("0,0,0") : QStringLiteral("255,255,255");
        selectionGroup.writeEntry("ForegroundNormal", foreground, KConfigGroup::Notify);
        selectionGroup.writeEntry("ForegroundActive", foreground, KConfigGroup::Notify);
    }
    m_config->sync();
    QDBusMessage notify = QDBusMessage::createMethodCall(QStringLiteral("org.kde.KGlobalSettings"),
        QStringLiteral("/KGlobalSettings"), QString(), QStringLiteral("notifyChange"));
    notify << 0 << 0;
    QDBusConnection::sessionBus().send(notify);
    if (m_accentColor != color) {
        m_accentColor = color;
        Q_EMIT accentColorChanged();
    }
}

ThemeListModel *BigscreenSettings::iconThemeListModel()
{
    return m_iconThemeListModel;
}

ThemeListModel *BigscreenSettings::plasmaStyleListModel()
{
    return m_plasmaStyleListModel;
}

ThemeListModel *BigscreenSettings::cursorThemeListModel()
{
    return m_cursorThemeListModel;
}

bool BigscreenSettings::useColoredTiles()
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "coloredTilesActive");
    QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    QList<QVariant> responseArg = response.arguments();
    return responseArg.at(0).toBool();
}

void BigscreenSettings::setUseColoredTiles(bool useColoredTiles)
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "useColoredTiles");
    msg << useColoredTiles;
    QDBusConnection::sessionBus().send(msg);
}

bool BigscreenSettings::useWallpaperBlur()
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "wallpaperBlurActive");
    QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    QList<QVariant> responseArg = response.arguments();
    return responseArg.at(0).toBool();
}

void BigscreenSettings::setUseWallpaperBlur(bool useWallpaperBlur)
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "useWallpaperBlur");
    msg << useWallpaperBlur;
    QDBusConnection::sessionBus().send(msg);
}

namespace {
QVariant callBigLauncher(const QString &method, const QVariantList &arguments = {})
{
    QDBusMessage msg = QDBusMessage::createMethodCall(QStringLiteral("org.kde.biglauncher"), QStringLiteral("/BigLauncher"), QString(), method);
    msg.setArguments(arguments);
    const QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    const QList<QVariant> responseArgs = response.arguments();
    return responseArgs.isEmpty() ? QVariant() : responseArgs.at(0);
}
}

int BigscreenSettings::clockScale()
{
    const int scale = callBigLauncher(QStringLiteral("clockScaleActive")).toInt();
    return scale > 0 ? scale : 100;
}

void BigscreenSettings::setClockScale(int clockScale)
{
    callBigLauncher(QStringLiteral("setClockScale"), {QVariant(clockScale)});
}

int BigscreenSettings::clockWeight()
{
    const int weight = callBigLauncher(QStringLiteral("clockWeightActive")).toInt();
    return weight > 0 ? weight : 300;
}

void BigscreenSettings::setClockWeight(int clockWeight)
{
    callBigLauncher(QStringLiteral("setClockWeight"), {QVariant(clockWeight)});
}

int BigscreenSettings::clockLetterSpacing()
{
    return callBigLauncher(QStringLiteral("clockLetterSpacingActive")).toInt();
}

void BigscreenSettings::setClockLetterSpacing(int clockLetterSpacing)
{
    callBigLauncher(QStringLiteral("setClockLetterSpacing"), {QVariant(clockLetterSpacing)});
}

bool BigscreenSettings::clockShowSeconds()
{
    return callBigLauncher(QStringLiteral("clockShowSecondsActive")).toBool();
}

void BigscreenSettings::setClockShowSeconds(bool clockShowSeconds)
{
    callBigLauncher(QStringLiteral("setClockShowSeconds"), {QVariant(clockShowSeconds)});
}

bool BigscreenSettings::clockShowClock()
{
    return callBigLauncher(QStringLiteral("clockShowClockActive")).toBool();
}

void BigscreenSettings::setClockShowClock(bool clockShowClock)
{
    callBigLauncher(QStringLiteral("setClockShowClock"), {QVariant(clockShowClock)});
}

bool BigscreenSettings::clockShowDate()
{
    return callBigLauncher(QStringLiteral("clockShowDateActive")).toBool();
}

void BigscreenSettings::setClockShowDate(bool clockShowDate)
{
    callBigLauncher(QStringLiteral("setClockShowDate"), {QVariant(clockShowDate)});
}

bool BigscreenSettings::settingsShowCategories()
{
    m_settingsAppConfig->reparseConfiguration();
    return KConfigGroup(m_settingsAppConfig, QStringLiteral("Sidebar")).readEntry("showCategories", true);
}

void BigscreenSettings::setSettingsShowCategories(bool showCategories)
{
    KConfigGroup group(m_settingsAppConfig, QStringLiteral("Sidebar"));
    group.writeEntry("showCategories", showCategories);
    m_settingsAppConfig->sync();
}

bool BigscreenSettings::settingsDefaultOrder()
{
    m_settingsAppConfig->reparseConfiguration();
    return KConfigGroup(m_settingsAppConfig, QStringLiteral("Sidebar")).readEntry("defaultOrder", false);
}

void BigscreenSettings::setSettingsDefaultOrder(bool defaultOrder)
{
    KConfigGroup group(m_settingsAppConfig, QStringLiteral("Sidebar"));
    group.writeEntry("defaultOrder", defaultOrder);
    m_settingsAppConfig->sync();
}

bool BigscreenSettings::useHeroGradients()
{
    return callBigLauncher(QStringLiteral("heroGradientsActive")).toBool();
}

void BigscreenSettings::setUseHeroGradients(bool useHeroGradients)
{
    callBigLauncher(QStringLiteral("setHeroGradients"), {QVariant(useHeroGradients)});
}

void BigscreenSettings::saveTimeZone(const QString &newtimezone)
{
    OrgFreedesktopTimedate1Interface timedateIface(QStringLiteral("org.freedesktop.timedate1"),
                                                   QStringLiteral("/org/freedesktop/timedate1"),
                                                   QDBusConnection::systemBus());

    if (!newtimezone.isEmpty()) {
        auto reply = timedateIface.SetTimezone(newtimezone, true);
        reply.waitForFinished();
        if (reply.isError()) {
            qDebug() << "Failed to set timezone" << reply.error().name() << reply.error().message();
        }
    }
}

void BigscreenSettings::setCurrentTime(const QTime &currentTime)
{
    if (m_currentTime != currentTime) {
        m_currentTime = currentTime;
        Q_EMIT currentTimeChanged();
    }
}

void BigscreenSettings::setCurrentDate(const QDate &currentDate)
{
    if (m_currentDate != currentDate) {
        m_currentDate = currentDate;
        Q_EMIT currentDateChanged();
    }
}

QTime BigscreenSettings::currentTime()
{
    return m_currentTime;
}

QDate BigscreenSettings::currentDate()
{
    return m_currentDate;
}

bool BigscreenSettings::useNtp()
{
    return m_useNtp;
}

void BigscreenSettings::setUseNtp(bool ntp)
{
    if (m_useNtp != ntp) {
        m_useNtp = ntp;
        saveTime();
        Q_EMIT useNtpChanged();
    }
}

bool BigscreenSettings::saveTime()
{
    OrgFreedesktopTimedate1Interface timedateIface(QStringLiteral("org.freedesktop.timedate1"),
                                                   QStringLiteral("/org/freedesktop/timedate1"),
                                                   QDBusConnection::systemBus());

    bool rc = true;
    // final arg in each method is "user-interaction" i.e whether it's OK for polkit to ask for auth

    // we cannot send requests up front then block for all replies as we need NTP to be disabled before we can make a call to SetTime
    // timedated processes these in parallel and will return an error otherwise

    auto reply = timedateIface.SetNTP(m_useNtp, true);
    reply.waitForFinished();
    if (reply.isError()) {
        qWarning() << "Failed to enable NTP" << reply.error().name() << reply.error().message();
        rc = false;
    }

    if (!useNtp()) {
        QDateTime userTime;
        userTime.setTime(currentTime());
        userTime.setDate(currentDate());
        qint64 timeDiff = userTime.toMSecsSinceEpoch() - QDateTime::currentMSecsSinceEpoch();
        auto reply = timedateIface.SetTime(timeDiff * 1000, true, true);
        reply.waitForFinished();
        if (reply.isError()) {
            qWarning() << "Failed to set current time" << reply.error().name() << reply.error().message();
            rc = false;
        }
    }
    return rc;
}

QString BigscreenSettings::getShortcut(const QString &action)
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", action);
    QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    QList<QVariant> responseArg = response.arguments();
    return responseArg.at(0).toString();
}

bool BigscreenSettings::setShortcut(const QString &action, const QKeySequence &shortcut)
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", action);
    msg << shortcut.toString();
    QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    QList<QVariant> responseArg = response.arguments();
    bool res = responseArg.at(0).toBool();

    if (res) {
        qDebug() << "Set shortcut" << action << shortcut;
    } else {
        qWarning() << "Set shortcut failed" << action << shortcut;
    }

    return res;
}

void BigscreenSettings::resetShortcut(const QString &action)
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", action);
    QDBusConnection::sessionBus().send(msg);
}

ColorSchemeListModel *BigscreenSettings::colorSchemeListModel()
{
    return m_colorSchemeListModel;
}

WebBrowserOptionModel *BigscreenSettings::webBrowserOptionModel()
{
    return m_webBrowserOptionModel;
}

K_PLUGIN_CLASS_WITH_JSON(BigscreenSettings, "kcm_mediacenter_bigscreen_settings.json")

#include "bigscreensettings.moc"
#include "moc_bigscreensettings.cpp"
