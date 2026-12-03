/****************************************************************************
** Meta object code from reading C++ file 'TeslaCloudPage.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/global/TeslaCloudPage.h"
#include <QtCore/qmetatype.h>
#include <QtCore/QList>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TeslaCloudPage.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN14TeslaCloudPageE_t {};
} // unnamed namespace

template <> constexpr inline auto TeslaCloudPage::qt_create_metaobjectdata<qt_meta_tag_ZN14TeslaCloudPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TeslaCloudPage",
        "syncRequested",
        "",
        "instanceId",
        "validateRequested",
        "repairRequested",
        "onAuthStateChanged",
        "TeslaAuthManager::AuthState",
        "state",
        "onMicrosoftLoginClicked",
        "onLoginSucceeded",
        "onLogoutCompleted",
        "onDevicesChanged",
        "onSyncProgress",
        "syncId",
        "TeslaSync::SyncProgress",
        "progress",
        "onSyncCompleted",
        "success",
        "errorMessage",
        "onConflictDetected",
        "QList<TeslaSync::ConflictInfo>",
        "conflicts",
        "onValidationCompleted",
        "TeslaSync::ValidationResult",
        "result",
        "onRefreshClicked",
        "onSyncAllClicked",
        "onLinkInstanceClicked",
        "onValidateSelected",
        "onDeviceActionClicked",
        "createSyncActionWidget",
        "QWidget*",
        "instanceName",
        "status",
        "syncInstance",
        "cancelSync",
        "uploadToCloud",
        "showSyncDetails"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'syncRequested'
        QtMocHelpers::SignalData<void(const QString &)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'validateRequested'
        QtMocHelpers::SignalData<void(const QString &)>(4, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'repairRequested'
        QtMocHelpers::SignalData<void(const QString &)>(5, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Slot 'onAuthStateChanged'
        QtMocHelpers::SlotData<void(TeslaAuthManager::AuthState)>(6, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 7, 8 },
        }}),
        // Slot 'onMicrosoftLoginClicked'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onLoginSucceeded'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onLogoutCompleted'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDevicesChanged'
        QtMocHelpers::SlotData<void()>(12, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSyncProgress'
        QtMocHelpers::SlotData<void(const QString &, const TeslaSync::SyncProgress &)>(13, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { 0x80000000 | 15, 16 },
        }}),
        // Slot 'onSyncCompleted'
        QtMocHelpers::SlotData<void(const QString &, bool, const QString &)>(17, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { QMetaType::Bool, 18 }, { QMetaType::QString, 19 },
        }}),
        // Slot 'onConflictDetected'
        QtMocHelpers::SlotData<void(const QString &, const QList<TeslaSync::ConflictInfo> &)>(20, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 }, { 0x80000000 | 21, 22 },
        }}),
        // Slot 'onValidationCompleted'
        QtMocHelpers::SlotData<void(const QString &, const TeslaSync::ValidationResult &)>(23, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { 0x80000000 | 24, 25 },
        }}),
        // Slot 'onRefreshClicked'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onSyncAllClicked'
        QtMocHelpers::SlotData<void()>(27, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onLinkInstanceClicked'
        QtMocHelpers::SlotData<void()>(28, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onValidateSelected'
        QtMocHelpers::SlotData<void()>(29, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onDeviceActionClicked'
        QtMocHelpers::SlotData<void()>(30, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'createSyncActionWidget'
        QtMocHelpers::SlotData<QWidget *(const QString &, const QString &)>(31, 2, QMC::AccessPrivate, 0x80000000 | 32, {{
            { QMetaType::QString, 33 }, { QMetaType::QString, 34 },
        }}),
        // Slot 'syncInstance'
        QtMocHelpers::SlotData<void(const QString &)>(35, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 33 },
        }}),
        // Slot 'cancelSync'
        QtMocHelpers::SlotData<void(const QString &)>(36, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 33 },
        }}),
        // Slot 'uploadToCloud'
        QtMocHelpers::SlotData<void(const QString &)>(37, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 33 },
        }}),
        // Slot 'showSyncDetails'
        QtMocHelpers::SlotData<void(const QString &)>(38, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 33 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<TeslaCloudPage, qt_meta_tag_ZN14TeslaCloudPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject TeslaCloudPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaCloudPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaCloudPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14TeslaCloudPageE_t>.metaTypes,
    nullptr
} };

void TeslaCloudPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<TeslaCloudPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->syncRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 1: _t->validateRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->repairRequested((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onAuthStateChanged((*reinterpret_cast<std::add_pointer_t<TeslaAuthManager::AuthState>>(_a[1]))); break;
        case 4: _t->onMicrosoftLoginClicked(); break;
        case 5: _t->onLoginSucceeded(); break;
        case 6: _t->onLogoutCompleted(); break;
        case 7: _t->onDevicesChanged(); break;
        case 8: _t->onSyncProgress((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TeslaSync::SyncProgress>>(_a[2]))); break;
        case 9: _t->onSyncCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        case 10: _t->onConflictDetected((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QList<TeslaSync::ConflictInfo>>>(_a[2]))); break;
        case 11: _t->onValidationCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TeslaSync::ValidationResult>>(_a[2]))); break;
        case 12: _t->onRefreshClicked(); break;
        case 13: _t->onSyncAllClicked(); break;
        case 14: _t->onLinkInstanceClicked(); break;
        case 15: _t->onValidateSelected(); break;
        case 16: _t->onDeviceActionClicked(); break;
        case 17: { QWidget* _r = _t->createSyncActionWidget((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2])));
            if (_a[0]) *reinterpret_cast<QWidget**>(_a[0]) = std::move(_r); }  break;
        case 18: _t->syncInstance((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 19: _t->cancelSync((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 20: _t->uploadToCloud((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 21: _t->showSyncDetails((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 3:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaAuthManager::AuthState >(); break;
            }
            break;
        case 8:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaSync::SyncProgress >(); break;
            }
            break;
        case 10:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< QList<TeslaSync::ConflictInfo> >(); break;
            }
            break;
        case 11:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaSync::ValidationResult >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (TeslaCloudPage::*)(const QString & )>(_a, &TeslaCloudPage::syncRequested, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaCloudPage::*)(const QString & )>(_a, &TeslaCloudPage::validateRequested, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaCloudPage::*)(const QString & )>(_a, &TeslaCloudPage::repairRequested, 2))
            return;
    }
}

const QMetaObject *TeslaCloudPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TeslaCloudPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaCloudPageE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "BasePage"))
        return static_cast< BasePage*>(this);
    return QWidget::qt_metacast(_clname);
}

int TeslaCloudPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 22)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 22;
    }
    return _id;
}

// SIGNAL 0
void TeslaCloudPage::syncRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1);
}

// SIGNAL 1
void TeslaCloudPage::validateRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void TeslaCloudPage::repairRequested(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1);
}
QT_WARNING_POP
