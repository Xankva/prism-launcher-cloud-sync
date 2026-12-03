/****************************************************************************
** Meta object code from reading C++ file 'PackFetchTask.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/modplatform/legacy_ftb/PackFetchTask.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'PackFetchTask.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t {};
} // unnamed namespace

template <> constexpr inline auto LegacyFTB::PackFetchTask::qt_create_metaobjectdata<qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "LegacyFTB::PackFetchTask",
        "finished",
        "",
        "ModpackList",
        "publicPacks",
        "thirdPartyPacks",
        "failed",
        "reason",
        "aborted",
        "privateFileDownloadFinished",
        "Modpack",
        "modpack",
        "privateFileDownloadFailed",
        "packCode",
        "fileDownloadFinished",
        "QByteArray*",
        "publicResponse",
        "thirdPartyResponse",
        "fileDownloadFailed",
        "fileDownloadAborted"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'finished'
        QtMocHelpers::SignalData<void(ModpackList, ModpackList)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 3, 5 },
        }}),
        // Signal 'failed'
        QtMocHelpers::SignalData<void(QString)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Signal 'aborted'
        QtMocHelpers::SignalData<void()>(8, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'privateFileDownloadFinished'
        QtMocHelpers::SignalData<void(const Modpack &)>(9, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 10, 11 },
        }}),
        // Signal 'privateFileDownloadFailed'
        QtMocHelpers::SignalData<void(QString, QString)>(12, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 7 }, { QMetaType::QString, 13 },
        }}),
        // Slot 'fileDownloadFinished'
        QtMocHelpers::SlotData<void(QByteArray *, QByteArray *)>(14, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 15, 16 }, { 0x80000000 | 15, 17 },
        }}),
        // Slot 'fileDownloadFailed'
        QtMocHelpers::SlotData<void(const QString &)>(18, 2, QMC::AccessProtected, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Slot 'fileDownloadAborted'
        QtMocHelpers::SlotData<void()>(19, 2, QMC::AccessProtected, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<PackFetchTask, qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject LegacyFTB::PackFetchTask::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>.metaTypes,
    nullptr
} };

void LegacyFTB::PackFetchTask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<PackFetchTask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->finished((*reinterpret_cast<std::add_pointer_t<ModpackList>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<ModpackList>>(_a[2]))); break;
        case 1: _t->failed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->aborted(); break;
        case 3: _t->privateFileDownloadFinished((*reinterpret_cast<std::add_pointer_t<Modpack>>(_a[1]))); break;
        case 4: _t->privateFileDownloadFailed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 5: _t->fileDownloadFinished((*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[2]))); break;
        case 6: _t->fileDownloadFailed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->fileDownloadAborted(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (PackFetchTask::*)(ModpackList , ModpackList )>(_a, &PackFetchTask::finished, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (PackFetchTask::*)(QString )>(_a, &PackFetchTask::failed, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (PackFetchTask::*)()>(_a, &PackFetchTask::aborted, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (PackFetchTask::*)(const Modpack & )>(_a, &PackFetchTask::privateFileDownloadFinished, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (PackFetchTask::*)(QString , QString )>(_a, &PackFetchTask::privateFileDownloadFailed, 4))
            return;
    }
}

const QMetaObject *LegacyFTB::PackFetchTask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LegacyFTB::PackFetchTask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB13PackFetchTaskE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int LegacyFTB::PackFetchTask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void LegacyFTB::PackFetchTask::finished(ModpackList _t1, ModpackList _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2);
}

// SIGNAL 1
void LegacyFTB::PackFetchTask::failed(QString _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void LegacyFTB::PackFetchTask::aborted()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void LegacyFTB::PackFetchTask::privateFileDownloadFinished(const Modpack & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void LegacyFTB::PackFetchTask::privateFileDownloadFailed(QString _t1, QString _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2);
}
QT_WARNING_POP
