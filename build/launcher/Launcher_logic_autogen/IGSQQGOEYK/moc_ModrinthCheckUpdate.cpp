/****************************************************************************
** Meta object code from reading C++ file 'ModrinthCheckUpdate.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/modplatform/modrinth/ModrinthCheckUpdate.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ModrinthCheckUpdate.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN19ModrinthCheckUpdateE_t {};
} // unnamed namespace

template <> constexpr inline auto ModrinthCheckUpdate::qt_create_metaobjectdata<qt_meta_tag_ZN19ModrinthCheckUpdateE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ModrinthCheckUpdate",
        "abort",
        "",
        "executeTask",
        "getUpdateModsForLoader",
        "std::optional<ModPlatform::ModLoaderTypes>",
        "loader",
        "forceModLoaderCheck",
        "checkVersionsResponse",
        "QByteArray*",
        "response",
        "checkNextLoader"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'abort'
        QtMocHelpers::SlotData<bool()>(1, 2, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'executeTask'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessProtected, QMetaType::Void),
        // Slot 'getUpdateModsForLoader'
        QtMocHelpers::SlotData<void(std::optional<ModPlatform::ModLoaderTypes>, bool)>(4, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 5, 6 }, { QMetaType::Bool, 7 },
        }}),
        // Slot 'getUpdateModsForLoader'
        QtMocHelpers::SlotData<void(std::optional<ModPlatform::ModLoaderTypes>)>(4, 2, QMC::AccessProtected | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 5, 6 },
        }}),
        // Slot 'getUpdateModsForLoader'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessProtected | QMC::MethodCloned, QMetaType::Void),
        // Slot 'checkVersionsResponse'
        QtMocHelpers::SlotData<void(QByteArray *, std::optional<ModPlatform::ModLoaderTypes>)>(8, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 9, 10 }, { 0x80000000 | 5, 6 },
        }}),
        // Slot 'checkNextLoader'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessProtected, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ModrinthCheckUpdate, qt_meta_tag_ZN19ModrinthCheckUpdateE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ModrinthCheckUpdate::staticMetaObject = { {
    QMetaObject::SuperData::link<CheckUpdateTask::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ModrinthCheckUpdateE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ModrinthCheckUpdateE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN19ModrinthCheckUpdateE_t>.metaTypes,
    nullptr
} };

void ModrinthCheckUpdate::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ModrinthCheckUpdate *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { bool _r = _t->abort();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 1: _t->executeTask(); break;
        case 2: _t->getUpdateModsForLoader((*reinterpret_cast<std::add_pointer_t<std::optional<ModPlatform::ModLoaderTypes>>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 3: _t->getUpdateModsForLoader((*reinterpret_cast<std::add_pointer_t<std::optional<ModPlatform::ModLoaderTypes>>>(_a[1]))); break;
        case 4: _t->getUpdateModsForLoader(); break;
        case 5: _t->checkVersionsResponse((*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<std::optional<ModPlatform::ModLoaderTypes>>>(_a[2]))); break;
        case 6: _t->checkNextLoader(); break;
        default: ;
        }
    }
}

const QMetaObject *ModrinthCheckUpdate::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModrinthCheckUpdate::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN19ModrinthCheckUpdateE_t>.strings))
        return static_cast<void*>(this);
    return CheckUpdateTask::qt_metacast(_clname);
}

int ModrinthCheckUpdate::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = CheckUpdateTask::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}
QT_WARNING_POP
