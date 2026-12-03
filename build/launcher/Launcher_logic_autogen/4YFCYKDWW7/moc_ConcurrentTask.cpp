/****************************************************************************
** Meta object code from reading C++ file 'ConcurrentTask.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/tasks/ConcurrentTask.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ConcurrentTask.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN14ConcurrentTaskE_t {};
} // unnamed namespace

template <> constexpr inline auto ConcurrentTask::qt_create_metaobjectdata<qt_meta_tag_ZN14ConcurrentTaskE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ConcurrentTask",
        "abort",
        "",
        "clear",
        "executeTask",
        "executeNextSubTask",
        "subTaskSucceeded",
        "Task::Ptr",
        "subTaskFailed",
        "msg",
        "subTaskFinished",
        "TaskStepState",
        "subTaskStatus",
        "task",
        "subTaskDetails",
        "subTaskProgress",
        "current",
        "total"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'abort'
        QtMocHelpers::SlotData<bool()>(1, 2, QMC::AccessPublic, QMetaType::Bool),
        // Slot 'clear'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'executeTask'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessProtected, QMetaType::Void),
        // Slot 'executeNextSubTask'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessProtected, QMetaType::Void),
        // Slot 'subTaskSucceeded'
        QtMocHelpers::SlotData<void(Task::Ptr)>(6, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 2 },
        }}),
        // Slot 'subTaskFailed'
        QtMocHelpers::SlotData<void(Task::Ptr, const QString &)>(8, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 2 }, { QMetaType::QString, 9 },
        }}),
        // Slot 'subTaskFinished'
        QtMocHelpers::SlotData<void(Task::Ptr, TaskStepState)>(10, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 2 }, { 0x80000000 | 11, 2 },
        }}),
        // Slot 'subTaskStatus'
        QtMocHelpers::SlotData<void(Task::Ptr, const QString &)>(12, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 13 }, { QMetaType::QString, 9 },
        }}),
        // Slot 'subTaskDetails'
        QtMocHelpers::SlotData<void(Task::Ptr, const QString &)>(14, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 13 }, { QMetaType::QString, 9 },
        }}),
        // Slot 'subTaskProgress'
        QtMocHelpers::SlotData<void(Task::Ptr, qint64, qint64)>(15, 2, QMC::AccessProtected, QMetaType::Void, {{
            { 0x80000000 | 7, 13 }, { QMetaType::LongLong, 16 }, { QMetaType::LongLong, 17 },
        }}),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ConcurrentTask, qt_meta_tag_ZN14ConcurrentTaskE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ConcurrentTask::staticMetaObject = { {
    QMetaObject::SuperData::link<Task::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14ConcurrentTaskE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14ConcurrentTaskE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN14ConcurrentTaskE_t>.metaTypes,
    nullptr
} };

void ConcurrentTask::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ConcurrentTask *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: { bool _r = _t->abort();
            if (_a[0]) *reinterpret_cast<bool*>(_a[0]) = std::move(_r); }  break;
        case 1: _t->clear(); break;
        case 2: _t->executeTask(); break;
        case 3: _t->executeNextSubTask(); break;
        case 4: _t->subTaskSucceeded((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1]))); break;
        case 5: _t->subTaskFailed((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 6: _t->subTaskFinished((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<TaskStepState>>(_a[2]))); break;
        case 7: _t->subTaskStatus((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 8: _t->subTaskDetails((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 9: _t->subTaskProgress((*reinterpret_cast<std::add_pointer_t<Task::Ptr>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<qint64>>(_a[2])),(*reinterpret_cast<std::add_pointer_t<qint64>>(_a[3]))); break;
        default: ;
        }
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        switch (_id) {
        default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
        case 6:
            switch (*reinterpret_cast<int*>(_a[1])) {
            default: *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType(); break;
            case 1:
                *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType::fromType< TaskStepState >(); break;
            }
            break;
        }
    }
}

const QMetaObject *ConcurrentTask::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ConcurrentTask::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN14ConcurrentTaskE_t>.strings))
        return static_cast<void*>(this);
    return Task::qt_metacast(_clname);
}

int ConcurrentTask::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
QT_WARNING_POP
