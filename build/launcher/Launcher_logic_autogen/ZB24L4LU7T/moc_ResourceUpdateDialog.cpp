/****************************************************************************
** Meta object code from reading C++ file 'ResourceUpdateDialog.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/dialogs/ResourceUpdateDialog.h"
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ResourceUpdateDialog.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN20ResourceUpdateDialogE_t {};
} // unnamed namespace

template <> constexpr inline auto ResourceUpdateDialog::qt_create_metaobjectdata<qt_meta_tag_ZN20ResourceUpdateDialogE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ResourceUpdateDialog",
        "onMetadataEnsured",
        "",
        "Resource*",
        "resource",
        "onMetadataFailed",
        "tryOthers",
        "ModPlatform::ResourceProvider",
        "firstChoice"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'onMetadataEnsured'
        QtMocHelpers::SlotData<void(Resource *)>(1, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Slot 'onMetadataFailed'
        QtMocHelpers::SlotData<void(Resource *, bool, ModPlatform::ResourceProvider)>(5, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Bool, 6 }, { 0x80000000 | 7, 8 },
        }}),
        // Slot 'onMetadataFailed'
        QtMocHelpers::SlotData<void(Resource *, bool)>(5, 2, QMC::AccessPrivate | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { QMetaType::Bool, 6 },
        }}),
        // Slot 'onMetadataFailed'
        QtMocHelpers::SlotData<void(Resource *)>(5, 2, QMC::AccessPrivate | QMC::MethodCloned, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ResourceUpdateDialog, qt_meta_tag_ZN20ResourceUpdateDialogE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ResourceUpdateDialog::staticMetaObject = { {
    QMetaObject::SuperData::link<ReviewMessageBox::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20ResourceUpdateDialogE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20ResourceUpdateDialogE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN20ResourceUpdateDialogE_t>.metaTypes,
    nullptr
} };

void ResourceUpdateDialog::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ResourceUpdateDialog *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->onMetadataEnsured((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1]))); break;
        case 1: _t->onMetadataFailed((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<ModPlatform::ResourceProvider>>(_a[3]))); break;
        case 2: _t->onMetadataFailed((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2]))); break;
        case 3: _t->onMetadataFailed((*reinterpret_cast<std::add_pointer_t<Resource*>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 2:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< ModPlatform::ResourceProvider >(); break;
            }
            break;
        }
    }
}

const QMetaObject *ResourceUpdateDialog::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ResourceUpdateDialog::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20ResourceUpdateDialogE_t>.strings))
        return static_cast<void*>(this);
    return ReviewMessageBox::qt_metacast(_clname);
}

int ResourceUpdateDialog::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ReviewMessageBox::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 4)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 4;
    }
    return _id;
}
QT_WARNING_POP
