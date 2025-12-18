/****************************************************************************
** Meta object code from reading C++ file 'EditData.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../../include/EditData.h"
#include <QtGui/qtextcursor.h>
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'EditData.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 68
#error "This file was generated using the moc from 6.5.0. It"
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
struct qt_meta_stringdata_CLASSEditDataENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSEditDataENDCLASS = QtMocHelpers::stringData(
    "EditData",
    "loadUsers",
    "",
    "loadProducts",
    "loadPurchases",
    "onUserSelected",
    "onProductSelected",
    "onPurchaseSelected",
    "saveUser",
    "saveProduct",
    "savePurchase",
    "deleteUser",
    "deleteProduct",
    "deletePurchase"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSEditDataENDCLASS_t {
    uint offsetsAndSizes[28];
    char stringdata0[9];
    char stringdata1[10];
    char stringdata2[1];
    char stringdata3[13];
    char stringdata4[14];
    char stringdata5[15];
    char stringdata6[18];
    char stringdata7[19];
    char stringdata8[9];
    char stringdata9[12];
    char stringdata10[13];
    char stringdata11[11];
    char stringdata12[14];
    char stringdata13[15];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSEditDataENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSEditDataENDCLASS_t qt_meta_stringdata_CLASSEditDataENDCLASS = {
    {
        QT_MOC_LITERAL(0, 8),  // "EditData"
        QT_MOC_LITERAL(9, 9),  // "loadUsers"
        QT_MOC_LITERAL(19, 0),  // ""
        QT_MOC_LITERAL(20, 12),  // "loadProducts"
        QT_MOC_LITERAL(33, 13),  // "loadPurchases"
        QT_MOC_LITERAL(47, 14),  // "onUserSelected"
        QT_MOC_LITERAL(62, 17),  // "onProductSelected"
        QT_MOC_LITERAL(80, 18),  // "onPurchaseSelected"
        QT_MOC_LITERAL(99, 8),  // "saveUser"
        QT_MOC_LITERAL(108, 11),  // "saveProduct"
        QT_MOC_LITERAL(120, 12),  // "savePurchase"
        QT_MOC_LITERAL(133, 10),  // "deleteUser"
        QT_MOC_LITERAL(144, 13),  // "deleteProduct"
        QT_MOC_LITERAL(158, 14)   // "deletePurchase"
    },
    "EditData",
    "loadUsers",
    "",
    "loadProducts",
    "loadPurchases",
    "onUserSelected",
    "onProductSelected",
    "onPurchaseSelected",
    "saveUser",
    "saveProduct",
    "savePurchase",
    "deleteUser",
    "deleteProduct",
    "deletePurchase"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSEditDataENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
      12,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   86,    2, 0x08,    1 /* Private */,
       3,    0,   87,    2, 0x08,    2 /* Private */,
       4,    0,   88,    2, 0x08,    3 /* Private */,
       5,    0,   89,    2, 0x08,    4 /* Private */,
       6,    0,   90,    2, 0x08,    5 /* Private */,
       7,    0,   91,    2, 0x08,    6 /* Private */,
       8,    0,   92,    2, 0x08,    7 /* Private */,
       9,    0,   93,    2, 0x08,    8 /* Private */,
      10,    0,   94,    2, 0x08,    9 /* Private */,
      11,    0,   95,    2, 0x08,   10 /* Private */,
      12,    0,   96,    2, 0x08,   11 /* Private */,
      13,    0,   97,    2, 0x08,   12 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject EditData::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSEditDataENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSEditDataENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSEditDataENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<EditData, std::true_type>,
        // method 'loadUsers'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loadProducts'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loadPurchases'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onUserSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onProductSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onPurchaseSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'saveUser'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'saveProduct'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'savePurchase'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deleteUser'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deleteProduct'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deletePurchase'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void EditData::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<EditData *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->loadUsers(); break;
        case 1: _t->loadProducts(); break;
        case 2: _t->loadPurchases(); break;
        case 3: _t->onUserSelected(); break;
        case 4: _t->onProductSelected(); break;
        case 5: _t->onPurchaseSelected(); break;
        case 6: _t->saveUser(); break;
        case 7: _t->saveProduct(); break;
        case 8: _t->savePurchase(); break;
        case 9: _t->deleteUser(); break;
        case 10: _t->deleteProduct(); break;
        case 11: _t->deletePurchase(); break;
        default: ;
        }
    }
    (void)_a;
}

const QMetaObject *EditData::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *EditData::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSEditDataENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int EditData::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 12)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 12;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 12)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 12;
    }
    return _id;
}
QT_WARNING_POP
