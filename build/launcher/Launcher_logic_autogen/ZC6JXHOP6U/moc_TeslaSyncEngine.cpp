/****************************************************************************
** Meta object code from reading C++ file 'TeslaSyncEngine.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/tesla/TeslaSyncEngine.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TeslaSyncEngine.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN15TeslaSyncEngineE_t {};
} // unnamed namespace

template <> constexpr inline auto TeslaSyncEngine::qt_create_metaobjectdata<qt_meta_tag_ZN15TeslaSyncEngineE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TeslaSyncEngine",
        "syncStarted",
        "",
        "syncId",
        "instanceId",
        "syncProgress",
        "TeslaSync::SyncProgress",
        "progress",
        "syncCompleted",
        "success",
        "errorMessage",
        "syncPaused",
        "syncResumed",
        "syncCancelled",
        "conflictDetected",
        "QList<TeslaSync::ConflictInfo>",
        "conflicts",
        "validationCompleted",
        "TeslaSync::ValidationResult",
        "result",
        "repairCompleted",
        "instanceSyncStateChanged",
        "synced",
        "lastSyncedAt",
        "instanceSyncStatesRefreshed"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'syncStarted'
        QtMocHelpers::SignalData<void(const QString &, const QString &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::QString, 4 },
        }}),
        // Signal 'syncProgress'
        QtMocHelpers::SignalData<void(const QString &, const TeslaSync::SyncProgress &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { 0x80000000 | 6, 7 },
        }}),
        // Signal 'syncCompleted'
        QtMocHelpers::SignalData<void(const QString &, bool, const QString &)>(8, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::Bool, 9 }, { QMetaType::QString, 10 },
        }}),
        // Signal 'syncPaused'
        QtMocHelpers::SignalData<void(const QString &)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'syncResumed'
        QtMocHelpers::SignalData<void(const QString &)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'syncCancelled'
        QtMocHelpers::SignalData<void(const QString &)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'conflictDetected'
        QtMocHelpers::SignalData<void(const QString &, const QList<TeslaSync::ConflictInfo> &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { 0x80000000 | 15, 16 },
        }}),
        // Signal 'validationCompleted'
        QtMocHelpers::SignalData<void(const QString &, const TeslaSync::ValidationResult &)>(17, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 4 }, { 0x80000000 | 18, 19 },
        }}),
        // Signal 'repairCompleted'
        QtMocHelpers::SignalData<void(const QString &, bool)>(20, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 4 }, { QMetaType::Bool, 9 },
        }}),
        // Signal 'instanceSyncStateChanged'
        QtMocHelpers::SignalData<void(const QString &, bool, const QDateTime &)>(21, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 4 }, { QMetaType::Bool, 22 }, { QMetaType::QDateTime, 23 },
        }}),
        // Signal 'instanceSyncStatesRefreshed'
        QtMocHelpers::SignalData<void()>(24, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<TeslaSyncEngine, qt_meta_tag_ZN15TeslaSyncEngineE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject TeslaSyncEngine::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15TeslaSyncEngineE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15TeslaSyncEngineE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15TeslaSyncEngineE_t>.metaTypes,
    nullptr
} };

void TeslaSyncEngine::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<TeslaSyncEngine *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->syncStarted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 1: _t->syncProgress((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TeslaSync::SyncProgress>>(_a[2]))); break;
        case 2: _t->syncCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 3: _t->syncPaused((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->syncResumed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->syncCancelled((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->conflictDetected((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<TeslaSync::ConflictInfo>>>(_a[2]))); break;
        case 7: _t->validationCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TeslaSync::ValidationResult>>(_a[2]))); break;
        case 8: _t->repairCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 9: _t->instanceSyncStateChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QDateTime>>(_a[3]))); break;
        case 10: _t->instanceSyncStatesRefreshed(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaSync::SyncProgress >(); break;
            }
            break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<TeslaSync::ConflictInfo> >(); break;
            }
            break;
        case 7:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaSync::ValidationResult >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , const QString & )>(_a, &TeslaSyncEngine::syncStarted, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , const TeslaSync::SyncProgress & )>(_a, &TeslaSyncEngine::syncProgress, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , bool , const QString & )>(_a, &TeslaSyncEngine::syncCompleted, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & )>(_a, &TeslaSyncEngine::syncPaused, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & )>(_a, &TeslaSyncEngine::syncResumed, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & )>(_a, &TeslaSyncEngine::syncCancelled, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , const QList<TeslaSync::ConflictInfo> & )>(_a, &TeslaSyncEngine::conflictDetected, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , const TeslaSync::ValidationResult & )>(_a, &TeslaSyncEngine::validationCompleted, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , bool )>(_a, &TeslaSyncEngine::repairCompleted, 8))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)(const QString & , bool , const QDateTime & )>(_a, &TeslaSyncEngine::instanceSyncStateChanged, 9))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaSyncEngine::*)()>(_a, &TeslaSyncEngine::instanceSyncStatesRefreshed, 10))
            return;
    }
}

const QMetaObject *TeslaSyncEngine::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TeslaSyncEngine::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15TeslaSyncEngineE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int TeslaSyncEngine::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 11)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 11;
    }
    return _id;
}

// SIGNAL 0
void TeslaSyncEngine::syncStarted(const QString & _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2);
}

// SIGNAL 1
void TeslaSyncEngine::syncProgress(const QString & _t1, const TeslaSync::SyncProgress & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2);
}

// SIGNAL 2
void TeslaSyncEngine::syncCompleted(const QString & _t1, bool _t2, const QString & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2, _t3);
}

// SIGNAL 3
void TeslaSyncEngine::syncPaused(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void TeslaSyncEngine::syncResumed(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1);
}

// SIGNAL 5
void TeslaSyncEngine::syncCancelled(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1);
}

// SIGNAL 6
void TeslaSyncEngine::conflictDetected(const QString & _t1, const QList<TeslaSync::ConflictInfo> & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2);
}

// SIGNAL 7
void TeslaSyncEngine::validationCompleted(const QString & _t1, const TeslaSync::ValidationResult & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 7, nullptr, _t1, _t2);
}

// SIGNAL 8
void TeslaSyncEngine::repairCompleted(const QString & _t1, bool _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 8, nullptr, _t1, _t2);
}

// SIGNAL 9
void TeslaSyncEngine::instanceSyncStateChanged(const QString & _t1, bool _t2, const QDateTime & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 9, nullptr, _t1, _t2, _t3);
}

// SIGNAL 10
void TeslaSyncEngine::instanceSyncStatesRefreshed()
{
    QMetaObject::activate(this, &staticMetaObject, 10, nullptr);
}
QT_WARNING_POP
