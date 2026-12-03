/****************************************************************************
** Meta object code from reading C++ file 'inputsettings.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../kcms/input/inputsettings.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'inputsettings.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN13InputSettingsE_t {};
} // unnamed namespace

template <> constexpr inline auto InputSettings::qt_create_metaobjectdata<qt_meta_tag_ZN13InputSettingsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "InputSettings",
        "serviceAvailableChanged",
        "",
        "enabledChanged",
        "gameControllerEnabledChanged",
        "cecEnabledChanged",
        "hdmiPortChanged",
        "autoSuppressInputChanged",
        "pointerStepChanged",
        "gamepadPointerNavigationChanged",
        "connectedControllersChanged",
        "connectToService",
        "disconnectFromService",
        "scheduleUpdateFromService",
        "updateFromService",
        "refresh",
        "setControllerEnabled",
        "uniqueIdentifier",
        "enabled",
        "setStartButtonEnabledWhenSuppressed",
        "serviceAvailable",
        "gameControllerEnabled",
        "cecEnabled",
        "hdmiPort",
        "autoSuppressInput",
        "pointerStep",
        "gamepadPointerNavigation",
        "connectedControllers",
        "QVariantList"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'serviceAvailableChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'enabledChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'gameControllerEnabledChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'cecEnabledChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'hdmiPortChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'autoSuppressInputChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pointerStepChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'gamepadPointerNavigationChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'connectedControllersChanged'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'connectToService'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'disconnectFromService'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'scheduleUpdateFromService'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'updateFromService'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPrivate, QMetaType::Void),
        // Method 'refresh'
        QtMocHelpers::MethodData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Method 'setControllerEnabled'
        QtMocHelpers::MethodData<void(const QString &, bool)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 17 }, { QMetaType::Bool, 18 },
        }}),
        // Method 'setStartButtonEnabledWhenSuppressed'
        QtMocHelpers::MethodData<void(const QString &, bool)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 17 }, { QMetaType::Bool, 18 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'serviceAvailable'
        QtMocHelpers::PropertyData<bool>(20, QMetaType::Bool, QMC::DefaultPropertyFlags, 0),
        // property 'enabled'
        QtMocHelpers::PropertyData<bool>(18, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'gameControllerEnabled'
        QtMocHelpers::PropertyData<bool>(21, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'cecEnabled'
        QtMocHelpers::PropertyData<bool>(22, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'hdmiPort'
        QtMocHelpers::PropertyData<int>(23, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 4),
        // property 'autoSuppressInput'
        QtMocHelpers::PropertyData<bool>(24, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'pointerStep'
        QtMocHelpers::PropertyData<double>(25, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'gamepadPointerNavigation'
        QtMocHelpers::PropertyData<bool>(26, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 7),
        // property 'connectedControllers'
        QtMocHelpers::PropertyData<QVariantList>(27, 0x80000000 | 28, QMC::DefaultPropertyFlags | QMC::EnumOrFlag, 8),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<InputSettings, qt_meta_tag_ZN13InputSettingsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject InputSettings::staticMetaObject = { {
    QMetaObject::SuperData::link<KQuickConfigModule::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13InputSettingsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13InputSettingsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN13InputSettingsE_t>.metaTypes,
    nullptr
} };

void InputSettings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<InputSettings *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->serviceAvailableChanged(); break;
        case 1: _t->enabledChanged(); break;
        case 2: _t->gameControllerEnabledChanged(); break;
        case 3: _t->cecEnabledChanged(); break;
        case 4: _t->hdmiPortChanged(); break;
        case 5: _t->autoSuppressInputChanged(); break;
        case 6: _t->pointerStepChanged(); break;
        case 7: _t->gamepadPointerNavigationChanged(); break;
        case 8: _t->connectedControllersChanged(); break;
        case 9: _t->connectToService(); break;
        case 10: _t->disconnectFromService(); break;
        case 11: _t->scheduleUpdateFromService(); break;
        case 12: _t->updateFromService(); break;
        case 13: _t->refresh(); break;
        case 14: _t->setControllerEnabled((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 15: _t->setStartButtonEnabledWhenSuppressed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::serviceAvailableChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::enabledChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::gameControllerEnabledChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::cecEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::hdmiPortChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::autoSuppressInputChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::pointerStepChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::gamepadPointerNavigationChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputSettings::*)()>(_a, &InputSettings::connectedControllersChanged, 8))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->serviceAvailable(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->enabled(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->gameControllerEnabled(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->cecEnabled(); break;
        case 4: *reinterpret_cast<int*>(_v) = _t->hdmiPort(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->autoSuppressInput(); break;
        case 6: *reinterpret_cast<double*>(_v) = _t->pointerStep(); break;
        case 7: *reinterpret_cast<bool*>(_v) = _t->gamepadPointerNavigation(); break;
        case 8: *reinterpret_cast<QVariantList*>(_v) = _t->connectedControllers(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 1: _t->setEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 2: _t->setGameControllerEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 3: _t->setCecEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setHdmiPort(*reinterpret_cast<int*>(_v)); break;
        case 5: _t->setAutoSuppressInput(*reinterpret_cast<bool*>(_v)); break;
        case 6: _t->setPointerStep(*reinterpret_cast<double*>(_v)); break;
        case 7: _t->setGamepadPointerNavigation(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *InputSettings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *InputSettings::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN13InputSettingsE_t>.strings))
        return static_cast<void*>(this);
    return KQuickConfigModule::qt_metacast(_clname);
}

int InputSettings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = KQuickConfigModule::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 16)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 16;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 16)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 16;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    }
    return _id;
}

// SIGNAL 0
void InputSettings::serviceAvailableChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void InputSettings::enabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void InputSettings::gameControllerEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void InputSettings::cecEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void InputSettings::hdmiPortChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void InputSettings::autoSuppressInputChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void InputSettings::pointerStepChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void InputSettings::gamepadPointerNavigationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void InputSettings::connectedControllersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}
QT_WARNING_POP
