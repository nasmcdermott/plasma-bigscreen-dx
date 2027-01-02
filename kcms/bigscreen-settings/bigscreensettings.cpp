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
#include "launchpadoptionmodel.h"
#include "webbrowseroptionmodel.h"

#include <QDBusConnection>
#include <QDBusMessage>
#include <QColor>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QList>
#include <QQuickItem>
#include <QStandardPaths>
#include <QtMath>

#include <KAboutData>
#include <KConfigGroup>
#include <KLocalizedString>
#include <KPluginFactory>

#include "timedated_interface.h"

namespace {
struct ColorTarget {
    QString group;
    QString key;
};

const QHash<QString, QList<ColorTarget>> &colorRoleTargets()
{
    static const QHash<QString, QList<ColorTarget>> roles = {
        {QStringLiteral("windowBackground"),
         {{QStringLiteral("Colors:Window"), QStringLiteral("BackgroundNormal")},
          {QStringLiteral("Colors:Header"), QStringLiteral("BackgroundNormal")}}},
        {QStringLiteral("viewBackground"),
         {{QStringLiteral("Colors:View"), QStringLiteral("BackgroundNormal")}}},
        {QStringLiteral("buttonBackground"),
         {{QStringLiteral("Colors:Button"), QStringLiteral("BackgroundNormal")}}},
        {QStringLiteral("text"),
         {{QStringLiteral("Colors:Window"), QStringLiteral("ForegroundNormal")},
          {QStringLiteral("Colors:View"), QStringLiteral("ForegroundNormal")},
          {QStringLiteral("Colors:Button"), QStringLiteral("ForegroundNormal")},
          {QStringLiteral("Colors:Tooltip"), QStringLiteral("ForegroundNormal")},
          {QStringLiteral("Colors:Header"), QStringLiteral("ForegroundNormal")},
          {QStringLiteral("Colors:Complementary"), QStringLiteral("ForegroundNormal")}}},
        {QStringLiteral("secondaryText"),
         {{QStringLiteral("Colors:Window"), QStringLiteral("ForegroundInactive")},
          {QStringLiteral("Colors:View"), QStringLiteral("ForegroundInactive")},
          {QStringLiteral("Colors:Button"), QStringLiteral("ForegroundInactive")},
          {QStringLiteral("Colors:Tooltip"), QStringLiteral("ForegroundInactive")},
          {QStringLiteral("Colors:Header"), QStringLiteral("ForegroundInactive")},
          {QStringLiteral("Colors:Complementary"), QStringLiteral("ForegroundInactive")}}},
    };
    return roles;
}

const QStringList &standardColorSets()
{
    static const QStringList sets = {
        QStringLiteral("Window"), QStringLiteral("View"), QStringLiteral("Button"),
        QStringLiteral("Selection"), QStringLiteral("Tooltip"), QStringLiteral("Header"),
        QStringLiteral("Complementary"),
    };
    return sets;
}

QString toRgb(const QColor &color)
{
    return QStringLiteral("%1,%2,%3").arg(color.red()).arg(color.green()).arg(color.blue());
}

QColor parseColorEntry(const QString &value)
{
    const QStringList parts = value.split(QLatin1Char(','));
    if (parts.size() == 3) {
        bool okR = false;
        bool okG = false;
        bool okB = false;
        const int r = parts.at(0).trimmed().toInt(&okR);
        const int g = parts.at(1).trimmed().toInt(&okG);
        const int b = parts.at(2).trimmed().toInt(&okB);
        if (okR && okG && okB) {
            return QColor(r, g, b);
        }
    }
    return QColor(value);
}

QColor readableForeground(const QColor &background)
{
    const auto linear = [](double channel) {
        return channel <= 0.04045 ? channel / 12.92 : qPow((channel + 0.055) / 1.055, 2.4);
    };
    const double luminance = 0.2126 * linear(background.redF())
        + 0.7152 * linear(background.greenF())
        + 0.0722 * linear(background.blueF());
    return luminance > 0.45 ? QColor(0, 0, 0) : QColor(255, 255, 255);
}

QColor blendColors(const QColor &background, const QColor &foreground, double foregroundAmount)
{
    const double backgroundAmount = 1.0 - foregroundAmount;
    return QColor(qRound(background.red() * backgroundAmount + foreground.red() * foregroundAmount),
                  qRound(background.green() * backgroundAmount + foreground.green() * foregroundAmount),
                  qRound(background.blue() * backgroundAmount + foreground.blue() * foregroundAmount));
}

bool colorSetIsWritable(const KConfigGroup &group, const QString &entry)
{
    if (!group.exists()) {
        return false;
    }
    if (!group.hasKey(QStringLiteral("BackgroundNormal"))) {
        return false;
    }
    // Do not turn a partially-defined color set (for example a scheme that
    // only provides a Header background) into a full custom set by writing
    // text roles into it; KColorScheme would start preferring it over its
    // parent set while most of its roles are missing.
    if (entry.startsWith(QLatin1String("Foreground")) && !group.hasKey(QStringLiteral("ForegroundNormal"))) {
        return false;
    }
    return true;
}

QString colorSchemeFileForName(const QString &scheme)
{
    if (scheme.isEmpty()) {
        return {};
    }
    return QStandardPaths::locate(QStandardPaths::GenericDataLocation,
        QStringLiteral("color-schemes/%1.colors").arg(scheme));
}

QString currentColorSchemeFile(const KSharedConfigPtr &config)
{
    const QString scheme = KConfigGroup(config, QStringLiteral("General")).readEntry("ColorScheme", QStringLiteral("BreezeLight"));
    return colorSchemeFileForName(scheme);
}
}

