/****************************************************************************
** Meta object code from reading C++ file 'ManagedPackPage.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/instance/ManagedPackPage.h"
#include <QtNetwork/QSslError>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'ManagedPackPage.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN15ManagedPackPageE_t {};
} // unnamed namespace

template <> constexpr inline auto ManagedPackPage::qt_create_metaobjectdata<qt_meta_tag_ZN15ManagedPackPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ManagedPackPage",
        "suggestVersion",
        "",
        "update",
        "updateFromFile",
        "updateFromUrl",
        "setFailState"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'suggestVersion'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'update'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'updateFromFile'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'updateFromUrl'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'setFailState'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessProtected, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ManagedPackPage, qt_meta_tag_ZN15ManagedPackPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ManagedPackPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ManagedPackPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ManagedPackPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15ManagedPackPageE_t>.metaTypes,
    nullptr
} };

void ManagedPackPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ManagedPackPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->suggestVersion(); break;
        case 1: _t->update(); break;
        case 2: _t->updateFromFile(); break;
        case 3: _t->updateFromUrl(); break;
        case 4: _t->setFailState(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *ManagedPackPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ManagedPackPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15ManagedPackPageE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "BasePage"))
        return static_cast< BasePage*>(this);
    return QWidget::qt_metacast(_clname);
}

int ManagedPackPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 5)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 5;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 5)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 5;
    }
    return _id;
}
namespace {
struct qt_meta_tag_ZN22GenericManagedPackPageE_t {};
} // unnamed namespace

template <> constexpr inline auto GenericManagedPackPage::qt_create_metaobjectdata<qt_meta_tag_ZN22GenericManagedPackPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "GenericManagedPackPage"
    };

    QtMocHelpers::UintData qt_methods {
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<GenericManagedPackPage, qt_meta_tag_ZN22GenericManagedPackPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject GenericManagedPackPage::staticMetaObject = { {
    QMetaObject::SuperData::link<ManagedPackPage::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN22GenericManagedPackPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN22GenericManagedPackPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN22GenericManagedPackPageE_t>.metaTypes,
    nullptr
} };

void GenericManagedPackPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<GenericManagedPackPage *>(_o);
    (void)_t;
    (void)_c;
    (void)_id;
    (void)_a;
}

const QMetaObject *GenericManagedPackPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *GenericManagedPackPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN22GenericManagedPackPageE_t>.strings))
        return static_cast<void*>(this);
    return ManagedPackPage::qt_metacast(_clname);
}

int GenericManagedPackPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ManagedPackPage::qt_metacall(_c, _id, _a);
    return _id;
}
namespace {
struct qt_meta_tag_ZN23ModrinthManagedPackPageE_t {};
} // unnamed namespace

template <> constexpr inline auto ModrinthManagedPackPage::qt_create_metaobjectdata<qt_meta_tag_ZN23ModrinthManagedPackPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "ModrinthManagedPackPage",
        "suggestVersion",
        "",
        "update",
        "updateFromFile"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'suggestVersion'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'update'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'updateFromFile'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<ModrinthManagedPackPage, qt_meta_tag_ZN23ModrinthManagedPackPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject ModrinthManagedPackPage::staticMetaObject = { {
    QMetaObject::SuperData::link<ManagedPackPage::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN23ModrinthManagedPackPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN23ModrinthManagedPackPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN23ModrinthManagedPackPageE_t>.metaTypes,
    nullptr
} };

void ModrinthManagedPackPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<ModrinthManagedPackPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->suggestVersion(); break;
        case 1: _t->update(); break;
        case 2: _t->updateFromFile(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *ModrinthManagedPackPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *ModrinthManagedPackPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN23ModrinthManagedPackPageE_t>.strings))
        return static_cast<void*>(this);
    return ManagedPackPage::qt_metacast(_clname);
}

int ModrinthManagedPackPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ManagedPackPage::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }
    return _id;
}
namespace {
struct qt_meta_tag_ZN20FlameManagedPackPageE_t {};
} // unnamed namespace

template <> constexpr inline auto FlameManagedPackPage::qt_create_metaobjectdata<qt_meta_tag_ZN20FlameManagedPackPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "FlameManagedPackPage",
        "suggestVersion",
        "",
        "update",
        "updateFromFile"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'suggestVersion'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'update'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPublic, QMetaType::Void),
        // Slot 'updateFromFile'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<FlameManagedPackPage, qt_meta_tag_ZN20FlameManagedPackPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject FlameManagedPackPage::staticMetaObject = { {
    QMetaObject::SuperData::link<ManagedPackPage::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20FlameManagedPackPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20FlameManagedPackPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN20FlameManagedPackPageE_t>.metaTypes,
    nullptr
} };

void FlameManagedPackPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<FlameManagedPackPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->suggestVersion(); break;
        case 1: _t->update(); break;
        case 2: _t->updateFromFile(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *FlameManagedPackPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FlameManagedPackPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN20FlameManagedPackPageE_t>.strings))
        return static_cast<void*>(this);
    return ManagedPackPage::qt_metacast(_clname);
}

int FlameManagedPackPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = ManagedPackPage::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 3)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 3;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 3)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 3;
    }
    return _id;
}
QT_WARNING_POP
