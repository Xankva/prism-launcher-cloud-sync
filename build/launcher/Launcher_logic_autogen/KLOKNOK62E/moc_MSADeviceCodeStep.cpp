/****************************************************************************
** Meta object code from reading C++ file 'MSADeviceCodeStep.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/minecraft/auth/steps/MSADeviceCodeStep.h"
#include <QtNetwork/QSslError>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'MSADeviceCodeStep.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN17MSADeviceCodeStepE_t {};
} // unnamed namespace

template <> constexpr inline auto MSADeviceCodeStep::qt_create_metaobjectdata<qt_meta_tag_ZN17MSADeviceCodeStepE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "MSADeviceCodeStep",
        "authorizeWithBrowser",
        "",
        "url",
        "code",
        "expiresIn",
        "abort",
        "deviceAuthorizationFinished",
        "QByteArray*",
        "response",
        "startPoolTimer",
        "authenticateUser",
        "authenticationFinished"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'authorizeWithBrowser'
        QtMocHelpers::SignalData<void(QString, QString, int)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::QString, 4 }, { QMetaType::Int, 5 },
        }}),
        // Slot 'abort'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'deviceAuthorizationFinished'
        QtMocHelpers::SlotData<void(QByteArray *)>(7, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 8, 9 },
        }}),
        // Slot 'startPoolTimer'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'authenticateUser'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'authenticationFinished'
        QtMocHelpers::SlotData<void(QByteArray *)>(12, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 8, 9 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<MSADeviceCodeStep, qt_meta_tag_ZN17MSADeviceCodeStepE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject MSADeviceCodeStep::staticMetaObject = { {
    QMetaObject::SuperData::link<AuthStep::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17MSADeviceCodeStepE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17MSADeviceCodeStepE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN17MSADeviceCodeStepE_t>.metaTypes,
    nullptr
} };

void MSADeviceCodeStep::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<MSADeviceCodeStep *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->authorizeWithBrowser((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3]))); break;
        case 1: _t->abort(); break;
        case 2: _t->deviceAuthorizationFinished((*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[1]))); break;
        case 3: _t->startPoolTimer(); break;
        case 4: _t->authenticateUser(); break;
        case 5: _t->authenticationFinished((*reinterpret_cast<std::add_pointer_t<QByteArray*>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (MSADeviceCodeStep::*)(QString , QString , int )>(_a, &MSADeviceCodeStep::authorizeWithBrowser, 0))
            return;
    }
}

const QMetaObject *MSADeviceCodeStep::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *MSADeviceCodeStep::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN17MSADeviceCodeStepE_t>.strings))
        return static_cast<void*>(this);
    return AuthStep::qt_metacast(_clname);
}

int MSADeviceCodeStep::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = AuthStep::qt_metacall(_c, _id, _a);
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

// SIGNAL 0
void MSADeviceCodeStep::authorizeWithBrowser(QString _t1, QString _t2, int _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2, _t3);
}
QT_WARNING_POP