BigscreenSettings::BigscreenSettings(QObject *parent, const KPluginMetaData &data)
    : KQuickConfigModule(parent, data)
    , m_config(KSharedConfig::openConfig(QStringLiteral("kdeglobals")))
    , m_colorSchemeListModel(new ColorSchemeListModel(this))
    , m_iconThemeListModel(new ThemeListModel(ThemeListModel::IconThemes, this))
    , m_plasmaStyleListModel(new ThemeListModel(ThemeListModel::PlasmaStyles, this))
    , m_cursorThemeListModel(new ThemeListModel(ThemeListModel::CursorThemes, this))
    , m_webBrowserOptionModel(new WebBrowserOptionModel(this))
    , m_launchpadOptionModel(new LaunchpadOptionModel(this))
{
    const QString settingsAppConfigPath = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
        + QStringLiteral("/plasma-bigscreen-dx/settingsapprc");
    QDir().mkpath(QFileInfo(settingsAppConfigPath).absolutePath());
    m_settingsAppConfig = KSharedConfig::openConfig(settingsAppConfigPath, KConfig::SimpleConfig);

    setButtons(Apply);

    qmlRegisterAnonymousType<ColorSchemeListModel>("ColorSchemeListModel", 1);
    qmlRegisterAnonymousType<ThemeListModel>("ThemeListModel", 1);
    installBundledColorSchemes();
    m_colorSchemeListModel->reload();
    loadColorSchemeName();
    KConfigGroup generalGroup(m_config, QStringLiteral("General"));
    m_accentColor = generalGroup.readEntry("AccentColor", QString());
    if (!m_accentColor.isEmpty()) {
        const QColor accentColor(m_accentColor);
        if (accentColor.isValid()) {
            applyAccentRoles(accentColor);
        }
    }
    applyStoredCustomColorOverrides();
    m_config->sync();
    notifyPaletteChanged();
    connect(m_colorSchemeListModel, &ColorSchemeListModel::colorSchemeChanged, this, [this]() {
        loadColorSchemeName();
        m_config->reparseConfiguration();
        KConfigGroup general(m_config, QStringLiteral("General"));
        QString accent = general.readEntry("AccentColor", QString());
        if (accent.isEmpty() && !m_accentColor.isEmpty()) {
            accent = m_accentColor;
            general.writeEntry("AccentColor", accent, KConfigGroup::Notify);
        }
        if (!accent.isEmpty()) {
            const QColor accentColor(accent);
            if (accentColor.isValid()) {
                applyAccentRoles(accentColor);
            }
        }
        applyStoredCustomColorOverrides();
        m_config->sync();
        notifyPaletteChanged();
        bumpColorsRevision();
    });

    OrgFreedesktopTimedate1Interface timedateIface(QStringLiteral("org.freedesktop.timedate1"),
                                                   QStringLiteral("/org/freedesktop/timedate1"),
                                                   QDBusConnection::systemBus());
    m_useNtp = timedateIface.nTP();
    m_searchLauncherApp = querySearchLauncherApp();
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
    m_colorSchemeListModel->reload();
    m_iconThemeListModel->reload();
    m_plasmaStyleListModel->reload();
    m_cursorThemeListModel->reload();
    const QString searchLauncher = querySearchLauncherApp();
    if (searchLauncher != m_searchLauncherApp) {
        m_searchLauncherApp = searchLauncher;
        Q_EMIT searchLauncherAppChanged();
    }
    bumpColorsRevision();
}

