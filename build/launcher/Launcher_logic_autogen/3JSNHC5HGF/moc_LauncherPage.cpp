/****************************************************************************
** Meta object code from reading C++ file 'LauncherPage.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/global/LauncherPage.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'LauncherPage.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN12LauncherPageE_t {};
} // unnamed namespace

template <> constexpr inline auto LauncherPage::qt_create_metaobjectdata<qt_meta_tag_ZN12LauncherPageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "LauncherPage",
        "on_instDirBrowseBtn_clicked",
        "",
        "on_addInstDirBtn_clicked",
        "on_removeInstDirBtn_clicked",
        "on_modsDirBrowseBtn_clicked",
        "on_iconsDirBrowseBtn_clicked",
        "on_downloadsDirBrowseBtn_clicked",
        "on_javaDirBrowseBtn_clicked",
        "on_templateDirBrowseBtn_clicked",
        "on_skinsDirBrowseBtn_clicked",
        "on_metadataEnableBtn_clicked"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'on_instDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(1, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_addInstDirBtn_clicked'
        QtMocHelpers::SlotData<void()>(3, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_removeInstDirBtn_clicked'
        QtMocHelpers::SlotData<void()>(4, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_modsDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(5, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_iconsDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(6, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_downloadsDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(7, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_javaDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(8, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_templateDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(9, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_skinsDirBrowseBtn_clicked'
        QtMocHelpers::SlotData<void()>(10, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'on_metadataEnableBtn_clicked'
        QtMocHelpers::SlotData<void()>(11, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<LauncherPage, qt_meta_tag_ZN12LauncherPageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject LauncherPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12LauncherPageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12LauncherPageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN12LauncherPageE_t>.metaTypes,
    nullptr
} };

void LauncherPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<LauncherPage *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->on_instDirBrowseBtn_clicked(); break;
        case 1: _t->on_addInstDirBtn_clicked(); break;
        case 2: _t->on_removeInstDirBtn_clicked(); break;
        case 3: _t->on_modsDirBrowseBtn_clicked(); break;
        case 4: _t->on_iconsDirBrowseBtn_clicked(); break;
        case 5: _t->on_downloadsDirBrowseBtn_clicked(); break;
        case 6: _t->on_javaDirBrowseBtn_clicked(); break;
        case 7: _t->on_templateDirBrowseBtn_clicked(); break;
        case 8: _t->on_skinsDirBrowseBtn_clicked(); break;
        case 9: _t->on_metadataEnableBtn_clicked(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *LauncherPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LauncherPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN12LauncherPageE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "BasePage"))
        return static_cast< BasePage*>(this);
    return QWidget::qt_metacast(_clname);
}

int LauncherPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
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
QT_WARNING_POP
