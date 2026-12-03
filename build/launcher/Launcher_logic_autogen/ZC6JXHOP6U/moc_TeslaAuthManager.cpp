/****************************************************************************
** Meta object code from reading C++ file 'TeslaAuthManager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/tesla/TeslaAuthManager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TeslaAuthManager.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN16TeslaAuthManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto TeslaAuthManager::qt_create_metaobjectdata<qt_meta_tag_ZN16TeslaAuthManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TeslaAuthManager",
        "stateChanged",
        "",
        "AuthState",
        "newState",
        "errorOccurred",
        "AuthError",
        "error",
        "errorString",
        "loginSucceeded",
        "loginFailed",
        "logoutCompleted",
        "tokenRefreshed",
        "tokenRefreshFailed",
        "accountChanged",
        "devicesChanged",
        "onNetworkReplyFinished",
        "QNetworkReply*",
        "reply",
        "Unauthenticated",
        "Authenticating",
        "Authenticated",
        "TokenExpired",
        "Error",
        "NoError",
        "NetworkError",
        "InvalidCredentials",
        "EmailNotVerified",
        "TokenRefreshFailed",
        "AccountNotFound",
        "DeviceRevoked",
        "RateLimited",
        "ServerError",
        "UnknownError"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'stateChanged'
        QtMocHelpers::SignalData<void(enum AuthState)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 3, 4 },
        }}),
        // Signal 'errorOccurred'
        QtMocHelpers::SignalData<void(enum AuthError, const QString &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'loginSucceeded'
        QtMocHelpers::SignalData<void()>(9, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'loginFailed'
        QtMocHelpers::SignalData<void(enum AuthError, const QString &)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'logoutCompleted'
        QtMocHelpers::SignalData<void()>(11, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'tokenRefreshed'
        QtMocHelpers::SignalData<void()>(12, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'tokenRefreshFailed'
        QtMocHelpers::SignalData<void(enum AuthError, const QString &)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 6, 7 }, { QMetaType::QString, 8 },
        }}),
        // Signal 'accountChanged'
        QtMocHelpers::SignalData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'devicesChanged'
        QtMocHelpers::SignalData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onNetworkReplyFinished'
        QtMocHelpers::SlotData<void(QNetworkReply *)>(16, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 18 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'AuthState'
        QtMocHelpers::EnumData<enum AuthState>(3, 3, QMC::EnumIsScoped).add({
            {   19, AuthState::Unauthenticated },
            {   20, AuthState::Authenticating },
            {   21, AuthState::Authenticated },
            {   22, AuthState::TokenExpired },
            {   23, AuthState::Error },
        }),
        // enum 'AuthError'
        QtMocHelpers::EnumData<enum AuthError>(6, 6, QMC::EnumIsScoped).add({
            {   24, AuthError::NoError },
            {   25, AuthError::NetworkError },
            {   26, AuthError::InvalidCredentials },
            {   27, AuthError::EmailNotVerified },
            {   22, AuthError::TokenExpired },
            {   28, AuthError::TokenRefreshFailed },
            {   29, AuthError::AccountNotFound },
            {   30, AuthError::DeviceRevoked },
            {   31, AuthError::RateLimited },
            {   32, AuthError::ServerError },
            {   33, AuthError::UnknownError },
        }),
    };
    return QtMocHelpers::metaObjectData<TeslaAuthManager, qt_meta_tag_ZN16TeslaAuthManagerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject TeslaAuthManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16TeslaAuthManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16TeslaAuthManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN16TeslaAuthManagerE_t>.metaTypes,
    nullptr
} };

void TeslaAuthManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<TeslaAuthManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->stateChanged((*reinterpret_cast<std::add_pointer_t<enum AuthState>>(_a[1]))); break;
        case 1: _t->errorOccurred((*reinterpret_cast<std::add_pointer_t<enum AuthError>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 2: _t->loginSucceeded(); break;
        case 3: _t->loginFailed((*reinterpret_cast<std::add_pointer_t<enum AuthError>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 4: _t->logoutCompleted(); break;
        case 5: _t->tokenRefreshed(); break;
        case 6: _t->tokenRefreshFailed((*reinterpret_cast<std::add_pointer_t<enum AuthError>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 7: _t->accountChanged(); break;
        case 8: _t->devicesChanged(); break;
        case 9: _t->onNetworkReplyFinished((*reinterpret_cast<std::add_pointer_t<QNetworkReply*>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)(AuthState )>(_a, &TeslaAuthManager::stateChanged, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)(AuthError , const QString & )>(_a, &TeslaAuthManager::errorOccurred, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)()>(_a, &TeslaAuthManager::loginSucceeded, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)(AuthError , const QString & )>(_a, &TeslaAuthManager::loginFailed, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)()>(_a, &TeslaAuthManager::logoutCompleted, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)()>(_a, &TeslaAuthManager::tokenRefreshed, 5))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)(AuthError , const QString & )>(_a, &TeslaAuthManager::tokenRefreshFailed, 6))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)()>(_a, &TeslaAuthManager::accountChanged, 7))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaAuthManager::*)()>(_a, &TeslaAuthManager::devicesChanged, 8))
            return;
    }
}

const QMetaObject *TeslaAuthManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TeslaAuthManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN16TeslaAuthManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int TeslaAuthManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void TeslaAuthManager::stateChanged(AuthState _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void TeslaAuthManager::errorOccurred(AuthError _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2);
}

// SIGNAL 2
void TeslaAuthManager::loginSucceeded()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}

// SIGNAL 3
void TeslaAuthManager::loginFailed(AuthError _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1, _t2);
}

// SIGNAL 4
void TeslaAuthManager::logoutCompleted()
{
    QMetaObject::activate(this, &staticMetaObject, 4, nullptr);
}

// SIGNAL 5
void TeslaAuthManager::tokenRefreshed()
{
    QMetaObject::activate(this, &staticMetaObject, 5, nullptr);
}

// SIGNAL 6
void TeslaAuthManager::tokenRefreshFailed(AuthError _t1, const QString & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 6, nullptr, _t1, _t2);
}

// SIGNAL 7
void TeslaAuthManager::accountChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 7, nullptr);
}

// SIGNAL 8
void TeslaAuthManager::devicesChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 8, nullptr);
}
QT_WARNING_POP
