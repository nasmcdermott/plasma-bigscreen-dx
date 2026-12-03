/****************************************************************************
** Meta object code from reading C++ file 'inputhandlerinterface.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "inputhandlerinterface.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'inputhandlerinterface.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t {};
} // unnamed namespace

template <> constexpr inline auto OrgKdePlasmaBigscreenInputhandlerInterface::qt_create_metaobjectdata<qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OrgKdePlasmaBigscreenInputhandlerInterface",
        "autoSuppressInputChanged",
        "",
        "enabled",
        "cecControllerAdded",
        "name",
        "cecControllerRemoved",
        "cecEnabledChanged",
        "connectedControllersChanged",
        "enabledChanged",
        "gameControllerEnabledChanged",
        "hdmiPortChanged",
        "port",
        "homeActionRequested",
        "inputSuppressedChanged",
        "suppressed",
        "automatic",
        "overlayVisibleChanged",
        "visible",
        "pointerNavigationEnabledChanged",
        "pointerStepChanged",
        "step",
        "sdlControllerAdded",
        "sdlControllerRemoved",
        "beginIgnoreSuppression",
        "QDBusPendingReply<>",
        "clickPointerButton",
        "button",
        "connectedControllers",
        "QDBusPendingReply<QVariantList>",
        "emitPointerClick",
        "emitPointerDelta",
        "dx",
        "dy",
        "endIgnoreSuppression",
        "holdPointerArrow",
        "isActiveSource",
        "QDBusPendingReply<bool>",
        "isCecControllerConnected",
        "isSdlControllerConnected",
        "pressPointerButton",
        "queryActiveSource",
        "QDBusPendingReply<int>",
        "queryAudioStatus",
        "queryDeviceOsdName",
        "QDBusPendingReply<QString>",
        "logicalAddress",
        "queryDevicePowerStatus",
        "releasePointerArrow",
        "releasePointerButton",
        "sendActiveSource",
        "sendImageViewOn",
        "sendMuteToggle",
        "sendSdlControllerRumble",
        "lowFreq",
        "highFreq",
        "durationMs",
        "sendStandby",
        "sendVolumeDown",
        "sendVolumeUp",
        "setControllerEnabled",
        "uniqueIdentifier",
        "setOverlayVisible",
        "setStartButtonEnabledWhenSuppressed",
        "autoSuppressInput",
        "cecEnabled",
        "gameControllerEnabled",
        "hdmiPort",
        "inputManuallySuppressed",
        "inputSuppressed",
        "overlayVisible",
        "pointerNavigationEnabled",
        "pointerStep"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'autoSuppressInputChanged'
        QtMocHelpers::SignalData<void(bool)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'cecControllerAdded'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'cecControllerRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'cecEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'connectedControllersChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'enabledChanged'
        QtMocHelpers::SignalData<void(bool)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'gameControllerEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'hdmiPortChanged'
        QtMocHelpers::SignalData<void(int)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 12 },
        }}),
        // Signal 'homeActionRequested'
        QtMocHelpers::SignalData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'inputSuppressedChanged'
        QtMocHelpers::SignalData<void(bool, bool)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 15 }, { QMetaType::Bool, 16 },
        }}),
        // Signal 'overlayVisibleChanged'
        QtMocHelpers::SignalData<void(bool)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 18 },
        }}),
        // Signal 'pointerNavigationEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 3 },
        }}),
        // Signal 'pointerStepChanged'
        QtMocHelpers::SignalData<void(double)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 21 },
        }}),
        // Signal 'sdlControllerAdded'
        QtMocHelpers::SignalData<void(const QString &)>(22, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Signal 'sdlControllerRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(23, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 5 },
        }}),
        // Slot 'beginIgnoreSuppression'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(24, 2, QMC::AccessPublic, 0x80000000 | 25),
        // Slot 'clickPointerButton'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int)>(26, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 27 },
        }}),
        // Slot 'connectedControllers'
        QtMocHelpers::SlotData<QDBusPendingReply<QVariantList>()>(28, 2, QMC::AccessPublic, 0x80000000 | 29),
        // Slot 'emitPointerClick'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int)>(30, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 27 },
        }}),
        // Slot 'emitPointerDelta'
        QtMocHelpers::SlotData<QDBusPendingReply<>(double, double)>(31, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Double, 32 }, { QMetaType::Double, 33 },
        }}),
        // Slot 'endIgnoreSuppression'
        QtMocHelpers::SlotData<QDBusPendingReply<>()>(34, 2, QMC::AccessPublic, 0x80000000 | 25),
        // Slot 'holdPointerArrow'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int, int)>(35, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 32 }, { QMetaType::Int, 33 },
        }}),
        // Slot 'isActiveSource'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(36, 2, QMC::AccessPublic, 0x80000000 | 37),
        // Slot 'isCecControllerConnected'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(38, 2, QMC::AccessPublic, 0x80000000 | 37),
        // Slot 'isSdlControllerConnected'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(39, 2, QMC::AccessPublic, 0x80000000 | 37),
        // Slot 'pressPointerButton'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int)>(40, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 27 },
        }}),
        // Slot 'queryActiveSource'
        QtMocHelpers::SlotData<QDBusPendingReply<int>()>(41, 2, QMC::AccessPublic, 0x80000000 | 42),
        // Slot 'queryAudioStatus'
        QtMocHelpers::SlotData<QDBusPendingReply<int>()>(43, 2, QMC::AccessPublic, 0x80000000 | 42),
        // Slot 'queryDeviceOsdName'
        QtMocHelpers::SlotData<QDBusPendingReply<QString>(int)>(44, 2, QMC::AccessPublic, 0x80000000 | 45, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'queryDevicePowerStatus'
        QtMocHelpers::SlotData<QDBusPendingReply<int>(int)>(47, 2, QMC::AccessPublic, 0x80000000 | 42, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'releasePointerArrow'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int, int)>(48, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 32 }, { QMetaType::Int, 33 },
        }}),
        // Slot 'releasePointerButton'
        QtMocHelpers::SlotData<QDBusPendingReply<>(int)>(49, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Int, 27 },
        }}),
        // Slot 'sendActiveSource'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>()>(50, 2, QMC::AccessPublic, 0x80000000 | 37),
        // Slot 'sendImageViewOn'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(int)>(51, 2, QMC::AccessPublic, 0x80000000 | 37, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'sendMuteToggle'
        QtMocHelpers::SlotData<QDBusPendingReply<int>()>(52, 2, QMC::AccessPublic, 0x80000000 | 42),
        // Slot 'sendSdlControllerRumble'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(int, int, int)>(53, 2, QMC::AccessPublic, 0x80000000 | 37, {{
            { QMetaType::Int, 54 }, { QMetaType::Int, 55 }, { QMetaType::Int, 56 },
        }}),
        // Slot 'sendStandby'
        QtMocHelpers::SlotData<QDBusPendingReply<bool>(int)>(57, 2, QMC::AccessPublic, 0x80000000 | 37, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'sendVolumeDown'
        QtMocHelpers::SlotData<QDBusPendingReply<int>()>(58, 2, QMC::AccessPublic, 0x80000000 | 42),
        // Slot 'sendVolumeUp'
        QtMocHelpers::SlotData<QDBusPendingReply<int>()>(59, 2, QMC::AccessPublic, 0x80000000 | 42),
        // Slot 'setControllerEnabled'
        QtMocHelpers::SlotData<QDBusPendingReply<>(const QString &, bool)>(60, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::QString, 61 }, { QMetaType::Bool, 3 },
        }}),
        // Slot 'setOverlayVisible'
        QtMocHelpers::SlotData<QDBusPendingReply<>(bool)>(62, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::Bool, 18 },
        }}),
        // Slot 'setStartButtonEnabledWhenSuppressed'
        QtMocHelpers::SlotData<QDBusPendingReply<>(const QString &, bool)>(63, 2, QMC::AccessPublic, 0x80000000 | 25, {{
            { QMetaType::QString, 61 }, { QMetaType::Bool, 3 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'autoSuppressInput'
        QtMocHelpers::PropertyData<bool>(64, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'cecEnabled'
        QtMocHelpers::PropertyData<bool>(65, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'enabled'
        QtMocHelpers::PropertyData<bool>(3, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'gameControllerEnabled'
        QtMocHelpers::PropertyData<bool>(66, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'hdmiPort'
        QtMocHelpers::PropertyData<int>(67, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'inputManuallySuppressed'
        QtMocHelpers::PropertyData<bool>(68, QMetaType::Bool, QMC::DefaultPropertyFlags),
        // property 'inputSuppressed'
        QtMocHelpers::PropertyData<bool>(69, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'overlayVisible'
        QtMocHelpers::PropertyData<bool>(70, QMetaType::Bool, QMC::DefaultPropertyFlags),
        // property 'pointerNavigationEnabled'
        QtMocHelpers::PropertyData<bool>(71, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'pointerStep'
        QtMocHelpers::PropertyData<double>(72, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OrgKdePlasmaBigscreenInputhandlerInterface, qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OrgKdePlasmaBigscreenInputhandlerInterface::staticMetaObject = { {
    QMetaObject::SuperData::link<QDBusAbstractInterface::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>.metaTypes,
    nullptr
} };

void OrgKdePlasmaBigscreenInputhandlerInterface::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OrgKdePlasmaBigscreenInputhandlerInterface *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->autoSuppressInputChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 1: _t->cecControllerAdded((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->cecControllerRemoved((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->cecEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 4: _t->connectedControllersChanged(); break;
        case 5: _t->enabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 6: _t->gameControllerEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 7: _t->hdmiPortChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 8: _t->homeActionRequested(); break;
        case 9: _t->inputSuppressedChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 10: _t->overlayVisibleChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->pointerNavigationEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 12: _t->pointerStepChanged((*reinterpret_cast<std::add_pointer_t<double>>(_a[1]))); break;
        case 13: _t->sdlControllerAdded((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 14: _t->sdlControllerRemoved((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 15: { QDBusPendingReply<> _r = _t->beginIgnoreSuppression();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 16: { QDBusPendingReply<> _r = _t->clickPointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 17: { QDBusPendingReply<QVariantList> _r = _t->connectedControllers();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QVariantList>*>(_a[0]) = std::move(_r); }  break;
        case 18: { QDBusPendingReply<> _r = _t->emitPointerClick((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 19: { QDBusPendingReply<> _r = _t->emitPointerDelta((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 20: { QDBusPendingReply<> _r = _t->endIgnoreSuppression();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 21: { QDBusPendingReply<> _r = _t->holdPointerArrow((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 22: { QDBusPendingReply<bool> _r = _t->isActiveSource();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 23: { QDBusPendingReply<bool> _r = _t->isCecControllerConnected();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 24: { QDBusPendingReply<bool> _r = _t->isSdlControllerConnected();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 25: { QDBusPendingReply<> _r = _t->pressPointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 26: { QDBusPendingReply<int> _r = _t->queryActiveSource();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 27: { QDBusPendingReply<int> _r = _t->queryAudioStatus();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 28: { QDBusPendingReply<QString> _r = _t->queryDeviceOsdName((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<QString>*>(_a[0]) = std::move(_r); }  break;
        case 29: { QDBusPendingReply<int> _r = _t->queryDevicePowerStatus((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 30: { QDBusPendingReply<> _r = _t->releasePointerArrow((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 31: { QDBusPendingReply<> _r = _t->releasePointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 32: { QDBusPendingReply<bool> _r = _t->sendActiveSource();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 33: { QDBusPendingReply<bool> _r = _t->sendImageViewOn((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 34: { QDBusPendingReply<int> _r = _t->sendMuteToggle();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 35: { QDBusPendingReply<bool> _r = _t->sendSdlControllerRumble((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 36: { QDBusPendingReply<bool> _r = _t->sendStandby((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<bool>*>(_a[0]) = std::move(_r); }  break;
        case 37: { QDBusPendingReply<int> _r = _t->sendVolumeDown();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 38: { QDBusPendingReply<int> _r = _t->sendVolumeUp();
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<int>*>(_a[0]) = std::move(_r); }  break;
        case 39: { QDBusPendingReply<> _r = _t->setControllerEnabled((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 40: { QDBusPendingReply<> _r = _t->setOverlayVisible((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        case 41: { QDBusPendingReply<> _r = _t->setStartButtonEnabledWhenSuppressed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QDBusPendingReply<>*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::autoSuppressInputChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(const QString & )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::cecControllerAdded, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(const QString & )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::cecControllerRemoved, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::cecEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)()>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::connectedControllersChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::enabledChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::gameControllerEnabledChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(int )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::hdmiPortChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)()>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::homeActionRequested, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool , bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::inputSuppressedChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::overlayVisibleChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(bool )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::pointerNavigationEnabledChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(double )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::pointerStepChanged, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(const QString & )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::sdlControllerAdded, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (OrgKdePlasmaBigscreenInputhandlerInterface::*)(const QString & )>(_a, &OrgKdePlasmaBigscreenInputhandlerInterface::sdlControllerRemoved, 14))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->autoSuppressInput(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->cecEnabled(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->enabled(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->gameControllerEnabled(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->hdmiPort(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->inputManuallySuppressed(); break;
        case 6: *reinterpret_cast<bool*>(_v) = _t->inputSuppressed(); break;
        case 7: *reinterpret_cast<bool*>(_v) = _t->overlayVisible(); break;
        case 8: *reinterpret_cast<bool*>(_v) = _t->pointerNavigationEnabled(); break;
        case 9: *reinterpret_cast<double*>(_v) = _t->pointerStep(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setAutoSuppressInput(*reinterpret_cast<bool*>(_v)); break;
        case 1: _t->setCecEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 2: _t->setEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 3: _t->setGameControllerEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setHdmiPort(*reinterpret_cast<int*>(_v)); break;
        case 6: _t->setInputSuppressed(*reinterpret_cast<bool*>(_v)); break;
        case 8: _t->setPointerNavigationEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 9: _t->setPointerStep(*reinterpret_cast<double*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *OrgKdePlasmaBigscreenInputhandlerInterface::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OrgKdePlasmaBigscreenInputhandlerInterface::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN42OrgKdePlasmaBigscreenInputhandlerInterfaceE_t>.strings))
        return static_cast<void*>(this);
    return QDBusAbstractInterface::qt_metacast(_clname);
}

int OrgKdePlasmaBigscreenInputhandlerInterface::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDBusAbstractInterface::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 42)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 42;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 42)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 42;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void OrgKdePlasmaBigscreenInputhandlerInterface::autoSuppressInputChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void OrgKdePlasmaBigscreenInputhandlerInterface::cecControllerAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void OrgKdePlasmaBigscreenInputhandlerInterface::cecControllerRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void OrgKdePlasmaBigscreenInputhandlerInterface::cecEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void OrgKdePlasmaBigscreenInputhandlerInterface::connectedControllersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void OrgKdePlasmaBigscreenInputhandlerInterface::enabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void OrgKdePlasmaBigscreenInputhandlerInterface::gameControllerEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void OrgKdePlasmaBigscreenInputhandlerInterface::hdmiPortChanged(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void OrgKdePlasmaBigscreenInputhandlerInterface::homeActionRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void OrgKdePlasmaBigscreenInputhandlerInterface::inputSuppressedChanged(bool _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1, _t2);
}

// SIGNAL 10
void OrgKdePlasmaBigscreenInputhandlerInterface::overlayVisibleChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void OrgKdePlasmaBigscreenInputhandlerInterface::pointerNavigationEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void OrgKdePlasmaBigscreenInputhandlerInterface::pointerStepChanged(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void OrgKdePlasmaBigscreenInputhandlerInterface::sdlControllerAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 13, nullptr, _t1);
}

// SIGNAL 14
void OrgKdePlasmaBigscreenInputhandlerInterface::sdlControllerRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1);
}
QT_WARNING_POP
