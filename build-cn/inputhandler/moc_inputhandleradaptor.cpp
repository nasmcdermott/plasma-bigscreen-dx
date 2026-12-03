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
        "perty access=\"readwrite\" type=\"i\" name=\"hdmiPort\"/>\n    <si"
        "gnal name=\"sdlControllerAdded\">\n      <arg direction=\"out\" ty"
        "pe=\"s\" name=\"name\"/>\n    </signal>\n    <signal name=\"sdlCon"
        "trollerRemoved\">\n      <arg direction=\"out\" type=\"s\" name=\""
        "name\"/>\n    </signal>\n    <signal name=\"cecControllerAdded\">\n"
        "      <arg direction=\"out\" type=\"s\" name=\"name\"/>\n    </sig"
        "nal>\n    <signal name=\"cecControllerRemoved\">\n      <arg direc"
        "tion=\"out\" type=\"s\" name=\"name\"/>\n    </signal>\n    <signa"
        "l name=\"inputSuppressedChanged\">\n      <arg direction=\"out\" t"
        "ype=\"b\" name=\"suppressed\"/>\n      <arg direction=\"out\" type"
        "=\"b\" name=\"automatic\"/>\n    </signal>\n    <signal name=\"aut"
        "oSuppressInputChanged\">\n      <arg direction=\"out\" type=\"b\" "
        "name=\"enabled\"/>\n    </signal>\n    <signal name=\"homeActionRe"
        "quested\"/>\n    <signal name=\"enabledChanged\">\n      <arg dire"
        "ction=\"out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n    <s"
        "ignal name=\"gameControllerEnabledChanged\">\n      <arg direction"
        "=\"out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n    <signal"
        " name=\"pointerNavigationEnabledChanged\">\n      <arg direction=\""
        "out\" type=\"b\" name=\"enabled\"/>\n    </signal>\n    <signal na"
        "me=\"cecEnabledChanged\">\n      <arg direction=\"out\" type=\"b\""
        " name=\"enabled\"/>\n    </signal>\n    <signal name=\"hdmiPortCha"
        "nged\">\n      <arg direction=\"out\" type=\"i\" name=\"port\"/>\n"
        "    </signal>\n    <signal name=\"connectedControllersChanged\"/>\n"
        "    <method name=\"isSdlControllerConnected\">\n      <arg directi"
        "on=\"out\" type=\"b\"/>\n    </method>\n    <method name=\"isCecCo"
        "ntrollerConnected\">\n      <arg direction=\"out\" type=\"b\"/>\n "
        "   </method>\n    <method name=\"connectedControllers\">\n      <a"
        "rg direction=\"out\" type=\"av\"/>\n    </method>\n    <method nam"
        "e=\"beginIgnoreSuppression\"/>\n    <method name=\"endIgnoreSuppre"
        "ssion\"/>\n    <method name=\"setControllerEnabled\">\n      <arg "
        "direction=\"in\" type=\"s\" name=\"uniqueIdentifier\"/>\n      <ar"
        "g direction=\"in\" type=\"b\" name=\"enabled\"/>\n    </method>\n "
        "   <method name=\"setStartButtonEnabledWhenSuppressed\">\n      <a"
        "rg direction=\"in\" type=\"s\" name=\"uniqueIdentifier\"/>\n      "
        "<arg direction=\"in\" type=\"b\" name=\"enabled\"/>\n    </method>"
        "\n    <method name=\"sendSdlControllerRumble\">\n      <arg direct"
        "ion=\"out\" type=\"b\"/>\n      <arg direction=\"in\" type=\"i\" n"
        "ame=\"lowFreq\"/>\n      <arg direction=\"in\" type=\"i\" name=\"h"
        "ighFreq\"/>\n      <arg direction=\"in\" type=\"i\" name=\"duratio"
        "nMs\"/>\n    </method>\n    <method name=\"sendStandby\">\n      <"
        "arg direction=\"out\" type=\"b\"/>\n      <arg direction=\"in\" ty"
        "pe=\"i\" name=\"logicalAddress\"/>\n    </method>\n    <method nam"
        "e=\"sendImageViewOn\">\n      <arg direction=\"out\" type=\"b\"/>\n"
        "      <arg direction=\"in\" type=\"i\" name=\"logicalAddress\"/>\n"
        "    </method>\n    <method name=\"sendActiveSource\">\n      <arg "
        "direction=\"out\" type=\"b\"/>\n    </method>\n    <method name=\""
        "queryDevicePowerStatus\">\n      <arg direction=\"out\" type=\"i\""
        "/>\n      <arg direction=\"in\" type=\"i\" name=\"logicalAddress\""
        "/>\n    </method>\n    <method name=\"queryActiveSource\">\n      "
        "<arg direction=\"out\" type=\"i\"/>\n    </method>\n    <method na"
        "me=\"isActiveSource\">\n      <arg direction=\"out\" type=\"b\"/>\n"
        "    </method>\n    <method name=\"queryDeviceOsdName\">\n      <ar"
        "g direction=\"out\" type=\"s\"/>\n      <arg direction=\"in\" type"
        "=\"i\" name=\"logicalAddress\"/>\n    </method>\n    <method name="
        "\"sendVolumeUp\">\n      <arg direction=\"out\" type=\"i\"/>\n    "
        "</method>\n    <method name=\"sendVolumeDown\">\n      <arg direct"
        "ion=\"out\" type=\"i\"/>\n    </method>\n    <method name=\"sendMu"
        "teToggle\">\n      <arg direction=\"out\" type=\"i\"/>\n    </meth"
        "od>\n    <method name=\"queryAudioStatus\">\n      <arg direction="
        "\"out\" type=\"i\"/>\n    </method>\n    <method name=\"emitPointe"
        "rDelta\">\n      <arg direction=\"in\" type=\"d\" name=\"dx\"/>\n "
        "     <arg direction=\"in\" type=\"d\" name=\"dy\"/>\n    </method>"
        "\n    <method name=\"emitPointerClick\">\n      <arg direction=\"i"
        "n\" type=\"i\" name=\"button\"/>\n    </method>\n  </interface>\n",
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
        "pointerNavigationEnabledChanged",
        "sdlControllerAdded",
        "sdlControllerRemoved",
        "beginIgnoreSuppression",
        "connectedControllers",
        "QVariantList",
        "emitPointerClick",
        "button",
        "emitPointerDelta",
        "dx",
        "dy",
        "endIgnoreSuppression",
        "isActiveSource",
        "isCecControllerConnected",
        "isSdlControllerConnected",
        "queryActiveSource",
        "queryAudioStatus",
        "queryDeviceOsdName",
        "logicalAddress",
        "queryDevicePowerStatus",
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
        "setStartButtonEnabledWhenSuppressed",
        "autoSuppressInput",
        "cecEnabled",
        "gameControllerEnabled",
        "hdmiPort",
        "inputManuallySuppressed",
        "inputSuppressed",
        "pointerNavigationEnabled"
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
        // Signal 'pointerNavigationEnabledChanged'
        QtMocHelpers::SignalData<void(bool)>(21, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 7 },
        }}),
        // Signal 'sdlControllerAdded'
        QtMocHelpers::SignalData<void(const QString &)>(22, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Signal 'sdlControllerRemoved'
        QtMocHelpers::SignalData<void(const QString &)>(23, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 9 },
        }}),
        // Slot 'beginIgnoreSuppression'
        QtMocHelpers::SlotData<void()>(24, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'connectedControllers'
        QtMocHelpers::SlotData<QVariantList()>(25, 6, QMC::AccessPublic, 0x80000000 | 26),
        // Slot 'emitPointerClick'
        QtMocHelpers::SlotData<void(int)>(27, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 28 },
        }}),
        // Slot 'emitPointerDelta'
        QtMocHelpers::SlotData<void(double, double)>(29, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Double, 30 }, { QMetaType::Double, 31 },
        }}),
        // Slot 'endIgnoreSuppression'
        QtMocHelpers::SlotData<void()>(32, 6, QMC::AccessPublic, QMetaType::Void),
        // Slot 'isActiveSource'
        QtMocHelpers::SlotData<bool()>(33, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'isCecControllerConnected'
        QtMocHelpers::SlotData<bool()>(34, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'isSdlControllerConnected'
        QtMocHelpers::SlotData<bool()>(35, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'queryActiveSource'
        QtMocHelpers::SlotData<int()>(36, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'queryAudioStatus'
        QtMocHelpers::SlotData<int()>(37, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'queryDeviceOsdName'
        QtMocHelpers::SlotData<QString(int)>(38, 6, QMC::AccessPublic, QMetaType::QString, {{
            { QMetaType::Int, 39 },
        }}),
        // Slot 'queryDevicePowerStatus'
        QtMocHelpers::SlotData<int(int)>(40, 6, QMC::AccessPublic, QMetaType::Int, {{
            { QMetaType::Int, 39 },
        }}),
        // Slot 'sendActiveSource'
        QtMocHelpers::SlotData<bool()>(41, 6, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'sendImageViewOn'
        QtMocHelpers::SlotData<bool(int)>(42, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 39 },
        }}),
        // Slot 'sendMuteToggle'
        QtMocHelpers::SlotData<int()>(43, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'sendSdlControllerRumble'
        QtMocHelpers::SlotData<bool(int, int, int)>(44, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 45 }, { QMetaType::Int, 46 }, { QMetaType::Int, 47 },
        }}),
        // Slot 'sendStandby'
        QtMocHelpers::SlotData<bool(int)>(48, 6, QMC::AccessPublic, QMetaType::Bool, {{
            { QMetaType::Int, 39 },
        }}),
        // Slot 'sendVolumeDown'
        QtMocHelpers::SlotData<int()>(49, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'sendVolumeUp'
        QtMocHelpers::SlotData<int()>(50, 6, QMC::AccessPublic, QMetaType::Int),
        // Slot 'setControllerEnabled'
        QtMocHelpers::SlotData<void(const QString &, bool)>(51, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 52 }, { QMetaType::Bool, 7 },
        }}),
        // Slot 'setStartButtonEnabledWhenSuppressed'
        QtMocHelpers::SlotData<void(const QString &, bool)>(53, 6, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 52 }, { QMetaType::Bool, 7 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'autoSuppressInput'
        QtMocHelpers::PropertyData<bool>(54, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'cecEnabled'
        QtMocHelpers::PropertyData<bool>(55, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'enabled'
        QtMocHelpers::PropertyData<bool>(7, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'gameControllerEnabled'
        QtMocHelpers::PropertyData<bool>(56, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'hdmiPort'
        QtMocHelpers::PropertyData<int>(57, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'inputManuallySuppressed'
        QtMocHelpers::PropertyData<bool>(58, QMetaType::Bool, QMC::DefaultPropertyFlags),
        // property 'inputSuppressed'
        QtMocHelpers::PropertyData<bool>(59, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
        // property 'pointerNavigationEnabled'
        QtMocHelpers::PropertyData<bool>(60, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet),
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
        case 10: _t->pointerNavigationEnabledChanged((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        case 11: _t->sdlControllerAdded((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 12: _t->sdlControllerRemoved((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 13: _t->beginIgnoreSuppression(); break;
        case 14: { QVariantList _r = _t->connectedControllers();
            if (_a[0]) *reinterpret_cast<QVariantList*>(_a[0]) = std::move(_r); }  break;
        case 15: _t->emitPointerClick((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 16: _t->emitPointerDelta((*reinterpret_cast<std::add_pointer_t<double>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<double>>(_a[2]))); break;
        case 17: _t->endIgnoreSuppression(); break;
        case 18: { bool _r = _t->isActiveSource();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 19: { bool _r = _t->isCecControllerConnected();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 20: { bool _r = _t->isSdlControllerConnected();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 21: { int _r = _t->queryActiveSource();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 22: { int _r = _t->queryAudioStatus();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 23: { QString _r = _t->queryDeviceOsdName((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 24: { int _r = _t->queryDevicePowerStatus((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 25: { bool _r = _t->sendActiveSource();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 26: { bool _r = _t->sendImageViewOn((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 27: { int _r = _t->sendMuteToggle();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 28: { bool _r = _t->sendSdlControllerRumble((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 29: { bool _r = _t->sendStandby((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])));
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 30: { int _r = _t->sendVolumeDown();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 31: { int _r = _t->sendVolumeUp();
            if (_a[0]) *reinterpret_cast<int*>(_a[0]) = std::move(_r); }  break;
        case 32: _t->setControllerEnabled((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 33: _t->setStartButtonEnabledWhenSuppressed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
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
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(bool )>(_a, &InputhandlerAdaptor::pointerNavigationEnabledChanged, 10))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::sdlControllerAdded, 11))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputhandlerAdaptor::*)(const QString & )>(_a, &InputhandlerAdaptor::sdlControllerRemoved, 12))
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
        case 7: *reinterpret_cast<bool*>(_v) = _t->pointerNavigationEnabled(); break;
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
        case 7: _t->setPointerNavigationEnabled(*reinterpret_cast<bool*>(_v)); break;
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
        if (_id < 34)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 34;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 34)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 34;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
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
void InputhandlerAdaptor::pointerNavigationEnabledChanged(bool _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 10, nullptr, _t1);
}

// SIGNAL 11
void InputhandlerAdaptor::sdlControllerAdded(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 11, nullptr, _t1);
}

// SIGNAL 12
void InputhandlerAdaptor::sdlControllerRemoved(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 12, nullptr, _t1);
}
QT_WARNING_POP
