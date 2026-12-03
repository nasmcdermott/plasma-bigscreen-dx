/****************************************************************************
** Meta object code from reading C++ file 'biglauncherinterface.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "biglauncherinterface.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'biglauncherinterface.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t {};
} // unnamed namespace

template <> constexpr inline auto OrgKdeBiglauncherInterface::qt_create_metaobjectdata<qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OrgKdeBiglauncherInterface",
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
        "QDBusPendingReply<QString>",
        "activateTasksShortcut",
        "activateWallpaperSelector",
        "QDBusPendingReply<>",
        "boldRowTitlesActive",
        "QDBusPendingReply<bool>",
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
        QtMocHelpers::SignalData<void(bool)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'showApplicationsChanged'
        QtMocHelpers::SignalData<void(bool)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 5 },
        }}),
        // Signal 'showGamesChanged'
        QtMocHelpers::SignalData<void(bool)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'showHeroChanged'
        QtMocHelpers::SignalData<void(bool)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 9 },
        }}),
        // Signal 'showRecentChanged'
        QtMocHelpers::SignalData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 11 },
        }}),
        // Signal 'showWatchNextChanged'
        QtMocHelpers::SignalData<void(bool)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 13 },
        }}),
        // Signal 'showWeatherChanged'
        QtMocHelpers::SignalData<void(bool)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 15 },
        }}),
        // Signal 'showWeatherLocationChanged'
        QtMocHelpers::SignalData<void(bool)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 17 },
        }}),
        // Signal 'steamGridDbApiKeyChanged'
        QtMocHelpers::SignalData<void(const QString &)>(18, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 19 },
        }}),
        // Signal 'useColoredTilesChanged'
        QtMocHelpers::SignalData<void(bool)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 21 },
        }}),
        // Signal 'useWallpaperBlurChanged'
        QtMocHelpers::SignalData<void(bool)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 23 },
        }}),
        // Signal 'weatherLocationChanged'
        QtMocHelpers::SignalData<void(const QString &)>(24, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 25 },
        }}),
        // Signal 'weatherUnitsChanged'
        QtMocHelpers::SignalData<void(const QString &)>(26, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 27 },
        }}),
        // Slot 'activateSettingsShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(28, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'activateTasksShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(30, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'activateWallpaperSelector'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(31, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'boldRowTitlesActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(33, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'coloredTilesActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(35, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'displayHomeOverlayShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(36, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'displayHomeScreenShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(37, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'displaySearchShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(38, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'resetActivateSettingsShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(39, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'resetActivateTasksShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(40, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'resetDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(41, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'resetDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(42, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'resetDisplaySearchShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(43, 2, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'setActivateSettingsShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(const QString &)>(44, 2, QMC::AccessPublic, 0x80000000 | 34, {{
            { QMetaType::QString, 45 },
        }}),
        // Slot 'setActivateTasksShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(const QString &)>(46, 2, QMC::AccessPublic, 0x80000000 | 34, {{
            { QMetaType::QString, 45 },
        }}),
        // Slot 'setBoldRowTitles'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(47, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 48 },
        }}),
        // Slot 'setDisplayHomeOverlayShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(const QString &)>(49, 2, QMC::AccessPublic, 0x80000000 | 34, {{
            { QMetaType::QString, 45 },
        }}),
        // Slot 'setDisplayHomeScreenShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(const QString &)>(50, 2, QMC::AccessPublic, 0x80000000 | 34, {{
            { QMetaType::QString, 45 },
        }}),
        // Slot 'setDisplaySearchShortcut'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(const QString &)>(51, 2, QMC::AccessPublic, 0x80000000 | 34, {{
            { QMetaType::QString, 45 },
        }}),
        // Slot 'setShowApplications'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(52, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 53 },
        }}),
        // Slot 'setShowGames'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(54, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 55 },
        }}),
        // Slot 'setShowHero'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(56, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 57 },
        }}),
        // Slot 'setShowRecent'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(58, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 59 },
        }}),
        // Slot 'setShowWatchNext'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(60, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 61 },
        }}),
        // Slot 'setShowWeather'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(62, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 63 },
        }}),
        // Slot 'setShowWeatherLocation'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(64, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 65 },
        }}),
        // Slot 'setSteamGridDbApiKey'
        QtMocHelpers::SlotData<QDBusPendingReply<>(const QString &)>(66, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::QString, 67 },
        }}),
        // Slot 'setWeatherLocation'
        QtMocHelpers::SlotData<QDBusPendingReply<>(const QString &)>(68, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::QString, 69 },
        }}),
        // Slot 'setWeatherUnits'
        QtMocHelpers::SlotData<QDBusPendingReply<>(const QString &)>(70, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::QString, 71 },
        }}),
        // Slot 'showApplicationsActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(72, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showGamesActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(73, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showHeroActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(74, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showRecentActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(75, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showWatchNextActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(76, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showWeatherActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(77, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'showWeatherLocationActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(78, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'steamGridDbApiKeyActive'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(79, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'useColoredTiles'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(80, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 81 },
        }}),
        // Slot 'useWallpaperBlur'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(82, 2, QMC::AccessPublic, 0x80000000 | 32, {{
            { QMetaType::Bool, 83 },
        }}),
        // Slot 'wallpaperBlurActive'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(84, 2, QMC::AccessPublic, 0x80000000 | 34),
        // Slot 'weatherLocationActive'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(85, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'weatherUnitsActive'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>()>(86, 2, QMC::AccessPublic, 0x80000000 | 29),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OrgKdeBiglauncherInterface, qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OrgKdeBiglauncherInterface::staticMetaObject = { {
    QMetaObject::SuperData::link<QDBusAbstractInterface::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>.metaTypes,
    nullptr
} };

void OrgKdeBiglauncherInterface::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OrgKdeBiglauncherInterface *>(_o);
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
        case 13: { QDBusPendingReply<QString> _r = _t->activateSettingsShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 14: { QDBusPendingReply<QString> _r = _t->activateTasksShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 15: { QDBusPendingReply<> _r = _t->activateWallpaperSelector();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 16: { QDBusPendingReply<bool> _r = _t->boldRowTitlesActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 17: { QDBusPendingReply<bool> _r = _t->coloredTilesActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 18: { QDBusPendingReply<QString> _r = _t->displayHomeOverlayShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 19: { QDBusPendingReply<QString> _r = _t->displayHomeScreenShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 20: { QDBusPendingReply<QString> _r = _t->displaySearchShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 21: { QDBusPendingReply<> _r = _t->resetActivateSettingsShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 22: { QDBusPendingReply<> _r = _t->resetActivateTasksShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 23: { QDBusPendingReply<> _r = _t->resetDisplayHomeOverlayShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 24: { QDBusPendingReply<> _r = _t->resetDisplayHomeScreenShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 25: { QDBusPendingReply<> _r = _t->resetDisplaySearchShortcut();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 26: { QDBusPendingReply<bool> _r = _t->setActivateSettingsShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 27: { QDBusPendingReply<bool> _r = _t->setActivateTasksShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 28: { QDBusPendingReply<> _r = _t->setBoldRowTitles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 29: { QDBusPendingReply<bool> _r = _t->setDisplayHomeOverlayShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 30: { QDBusPendingReply<bool> _r = _t->setDisplayHomeScreenShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 31: { QDBusPendingReply<bool> _r = _t->setDisplaySearchShortcut((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 32: { QDBusPendingReply<> _r = _t->setShowApplications((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 33: { QDBusPendingReply<> _r = _t->setShowGames((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 34: { QDBusPendingReply<> _r = _t->setShowHero((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 35: { QDBusPendingReply<> _r = _t->setShowRecent((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 36: { QDBusPendingReply<> _r = _t->setShowWatchNext((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 37: { QDBusPendingReply<> _r = _t->setShowWeather((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 38: { QDBusPendingReply<> _r = _t->setShowWeatherLocation((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 39: { QDBusPendingReply<> _r = _t->setSteamGridDbApiKey((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 40: { QDBusPendingReply<> _r = _t->setWeatherLocation((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 41: { QDBusPendingReply<> _r = _t->setWeatherUnits((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 42: { QDBusPendingReply<bool> _r = _t->showApplicationsActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 43: { QDBusPendingReply<bool> _r = _t->showGamesActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 44: { QDBusPendingReply<bool> _r = _t->showHeroActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 45: { QDBusPendingReply<bool> _r = _t->showRecentActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 46: { QDBusPendingReply<bool> _r = _t->showWatchNextActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 47: { QDBusPendingReply<bool> _r = _t->showWeatherActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 48: { QDBusPendingReply<bool> _r = _t->showWeatherLocationActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 49: { QDBusPendingReply<QString> _r = _t->steamGridDbApiKeyActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 50: { QDBusPendingReply<> _r = _t->useColoredTiles((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 51: { QDBusPendingReply<> _r = _t->useWallpaperBlur((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 52: { QDBusPendingReply<bool> _r = _t->wallpaperBlurActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 53: { QDBusPendingReply<QString> _r = _t->weatherLocationActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 54: { QDBusPendingReply<QString> _r = _t->weatherUnitsActive();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::boldRowTitlesChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showApplicationsChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showGamesChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showHeroChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showRecentChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showWatchNextChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showWeatherChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::showWeatherLocationChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(const QString & )>(_a, &OrgKdeBiglauncherInterface::steamGridDbApiKeyChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::useColoredTilesChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(bool )>(_a, &OrgKdeBiglauncherInterface::useWallpaperBlurChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(const QString & )>(_a, &OrgKdeBiglauncherInterface::weatherLocationChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdeBiglauncherInterface::*)(const QString & )>(_a, &OrgKdeBiglauncherInterface::weatherUnitsChanged, 12))
            return;
    }
}

const QMetaObject *OrgKdeBiglauncherInterface::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OrgKdeBiglauncherInterface::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN26OrgKdeBiglauncherInterfaceE_t>.strings))
        return static_cast<void*>(this);
    return QDBusAbstractInterface::qt_metacast(_clname);
}

int OrgKdeBiglauncherInterface::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDBusAbstractInterface::qt_metacall(_c, _id, _a);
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
void OrgKdeBiglauncherInterface::boldRowTitlesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void OrgKdeBiglauncherInterface::showApplicationsChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void OrgKdeBiglauncherInterface::showGamesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void OrgKdeBiglauncherInterface::showHeroChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void OrgKdeBiglauncherInterface::showRecentChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void OrgKdeBiglauncherInterface::showWatchNextChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void OrgKdeBiglauncherInterface::showWeatherChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void OrgKdeBiglauncherInterface::showWeatherLocationChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void OrgKdeBiglauncherInterface::steamGridDbApiKeyChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1);
}

// SIGNAL 9
void OrgKdeBiglauncherInterface::useColoredTilesChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1);
}

// SIGNAL 10
void OrgKdeBiglauncherInterface::useWallpaperBlurChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void OrgKdeBiglauncherInterface::weatherLocationChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void OrgKdeBiglauncherInterface::weatherUnitsChanged(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}
QT_WARNING_POP
