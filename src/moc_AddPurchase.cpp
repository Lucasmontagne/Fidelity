/****************************************************************************
** Meta object code from reading C++ file 'AddPurchase.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../include/AddPurchase.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'AddPurchase.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSAddPurchaseENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSAddPurchaseENDCLASS = QtMocHelpers::stringData(
    "AddPurchase",
    "purchaseAdded",
    "",
    "userId",
    "loadUsers",
    "loadProducts",
    "resetCombos",
    "addPurchase",
    "onProductChanged",
    "updateBouquetPrice"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSAddPurchaseENDCLASS_t {
    uint offsetsAndSizes[20];
    char stringdata0[12];
    char stringdata1[14];
    char stringdata2[1];
    char stringdata3[7];
    char stringdata4[10];
    char stringdata5[13];
    char stringdata6[12];
    char stringdata7[12];
    char stringdata8[17];
    char stringdata9[19];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSAddPurchaseENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSAddPurchaseENDCLASS_t qt_meta_stringdata_CLASSAddPurchaseENDCLASS = {
    {
        QT_MOC_LITERAL(0, 11),  // "AddPurchase"
        QT_MOC_LITERAL(12, 13),  // "purchaseAdded"
        QT_MOC_LITERAL(26, 0),  // ""
        QT_MOC_LITERAL(27, 6),  // "userId"
        QT_MOC_LITERAL(34, 9),  // "loadUsers"
        QT_MOC_LITERAL(44, 12),  // "loadProducts"
        QT_MOC_LITERAL(57, 11),  // "resetCombos"
        QT_MOC_LITERAL(69, 11),  // "addPurchase"
        QT_MOC_LITERAL(81, 16),  // "onProductChanged"
        QT_MOC_LITERAL(98, 18)   // "updateBouquetPrice"
    },
    "AddPurchase",
    "purchaseAdded",
    "",
    "userId",
    "loadUsers",
    "loadProducts",
    "resetCombos",
    "addPurchase",
    "onProductChanged",
    "updateBouquetPrice"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSAddPurchaseENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    1,   56,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       4,    0,   59,    2, 0x0a,    3 /* Public */,
       5,    0,   60,    2, 0x0a,    4 /* Public */,
       6,    0,   61,    2, 0x0a,    5 /* Public */,
       7,    0,   62,    2, 0x08,    6 /* Private */,
       8,    0,   63,    2, 0x08,    7 /* Private */,
       9,    0,   64,    2, 0x08,    8 /* Private */,

 // signals: parameters
    QMetaType::Void, QMetaType::Int,    3,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject AddPurchase::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSAddPurchaseENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSAddPurchaseENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSAddPurchaseENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<AddPurchase, std::true_type>,
        // method 'purchaseAdded'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        QtPrivate::TypeAndForceComplete<int, std::false_type>,
        // method 'loadUsers'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loadProducts'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'resetCombos'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'addPurchase'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onProductChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'updateBouquetPrice'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void AddPurchase::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<AddPurchase *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->purchaseAdded((*reinterpret_cast< std::add_pointer_t<int>>(_a[1]))); break;
        case 1: _t->loadUsers(); break;
        case 2: _t->loadProducts(); break;
        case 3: _t->resetCombos(); break;
        case 4: _t->addPurchase(); break;
        case 5: _t->onProductChanged(); break;
        case 6: _t->updateBouquetPrice(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (AddPurchase::*)(int );
            if (_t _q_method = &AddPurchase::purchaseAdded; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }
}

const QMetaObject *AddPurchase::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *AddPurchase::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSAddPurchaseENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int AddPurchase::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 7)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 7;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 7)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void AddPurchase::purchaseAdded(int _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(std::addressof(_t1))) };
    QMetaObject::activate(this, &staticMetaObject, 0, _a);
}
QT_WARNING_POP