BigscreenSettings::~BigscreenSettings() = default;

void BigscreenSettings::loadColorSchemeName()
{
    m_config->reparseConfiguration();

    // The generated plasma-bigscreen config overlay pins ColorScheme
    // immutable (to the profile default), so KConfig's cascade can report
    // that stale name even after another scheme was applied. The actual
    // applied scheme is tracked by ColorSchemeHash in the user's writable
    // kdeglobals; match it against the installed scheme files first.
    QString colorSchemeName;
    const QString userKdeGlobals = QStandardPaths::writableLocation(QStandardPaths::GenericConfigLocation)
        + QStringLiteral("/kdeglobals");
    KConfig userConfig(userKdeGlobals, KConfig::SimpleConfig);
    KConfigGroup userGeneral(&userConfig, QStringLiteral("General"));
    colorSchemeName = m_colorSchemeListModel->schemeNameForHash(
        userGeneral.readEntry("ColorSchemeHash", QString()));

    if (colorSchemeName.isEmpty()) {
        const QString hash = userGeneral.readEntry("ColorSchemeHash", QString());
        if (!hash.isEmpty()) {
            // Unknown hash (custom scheme no longer installed): don't fall
            // back to the immutable overlay name and show a wrong check mark.
            colorSchemeName = userGeneral.readEntry("ColorScheme", QString());
        } else {
            KConfigGroup generalGroup(m_config, QStringLiteral("General"));
            colorSchemeName = generalGroup.readEntry("ColorScheme", QStringLiteral("BreezeLight"));
        }
    }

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

int BigscreenSettings::colorsRevision() const
{
    return m_colorsRevision;
}

QString BigscreenSettings::colorValue(const QString &key) const
{
    m_config->reparseConfiguration();
    if (key == QLatin1String("accent")) {
        const QString accent = KConfigGroup(m_config, QStringLiteral("General")).readEntry("AccentColor", QString());
        if (!accent.isEmpty()) {
            const QColor color(accent);
            if (color.isValid()) {
                return color.name();
            }
        }
        const QColor selectionBackground = parseColorEntry(
            KConfigGroup(m_config, QStringLiteral("Colors:Selection")).readEntry("BackgroundNormal", QString()));
        return selectionBackground.isValid() ? selectionBackground.name() : QStringLiteral("#3daee9");
    }

    const auto targets = colorRoleTargets().value(key);
    for (const ColorTarget &target : targets) {
        const KConfigGroup group(m_config, target.group);
        if (!group.hasKey(target.key)) {
            continue;
        }
        const QColor color = parseColorEntry(group.readEntry(target.key, QString()));
        if (color.isValid()) {
            return color.name();
        }
    }
    return QString();
}

void BigscreenSettings::setColorValue(const QString &key, const QString &color)
{
    if (key == QLatin1String("accent")) {
        setAccentColor(color);
        return;
    }
    const QColor requested(color);
    if (!requested.isValid()) {
        return;
    }
    const auto targets = colorRoleTargets().value(key);
    if (targets.isEmpty()) {
        return;
    }

    m_config->reparseConfiguration();
    const QString rgb = toRgb(requested);
    bool changed = false;
    for (const ColorTarget &target : targets) {
        KConfigGroup group(m_config, target.group);
        if (!colorSetIsWritable(group, target.key)) {
            continue;
        }
        group.writeEntry(target.key, rgb, KConfigGroup::Notify);
        changed = true;
    }
    if (!changed) {
        return;
    }
    KConfigGroup overrides(m_config, QStringLiteral("BigscreenColors"));
    overrides.writeEntry(key, requested.name(), KConfigGroup::Notify);
    m_config->sync();
    notifyPaletteChanged();
    bumpColorsRevision();
}

void BigscreenSettings::resetColorValue(const QString &key)
{
    if (key == QLatin1String("accent")) {
        setAccentColor(QString());
        return;
    }
    const auto targets = colorRoleTargets().value(key);
    if (targets.isEmpty()) {
        return;
    }
    m_config->reparseConfiguration();
    KConfigGroup overrides(m_config, QStringLiteral("BigscreenColors"));
    if (overrides.hasKey(key)) {
        overrides.deleteEntry(key);
    }
    const QString schemeFile = !m_colorSchemeName.isEmpty()
        ? colorSchemeFileForName(m_colorSchemeName)
        : currentColorSchemeFile(m_config);
    KSharedConfigPtr schemeConfig;
    if (!schemeFile.isEmpty()) {
        schemeConfig = KSharedConfig::openConfig(schemeFile, KConfig::SimpleConfig);
    }
    for (const ColorTarget &target : targets) {
        KConfigGroup group(m_config, target.group);
        if (!group.exists() || !group.hasKey(QStringLiteral("BackgroundNormal"))) {
            continue;
        }
        QString defaultValue;
        if (schemeConfig) {
            const KConfigGroup schemeGroup(schemeConfig, target.group);
            if (schemeGroup.hasKey(target.key)) {
                defaultValue = schemeGroup.readEntry(target.key, QString());
            }
        }
        if (!defaultValue.isEmpty()) {
            group.writeEntry(target.key, defaultValue, KConfigGroup::Notify);
        } else {
            group.deleteEntry(target.key);
        }
    }
    m_config->sync();
    notifyPaletteChanged();
    bumpColorsRevision();
}

void BigscreenSettings::resetCustomColors()
{
    for (auto it = colorRoleTargets().constBegin(); it != colorRoleTargets().constEnd(); ++it) {
        resetColorValue(it.key());
    }
    resetColorValue(QStringLiteral("accent"));
}

void BigscreenSettings::installBundledColorSchemes()
{
    const QString schemesDir = QStandardPaths::writableLocation(QStandardPaths::GenericDataLocation)
        + QStringLiteral("/color-schemes");
    QDir().mkpath(schemesDir);
    QFile resource(QStringLiteral(":/BigscreenAMOLED.colors"));
    if (!resource.open(QIODevice::ReadOnly)) {
        return;
    }
    const QByteArray data = resource.readAll();
    const QString destination = schemesDir + QStringLiteral("/BigscreenAMOLED.colors");
    QFile existing(destination);
    if (existing.open(QIODevice::ReadOnly) && existing.readAll() == data) {
        existing.close();
        return;
    }
    existing.close();
    QFile target(destination);
    if (!target.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return;
    }
    target.write(data);
    target.close();
    QFile::setPermissions(destination,
        QFileDevice::ReadOwner | QFileDevice::WriteOwner | QFileDevice::ReadGroup | QFileDevice::ReadOther);
}

void BigscreenSettings::applyAccentRoles(const QColor &accent)
{
    const QString rgb = toRgb(accent);
    const QColor foreground = readableForeground(accent);
    const QColor inactiveForeground = blendColors(accent, foreground, 0.72);
    const QString foregroundRgb = toRgb(foreground);
    const QString inactiveRgb = toRgb(inactiveForeground);

    for (const QString &set : standardColorSets()) {
        KConfigGroup group(m_config, QStringLiteral("Colors:") + set);
        if (set != QLatin1String("Selection") && !colorSetIsWritable(group, QStringLiteral("ForegroundActive"))) {
            continue;
        }
        group.writeEntry(QStringLiteral("DecorationFocus"), rgb, KConfigGroup::Notify);
        group.writeEntry(QStringLiteral("DecorationHover"), rgb, KConfigGroup::Notify);
        group.writeEntry(QStringLiteral("ForegroundActive"), rgb, KConfigGroup::Notify);
        group.writeEntry(QStringLiteral("ForegroundLink"), rgb, KConfigGroup::Notify);
        if (set == QLatin1String("Selection")) {
            group.writeEntry(QStringLiteral("BackgroundNormal"), rgb, KConfigGroup::Notify);
            group.writeEntry(QStringLiteral("BackgroundAlternate"), rgb, KConfigGroup::Notify);
            group.writeEntry(QStringLiteral("ForegroundNormal"), foregroundRgb, KConfigGroup::Notify);
            group.writeEntry(QStringLiteral("ForegroundInactive"), inactiveRgb, KConfigGroup::Notify);
        }
    }
}

void BigscreenSettings::restoreAccentFromScheme()
{
    const QString schemeFile = !m_colorSchemeName.isEmpty()
        ? colorSchemeFileForName(m_colorSchemeName)
        : currentColorSchemeFile(m_config);
    if (schemeFile.isEmpty()) {
        return;
    }
    KSharedConfigPtr schemeConfig = KSharedConfig::openConfig(schemeFile, KConfig::SimpleConfig);
    static const QStringList accentKeys = {
        QStringLiteral("DecorationFocus"), QStringLiteral("DecorationHover"),
        QStringLiteral("ForegroundActive"), QStringLiteral("ForegroundLink"),
    };
    static const QStringList selectionKeys = {
        QStringLiteral("BackgroundNormal"), QStringLiteral("BackgroundAlternate"),
        QStringLiteral("ForegroundNormal"), QStringLiteral("ForegroundInactive"),
    };
    for (const QString &set : standardColorSets()) {
        KConfigGroup target(m_config, QStringLiteral("Colors:") + set);
        if (!target.exists()) {
            continue;
        }
        const KConfigGroup source(schemeConfig, QStringLiteral("Colors:") + set);
        for (const QString &key : accentKeys) {
            if (source.hasKey(key)) {
                target.writeEntry(key, source.readEntry(key, QString()), KConfigGroup::Notify);
            } else {
                target.deleteEntry(key);
            }
        }
        if (set == QLatin1String("Selection")) {
            for (const QString &key : selectionKeys) {
                if (source.hasKey(key)) {
                    target.writeEntry(key, source.readEntry(key, QString()), KConfigGroup::Notify);
                } else {
                    target.deleteEntry(key);
                }
            }
        }
    }
}

void BigscreenSettings::applyStoredCustomColorOverrides()
{
    const KConfigGroup overrides(m_config, QStringLiteral("BigscreenColors"));
    for (auto it = colorRoleTargets().constBegin(); it != colorRoleTargets().constEnd(); ++it) {
        if (!overrides.hasKey(it.key())) {
            continue;
        }
        const QColor color(overrides.readEntry(it.key(), QString()));
        if (!color.isValid()) {
            continue;
        }
        const QString rgb = toRgb(color);
        for (const ColorTarget &target : it.value()) {
            KConfigGroup group(m_config, target.group);
            if (!colorSetIsWritable(group, target.key)) {
                continue;
            }
            group.writeEntry(target.key, rgb, KConfigGroup::Notify);
        }
    }
}

void BigscreenSettings::notifyPaletteChanged()
{
    QDBusMessage signal = QDBusMessage::createSignal(QStringLiteral("/KGlobalSettings"),
        QStringLiteral("org.kde.KGlobalSettings"), QStringLiteral("notifyChange"));
    signal << 0 << 0;
    QDBusConnection::sessionBus().send(signal);
}

void BigscreenSettings::bumpColorsRevision()
{
    ++m_colorsRevision;
    Q_EMIT colorsChanged();
}

void BigscreenSettings::setAccentColor(const QString &color)
{
    m_config->reparseConfiguration();
    KConfigGroup generalGroup(m_config, QStringLiteral("General"));
    QString normalized;
    if (color.isEmpty()) {
        generalGroup.deleteEntry("AccentColor");
        restoreAccentFromScheme();
    } else {
        const QColor accent(color);
        if (!accent.isValid()) {
            return;
        }
        normalized = accent.name();
        generalGroup.writeEntry(QStringLiteral("AccentColor"), normalized, KConfigGroup::Notify);
        applyAccentRoles(accent);
    }
    m_config->sync();
    notifyPaletteChanged();
    if (m_accentColor != normalized) {
        m_accentColor = normalized;
        Q_EMIT accentColorChanged();
    }
    bumpColorsRevision();
}

LaunchpadOptionModel *BigscreenSettings::launchpadOptionModel()
{
    return m_launchpadOptionModel;
}

QString BigscreenSettings::querySearchLauncherApp() const
{
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "searchLauncherAppActive");
    const QDBusMessage response = QDBusConnection::sessionBus().call(msg);
    if (response.type() == QDBusMessage::ReplyMessage && !response.arguments().isEmpty()) {
        return response.arguments().constFirst().toString();
    }
    return {};
}

