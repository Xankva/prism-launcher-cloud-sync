/****************************************************************************
** Meta object code from reading C++ file 'FlameCheckUpdate.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/modplatform/flame/FlameCheckUpdate.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlameCheckUpdate.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.12.1. It"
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
struct qt_meta_tag_ZN16FlameCheckUpdateE_t {};
} // unnamed namespace

template <> constexpr inline auto FlameCheckUpdate::qt_create_metaobjectdata<qt_meta_tag_ZN16FlameCheckUpdateE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "FlameCheckUpdate",
        "abort",
        "",
        "executeTask",
        "getLatestVersionCallback",
        "Resource*",
        "resource",
        "QByteArray*",
        "response",
        "collectBlockedMods"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'abort'
        QtMocHelpers::SlotData<bool()>(1, 2, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'executeTask'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessProtected, QMetaType::Void),
        // Slot 'getLatestVersionCallback'
        QtMocHelpers::SlotData<void(Resource *, QByteArray *)>(4, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 5, 6 }, { 0x80000000 | 7, 8 },
        }}),
        // Slot 'collectBlockedMods'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FlameCheckUpdate, qt_meta_tag_ZN16FlameCheckUpdateE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject FlameCheckUpdate::staticMetaObject = { {
    QMetaObject::SuperData::link<CheckUpdateTask::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16FlameCheckUpdateE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16FlameCheckUpdateE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16FlameCheckUpdateE_t>.metaTypes,
    nullptr
} };

void FlameCheckUpdate::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FlameCheckUpdate *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { bool _r = _t->abort();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 1: _t->executeTask(); break;
        case 2: _t->getLatestVersionCallback((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[2]))); break;
        case 3: _t->collectBlockedMods(); break;
        default: ;
        }
    }
}

const QMetaObject *FlameCheckUpdate::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FlameCheckUpdate::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16FlameCheckUpdateE_t>.strings))
        return static_cast<void*>(this);
    return CheckUpdateTask::qt_metacast(_clname);
}

int FlameCheckUpdate::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CheckUpdateTask::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
