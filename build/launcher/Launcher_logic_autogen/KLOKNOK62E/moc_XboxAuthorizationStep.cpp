/****************************************************************************
** Meta object code from reading C++ file 'XboxAuthorizationStep.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/minecraft/auth/steps/XboxAuthorizationStep.h"
#include <QtNetwork/QSslError>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'XboxAuthorizationStep.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN21XboxAuthorizationStepE_t {};
} // unnamed namespace

template <> constexpr inline auto XboxAuthorizationStep::qt_create_metaobjectdata<qt_meta_tag_ZN21XboxAuthorizationStepE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "XboxAuthorizationStep",
        "onRequestDone",
        "",
        "QByteArray*",
        "response"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'onRequestDone'
        QtMocHelpers::SlotData<void(QByteArray *)>(1, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<XboxAuthorizationStep, qt_meta_tag_ZN21XboxAuthorizationStepE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject XboxAuthorizationStep::staticMetaObject = { {
    QMetaObject::SuperData::link<AuthStep::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN21XboxAuthorizationStepE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN21XboxAuthorizationStepE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN21XboxAuthorizationStepE_t>.metaTypes,
    nullptr
} };

void XboxAuthorizationStep::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<XboxAuthorizationStep *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->onRequestDone((*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[1]))); break;
        default: ;
        }
    }
}

const QMetaObject *XboxAuthorizationStep::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *XboxAuthorizationStep::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN21XboxAuthorizationStepE_t>.strings))
        return static_cast<void*>(this);
    return AuthStep::qt_metacast(_clname);
}

int XboxAuthorizationStep::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = AuthStep::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 1;
    }
    return _id;
}
QT_WARNING_POP