QString BigscreenSettings::searchLauncherApp() const
{
    return m_searchLauncherApp;
}

void BigscreenSettings::setSearchLauncherApp(const QString &storageId)
{
    if (m_searchLauncherApp == storageId) {
        return;
    }
    m_searchLauncherApp = storageId;
    QDBusMessage msg = QDBusMessage::createMethodCall("org.kde.biglauncher", "/BigLauncher", "", "setSearchLauncherApp");
    msg << storageId;
    QDBusConnection::sessionBus().send(msg);
    Q_EMIT searchLauncherAppChanged();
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


namespace {
KConfigGroup screenLockerDaemonGroup()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"));
    return KConfigGroup(config, QStringLiteral("Daemon"));
}

KConfigGroup powerDevilDisplayGroup()
{
    KSharedConfigPtr config = KSharedConfig::openConfig(QStringLiteral("powerdevilrc"));
    return KConfigGroup(config, QStringLiteral("AC")).group(QStringLiteral("Display"));
}

void reparsePowerDevil()
{
    QDBusMessage msg = QDBusMessage::createMethodCall(QStringLiteral("org.kde.Solid.PowerManagement"),
                                                      QStringLiteral("/org/kde/Solid/PowerManagement"),
                                                      QStringLiteral("org.kde.Solid.PowerManagement"),
                                                      QStringLiteral("reparseConfiguration"));
    QDBusConnection::sessionBus().send(msg);
}
}

