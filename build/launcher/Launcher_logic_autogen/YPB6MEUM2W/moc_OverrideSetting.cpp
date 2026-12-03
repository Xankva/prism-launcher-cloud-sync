/****************************************************************************
** Meta object code from reading C++ file 'OverrideSetting.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/settings/OverrideSetting.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'OverrideSetting.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN15OverrideSettingE_t {};
} // unnamed namespace

template <> constexpr inline auto OverrideSetting::qt_create_metaobjectdata<qt_meta_tag_ZN15OverrideSettingE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "OverrideSetting"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<OverrideSetting, qt_meta_tag_ZN15OverrideSettingE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject OverrideSetting::staticMetaObject = { {
    QMetaObject::SuperData::link<Setting::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OverrideSettingE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OverrideSettingE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15OverrideSettingE_t>.metaTypes,
    nullptr
} };

void OverrideSetting::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<OverrideSetting *>(_o);
    (void)_t;
    (void)_c;
    (void)_id;
    (void)_a;
}

const QMetaObject *OverrideSetting::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *OverrideSetting::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15OverrideSettingE_t>.strings))
        return static_cast<void*>(this);
    return Setting::qt_metacast(_clname);
}

int OverrideSetting::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Setting::qt_metacall(_c, _id, _a);
    return _id;
}
QT_WARNING_POP
