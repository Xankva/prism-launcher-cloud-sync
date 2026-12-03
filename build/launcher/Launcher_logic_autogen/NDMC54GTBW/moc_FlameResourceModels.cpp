/****************************************************************************
** Meta object code from reading C++ file 'FlameResourceModels.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/modplatform/flame/FlameResourceModels.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlameResourceModels.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t {};
} // unnamed namespace

template <> constexpr inline auto ResourceDownload::FlameTexturePackModel::qt_create_metaobjectdata<qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ResourceDownload::FlameTexturePackModel"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FlameTexturePackModel, qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ResourceDownload::FlameTexturePackModel::staticMetaObject = { {
    QMetaObject::SuperData::link<TexturePackResourceModel::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>.metaTypes,
    nullptr
} };

void ResourceDownload::FlameTexturePackModel::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FlameTexturePackModel *>(_o);
    (void)_t;
    (void)_c;
    (void)_id;
    (void)_a;
}

const QMetaObject *ResourceDownload::FlameTexturePackModel::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ResourceDownload::FlameTexturePackModel::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16ResourceDownload21FlameTexturePackModelE_t>.strings))
        return static_cast<void*>(this);
    return TexturePackResourceModel::qt_metacast(_clname);
}

int ResourceDownload::FlameTexturePackModel::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = TexturePackResourceModel::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
