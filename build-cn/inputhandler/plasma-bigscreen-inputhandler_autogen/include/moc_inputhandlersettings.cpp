/****************************************************************************
** Meta object code from reading C++ file 'inputhandlersettings.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../inputhandlersettings.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'inputhandlersettings.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN20InputHandlerSettingsE_t {};
} // unnamed namespace

template <> constexpr inline auto InputHandlerSettings::qt_create_metaobjectdata<qt_meta_tag_ZN20InputHandlerSettingsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "InputHandlerSettings",
        "enabledChanged",
        "",
        "gameControllerEnabledChanged",
        "cecEnabledChanged",
        "pointerNavigationEnabledChanged",
        "pointerStepChanged",
        "gamepadPointerNavigationChanged",
        "autoSuppressInputChanged",
        "disabledControllersChanged",
        "startButtonDisabledWhenSuppressedControllersChanged",
        "hdmiPortChanged",
        "claimActiveSourceChanged",
        "enabled",
        "isEnabledImmutable",
        "defaultEnabledValue",
        "gameControllerEnabled",
        "isGameControllerEnabledImmutable",
        "defaultGameControllerEnabledValue",
        "cecEnabled",
        "isCecEnabledImmutable",
        "defaultCecEnabledValue",
        "pointerNavigationEnabled",
        "isPointerNavigationEnabledImmutable",
        "defaultPointerNavigationEnabledValue",
        "pointerStep",
        "isPointerStepImmutable",
        "defaultPointerStepValue",
        "gamepadPointerNavigation",
        "isGamepadPointerNavigationImmutable",
        "defaultGamepadPointerNavigationValue",
        "autoSuppressInput",
        "isAutoSuppressInputImmutable",
        "defaultAutoSuppressInputValue",
        "disabledControllers",
        "isDisabledControllersImmutable",
        "startButtonDisabledWhenSuppressedControllers",
        "isStartButtonDisabledWhenSuppressedControllersImmutable",
        "hdmiPort",
        "isHdmiPortImmutable",
        "defaultHdmiPortValue",
        "claimActiveSource",
        "isClaimActiveSourceImmutable",
        "defaultClaimActiveSourceValue"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'enabledChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'gameControllerEnabledChanged'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'cecEnabledChanged'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pointerNavigationEnabledChanged'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'pointerStepChanged'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'gamepadPointerNavigationChanged'
        QtMocHelpers::SignalData<void()>(7, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'autoSuppressInputChanged'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'disabledControllersChanged'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'startButtonDisabledWhenSuppressedControllersChanged'
        QtMocHelpers::SignalData<void()>(10, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'hdmiPortChanged'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'claimActiveSourceChanged'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'enabled'
        QtMocHelpers::PropertyData<bool>(13, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 0),
        // property 'isEnabledImmutable'
        QtMocHelpers::PropertyData<bool>(14, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultEnabledValue'
        QtMocHelpers::PropertyData<bool>(15, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'gameControllerEnabled'
        QtMocHelpers::PropertyData<bool>(16, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 1),
        // property 'isGameControllerEnabledImmutable'
        QtMocHelpers::PropertyData<bool>(17, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultGameControllerEnabledValue'
        QtMocHelpers::PropertyData<bool>(18, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'cecEnabled'
        QtMocHelpers::PropertyData<bool>(19, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 2),
        // property 'isCecEnabledImmutable'
        QtMocHelpers::PropertyData<bool>(20, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultCecEnabledValue'
        QtMocHelpers::PropertyData<bool>(21, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'pointerNavigationEnabled'
        QtMocHelpers::PropertyData<bool>(22, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 3),
        // property 'isPointerNavigationEnabledImmutable'
        QtMocHelpers::PropertyData<bool>(23, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultPointerNavigationEnabledValue'
        QtMocHelpers::PropertyData<bool>(24, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'pointerStep'
        QtMocHelpers::PropertyData<double>(25, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 4),
        // property 'isPointerStepImmutable'
        QtMocHelpers::PropertyData<bool>(26, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultPointerStepValue'
        QtMocHelpers::PropertyData<double>(27, QMetaType::Double, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'gamepadPointerNavigation'
        QtMocHelpers::PropertyData<bool>(28, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 5),
        // property 'isGamepadPointerNavigationImmutable'
        QtMocHelpers::PropertyData<bool>(29, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultGamepadPointerNavigationValue'
        QtMocHelpers::PropertyData<bool>(30, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'autoSuppressInput'
        QtMocHelpers::PropertyData<bool>(31, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 6),
        // property 'isAutoSuppressInputImmutable'
        QtMocHelpers::PropertyData<bool>(32, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultAutoSuppressInputValue'
        QtMocHelpers::PropertyData<bool>(33, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'disabledControllers'
        QtMocHelpers::PropertyData<QStringList>(34, QMetaType::QStringList, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 7),
        // property 'isDisabledControllersImmutable'
        QtMocHelpers::PropertyData<bool>(35, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'startButtonDisabledWhenSuppressedControllers'
        QtMocHelpers::PropertyData<QStringList>(36, QMetaType::QStringList, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 8),
        // property 'isStartButtonDisabledWhenSuppressedControllersImmutable'
        QtMocHelpers::PropertyData<bool>(37, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'hdmiPort'
        QtMocHelpers::PropertyData<int>(38, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 9),
        // property 'isHdmiPortImmutable'
        QtMocHelpers::PropertyData<bool>(39, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultHdmiPortValue'
        QtMocHelpers::PropertyData<int>(40, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'claimActiveSource'
        QtMocHelpers::PropertyData<bool>(41, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable | QMC::StdCppSet, 10),
        // property 'isClaimActiveSourceImmutable'
        QtMocHelpers::PropertyData<bool>(42, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
        // property 'defaultClaimActiveSourceValue'
        QtMocHelpers::PropertyData<bool>(43, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Constant),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<InputHandlerSettings, qt_meta_tag_ZN20InputHandlerSettingsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject InputHandlerSettings::staticMetaObject = { {
    QMetaObject::SuperData::link<KCoreConfigSkeleton::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20InputHandlerSettingsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20InputHandlerSettingsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN20InputHandlerSettingsE_t>.metaTypes,
    nullptr
} };

void InputHandlerSettings::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<InputHandlerSettings *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->enabledChanged(); break;
        case 1: _t->gameControllerEnabledChanged(); break;
        case 2: _t->cecEnabledChanged(); break;
        case 3: _t->pointerNavigationEnabledChanged(); break;
        case 4: _t->pointerStepChanged(); break;
        case 5: _t->gamepadPointerNavigationChanged(); break;
        case 6: _t->autoSuppressInputChanged(); break;
        case 7: _t->disabledControllersChanged(); break;
        case 8: _t->startButtonDisabledWhenSuppressedControllersChanged(); break;
        case 9: _t->hdmiPortChanged(); break;
        case 10: _t->claimActiveSourceChanged(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::enabledChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::gameControllerEnabledChanged, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::cecEnabledChanged, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::pointerNavigationEnabledChanged, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::pointerStepChanged, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::gamepadPointerNavigationChanged, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::autoSuppressInputChanged, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::disabledControllersChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::startButtonDisabledWhenSuppressedControllersChanged, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::hdmiPortChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (InputHandlerSettings::*)()>(_a, &InputHandlerSettings::claimActiveSourceChanged, 10))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<bool*>(_v) = _t->enabled(); break;
        case 1: *reinterpret_cast<bool*>(_v) = _t->isEnabledImmutable(); break;
        case 2: *reinterpret_cast<bool*>(_v) = _t->defaultEnabledValue(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->gameControllerEnabled(); break;
        case 4: *reinterpret_cast<bool*>(_v) = _t->isGameControllerEnabledImmutable(); break;
        case 5: *reinterpret_cast<bool*>(_v) = _t->defaultGameControllerEnabledValue(); break;
        case 6: *reinterpret_cast<bool*>(_v) = _t->cecEnabled(); break;
        case 7: *reinterpret_cast<bool*>(_v) = _t->isCecEnabledImmutable(); break;
        case 8: *reinterpret_cast<bool*>(_v) = _t->defaultCecEnabledValue(); break;
        case 9: *reinterpret_cast<bool*>(_v) = _t->pointerNavigationEnabled(); break;
        case 10: *reinterpret_cast<bool*>(_v) = _t->isPointerNavigationEnabledImmutable(); break;
        case 11: *reinterpret_cast<bool*>(_v) = _t->defaultPointerNavigationEnabledValue(); break;
        case 12: *reinterpret_cast<double*>(_v) = _t->pointerStep(); break;
        case 13: *reinterpret_cast<bool*>(_v) = _t->isPointerStepImmutable(); break;
        case 14: *reinterpret_cast<double*>(_v) = _t->defaultPointerStepValue(); break;
        case 15: *reinterpret_cast<bool*>(_v) = _t->gamepadPointerNavigation(); break;
        case 16: *reinterpret_cast<bool*>(_v) = _t->isGamepadPointerNavigationImmutable(); break;
        case 17: *reinterpret_cast<bool*>(_v) = _t->defaultGamepadPointerNavigationValue(); break;
        case 18: *reinterpret_cast<bool*>(_v) = _t->autoSuppressInput(); break;
        case 19: *reinterpret_cast<bool*>(_v) = _t->isAutoSuppressInputImmutable(); break;
        case 20: *reinterpret_cast<bool*>(_v) = _t->defaultAutoSuppressInputValue(); break;
        case 21: *reinterpret_cast<QStringList*>(_v) = _t->disabledControllers(); break;
        case 22: *reinterpret_cast<bool*>(_v) = _t->isDisabledControllersImmutable(); break;
        case 23: *reinterpret_cast<QStringList*>(_v) = _t->startButtonDisabledWhenSuppressedControllers(); break;
        case 24: *reinterpret_cast<bool*>(_v) = _t->isStartButtonDisabledWhenSuppressedControllersImmutable(); break;
        case 25: *reinterpret_cast<int*>(_v) = _t->hdmiPort(); break;
        case 26: *reinterpret_cast<bool*>(_v) = _t->isHdmiPortImmutable(); break;
        case 27: *reinterpret_cast<int*>(_v) = _t->defaultHdmiPortValue(); break;
        case 28: *reinterpret_cast<bool*>(_v) = _t->claimActiveSource(); break;
        case 29: *reinterpret_cast<bool*>(_v) = _t->isClaimActiveSourceImmutable(); break;
        case 30: *reinterpret_cast<bool*>(_v) = _t->defaultClaimActiveSourceValue(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 3: _t->setGameControllerEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 6: _t->setCecEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 9: _t->setPointerNavigationEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 12: _t->setPointerStep(*reinterpret_cast<double*>(_v)); break;
        case 15: _t->setGamepadPointerNavigation(*reinterpret_cast<bool*>(_v)); break;
        case 18: _t->setAutoSuppressInput(*reinterpret_cast<bool*>(_v)); break;
        case 21: _t->setDisabledControllers(*reinterpret_cast<QStringList*>(_v)); break;
        case 23: _t->setStartButtonDisabledWhenSuppressedControllers(*reinterpret_cast<QStringList*>(_v)); break;
        case 25: _t->setHdmiPort(*reinterpret_cast<int*>(_v)); break;
        case 28: _t->setClaimActiveSource(*reinterpret_cast<bool*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *InputHandlerSettings::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *InputHandlerSettings::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20InputHandlerSettingsE_t>.strings))
        return static_cast<void*>(this);
    return KCoreConfigSkeleton::qt_metacast(_clname);
}

int InputHandlerSettings::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = KCoreConfigSkeleton::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 11;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 31;
    }
    return _id;
}

// SIGNAL 0
void InputHandlerSettings::enabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void InputHandlerSettings::gameControllerEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void InputHandlerSettings::cecEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void InputHandlerSettings::pointerNavigationEnabledChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void InputHandlerSettings::pointerStepChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void InputHandlerSettings::gamepadPointerNavigationChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void InputHandlerSettings::autoSuppressInputChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 6, nullptr);
}

// SIGNAL 7
void InputHandlerSettings::disabledControllersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void InputHandlerSettings::startButtonDisabledWhenSuppressedControllersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}

// SIGNAL 9
void InputHandlerSettings::hdmiPortChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 9, nullptr);
}

// SIGNAL 10
void InputHandlerSettings::claimActiveSourceChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}
QT_WARNING_POP
