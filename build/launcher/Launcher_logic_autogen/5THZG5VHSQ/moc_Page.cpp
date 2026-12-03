/****************************************************************************
** Meta object code from reading C++ file 'Page.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.12.1)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../launcher/ui/pages/modplatform/legacy_ftb/Page.h"
#include <QtGui/qtextcursor.h>
#include <QtNetwork/QSslPreSharedKeyAuthenticator>
#include <QtNetwork/QSslError>
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'Page.h' doesn't include <QObject>."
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
struct qt_meta_tag_ZN9LegacyFTB4PageE_t {};
} // unnamed namespace

template <> constexpr inline auto LegacyFTB::Page::qt_create_metaobjectdata<qt_meta_tag_ZN9LegacyFTB4PageE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "LegacyFTB::Page",
        "ftbPackDataDownloadSuccessfully",
        "",
        "ModpackList",
        "publicPacks",
        "thirdPartyPacks",
        "ftbPackDataDownloadFailed",
        "reason",
        "ftbPrivatePackDataDownloadSuccessfully",
        "Modpack",
        "pack",
        "ftbPrivatePackDataDownloadFailed",
        "packCode",
        "onSortingSelectionChanged",
        "data",
        "onVersionSelectionItemChanged",
        "onPublicPackSelectionChanged",
        "QModelIndex",
        "first",
        "second",
        "onThirdPartyPackSelectionChanged",
        "onPrivatePackSelectionChanged",
        "onTabChanged",
        "tab",
        "onAddPackClicked",
        "onRemovePackClicked",
        "triggerSearch"
    };

    QtMocHelpers::UintData qt_methods {
        // Slot 'ftbPackDataDownloadSuccessfully'
        QtMocHelpers::SlotData<void(ModpackList, ModpackList)>(1, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 3, 4 }, { 0x80000000 | 3, 5 },
        }}),
        // Slot 'ftbPackDataDownloadFailed'
        QtMocHelpers::SlotData<void(QString)>(6, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 7 },
        }}),
        // Slot 'ftbPrivatePackDataDownloadSuccessfully'
        QtMocHelpers::SlotData<void(const Modpack &)>(8, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 9, 10 },
        }}),
        // Slot 'ftbPrivatePackDataDownloadFailed'
        QtMocHelpers::SlotData<void(QString, QString)>(11, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 7 }, { QMetaType::QString, 12 },
        }}),
        // Slot 'onSortingSelectionChanged'
        QtMocHelpers::SlotData<void(QString)>(13, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 },
        }}),
        // Slot 'onVersionSelectionItemChanged'
        QtMocHelpers::SlotData<void(QString)>(15, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::QString, 14 },
        }}),
        // Slot 'onPublicPackSelectionChanged'
        QtMocHelpers::SlotData<void(QModelIndex, QModelIndex)>(16, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 18 }, { 0x80000000 | 17, 19 },
        }}),
        // Slot 'onThirdPartyPackSelectionChanged'
        QtMocHelpers::SlotData<void(QModelIndex, QModelIndex)>(20, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 18 }, { 0x80000000 | 17, 19 },
        }}),
        // Slot 'onPrivatePackSelectionChanged'
        QtMocHelpers::SlotData<void(QModelIndex, QModelIndex)>(21, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { 0x80000000 | 17, 18 }, { 0x80000000 | 17, 19 },
        }}),
        // Slot 'onTabChanged'
        QtMocHelpers::SlotData<void(int)>(22, 2, QMC::AccessPrivate, QMetaType::Void, {{
            { QMetaType::Int, 23 },
        }}),
        // Slot 'onAddPackClicked'
        QtMocHelpers::SlotData<void()>(24, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'onRemovePackClicked'
        QtMocHelpers::SlotData<void()>(25, 2, QMC::AccessPrivate, QMetaType::Void),
        // Slot 'triggerSearch'
        QtMocHelpers::SlotData<void()>(26, 2, QMC::AccessPrivate, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<Page, qt_meta_tag_ZN9LegacyFTB4PageE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject LegacyFTB::Page::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB4PageE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB4PageE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN9LegacyFTB4PageE_t>.metaTypes,
    nullptr
} };

void LegacyFTB::Page::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<Page *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->ftbPackDataDownloadSuccessfully((*reinterpret_cast<std::add_pointer_t<ModpackList>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<ModpackList>>(_a[2]))); break;
        case 1: _t->ftbPackDataDownloadFailed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->ftbPrivatePackDataDownloadSuccessfully((*reinterpret_cast<std::add_pointer_t<Modpack>>(_a[1]))); break;
        case 3: _t->ftbPrivatePackDataDownloadFailed((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QString>>(_a[2]))); break;
        case 4: _t->onSortingSelectionChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 5: _t->onVersionSelectionItemChanged((*reinterpret_cast<std::add_pointer_t<QString>>(_a[1]))); break;
        case 6: _t->onPublicPackSelectionChanged((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[2]))); break;
        case 7: _t->onThirdPartyPackSelectionChanged((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[2]))); break;
        case 8: _t->onPrivatePackSelectionChanged((*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[1])),(*reinterpret_cast<std::add_pointer_t<QModelIndex>>(_a[2]))); break;
        case 9: _t->onTabChanged((*reinterpret_cast<std::add_pointer_t<int>>(_a[1]))); break;
        case 10: _t->onAddPackClicked(); break;
        case 11: _t->onRemovePackClicked(); break;
        case 12: _t->triggerSearch(); break;
        default: ;
        }
    }
}

const QMetaObject *LegacyFTB::Page::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *LegacyFTB::Page::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN9LegacyFTB4PageE_t>.strings))
        return static_cast<void*>(this);
    if (!strcmp(_clname, "ModpackProviderBasePage"))
        return static_cast< ModpackProviderBasePage*>(this);
    return QWidget::qt_metacast(_clname);
}

int LegacyFTB::Page::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 13)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 13;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 13)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 13;
    }
    return _id;
}
QT_WARNING_POP
