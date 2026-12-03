/****************************************************************************
** Meta object code from reading C++ file 'shortcuts.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.11.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../../../containments/homescreen/plugin/shortcuts.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'shortcuts.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN9ShortcutsE_t {};
} // unnamed namespace

template <> constexpr inline auto Shortcuts::qt_create_metaobjectdata<qt_meta_tag_ZN9ShortcutsE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Shortcuts",
        "toggleSettingsOverlay",
        "",
        "toggleTasksOverlay",
        "toggleHomeScreen",
        "toggleHomeOverlay",
        "toggleSearch",
        "cursorNudge",
        "dx",
        "dy",
        "cursorClick",
        "button",
        "cursorOff",
        "cursorShortcutPressed",
        "component",
        "name",
        "timestamp",
        "cursorShortcutRepeated",
        "cursorShortcutReleased",
        "setCursorShortcuts",
        "active"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'toggleSettingsOverlay'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'toggleTasksOverlay'
        QtMocHelpers::SignalData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'toggleHomeScreen'
        QtMocHelpers::SignalData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'toggleHomeOverlay'
        QtMocHelpers::SignalData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'toggleSearch'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'cursorNudge'
        QtMocHelpers::SignalData<void(int, int)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 8 }, { QMetaType::Int, 9 },
        }}),
        // Signal 'cursorClick'
        QtMocHelpers::SignalData<void(int)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Int, 11 },
        }}),
        // Signal 'cursorOff'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'cursorShortcutPressed'
        QtMocHelpers::SlotData<void(const QString &, const QString &, qlonglong)>(13, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::QString, 15 }, { QMetaType::LongLong, 16 },
        }}),
        // Slot 'cursorShortcutRepeated'
        QtMocHelpers::SlotData<void(const QString &, const QString &, qlonglong)>(17, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::QString, 15 }, { QMetaType::LongLong, 16 },
        }}),
        // Slot 'cursorShortcutReleased'
        QtMocHelpers::SlotData<void(const QString &, const QString &, qlonglong)>(18, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::QString, 15 }, { QMetaType::LongLong, 16 },
        }}),
        // Method 'setCursorShortcuts'
        QtMocHelpers::MethodData<void(bool)>(19, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::Bool, 20 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Shortcuts, qt_meta_tag_ZN9ShortcutsE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Shortcuts::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9ShortcutsE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9ShortcutsE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN9ShortcutsE_t>.metaTypes,
    nullptr
} };

void Shortcuts::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Shortcuts *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->toggleSettingsOverlay(); break;
        case 1: _t->toggleTasksOverlay(); break;
        case 2: _t->toggleHomeScreen(); break;
        case 3: _t->toggleHomeOverlay(); break;
        case 4: _t->toggleSearch(); break;
        case 5: _t->cursorNudge((*reinterpret_cast<std::add_pointer_t<int>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2]))); break;
        case 6: _t->cursorClick((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 7: _t->cursorOff(); break;
        case 8: _t->cursorShortcutPressed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qlonglong>>(_a[3]))); break;
        case 9: _t->cursorShortcutRepeated((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qlonglong>>(_a[3]))); break;
        case 10: _t->cursorShortcutReleased((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qlonglong>>(_a[3]))); break;
        case 11: _t->setCursorShortcuts((*reinterpret_cast<std::add_pointer_t<bool>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::toggleSettingsOverlay, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::toggleTasksOverlay, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::toggleHomeScreen, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::toggleHomeOverlay, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::toggleSearch, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)(int , int )>(_a, &Shortcuts::cursorNudge, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)(int )>(_a, &Shortcuts::cursorClick, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (Shortcuts::*)()>(_a, &Shortcuts::cursorOff, 7))
            return;
    }
}

const QMetaObject *Shortcuts::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Shortcuts::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9ShortcutsE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int Shortcuts::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}

// SIGNAL 0
void Shortcuts::toggleSettingsOverlay()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Shortcuts::toggleTasksOverlay()
{
    QMetaObject::activate(this, &staticMetaObject, 1, nullptr);
}

// SIGNAL 2
void Shortcuts::toggleHomeScreen()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void Shortcuts::toggleHomeOverlay()
{
    QMetaObject::activate(this, &staticMetaObject, 3, nullptr);
}

// SIGNAL 4
void Shortcuts::toggleSearch()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void Shortcuts::cursorNudge(int _t1, int _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2);
}

// SIGNAL 6
void Shortcuts::cursorClick(int _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1);
}

// SIGNAL 7
void Shortcuts::cursorOff()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}
QT_WARNING_POP
