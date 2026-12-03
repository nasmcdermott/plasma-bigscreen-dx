/****************************************************************************
** Meta object code from reading C++ file 'biglauncheradaptor.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "biglauncheradaptor.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'biglauncheradaptor.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.11.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

#ifndef Q_CONSTINIT
#define Q_CONSTINIT
#endif

QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
QT_WARNING_DISABLE_GCC("-Wuseless-cast")
namespace {
struct qt_meta_tag_ZN18BiglauncherAdaptorE_t {};
} // unnamed namespace

template <> constexpr inline auto BiglauncherAdaptor::qt_create_metaobjectdata<qt_meta_tag_ZN18BiglauncherAdaptorE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "BiglauncherAdaptor",
        "D-Bus Interface",
        "org.kde.biglauncher",
        "D-Bus Introspection",
        "  <interface name=\"org.kde.biglauncher\">\n    <signal name=\"use"
        "ColoredTilesChanged\">\n      <arg direction=\"out\" type=\"b\" na"
        "me=\"msgUseColoredTiles\"/>\n    </signal>\n    <signal name=\"use"
        "WallpaperBlurChanged\">\n      <arg direction=\"out\" type=\"b\" n"
        "ame=\"msgUseWallpaperBlur\"/>\n    </signal>\n    <signal name=\"s"
        "howWatchNextChanged\">\n      <arg direction=\"out\" type=\"b\" na"
        "me=\"msgShowWatchNext\"/>\n    </signal>\n    <signal name=\"showW"
        "eatherChanged\">\n      <arg direction=\"out\" type=\"b\" name=\"m"
        "sgShowWeather\"/>\n    </signal>\n    <signal name=\"weatherLocati"
        "onChanged\">\n      <arg direction=\"out\" type=\"s\" name=\"msgWe"
        "atherLocation\"/>\n    </signal>\n    <signal name=\"weatherUnitsC"
        "hanged\">\n      <arg direction=\"out\" type=\"s\" name=\"msgWeath"
        "erUnits\"/>\n    </signal>\n    <signal name=\"showWeatherLocation"
        "Changed\">\n      <arg direction=\"out\" type=\"b\" name=\"msgShow"
        "WeatherLocation\"/>\n    </signal>\n    <signal name=\"showHeroCha"
        "nged\">\n      <arg direction=\"out\" type=\"b\" name=\"msgShowHer"
        "o\"/>\n    </signal>\n    <signal name=\"steamGridDbApiKeyChanged\""
        ">\n      <arg direction=\"out\" type=\"s\" name=\"msgSteamGridDbAp"
        "iKey\"/>\n    </signal>\n    <signal name=\"boldRowTitlesChanged\""
        ">\n      <arg direction=\"out\" type=\"b\" name=\"msgBoldRowTitles"
        "\"/>\n    </signal>\n    <signal name=\"showRecentChanged\">\n    "
        "  <arg direction=\"out\" type=\"b\" name=\"msgShowRecent\"/>\n    "
        "</signal>\n    <signal name=\"showApplicationsChanged\">\n      <a"
        "rg direction=\"out\" type=\"b\" name=\"msgShowApplications\"/>\n  "
        "  </signal>\n    <signal name=\"showGamesChanged\">\n      <arg di"
        "rection=\"out\" type=\"b\" name=\"msgShowGames\"/>\n    </signal>\n"
        "    <method name=\"useColoredTiles\">\n      <arg direction=\"in\""
        " type=\"b\" name=\"coloredTiles\"/>\n    </method>\n    <method na"
        "me=\"coloredTilesActive\">\n      <arg direction=\"out\" type=\"b\""
        "/>\n    </method>\n    <method name=\"useWallpaperBlur\">\n      <"
        "arg direction=\"in\" type=\"b\" name=\"wallpaperBlur\"/>\n    </me"
        "thod>\n    <method name=\"wallpaperBlurActive\">\n      <arg direc"
        "tion=\"out\" type=\"b\"/>\n    </method>\n    <method name=\"setSh"
        "owWatchNext\">\n      <arg direction=\"in\" type=\"b\" name=\"show"
        "WatchNext\"/>\n    </method>\n    <method name=\"showWatchNextActi"
        "ve\">\n      <arg direction=\"out\" type=\"b\"/>\n    </method>\n "
        "   <method name=\"setShowWeather\">\n      <arg direction=\"in\" t"
        "ype=\"b\" name=\"showWeather\"/>\n    </method>\n    <method name="
        "\"showWeatherActive\">\n      <arg direction=\"out\" type=\"b\"/>\n"
        "    </method>\n    <method name=\"setWeatherLocation\">\n      <ar"
        "g direction=\"in\" type=\"s\" name=\"weatherLocation\"/>\n    </me"
        "thod>\n    <method name=\"weatherLocationActive\">\n      <arg dir"
        "ection=\"out\" type=\"s\"/>\n    </method>\n    <method name=\"set"
        "WeatherUnits\">\n      <arg direction=\"in\" type=\"s\" name=\"wea"
        "therUnits\"/>\n    </method>\n    <method name=\"weatherUnitsActiv"
        "e\">\n      <arg direction=\"out\" type=\"s\"/>\n    </method>\n  "
        "  <method name=\"setShowWeatherLocation\">\n      <arg direction=\""
        "in\" type=\"b\" name=\"showWeatherLocation\"/>\n    </method>\n   "
        " <method name=\"showWeatherLocationActive\">\n      <arg direction"
        "=\"out\" type=\"b\"/>\n    </method>\n    <method name=\"setShowHe"
        "ro\">\n      <arg direction=\"in\" type=\"b\" name=\"showHero\"/>\n"
        "    </method>\n    <method name=\"showHeroActive\">\n      <arg di"
        "rection=\"out\" type=\"b\"/>\n    </method>\n    <method name=\"se"
        "tSteamGridDbApiKey\">\n      <arg direction=\"in\" type=\"s\" name"
        "=\"steamGridDbApiKey\"/>\n    </method>\n    <method name=\"steamG"
        "ridDbApiKeyActive\">\n      <arg direction=\"out\" type=\"s\"/>\n "
        "   </method>\n    <method name=\"setBoldRowTitles\">\n      <arg d"
        "irection=\"in\" type=\"b\" name=\"boldRowTitles\"/>\n    </method>"
        "\n    <method name=\"boldRowTitlesActive\">\n      <arg direction="
        "\"out\" type=\"b\"/>\n    </method>\n    <method name=\"setShowRec"
        "ent\">\n      <arg direction=\"in\" type=\"b\" name=\"showRecent\""
        "/>\n    </method>\n    <method name=\"showRecentActive\">\n      <"
        "arg direction=\"out\" type=\"b\"/>\n    </method>\n    <method nam"
        "e=\"setShowApplications\">\n      <arg direction=\"in\" type=\"b\""
        " name=\"showApplications\"/>\n    </method>\n    <method name=\"sh"
        "owApplicationsActive\">\n      <arg direction=\"out\" type=\"b\"/>"
        "\n    </method>\n    <method name=\"setShowGames\">\n      <arg di"
        "rection=\"in\" type=\"b\" name=\"showGames\"/>\n    </method>\n   "
        " <method name=\"showGamesActive\">\n      <arg direction=\"out\" t"
        "ype=\"b\"/>\n    </method>\n    <method name=\"activateWallpaperSe"
        "lector\"/>\n    <method name=\"activateSettingsShortcut\">\n      "
        "<arg direction=\"out\" type=\"s\"/>\n    </method>\n    <method na"
        "me=\"activateTasksShortcut\">\n      <arg direction=\"out\" type=\""
        "s\"/>\n    </method>\n    <method name=\"displayHomeScreenShortcut"
        "\">\n      <arg direction=\"out\" type=\"s\"/>\n    </method>\n   "
        " <method name=\"displayHomeOverlayShortcut\">\n      <arg directio"
        "n=\"out\" type=\"s\"/>\n    </method>\n    <method name=\"displayS"
        "earchShortcut\">\n      <arg direction=\"out\" type=\"s\"/>\n    <"
        "/method>\n    <method name=\"setActivateSettingsShortcut\">\n     "
        " <arg direction=\"out\" type=\"b\"/>\n      <arg direction=\"in\" "
        "type=\"s\" name=\"shortcut\"/>\n    </method>\n    <method name=\""
        "setActivateTasksShortcut\">\n      <arg direction=\"out\" type=\"b"
        "\"/>\n      <arg direction=\"in\" type=\"s\" name=\"shortcut\"/>\n"
        "    </method>\n    <method name=\"setDisplayHomeScreenShortcut\">\n"
        "      <arg direction=\"out\" type=\"b\"/>\n      <arg direction=\""
        "in\" type=\"s\" name=\"shortcut\"/>\n    </method>\n    <method na"
        "me=\"setDisplayHomeOverlayShortcut\">\n      <arg direction=\"out\""
        " type=\"b\"/>\n      <arg direction=\"in\" type=\"s\" name=\"short"
        "cut\"/>\n    </method>\n    <method name=\"setDisplaySearchShortcu"
        "t\">\n      <arg direction=\"out\" type=\"b\"/>\n      <arg direct"
        "ion=\"in\" type=\"s\" name=\"shortcut\"/>\n    </method>\n    <met"
        "hod name=\"resetActivateSettingsShortcut\"/>\n    <method name=\"r"
        "esetActivateTasksShortcut\"/>\n    <method name=\"resetDisplayHome"
        "ScreenShortcut\"/>\n    <method name=\"resetDisplayHomeOverlayShor"
        "tcut\"/>\n    <method name=\"resetDisplaySearchShortcut\"/>\n  </i"
        "nterface>\n",
        "boldRowTitlesChanged",
        "",
        "msgBoldRowTitles",
        "showApplicationsChanged",
        "msgShowApplications",
        "showGamesChanged",
        "msgShowGames",
        "showHeroChanged",
        "msgShowHero",
        "showRecentChanged",
        "msgShowRecent",
        "showWatchNextChanged",
        "msgShowWatchNext",
        "showWeatherChanged",
        "msgShowWeather",
        "showWeatherLocationChanged",
        "msgShowWeatherLocation",
        "steamGridDbApiKeyChanged",
        "msgSteamGridDbApiKey",
        "useColoredTilesChanged",
        "msgUseColoredTiles",
        "useWallpaperBlurChanged",
        "msgUseWallpaperBlur",
        "weatherLocationChanged",
        "msgWeatherLocation",
        "weatherUnitsChanged",
        "msgWeatherUnits",
        "activateSettingsShortcut",
        "activateTasksShortcut",
        "activateWallpaperSelector",
        "boldRowTitlesActive",
        "coloredTilesActive",
        "displayHomeOverlayShortcut",
        "displayHomeScreenShortcut",
        "displaySearchShortcut",
        "resetActivateSettingsShortcut",
        "resetActivateTasksShortcut",
        "resetDisplayHomeOverlayShortcut",
        "resetDisplayHomeScreenShortcut",
        "resetDisplaySearchShortcut",
        "setActivateSettingsShortcut",
        "shortcut",
        "setActivateTasksShortcut",
        "setBoldRowTitles",
        "boldRowTitles",
        "setDisplayHomeOverlayShortcut",
        "setDisplayHomeScreenShortcut",
        "setDisplaySearchShortcut",
        "setShowApplications",
        "showApplications",
        "setShowGames",
        "showGames",
        "setShowHero",
        "showHero",
        "setShowRecent",
        "showRecent",
        "setShowWatchNext",
        "showWatchNext",
        "setShowWeather",
        "showWeather",
        "setShowWeatherLocation",
        "showWeatherLocation",
        "setSteamGridDbApiKey",
        "steamGridDbApiKey",
        "setWeatherLocation",
        "weatherLocation",
        "setWeatherUnits",
        "weatherUnits",
        "showApplicationsActive",
        "showGamesActive",
        "showHeroActive",
        "showRecentActive",
        "showWatchNextActive",
        "showWeatherActive",
        "showWeatherLocationActive",
        "steamGridDbApiKeyActive",
        "useColoredTiles",
        "coloredTiles",
        "useWallpaperBlur",
        "wallpaperBlur",
        "wallpaperBlurActive",
        "weatherLocationActive",
        "weatherUnitsActive"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'boldRowTitlesChanged'
        QtMocHelpers::SignalData<void(bool)>(5, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'showApplicationsChanged'
        QtMocHelpers::SignalData<void(bool)>(8, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'showGamesChanged'
        QtMocHelpers::SignalData<void(bool)>(10, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Signal 'showHeroChanged'
        QtMocHelpers::SignalData<void(bool)>(12, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 13 },
        }}),
        // Signal 'showRecentChanged'
        QtMocHelpers::SignalData<void(bool)>(14, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 15 },
        }}),
        // Signal 'showWatchNextChanged'
        QtMocHelpers::SignalData<void(bool)>(16, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Signal 'showWeatherChanged'
        QtMocHelpers::SignalData<void(bool)>(18, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 19 },
        }}),
        // Signal 'showWeatherLocationChanged'
        QtMocHelpers::SignalData<void(bool)>(20, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 21 },
        }}),
        // Signal 'steamGridDbApiKeyChanged'
        QtMocHelpers::SignalData<void(const QString &)>(22, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 23 },
        }}),
        // Signal 'useColoredTilesChanged'
        QtMocHelpers::SignalData<void(bool)>(24, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 25 },
        }}),
        // Signal 'useWallpaperBlurChanged'
        QtMocHelpers::SignalData<void(bool)>(26, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 27 },
        }}),
        // Signal 'weatherLocationChanged'
        QtMocHelpers::SignalData<void(const QString &)>(28, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 29 },
        }}),
        // Signal 'weatherUnitsChanged'
        QtMocHelpers::SignalData<void(const QString &)>(30, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 31 },
        }}),
        // Slot 'activateSettingsShortcut'
        QtMocHelpers::SlotData<QString()>(32, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'activateTasksShortcut'
        QtMocHelpers::SlotData<QString()>(33, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'activateWallpaperSelector'
        QtMocHelpers::SlotData<void()>(34, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'boldRowTitlesActive'
        QtMocHelpers::SlotData<bool()>(35, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'coloredTilesActive'
        QtMocHelpers::SlotData<bool()>(36, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'displayHomeOverlayShortcut'
        QtMocHelpers::SlotData<QString()>(37, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'displayHomeScreenShortcut'
        QtMocHelpers::SlotData<QString()>(38, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'displaySearchShortcut'
        QtMocHelpers::SlotData<QString()>(39, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'resetActivateSettingsShortcut'
        QtMocHelpers::SlotData<void()>(40, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetActivateTasksShortcut'
        QtMocHelpers::SlotData<void()>(41, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<void()>(42, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<void()>(43, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'resetDisplaySearchShortcut'
        QtMocHelpers::SlotData<void()>(44, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setActivateSettingsShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(45, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 46 },
        }}),
        // Slot 'setActivateTasksShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(47, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 46 },
        }}),
        // Slot 'setBoldRowTitles'
        QtMocHelpers::SlotData<void(bool)>(48, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 49 },
        }}),
        // Slot 'setDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(50, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 46 },
        }}),
        // Slot 'setDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(51, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 46 },
        }}),
        // Slot 'setDisplaySearchShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(52, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::QString, 46 },
        }}),
        // Slot 'setShowApplications'
        QtMocHelpers::SlotData<void(bool)>(53, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 54 },
        }}),
        // Slot 'setShowGames'
        QtMocHelpers::SlotData<void(bool)>(55, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 56 },
        }}),
        // Slot 'setShowHero'
        QtMocHelpers::SlotData<void(bool)>(57, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 58 },
        }}),
        // Slot 'setShowRecent'
        QtMocHelpers::SlotData<void(bool)>(59, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 60 },
        }}),
        // Slot 'setShowWatchNext'
        QtMocHelpers::SlotData<void(bool)>(61, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 62 },
        }}),
        // Slot 'setShowWeather'
        QtMocHelpers::SlotData<void(bool)>(63, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 64 },
        }}),
        // Slot 'setShowWeatherLocation'
        QtMocHelpers::SlotData<void(bool)>(65, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 66 },
        }}),
        // Slot 'setSteamGridDbApiKey'
        QtMocHelpers::SlotData<void(const QString &)>(67, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 68 },
        }}),
        // Slot 'setWeatherLocation'
        QtMocHelpers::SlotData<void(const QString &)>(69, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 70 },
        }}),
        // Slot 'setWeatherUnits'
        QtMocHelpers::SlotData<void(const QString &)>(71, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 72 },
        }}),
        // Slot 'showApplicationsActive'
        QtMocHelpers::SlotData<bool()>(73, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showGamesActive'
        QtMocHelpers::SlotData<bool()>(74, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showHeroActive'
        QtMocHelpers::SlotData<bool()>(75, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showRecentActive'
        QtMocHelpers::SlotData<bool()>(76, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showWatchNextActive'
        QtMocHelpers::SlotData<bool()>(77, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showWeatherActive'
        QtMocHelpers::SlotData<bool()>(78, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'showWeatherLocationActive'
        QtMocHelpers::SlotData<bool()>(79, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'steamGridDbApiKeyActive'
        QtMocHelpers::SlotData<QString()>(80, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'useColoredTiles'
        QtMocHelpers::SlotData<void(bool)>(81, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 82 },
        }}),
        // Slot 'useWallpaperBlur'
        QtMocHelpers::SlotData<void(bool)>(83, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 84 },
        }}),
        // Slot 'wallpaperBlurActive'
        QtMocHelpers::SlotData<bool()>(85, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'weatherLocationActive'
        QtMocHelpers::SlotData<QString()>(86, 6, QMC::AccessPublic, QMetaType::QString),
        // Slot 'weatherUnitsActive'
        QtMocHelpers::SlotData<QString()>(87, 6, QMC::AccessPublic, QMetaType::QString),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
            {    3,    4 },
    });
    return QtMocHelpers::metaObjectData<BiglauncherAdaptor, qt_meta_tag_ZN18BiglauncherAdaptorE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject BiglauncherAdaptor::staticMetaObject = { {
    QMetaObject::SuperData::link<QDBusAbstractAdaptor::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18BiglauncherAdaptorE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18BiglauncherAdaptorE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN18BiglauncherAdaptorE_t>.metaTypes,
    nullptr
} };

void BiglauncherAdaptor::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<BiglauncherAdaptor *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->boldRowTitlesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 1: _t->showApplicationsChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 2: _t->showGamesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->showHeroChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->showRecentChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 5: _t->showWatchNextChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->showWeatherChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->showWeatherLocationChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->steamGridDbApiKeyChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: _t->useColoredTilesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->useWallpaperBlurChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->weatherLocationChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 12: _t->weatherUnitsChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: { QString _r = _t->activateSettingsShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 14: { QString _r = _t->activateTasksShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 15: _t->activateWallpaperSelector(); break;
        case 16: { bool _r = _t->boldRowTitlesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 17: { bool _r = _t->coloredTilesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 18: { QString _r = _t->displayHomeOverlayShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 19: { QString _r = _t->displayHomeScreenShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 20: { QString _r = _t->displaySearchShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 21: _t->resetActivateSettingsShortcut(); break;
        case 22: _t->resetActivateTasksShortcut(); break;
        case 23: _t->resetDisplayHomeOverlayShortcut(); break;
        case 24: _t->resetDisplayHomeScreenShortcut(); break;
        case 25: _t->resetDisplaySearchShortcut(); break;
        case 26: { bool _r = _t->setActivateSettingsShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 27: { bool _r = _t->setActivateTasksShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 28: _t->setBoldRowTitles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 29: { bool _r = _t->setDisplayHomeOverlayShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 30: { bool _r = _t->setDisplayHomeScreenShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 31: { bool _r = _t->setDisplaySearchShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 32: _t->setShowApplications((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 33: _t->setShowGames((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 34: _t->setShowHero((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 35: _t->setShowRecent((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 36: _t->setShowWatchNext((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 37: _t->setShowWeather((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 38: _t->setShowWeatherLocation((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 39: _t->setSteamGridDbApiKey((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 40: _t->setWeatherLocation((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 41: _t->setWeatherUnits((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 42: { bool _r = _t->showApplicationsActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 43: { bool _r = _t->showGamesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 44: { bool _r = _t->showHeroActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 45: { bool _r = _t->showRecentActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 46: { bool _r = _t->showWatchNextActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 47: { bool _r = _t->showWeatherActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 48: { bool _r = _t->showWeatherLocationActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 49: { QString _r = _t->steamGridDbApiKeyActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 50: _t->useColoredTiles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 51: _t->useWallpaperBlur((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 52: { bool _r = _t->wallpaperBlurActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 53: { QString _r = _t->weatherLocationActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 54: { QString _r = _t->weatherUnitsActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::boldRowTitlesChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showApplicationsChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showGamesChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showHeroChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showRecentChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showWatchNextChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showWeatherChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::showWeatherLocationChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(const QString & )>(_a, &BiglauncherAdaptor::steamGridDbApiKeyChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::useColoredTilesChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(bool )>(_a, &BiglauncherAdaptor::useWallpaperBlurChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(const QString & )>(_a, &BiglauncherAdaptor::weatherLocationChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (BiglauncherAdaptor::*)(const QString & )>(_a, &BiglauncherAdaptor::weatherUnitsChanged, 12))
            return;
    }
}

const QMetaObject *BiglauncherAdaptor::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BiglauncherAdaptor::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18BiglauncherAdaptorE_t>.strings))
        return static_cast<void*>(this);
    return QDBusAbstractAdaptor::qt_metacast(_clname);
}

int BiglauncherAdaptor::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDBusAbstractAdaptor::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 55)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 55;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 55)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 55;
    }
    return _id;
}

// SIGNAL 0
void BiglauncherAdaptor::boldRowTitlesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void BiglauncherAdaptor::showApplicationsChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void BiglauncherAdaptor::showGamesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void BiglauncherAdaptor::showHeroChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void BiglauncherAdaptor::showRecentChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void BiglauncherAdaptor::showWatchNextChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void BiglauncherAdaptor::showWeatherChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void BiglauncherAdaptor::showWeatherLocationChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void BiglauncherAdaptor::steamGridDbApiKeyChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void BiglauncherAdaptor::useColoredTilesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void BiglauncherAdaptor::useWallpaperBlurChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void BiglauncherAdaptor::weatherLocationChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void BiglauncherAdaptor::weatherUnitsChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}
QT_WARNING_POP
