/****************************************************************************
** Meta object code from reading C++ file 'EnsureMetadataTask.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/modplatform/EnsureMetadataTask.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'EnsureMetadataTask.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN18EnsureMetadataTaskE_t {};
} // unnamed namespace

template <> constexpr inline auto EnsureMetadataTask::qt_create_metaobjectdata<qt_meta_tag_ZN18EnsureMetadataTaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "EnsureMetadataTask",
        "metadataReady",
        "",
        "Resource*",
        "metadataFailed",
        "abort",
        "executeTask",
        "updateMetadata",
        "ModPlatform::IndexedPack&",
        "pack",
        "ModPlatform::IndexedVersion&",
        "ver",
        "updateMetadataCallback",
        "resource"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'metadataReady'
        QtMocHelpers::SignalData<void(Resource *)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 2 },
        }}),
        // Signal 'metadataFailed'
        QtMocHelpers::SignalData<void(Resource *)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 2 },
        }}),
        // Slot 'abort'
        QtMocHelpers::SlotData<bool()>(5, 2, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'executeTask'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessProtected, QMetaType::Void),
        // Slot 'updateMetadata'
        QtMocHelpers::SlotData<void(ModPlatform::IndexedPack &, ModPlatform::IndexedVersion &, Resource *)>(7, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 8, 9 }, { 0x80000000 | 10, 11 }, { 0x80000000 | 3, 2 },
        }}),
        // Slot 'updateMetadataCallback'
        QtMocHelpers::SlotData<void(ModPlatform::IndexedPack &, Resource *)>(12, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 8, 9 }, { 0x80000000 | 3, 13 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<EnsureMetadataTask, qt_meta_tag_ZN18EnsureMetadataTaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject EnsureMetadataTask::staticMetaObject = { {
    QMetaObject::SuperData::link<Task::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18EnsureMetadataTaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18EnsureMetadataTaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN18EnsureMetadataTaskE_t>.metaTypes,
    nullptr
} };

void EnsureMetadataTask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<EnsureMetadataTask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->metadataReady((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1]))); break;
        case 1: _t->metadataFailed((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1]))); break;
        case 2: { bool _r = _t->abort();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 3: _t->executeTask(); break;
        case 4: _t->updateMetadata((*reinterpret_cast<std::add_pointer_t<ModPlatform::IndexedPack&>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<ModPlatform::IndexedVersion&>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[3]))); break;
        case 5: _t->updateMetadataCallback((*reinterpret_cast<std::add_pointer_t<ModPlatform::IndexedPack&>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[2]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (EnsureMetadataTask::*)(Resource * )>(_a, &EnsureMetadataTask::metadataReady, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (EnsureMetadataTask::*)(Resource * )>(_a, &EnsureMetadataTask::metadataFailed, 1))
            return;
    }
}

const QMetaObject *EnsureMetadataTask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *EnsureMetadataTask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN18EnsureMetadataTaskE_t>.strings))
        return static_cast<void*>(this);
    return Task::qt_metacast(_clname);
}

int EnsureMetadataTask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Task::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void EnsureMetadataTask::metadataReady(Resource * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void EnsureMetadataTask::metadataFailed(Resource * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}
QT_WARNING_POP
