/****************************************************************************
** Meta object code from reading C++ file 'FabricLoaderMetadataProvider.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/minecraft/metadata/FabricLoaderMetadataProvider.h"
#include <QtNetwork/QSslError>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FabricLoaderMetadataProvider.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t {};
} // unnamed namespace

template <> constexpr inline auto Meta::FabricLoaderMetadataProvider::qt_create_metaobjectdata<qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "Meta::FabricLoaderMetadataProvider"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FabricLoaderMetadataProvider, qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject Meta::FabricLoaderMetadataProvider::staticMetaObject = { {
    QMetaObject::SuperData::link<MetadataProvider::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>.metaTypes,
    nullptr
} };

void Meta::FabricLoaderMetadataProvider::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FabricLoaderMetadataProvider *>(_o);
    (void)_t;
    (void)_c;
    (void)_id;
    (void)_a;
}

const QMetaObject *Meta::FabricLoaderMetadataProvider::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Meta::FabricLoaderMetadataProvider::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN4Meta28FabricLoaderMetadataProviderE_t>.strings))
        return static_cast<void*>(this);
    return MetadataProvider::qt_metacast(_clname);
}

int Meta::FabricLoaderMetadataProvider::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = MetadataProvider::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
