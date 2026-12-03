/****************************************************************************
** Meta object code from reading C++ file 'TeslaValidator.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/tesla/TeslaValidator.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'TeslaValidator.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN14TeslaValidatorE_t {};
} // unnamed namespace

template <> constexpr inline auto TeslaValidator::qt_create_metaobjectdata<qt_meta_tag_ZN14TeslaValidatorE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "TeslaValidator",
        "validationStarted",
        "",
        "instanceId",
        "ValidationMode",
        "mode",
        "validationProgress",
        "filesChecked",
        "totalFiles",
        "currentFile",
        "validationCompleted",
        "TeslaSync::ValidationResult",
        "result",
        "repairStarted",
        "repairProgress",
        "filesRepaired",
        "repairCompleted",
        "success",
        "errorMessage",
        "Quick",
        "Standard",
        "Full",
        "RepairModes",
        "RepairMode",
        "DownloadMissing",
        "ReplaceCorrupted",
        "RemoveExtra",
        "FullRepair"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'validationStarted'
        QtMocHelpers::SignalData<void(const QString &, enum ValidationMode)>(1, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { 0x80000000 | 4, 5 },
        }}),
        // Signal 'validationProgress'
        QtMocHelpers::SignalData<void(const QString &, int, int, const QString &)>(6, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::Int, 7 }, { QMetaType::Int, 8 }, { QMetaType::QString, 9 },
        }}),
        // Signal 'validationCompleted'
        QtMocHelpers::SignalData<void(const QString &, const TeslaSync::ValidationResult &)>(10, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { 0x80000000 | 11, 12 },
        }}),
        // Signal 'repairStarted'
        QtMocHelpers::SignalData<void(const QString &)>(13, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 },
        }}),
        // Signal 'repairProgress'
        QtMocHelpers::SignalData<void(const QString &, int, int, const QString &)>(14, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::Int, 15 }, { QMetaType::Int, 8 }, { QMetaType::QString, 9 },
        }}),
        // Signal 'repairCompleted'
        QtMocHelpers::SignalData<void(const QString &, bool, const QString &)>(16, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 3 }, { QMetaType::Bool, 17 }, { QMetaType::QString, 18 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
        // enum 'ValidationMode'
        QtMocHelpers::EnumData<enum ValidationMode>(4, 4, QMC::EnumIsScoped).add({
            {   19, ValidationMode::Quick },
            {   20, ValidationMode::Standard },
            {   21, ValidationMode::Full },
        }),
        // flag 'RepairModes'
        QtMocHelpers::EnumData<RepairModes>(22, 23, QMC::EnumIsFlag).add({
            {   24, RepairMode::DownloadMissing },
            {   25, RepairMode::ReplaceCorrupted },
            {   26, RepairMode::RemoveExtra },
            {   27, RepairMode::FullRepair },
        }),
    };
    return QtMocHelpers::metaObjectData<TeslaValidator, qt_meta_tag_ZN14TeslaValidatorE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject TeslaValidator::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaValidatorE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaValidatorE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14TeslaValidatorE_t>.metaTypes,
    nullptr
} };

void TeslaValidator::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<TeslaValidator *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->validationStarted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<enum ValidationMode>>(_a[2]))); break;
        case 1: _t->validationProgress((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 2: _t->validationCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TeslaSync::ValidationResult>>(_a[2]))); break;
        case 3: _t->repairStarted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 4: _t->repairProgress((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<int>>(_a[3])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[4]))); break;
        case 5: _t->repairCompleted((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<bool>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[3]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 2:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TeslaSync::ValidationResult >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & , ValidationMode )>(_a, &TeslaValidator::validationStarted, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & , int , int , const QString & )>(_a, &TeslaValidator::validationProgress, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & , const TeslaSync::ValidationResult & )>(_a, &TeslaValidator::validationCompleted, 2))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & )>(_a, &TeslaValidator::repairStarted, 3))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & , int , int , const QString & )>(_a, &TeslaValidator::repairProgress, 4))
            return;
        if (QtMocHelpers::indexOfMethod<void (TeslaValidator::*)(const QString & , bool , const QString & )>(_a, &TeslaValidator::repairCompleted, 5))
            return;
    }
}

const QMetaObject *TeslaValidator::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *TeslaValidator::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14TeslaValidatorE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int TeslaValidator::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void TeslaValidator::validationStarted(const QString & _t1, ValidationMode _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 0, nullptr, _t1, _t2);
}

// SIGNAL 1
void TeslaValidator::validationProgress(const QString & _t1, int _t2, int _t3, const QString & _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 2
void TeslaValidator::validationCompleted(const QString & _t1, const TeslaSync::ValidationResult & _t2)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 2, nullptr, _t1, _t2);
}

// SIGNAL 3
void TeslaValidator::repairStarted(const QString & _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 3, nullptr, _t1);
}

// SIGNAL 4
void TeslaValidator::repairProgress(const QString & _t1, int _t2, int _t3, const QString & _t4)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 4, nullptr, _t1, _t2, _t3, _t4);
}

// SIGNAL 5
void TeslaValidator::repairCompleted(const QString & _t1, bool _t2, const QString & _t3)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 5, nullptr, _t1, _t2, _t3);
}
QT_WARNING_POP
