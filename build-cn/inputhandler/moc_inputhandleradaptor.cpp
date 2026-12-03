/****************************************************************************
** Meta object code from reading C++ file 'inputhandleradaptor.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "inputhandleradaptor.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'inputhandleradaptor.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN19InputhandlerAdaptorE_t {};
} // unnamed namespace

template <> constexpr inline auto InputhandlerAdaptor::qt_create_metaobjectdata<qt_meta_tag_ZN19InputhandlerAdaptorE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "InputhandlerAdaptor",
        "D-Bus Interface",
        "org.kde.plasma.bigscreen.inputhandler",
        "D-Bus Introspection",
        "  <interface name=\"org.kde.plasma.bigscreen.inputhandler\">\n    "
        "<property access=\"readwrite\" type=\"b\" name=\"inputSuppressed\""
        "/>\n    <property access=\"read\" type=\"b\" name=\"inputManuallyS"
        "uppressed\"/>\n    <property access=\"readwrite\" type=\"b\" name="
        "\"autoSuppressInput\"/>\n    <property access=\"readwrite\" type=\""
        "b\" name=\"enabled\"/>\n    <property access=\"readwrite\" type=\""
        "b\" name=\"gameControllerEnabled\"/>\n    <property access=\"readw"
        "rite\" type=\"b\" name=\"cecEnabled\"/>\n    <property access=\"re"
        "adwrite\" type=\"b\" name=\"pointerNavigationEnabled\"/>\n    <pro"
        "perty access=\"readwrite\" type=\"i\" name=\"hdmiPort\"/>\n    <pr"
        "operty access=\"read\" type=\"b\" name=\"overlayVisible\"/>\n    <"
        "property access=\"readwrite\" type=\"d\" name=\"pointerStep\"/>\n "
        "   <signal name=\"sdlControllerAdded\">\n      <arg direction=\"ou"
        "t\" type=\"s\" name=\"name\"/>\n    </signal>\n    <signal name=\""
        "sdlControllerRemoved\">\n      <arg direction=\"out\" type=\"s\" n"
        "ame=\"name\"/>\n    </signal>\n    <signal name=\"cecControllerAdd"
        "ed\">\n      <arg direction=\"out\" type=\"s\" name=\"name\"/>\n  "
        "  </signal>\n    <signal name=\"cecControllerRemoved\">\n      <ar"
        "g direction=\"out\" type=\"s\" name=\"name\"/>\n    </signal>\n   "
        " <signal name=\"inputSuppressedChanged\">\n      <arg direction=\""
        "out\" type=\"b\" name=\"suppressed\"/>\n      <arg direction=\"out"
        "\" type=\"b\" name=\"automatic\"/>\n    </signal>\n    <signal nam"
        "e=\"autoSuppressInputChanged\">\n      <arg direction=\"out\" type"
        "=\"b\" name=\"enabled\"/>\n    </signal>\n    <signal name=\"homeA"
        "ctionRequested\"/>\n    <signal name=\"enabledChanged\">\n      <a"
        "rg direction=\"out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n"
        "    <signal name=\"gameControllerEnabledChanged\">\n      <arg dir"
        "ection=\"out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n    <"
        "signal name=\"pointerNavigationEnabledChanged\">\n      <arg direc"
        "tion=\"out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n    <si"
        "gnal name=\"overlayVisibleChanged\">\n      <arg direction=\"out\""
        " type=\"b\" name=\"visible\"/>\n    </signal>\n    <signal name=\""
        "pointerStepChanged\">\n      <arg direction=\"out\" type=\"d\" nam"
        "e=\"step\"/>\n    </signal>\n    <signal name=\"cecEnabledChanged\""
        ">\n      <arg direction=\"out\" type=\"b\" name=\"enabled\"/>\n   "
        " </signal>\n    <signal name=\"hdmiPortChanged\">\n      <arg dire"
        "ction=\"out\" type=\"i\" name=\"port\"/>\n    </signal>\n    <sign"
        "al name=\"connectedControllersChanged\"/>\n    <method name=\"isSd"
        "lControllerConnected\">\n      <arg direction=\"out\" type=\"b\"/>"
        "\n    </method>\n    <method name=\"isCecControllerConnected\">\n "
        "     <arg direction=\"out\" type=\"b\"/>\n    </method>\n    <meth"
        "od name=\"connectedControllers\">\n      <arg direction=\"out\" ty"
        "pe=\"av\"/>\n    </method>\n    <method name=\"beginIgnoreSuppress"
        "ion\"/>\n    <method name=\"endIgnoreSuppression\"/>\n    <method "
        "name=\"setControllerEnabled\">\n      <arg direction=\"in\" type=\""
        "s\" name=\"uniqueIdentifier\"/>\n      <arg direction=\"in\" type="
        "\"b\" name=\"enabled\"/>\n    </method>\n    <method name=\"setSta"
        "rtButtonEnabledWhenSuppressed\">\n      <arg direction=\"in\" type"
        "=\"s\" name=\"uniqueIdentifier\"/>\n      <arg direction=\"in\" ty"
        "pe=\"b\" name=\"enabled\"/>\n    </method>\n    <method name=\"sen"
        "dSdlControllerRumble\">\n      <arg direction=\"out\" type=\"b\"/>"
        "\n      <arg direction=\"in\" type=\"i\" name=\"lowFreq\"/>\n     "
        " <arg direction=\"in\" type=\"i\" name=\"highFreq\"/>\n      <arg "
        "direction=\"in\" type=\"i\" name=\"durationMs\"/>\n    </method>\n"
        "    <method name=\"sendStandby\">\n      <arg direction=\"out\" ty"
        "pe=\"b\"/>\n      <arg direction=\"in\" type=\"i\" name=\"logicalA"
        "ddress\"/>\n    </method>\n    <method name=\"sendImageViewOn\">\n"
        "      <arg direction=\"out\" type=\"b\"/>\n      <arg direction=\""
        "in\" type=\"i\" name=\"logicalAddress\"/>\n    </method>\n    <met"
        "hod name=\"sendActiveSource\">\n      <arg direction=\"out\" type="
        "\"b\"/>\n    </method>\n    <method name=\"queryDevicePowerStatus\""
        ">\n      <arg direction=\"out\" type=\"i\"/>\n      <arg direction"
        "=\"in\" type=\"i\" name=\"logicalAddress\"/>\n    </method>\n    <"
        "method name=\"queryActiveSource\">\n      <arg direction=\"out\" t"
        "ype=\"i\"/>\n    </method>\n    <method name=\"isActiveSource\">\n"
        "      <arg direction=\"out\" type=\"b\"/>\n    </method>\n    <met"
        "hod name=\"queryDeviceOsdName\">\n      <arg direction=\"out\" typ"
        "e=\"s\"/>\n      <arg direction=\"in\" type=\"i\" name=\"logicalAd"
        "dress\"/>\n    </method>\n    <method name=\"sendVolumeUp\">\n    "
        "  <arg direction=\"out\" type=\"i\"/>\n    </method>\n    <method "
        "name=\"sendVolumeDown\">\n      <arg direction=\"out\" type=\"i\"/"
        ">\n    </method>\n    <method name=\"sendMuteToggle\">\n      <arg"
        " direction=\"out\" type=\"i\"/>\n    </method>\n    <method name=\""
        "queryAudioStatus\">\n      <arg direction=\"out\" type=\"i\"/>\n  "
        "  </method>\n    <method name=\"emitPointerDelta\">\n      <arg di"
        "rection=\"in\" type=\"d\" name=\"dx\"/>\n      <arg direction=\"in"
        "\" type=\"d\" name=\"dy\"/>\n    </method>\n    <method name=\"emi"
        "tPointerClick\">\n      <arg direction=\"in\" type=\"i\" name=\"bu"
        "tton\"/>\n    </method>\n    <method name=\"holdPointerArrow\">\n "
        "     <arg direction=\"in\" type=\"i\" name=\"dx\"/>\n      <arg di"
        "rection=\"in\" type=\"i\" name=\"dy\"/>\n    </method>\n    <metho"
        "d name=\"pressPointerButton\">\n      <arg direction=\"in\" type=\""
        "i\" name=\"button\"/>\n    </method>\n    <method name=\"releasePo"
        "interButton\">\n      <arg direction=\"in\" type=\"i\" name=\"butt"
        "on\"/>\n    </method>\n    <method name=\"clickPointerButton\">\n "
        "     <arg direction=\"in\" type=\"i\" name=\"button\"/>\n    </met"
        "hod>\n    <method name=\"releasePointerArrow\">\n      <arg direct"
        "ion=\"in\" type=\"i\" name=\"dx\"/>\n      <arg direction=\"in\" t"
        "ype=\"i\" name=\"dy\"/>\n    </method>\n    <method name=\"setOver"
        "layVisible\">\n      <arg direction=\"in\" type=\"b\" name=\"visib"
        "le\"/>\n    </method>\n  </interface>\n",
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
        "clickPointerButton",
        "button",
        "connectedControllers",
        "QVariantList",
        "emitPointerClick",
        "emitPointerDelta",
        "dx",
        "dy",
        "endIgnoreSuppression",
        "holdPointerArrow",
        "isActiveSource",
        "isCecControllerConnected",
        "isSdlControllerConnected",
        "pressPointerButton",
        "queryActiveSource",
        "queryAudioStatus",
        "queryDeviceOsdName",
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
        QtMocHelpers::SignalData<void(bool)>(5, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'cecControllerAdded'
        QtMocHelpers::SignalData<void(const QString &)>(8, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Signal 'cecControllerRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(10, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Signal 'cecEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(11, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'connectedControllersChanged'
        QtMocHelpers::SignalData<void()>(12, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'enabledChanged'
        QtMocHelpers::SignalData<void(bool)>(13, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'gameControllerEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(14, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'hdmiPortChanged'
        QtMocHelpers::SignalData<void(int)>(15, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 16 },
        }}),
        // Signal 'homeActionRequested'
        QtMocHelpers::SignalData<void()>(17, 6, QMC::AccessPublic, QMetaType::Void),
        // Signal 'inputSuppressedChanged'
        QtMocHelpers::SignalData<void(bool, bool)>(18, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 19 }, { QMetaType::Bool, 20 },
        }}),
        // Signal 'overlayVisibleChanged'
        QtMocHelpers::SignalData<void(bool)>(21, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 22 },
        }}),
        // Signal 'pointerNavigationEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(23, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'pointerStepChanged'
        QtMocHelpers::SignalData<void(double)>(24, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 25 },
        }}),
        // Signal 'sdlControllerAdded'
        QtMocHelpers::SignalData<void(const QString &)>(26, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Signal 'sdlControllerRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(27, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Slot 'beginIgnoreSuppression'
        QtMocHelpers::SlotData<void()>(28, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'clickPointerButton'
        QtMocHelpers::SlotData<void(int)>(29, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 30 },
        }}),
        // Slot 'connectedControllers'
        QtMocHelpers::SlotData<QVariantList()>(31, 6, QMC::AccessPublic, 0x80000000 | 32),
        // Slot 'emitPointerClick'
        QtMocHelpers::SlotData<void(int)>(33, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 30 },
        }}),
        // Slot 'emitPointerDelta'
        QtMocHelpers::SlotData<void(double, double)>(34, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 35 }, { QMetaType::Double, 36 },
        }}),
        // Slot 'endIgnoreSuppression'
        QtMocHelpers::SlotData<void()>(37, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'holdPointerArrow'
        QtMocHelpers::SlotData<void(int, int)>(38, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 35 }, { QMetaType::Int, 36 },
        }}),
        // Slot 'isActiveSource'
        QtMocHelpers::SlotData<bool()>(39, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'isCecControllerConnected'
        QtMocHelpers::SlotData<bool()>(40, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'isSdlControllerConnected'
        QtMocHelpers::SlotData<bool()>(41, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'pressPointerButton'
        QtMocHelpers::SlotData<void(int)>(42, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 30 },
        }}),
        // Slot 'queryActiveSource'
        QtMocHelpers::SlotData<int()>(43, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'queryAudioStatus'
        QtMocHelpers::SlotData<int()>(44, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'queryDeviceOsdName'
        QtMocHelpers::SlotData<QString(int)>(45, 6, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'queryDevicePowerStatus'
        QtMocHelpers::SlotData<int(int)>(47, 6, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'releasePointerArrow'
        QtMocHelpers::SlotData<void(int, int)>(48, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 35 }, { QMetaType::Int, 36 },
        }}),
        // Slot 'releasePointerButton'
        QtMocHelpers::SlotData<void(int)>(49, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 30 },
        }}),
        // Slot 'sendActiveSource'
        QtMocHelpers::SlotData<bool()>(50, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'sendImageViewOn'
        QtMocHelpers::SlotData<bool(int)>(51, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'sendMuteToggle'
        QtMocHelpers::SlotData<int()>(52, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'sendSdlControllerRumble'
        QtMocHelpers::SlotData<bool(int, int, int)>(53, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 54 }, { QMetaType::Int, 55 }, { QMetaType::Int, 56 },
        }}),
        // Slot 'sendStandby'
        QtMocHelpers::SlotData<bool(int)>(57, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 46 },
        }}),
        // Slot 'sendVolumeDown'
        QtMocHelpers::SlotData<int()>(58, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'sendVolumeUp'
        QtMocHelpers::SlotData<int()>(59, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'setControllerEnabled'
        QtMocHelpers::SlotData<void(const QString &, bool)>(60, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 61 }, { QMetaType::Bool, 7 },
        }}),
        // Slot 'setOverlayVisible'
        QtMocHelpers::SlotData<void(bool)>(62, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 22 },
        }}),
        // Slot 'setStartButtonEnabledWhenSuppressed'
        QtMocHelpers::SlotData<void(const QString &, bool)>(63, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 61 }, { QMetaType::Bool, 7 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'autoSuppressInput'
        QtMocHelpers::PropertyData<bool>(64, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'cecEnabled'
        QtMocHelpers::PropertyData<bool>(65, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'enabled'
        QtMocHelpers::PropertyData<bool>(7, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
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
    QtMocHelpers::UintData qt_constructors {};
    QtMocHelpers::ClassInfos qt_classinfo({
            {    1,    2 },
            {    3,    4 },
    });
    return QtMocHelpers::metaObjectData<InputhandlerAdaptor, qt_meta_tag_ZN19InputhandlerAdaptorE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums, qt_constructors, qt_classinfo);
}
Q_CONSTINIT const QMetaObject InputhandlerAdaptor::staticMetaObject = { {
    QMetaObject::SuperData::link<QDBusAbstractAdaptor::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19InputhandlerAdaptorE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19InputhandlerAdaptorE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN19InputhandlerAdaptorE_t>.metaTypes,
    nullptr
} };

void InputhandlerAdaptor::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<InputhandlerAdaptor *>(_o);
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
        case 15: _t->beginIgnoreSuppression(); break;
        case 16: _t->clickPointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 17: { QVariantList _r = _t->connectedControllers();
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 18: _t->emitPointerClick((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 19: _t->emitPointerDelta((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2]))); break;
        case 20: _t->endIgnoreSuppression(); break;
        case 21: _t->holdPointerArrow((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 22: { bool _r = _t->isActiveSource();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 23: { bool _r = _t->isCecControllerConnected();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 24: { bool _r = _t->isSdlControllerConnected();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 25: _t->pressPointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 26: { int _r = _t->queryActiveSource();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 27: { int _r = _t->queryAudioStatus();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 28: { QString _r = _t->queryDeviceOsdName((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 29: { int _r = _t->queryDevicePowerStatus((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 30: _t->releasePointerArrow((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 31: _t->releasePointerButton((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 32: { bool _r = _t->sendActiveSource();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 33: { bool _r = _t->sendImageViewOn((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 34: { int _r = _t->sendMuteToggle();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 35: { bool _r = _t->sendSdlControllerRumble((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 36: { bool _r = _t->sendStandby((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 37: { int _r = _t->sendVolumeDown();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 38: { int _r = _t->sendVolumeUp();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 39: _t->setControllerEnabled((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 40: _t->setOverlayVisible((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 41: _t->setStartButtonEnabledWhenSuppressed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::autoSuppressInputChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::cecControllerAdded, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::cecControllerRemoved, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::cecEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)()>(_a, &InputhandlerAdaptor::connectedControllersChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::enabledChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::gameControllerEnabledChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(int )>(_a, &InputhandlerAdaptor::hdmiPortChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)()>(_a, &InputhandlerAdaptor::homeActionRequested, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool , bool )>(_a, &InputhandlerAdaptor::inputSuppressedChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::overlayVisibleChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::pointerNavigationEnabledChanged, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(double )>(_a, &InputhandlerAdaptor::pointerStepChanged, 12))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::sdlControllerAdded, 13))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::sdlControllerRemoved, 14))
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

const QMetaObject *InputhandlerAdaptor::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *InputhandlerAdaptor::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19InputhandlerAdaptorE_t>.strings))
        return static_cast<void*>(this);
    return QDBusAbstractAdaptor::qt_metacast(_clname);
}

int InputhandlerAdaptor::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QDBusAbstractAdaptor::qt_metacall(_c, _id, _a);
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
void InputhandlerAdaptor::autoSuppressInputChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void InputhandlerAdaptor::cecControllerAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void InputhandlerAdaptor::cecControllerRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}

// SIGNAL 3
void InputhandlerAdaptor::cecEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void InputhandlerAdaptor::connectedControllersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void InputhandlerAdaptor::enabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void InputhandlerAdaptor::gameControllerEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void InputhandlerAdaptor::hdmiPortChanged(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1);
}

// SIGNAL 8
void InputhandlerAdaptor::homeActionRequested()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void InputhandlerAdaptor::inputSuppressedChanged(bool _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1, _t2);
}

// SIGNAL 10
void InputhandlerAdaptor::overlayVisibleChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void InputhandlerAdaptor::pointerNavigationEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void InputhandlerAdaptor::pointerStepChanged(double _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}

// SIGNAL 13
void InputhandlerAdaptor::sdlControllerAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 13, nullptr, _t1);
}

// SIGNAL 14
void InputhandlerAdaptor::sdlControllerRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 14, nullptr, _t1);
}
QT_WARNING_POP
