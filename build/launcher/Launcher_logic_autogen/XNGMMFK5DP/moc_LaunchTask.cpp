/****************************************************************************
** Meta object code from reading C++ file 'LaunchTask.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/launch/LaunchTask.h"
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LaunchTask.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN10LaunchTaskE_t {};
} // unnamed namespace

template <> constexpr inline auto LaunchTask::qt_create_metaobjectdata<qt_meta_tag_ZN10LaunchTaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "LaunchTask",
        "readyForLaunch",
        "",
        "requestProgress",
        "Task*",
        "task",
        "requestLogging",
        "onLogLines",
        "lines",
        "MessageLevel",
        "defaultLevel",
        "onLogLine",
        "line",
        "onReadyForLaunch",
        "onStepFinished",
        "onProgressReportingRequested"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'readyForLaunch'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Signal 'requestProgress'
        QtMocHelpers::SignalData<void(Task *)>(3, 2, QMC::AccessPublic, QMetaType::Void, {{
            { 0x80000000 | 4, 5 },
        }}),
        // Signal 'requestLogging'
        QtMocHelpers::SignalData<void()>(6, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onLogLines'
        QtMocHelpers::SlotData<void(const QStringList &, MessageLevel)>(7, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QStringList, 8 }, { 0x80000000 | 9, 10 },
        }}),
        // Slot 'onLogLines'
        QtMocHelpers::SlotData<void(const QStringList &)>(7, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QStringList, 8 },
        }}),
        // Slot 'onLogLine'
        QtMocHelpers::SlotData<void(QString, MessageLevel)>(11, 2, QMC::AccessPublic, QMetaType::Void, {{
            { QMetaType::QString, 12 }, { 0x80000000 | 9, 10 },
        }}),
        // Slot 'onLogLine'
        QtMocHelpers::SlotData<void(QString)>(11, 2, QMC::AccessPublic | QMC::MethodCloned, QMetaType::Void, {{
            { QMetaType::QString, 12 },
        }}),
        // Slot 'onReadyForLaunch'
        QtMocHelpers::SlotData<void()>(13, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onStepFinished'
        QtMocHelpers::SlotData<void()>(14, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'onProgressReportingRequested'
        QtMocHelpers::SlotData<void()>(15, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<LaunchTask, qt_meta_tag_ZN10LaunchTaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject LaunchTask::staticMetaObject = { {
    QMetaObject::SuperData::link<Task::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10LaunchTaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10LaunchTaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN10LaunchTaskE_t>.metaTypes,
    nullptr
} };

void LaunchTask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<LaunchTask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->readyForLaunch(); break;
        case 1: _t->requestProgress((*reinterpret_cast<std::add_pointer_t<Task*>>(_a[1]))); break;
        case 2: _t->requestLogging(); break;
        case 3: _t->onLogLines((*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<MessageLevel>>(_a[2]))); break;
        case 4: _t->onLogLines((*reinterpret_cast<std::add_pointer_t<QStringList>>(_a[1]))); break;
        case 5: _t->onLogLine((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<MessageLevel>>(_a[2]))); break;
        case 6: _t->onLogLine((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 7: _t->onReadyForLaunch(); break;
        case 8: _t->onStepFinished(); break;
        case 9: _t->onProgressReportingRequested(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 1:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 0:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< Task* >(); break;
            }
            break;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (LaunchTask::*)()>(_a, &LaunchTask::readyForLaunch, 0))
            return;
        if (QtMocHelpers::indexOfMethod<void (LaunchTask::*)(Task * )>(_a, &LaunchTask::requestProgress, 1))
            return;
        if (QtMocHelpers::indexOfMethod<void (LaunchTask::*)()>(_a, &LaunchTask::requestLogging, 2))
            return;
    }
}

const QMetaObject *LaunchTask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LaunchTask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN10LaunchTaskE_t>.strings))
        return static_cast<void*>(this);
    return Task::qt_metacast(_clname);
}

int LaunchTask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = Task::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    }
    return _id;
}

// SIGNAL 0
void LaunchTask::readyForLaunch()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void LaunchTask::requestProgress(Task * _t1)
{
    QMetaObject::activate<void>(this, &staticMetaObject, 1, nullptr, _t1);
}

// SIGNAL 2
void LaunchTask::requestLogging()
{
    QMetaObject::activate(this, &staticMetaObject, 2, nullptr);
}
QT_WARNING_POP