bool BigscreenSettings::screenLockEnabled()
{
    return screenLockerDaemonGroup().readEntry("Autolock", true);
}

void BigscreenSettings::setScreenLockEnabled(bool enabled)
{
    screenLockerDaemonGroup().writeEntry("Autolock", enabled);
    KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"))->syncNow();
}

int BigscreenSettings::screenLockTimeoutMinutes()
{
    const double minutes = screenLockerDaemonGroup().readEntry("Timeout", 5.0);
    return qBound(0, qRound(minutes), 120);
}

void BigscreenSettings::setScreenLockTimeoutMinutes(int minutes)
{
    screenLockerDaemonGroup().writeEntry("Timeout", double(qBound(0, minutes, 120)));
    KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"))->syncNow();
}

bool BigscreenSettings::lockOnResume()
{
    return screenLockerDaemonGroup().readEntry("LockOnResume", true);
}

void BigscreenSettings::setLockOnResume(bool enabled)
{
    screenLockerDaemonGroup().writeEntry("LockOnResume", enabled);
    KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"))->syncNow();
}

bool BigscreenSettings::requirePasswordOnUnlock()
{
    return screenLockerDaemonGroup().readEntry("RequirePassword", true);
}

void BigscreenSettings::setRequirePasswordOnUnlock(bool enabled)
{
    screenLockerDaemonGroup().writeEntry("RequirePassword", enabled);
    KSharedConfig::openConfig(QStringLiteral("kscreenlockerrc"))->syncNow();
}

