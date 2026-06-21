/****************************************************************************
** Meta object code from reading C++ file 'assetlistpage.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.3)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../src/ui/assets/assetlistpage.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'assetlistpage.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.3. It"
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

#ifdef QT_MOC_HAS_STRINGDATA
struct qt_meta_stringdata_CLASSAssetListPageENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSAssetListPageENDCLASS = QtMocHelpers::stringData(
    "AssetListPage",
    "refresh",
    "",
    "filterByText",
    "text",
    "filterByStatus",
    "status",
    "onFiltersChanged",
    "onAddAsset",
    "onEditAsset",
    "onDeleteAsset",
    "onRowDoubleClicked",
    "QModelIndex",
    "index",
    "onSelectionChanged"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSAssetListPageENDCLASS_t {
    uint offsetsAndSizes[30];
    char stringdata0[14];
    char stringdata1[8];
    char stringdata2[1];
    char stringdata3[13];
    char stringdata4[5];
    char stringdata5[15];
    char stringdata6[7];
    char stringdata7[17];
    char stringdata8[11];
    char stringdata9[12];
    char stringdata10[14];
    char stringdata11[19];
    char stringdata12[12];
    char stringdata13[6];
    char stringdata14[19];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSAssetListPageENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSAssetListPageENDCLASS_t qt_meta_stringdata_CLASSAssetListPageENDCLASS = {
    {
        QT_MOC_LITERAL(0, 13),  // "AssetListPage"
        QT_MOC_LITERAL(14, 7),  // "refresh"
        QT_MOC_LITERAL(22, 0),  // ""
        QT_MOC_LITERAL(23, 12),  // "filterByText"
        QT_MOC_LITERAL(36, 4),  // "text"
        QT_MOC_LITERAL(41, 14),  // "filterByStatus"
        QT_MOC_LITERAL(56, 6),  // "status"
        QT_MOC_LITERAL(63, 16),  // "onFiltersChanged"
        QT_MOC_LITERAL(80, 10),  // "onAddAsset"
        QT_MOC_LITERAL(91, 11),  // "onEditAsset"
        QT_MOC_LITERAL(103, 13),  // "onDeleteAsset"
        QT_MOC_LITERAL(117, 18),  // "onRowDoubleClicked"
        QT_MOC_LITERAL(136, 11),  // "QModelIndex"
        QT_MOC_LITERAL(148, 5),  // "index"
        QT_MOC_LITERAL(154, 18)   // "onSelectionChanged"
    },
    "AssetListPage",
    "refresh",
    "",
    "filterByText",
    "text",
    "filterByStatus",
    "status",
    "onFiltersChanged",
    "onAddAsset",
    "onEditAsset",
    "onDeleteAsset",
    "onRowDoubleClicked",
    "QModelIndex",
    "index",
    "onSelectionChanged"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSAssetListPageENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       9,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   68,    2, 0x0a,    1 /* Public */,
       3,    1,   69,    2, 0x0a,    2 /* Public */,
       5,    1,   72,    2, 0x0a,    4 /* Public */,
       7,    0,   75,    2, 0x08,    6 /* Private */,
       8,    0,   76,    2, 0x08,    7 /* Private */,
       9,    0,   77,    2, 0x08,    8 /* Private */,
      10,    0,   78,    2, 0x08,    9 /* Private */,
      11,    1,   79,    2, 0x08,   10 /* Private */,
      14,    0,   82,    2, 0x08,   12 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    4,
    QMetaType::Void, QMetaType::QString,    6,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 12,   13,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject AssetListPage::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSAssetListPageENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSAssetListPageENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSAssetListPageENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<AssetListPage, std::true_type>,
        // method 'refresh'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'filterByText'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'filterByStatus'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QString &, std::false_type>,
        // method 'onFiltersChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onAddAsset'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onEditAsset'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onDeleteAsset'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onRowDoubleClicked'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<const QModelIndex &, std::false_type>,
        // method 'onSelectionChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void AssetListPage::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AssetListPage *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->refresh(); break;
        case 1: _t->filterByText((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 2: _t->filterByStatus((*reinterpret_cast< std::add_pointer_t<QString>>(_a[1]))); break;
        case 3: _t->onFiltersChanged(); break;
        case 4: _t->onAddAsset(); break;
        case 5: _t->onEditAsset(); break;
        case 6: _t->onDeleteAsset(); break;
        case 7: _t->onRowDoubleClicked((*reinterpret_cast< std::add_pointer_t<QModelIndex>>(_a[1]))); break;
        case 8: _t->onSelectionChanged(); break;
        default: ;
        }
    }
}

const QMetaObject *AssetListPage::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AssetListPage::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSAssetListPageENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int AssetListPage::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 9)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 9;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 9)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 9;
    }
    return _id;
}
QT_WARNING_POP
