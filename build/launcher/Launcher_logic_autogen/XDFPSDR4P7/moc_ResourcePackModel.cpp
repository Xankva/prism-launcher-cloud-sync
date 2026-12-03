/****************************************************************************
** Meta object code from reading C++ file 'ResourcePackModel.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/modplatform/ResourcePackModel.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ResourcePackModel.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t {};
} // unnamed namespace

template <> constexpr inline auto ResourceDownload::ResourcePackResourceModel::qt_create_metaobjectdata<qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ResourceDownload::ResourcePackResourceModel",
        "createSearchArguments",
        "ResourceAPI::SearchArgs",
        "",
        "createVersionsArguments",
        "ResourceAPI::VersionSearchArgs",
        "QModelIndex"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'createSearchArguments'
        QtMocHelpers::SlotData<ResourceAPI::SearchArgs()>(1, 3, QMC::AccessPublic, 0x80000000 | 2),
        // Slot 'createVersionsArguments'
        QtMocHelpers::SlotData<ResourceAPI::VersionSearchArgs(const QModelIndex &)>(4, 3, QMC::AccessPublic, 0x80000000 | 5, {{
            { 0x80000000 | 6, 3 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ResourcePackResourceModel, qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ResourceDownload::ResourcePackResourceModel::staticMetaObject = { {
    QMetaObject::SuperData::link<ResourceModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>.metaTypes,
    nullptr
} };

void ResourceDownload::ResourcePackResourceModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ResourcePackResourceModel *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { ResourceAPI::SearchArgs _r = _t->createSearchArguments();
            if (_a[0]) *reinterpret_cast<ResourceAPI::SearchArgs*>(_a[0]) = std::move(_r); }  break;
        case 1: { ResourceAPI::VersionSearchArgs _r = _t->createVersionsArguments((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1])));
            if (_a[0]) *reinterpret_cast<ResourceAPI::VersionSearchArgs*>(_a[0]) = std::move(_r); }  break;
        default: ;
        }
    }
}

const QMetaObject *ResourceDownload::ResourcePackResourceModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ResourceDownload::ResourcePackResourceModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload25ResourcePackResourceModelE_t>.strings))
        return static_cast<void*>(this);
    return ResourceModel::qt_metacast(_clname);
}

int ResourceDownload::ResourcePackResourceModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ResourceModel::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 2)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 2;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 2)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 2;
    }
    return _id;
}
QT_WARNING_POP
