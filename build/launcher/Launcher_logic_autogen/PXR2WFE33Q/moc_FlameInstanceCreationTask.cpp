/****************************************************************************
** Meta object code from reading C++ file 'FlameInstanceCreationTask.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/modplatform/flame/FlameInstanceCreationTask.h"
#include <QtNetwork/QSslError>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlameInstanceCreationTask.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN17FlameCreationTaskE_t {};
} // unnamed namespace

template <> constexpr inline auto FlameCreationTask::qt_create_metaobjectdata<qt_meta_tag_ZN17FlameCreationTaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "FlameCreationTask",
        "idResolverSucceeded",
        "",
        "setupDownloadJob",
        "copyBlockedMods",
        "QList<BlockedMod>",
        "blockedMods",
        "validateOtherResources",
        "getVersionForLoader",
        "uid",
        "loaderType",
        "version",
        "mcVersion",
        "finishInstall"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'idResolverSucceeded'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'setupDownloadJob'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'copyBlockedMods'
        QtMocHelpers::SlotData<void(const QList<BlockedMod> &)>(4, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Slot 'validateOtherResources'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'getVersionForLoader'
        QtMocHelpers::SlotData<QString(const QString &, const QString &, const QString &, const QString &)>(8, 2, QMC::AccessPrivate, QMetaType::QString, {{
            { QMetaType::QString, 9 }, { QMetaType::QString, 10 }, { QMetaType::QString, 11 }, { QMetaType::QString, 12 },
        }}),
        // Slot 'finishInstall'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FlameCreationTask, qt_meta_tag_ZN17FlameCreationTaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject FlameCreationTask::staticMetaObject = { {
    QMetaObject::SuperData::link<InstanceTask::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17FlameCreationTaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17FlameCreationTaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN17FlameCreationTaskE_t>.metaTypes,
    nullptr
} };

void FlameCreationTask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FlameCreationTask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->idResolverSucceeded(); break;
        case 1: _t->setupDownloadJob(); break;
        case 2: _t->copyBlockedMods((*reinterpret_cast<std::add_pointer_t<QList<BlockedMod>>>(_a[1]))); break;
        case 3: _t->validateOtherResources(); break;
        case 4: { QString _r = _t->getVersionForLoader((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4])));
            if (_a[0]) *reinterpret_cast<QString*>(_a[0]) = std::move(_r); }  break;
        case 5: _t->finishInstall(); break;
        default: ;
        }
    }
}

const QMetaObject *FlameCreationTask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FlameCreationTask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17FlameCreationTaskE_t>.strings))
        return static_cast<void*>(this);
    return InstanceTask::qt_metacast(_clname);
}

int FlameCreationTask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = InstanceTask::qt_metacall(_c, _id, _a);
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
QT_WARNING_POP
