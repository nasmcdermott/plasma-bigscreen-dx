/****************************************************************************
** Meta object code from reading C++ file 'biglauncher_dbus.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../containments/homescreen/plugin/biglauncher_dbus.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'biglauncher_dbus.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t {};
} // unnamed namespace

template <> constexpr inline auto BigLauncherDbusAdapterInterface::qt_create_metaobjectdata<qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "BigLauncherDbusAdapterInterface",
        "D-Bus Interface",
        "org.kde.biglauncher",
        "useColoredTilesChanged",
        "",
        "msgUseColoredTiles",
        "useWallpaperBlurChanged",
        "msgUseWallpaperBlur",
        "showWatchNextChanged",
        "msgShowWatchNext",
        "showWeatherChanged",
        "msgShowWeather",
        "weatherLocationChanged",
        "msgWeatherLocation",
        "weatherUnitsChanged",
        "msgWeatherUnits",
        "showWeatherLocationChanged",
        "msgShowWeatherLocation",
        "showHeroChanged",
        "msgShowHero",
        "steamGridDbApiKeyChanged",
        "msgSteamGridDbApiKey",
        "boldRowTitlesChanged",
        "msgBoldRowTitles",
        "showRecentChanged",
        "msgShowRecent",
        "showApplicationsChanged",
        "msgShowApplications",
        "showGamesChanged",
        "msgShowGames",
        "activateWallpaperSelectorRequested",
        "useColoredTiles",
        "coloredTiles",
        "coloredTilesActive",
        "useWallpaperBlur",
        "wallpaperBlur",
        "wallpaperBlurActive",
        "setShowWatchNext",
        "showWatchNext",
        "showWatchNextActive",
        "setShowWeather",
        "showWeather",
        "showWeatherActive",
        "setWeatherLocation",
        "weatherLocation",
        "weatherLocationActive",
        "setWeatherUnits",
        "weatherUnits",
        "weatherUnitsActive",
        "setShowWeatherLocation",
        "showWeatherLocation",
        "showWeatherLocationActive",
        "setShowHero",
        "showHero",
        "showHeroActive",
        "setSteamGridDbApiKey",
        "steamGridDbApiKey",
        "steamGridDbApiKeyActive",
        "setBoldRowTitles",
        "boldRowTitles",
        "boldRowTitlesActive",
        "setShowRecent",
        "showRecent",
        "showRecentActive",
        "setShowApplications",
        "showApplications",
        "showApplicationsActive",
        "setShowGames",
        "showGames",
        "showGamesActive",
        "activateWallpaperSelector",
        "activateSettingsShortcut",
        "activateTasksShortcut",
        "displayHomeScreenShortcut",
        "displayHomeOverlayShortcut",
        "displaySearchShortcut",
        "setActivateSettingsShortcut",
        "shortcut",
        "setActivateTasksShortcut",
        "setDisplayHomeScreenShortcut",
        "setDisplayHomeOverlayShortcut",
        "setDisplaySearchShortcut",
        "resetActivateSettingsShortcut",
        "resetActivateTasksShortcut",
        "resetDisplayHomeScreenShortcut",
        "resetDisplayHomeOverlayShortcut",
        "resetDisplaySearchShortcut",
        "getMethod",
        "method"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'useColoredTilesChanged'
        QtMocHelpers::SignalData<void(const bool &)>(3, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 5 },
        }}),
        // Signal 'useWallpaperBlurChanged'
        QtMocHelpers::SignalData<void(const bool &)>(6, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'showWatchNextChanged'
        QtMocHelpers::SignalData<void(const bool &)>(8, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'showWeatherChanged'
        QtMocHelpers::SignalData<void(const bool &)>(10, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Signal 'weatherLocationChanged'
        QtMocHelpers::SignalData<void(const QString &)>(12, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 13 },
        }}),
        // Signal 'weatherUnitsChanged'
        QtMocHelpers::SignalData<void(const QString &)>(14, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 15 },
        }}),
        // Signal 'showWeatherLocationChanged'
        QtMocHelpers::SignalData<void(const bool &)>(16, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Signal 'showHeroChanged'
        QtMocHelpers::SignalData<void(const bool &)>(18, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 19 },
        }}),
        // Signal 'steamGridDbApiKeyChanged'
        QtMocHelpers::SignalData<void(const QString &)>(20, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 21 },
        }}),
        // Signal 'boldRowTitlesChanged'
        QtMocHelpers::SignalData<void(const bool &)>(22, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 23 },
        }}),
        // Signal 'showRecentChanged'
        QtMocHelpers::SignalData<void(const bool &)>(24, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 25 },
        }}),
        // Signal 'showApplicationsChanged'
        QtMocHelpers::SignalData<void(const bool &)>(26, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 27 },
        }}),
        // Signal 'showGamesChanged'
        QtMocHelpers::SignalData<void(const bool &)>(28, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 29 },
        }}),
        // Signal 'activateWallpaperSelectorRequested'
        QtMocHelpers::SignalData<void()>(30, 4, QMC::AccessPublic, QMetaType::Void),
        // Slot 'useColoredTiles'
        QtMocHelpers::SlotData<void(const bool &)>(31, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 32 },
        }}),
        // Slot 'coloredTilesActive'
        QtMocHelpers::SlotData<bool()>(33, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'useWallpaperBlur'
        QtMocHelpers::SlotData<void(const bool &)>(34, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 35 },
        }}),
        // Slot 'wallpaperBlurActive'
        QtMocHelpers::SlotData<bool()>(36, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowWatchNext'
        QtMocHelpers::SlotData<void(const bool &)>(37, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 38 },
        }}),
        // Slot 'showWatchNextActive'
        QtMocHelpers::SlotData<bool()>(39, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowWeather'
        QtMocHelpers::SlotData<void(const bool &)>(40, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 41 },
        }}),
        // Slot 'showWeatherActive'
        QtMocHelpers::SlotData<bool()>(42, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setWeatherLocation'
        QtMocHelpers::SlotData<void(const QString &)>(43, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 44 },
        }}),
        // Slot 'weatherLocationActive'
        QtMocHelpers::SlotData<QString()>(45, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'setWeatherUnits'
        QtMocHelpers::SlotData<void(const QString &)>(46, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 47 },
        }}),
        // Slot 'weatherUnitsActive'
        QtMocHelpers::SlotData<QString()>(48, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'setShowWeatherLocation'
        QtMocHelpers::SlotData<void(const bool &)>(49, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 50 },
        }}),
        // Slot 'showWeatherLocationActive'
        QtMocHelpers::SlotData<bool()>(51, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowHero'
        QtMocHelpers::SlotData<void(const bool &)>(52, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 53 },
        }}),
        // Slot 'showHeroActive'
        QtMocHelpers::SlotData<bool()>(54, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setSteamGridDbApiKey'
        QtMocHelpers::SlotData<void(const QString &)>(55, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::QString, 56 },
        }}),
        // Slot 'steamGridDbApiKeyActive'
        QtMocHelpers::SlotData<QString()>(57, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'setBoldRowTitles'
        QtMocHelpers::SlotData<void(const bool &)>(58, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 59 },
        }}),
        // Slot 'boldRowTitlesActive'
        QtMocHelpers::SlotData<bool()>(60, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowRecent'
        QtMocHelpers::SlotData<void(const bool &)>(61, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 62 },
        }}),
        // Slot 'showRecentActive'
        QtMocHelpers::SlotData<bool()>(63, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowApplications'
        QtMocHelpers::SlotData<void(const bool &)>(64, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 65 },
        }}),
        // Slot 'showApplicationsActive'
        QtMocHelpers::SlotData<bool()>(66, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'setShowGames'
        QtMocHelpers::SlotData<void(const bool &)>(67, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void, {{
            { QMetaType::Bool, 68 },
        }}),
        // Slot 'showGamesActive'
        QtMocHelpers::SlotData<bool()>(69, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool),
        // Slot 'activateWallpaperSelector'
        QtMocHelpers::SlotData<void()>(70, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Slot 'activateSettingsShortcut'
        QtMocHelpers::SlotData<QString()>(71, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'activateTasksShortcut'
        QtMocHelpers::SlotData<QString()>(72, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'displayHomeScreenShortcut'
        QtMocHelpers::SlotData<QString()>(73, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'displayHomeOverlayShortcut'
        QtMocHelpers::SlotData<QString()>(74, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'displaySearchShortcut'
        QtMocHelpers::SlotData<QString()>(75, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::QString),
        // Slot 'setActivateSettingsShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(76, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool, {{
            { QMetaType::QString, 77 },
        }}),
        // Slot 'setActivateTasksShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(78, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool, {{
            { QMetaType::QString, 77 },
        }}),
        // Slot 'setDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(79, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool, {{
            { QMetaType::QString, 77 },
        }}),
        // Slot 'setDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(80, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool, {{
            { QMetaType::QString, 77 },
        }}),
        // Slot 'setDisplaySearchShortcut'
        QtMocHelpers::SlotData<bool(const QString &)>(81, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Bool, {{
            { QMetaType::QString, 77 },
        }}),
        // Slot 'resetActivateSettingsShortcut'
        QtMocHelpers::SlotData<void()>(82, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Slot 'resetActivateTasksShortcut'
        QtMocHelpers::SlotData<void()>(83, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Slot 'resetDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<void()>(84, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Slot 'resetDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<void()>(85, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Slot 'resetDisplaySearchShortcut'
        QtMocHelpers::SlotData<void()>(86, 4, QMC::AccessPublic | QMC::MethodScriptable, QMetaType::Void),
        // Method 'getMethod'
        QtMocHelpers::MethodData<QString(const QString &)>(87, 4, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::QString, 88 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
    });
    return QtMocHelpers::metaObjectData<BigLauncherDbusAdapterInterface, qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject BigLauncherDbusAdapterInterface::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>.metaTypes,
    nullptr
} };

void BigLauncherDbusAdapterInterface::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<BigLauncherDbusAdapterInterface *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->useColoredTilesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 1: _t->useWallpaperBlurChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 2: _t->showWatchNextChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 3: _t->showWeatherChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->weatherLocationChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->weatherUnitsChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->showWeatherLocationChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->showHeroChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 8: _t->steamGridDbApiKeyChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 9: _t->boldRowTitlesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 10: _t->showRecentChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->showApplicationsChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 12: _t->showGamesChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 13: _t->activateWallpaperSelectorRequested(); break;
        case 14: _t->useColoredTiles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 15: { bool _r = _t->coloredTilesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 16: _t->useWallpaperBlur((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 17: { bool _r = _t->wallpaperBlurActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 18: _t->setShowWatchNext((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 19: { bool _r = _t->showWatchNextActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 20: _t->setShowWeather((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 21: { bool _r = _t->showWeatherActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 22: _t->setWeatherLocation((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 23: { QString _r = _t->weatherLocationActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 24: _t->setWeatherUnits((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 25: { QString _r = _t->weatherUnitsActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 26: _t->setShowWeatherLocation((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 27: { bool _r = _t->showWeatherLocationActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 28: _t->setShowHero((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 29: { bool _r = _t->showHeroActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 30: _t->setSteamGridDbApiKey((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 31: { QString _r = _t->steamGridDbApiKeyActive();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 32: _t->setBoldRowTitles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 33: { bool _r = _t->boldRowTitlesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 34: _t->setShowRecent((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 35: { bool _r = _t->showRecentActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 36: _t->setShowApplications((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 37: { bool _r = _t->showApplicationsActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 38: _t->setShowGames((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 39: { bool _r = _t->showGamesActive();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 40: _t->activateWallpaperSelector(); break;
        case 41: { QString _r = _t->activateSettingsShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 42: { QString _r = _t->activateTasksShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 43: { QString _r = _t->displayHomeScreenShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 44: { QString _r = _t->displayHomeOverlayShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 45: { QString _r = _t->displaySearchShortcut();
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 46: { bool _r = _t->setActivateSettingsShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 47: { bool _r = _t->setActivateTasksShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 48: { bool _r = _t->setDisplayHomeScreenShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 49: { bool _r = _t->setDisplayHomeOverlayShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 50: { bool _r = _t->setDisplaySearchShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 51: _t->resetActivateSettingsShortcut(); break;
        case 52: _t->resetActivateTasksShortcut(); break;
        case 53: _t->resetDisplayHomeScreenShortcut(); break;
        case 54: _t->resetDisplayHomeOverlayShortcut(); break;
        case 55: _t->resetDisplaySearchShortcut(); break;
        case 56: { QString _r = _t->getMethod((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::useColoredTilesChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::useWallpaperBlurChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showWatchNextChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showWeatherChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const QString & )>(_a, &BigLauncherDbusAdapterInterface::weatherLocationChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const QString & )>(_a, &BigLauncherDbusAdapterInterface::weatherUnitsChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showWeatherLocationChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showHeroChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const QString & )>(_a, &BigLauncherDbusAdapterInterface::steamGridDbApiKeyChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::boldRowTitlesChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showRecentChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showApplicationsChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)(const bool & )>(_a, &BigLauncherDbusAdapterInterface::showGamesChanged, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (BigLauncherDbusAdapterInterface::*)()>(_a, &BigLauncherDbusAdapterInterface::activateWallpaperSelectorRequested, 13))
            return;
    }
}

const QMetaObject *BigLauncherDbusAdapterInterface::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *BigLauncherDbusAdapterInterface::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN31BigLauncherDbusAdapterInterfaceE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int BigLauncherDbusAdapterInterface::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 57)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 57;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 57)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 57;
    }
    return _id;
}

// SIGNAL 0
void BigLauncherDbusAdapterInterface::useColoredTilesChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void BigLauncherDbusAdapterInterface::useWallpaperBlurChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void BigLauncherDbusAdapterInterface::showWatchNextChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void BigLauncherDbusAdapterInterface::showWeatherChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void BigLauncherDbusAdapterInterface::weatherLocationChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void BigLauncherDbusAdapterInterface::weatherUnitsChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void BigLauncherDbusAdapterInterface::showWeatherLocationChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void BigLauncherDbusAdapterInterface::showHeroChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void BigLauncherDbusAdapterInterface::steamGridDbApiKeyChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void BigLauncherDbusAdapterInterface::boldRowTitlesChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void BigLauncherDbusAdapterInterface::showRecentChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void BigLauncherDbusAdapterInterface::showApplicationsChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void BigLauncherDbusAdapterInterface::showGamesChanged(const bool & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void BigLauncherDbusAdapterInterface::activateWallpaperSelectorRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 13, nullptr);
}
QT_WARNING_POP