bool BigscreenSettings::turnOffScreenWhenIdle()
{
    return powerDevilDisplayGroup().readEntry("TurnOffDisplayWhenIdle", false);
}

void BigscreenSettings::setTurnOffScreenWhenIdle(bool enabled)
{
    KConfigGroup group = powerDevilDisplayGroup();
    group.writeEntry("TurnOffDisplayWhenIdle", enabled);
    if (enabled) {
        const int timeoutSec = group.readEntry("TurnOffDisplayIdleTimeoutSec", -1);
        if (timeoutSec <= 0) {
            group.writeEntry("TurnOffDisplayIdleTimeoutSec", 15 * 60);
        }
    }
    KSharedConfig::openConfig(QStringLiteral("powerdevilrc"))->syncNow();
    reparsePowerDevil();
}

int BigscreenSettings::turnOffScreenTimeoutMinutes()
{
    const int timeoutSec = powerDevilDisplayGroup().readEntry("TurnOffDisplayIdleTimeoutSec", -1);
    return timeoutSec > 0 ? qBound(1, qRound(double(timeoutSec) / 60.0), 120) : 0;
}

void BigscreenSettings::setTurnOffScreenTimeoutMinutes(int minutes)
{
    KConfigGroup group = powerDevilDisplayGroup();
    const int clamped = qBound(0, minutes, 120);
    group.writeEntry("TurnOffDisplayIdleTimeoutSec", clamped > 0 ? clamped * 60 : -1);
    if (clamped > 0) {
        group.writeEntry("TurnOffDisplayWhenIdle", true);
    }
    KSharedConfig::openConfig(QStringLiteral("powerdevilrc"))->syncNow();
    reparsePowerDevil();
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
