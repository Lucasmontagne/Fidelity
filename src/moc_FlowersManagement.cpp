/****************************************************************************
** Meta object code from reading C++ file 'FlowersManagement.h'
**
** Created by: The Qt Meta Object Compiler version 68 (Qt 6.5.0)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../include/FlowersManagement.h"
#include <QtCore/qmetatype.h>

#if __has_include(<QtCore/qtmochelpers.h>)
#include <QtCore/qtmochelpers.h>
#else
QT_BEGIN_MOC_NAMESPACE
#endif


#include <memory>

#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'FlowersManagement.h' doesn't include <QObject>."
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
struct qt_meta_stringdata_CLASSFlowersManagementENDCLASS_t {};
static constexpr auto qt_meta_stringdata_CLASSFlowersManagementENDCLASS = QtMocHelpers::stringData(
    "FlowersManagement",
    "flowersChanged",
    "",
    "loadFlowers",
    "addFlower",
    "updateFlower",
    "deleteFlower",
    "onFlowerSelected"
);
#else  // !QT_MOC_HAS_STRING_DATA
struct qt_meta_stringdata_CLASSFlowersManagementENDCLASS_t {
    uint offsetsAndSizes[16];
    char stringdata0[18];
    char stringdata1[15];
    char stringdata2[1];
    char stringdata3[12];
    char stringdata4[10];
    char stringdata5[13];
    char stringdata6[13];
    char stringdata7[17];
};
#define QT_MOC_LITERAL(ofs, len) \
    uint(sizeof(qt_meta_stringdata_CLASSFlowersManagementENDCLASS_t::offsetsAndSizes) + ofs), len 
Q_CONSTINIT static const qt_meta_stringdata_CLASSFlowersManagementENDCLASS_t qt_meta_stringdata_CLASSFlowersManagementENDCLASS = {
    {
        QT_MOC_LITERAL(0, 17),  // "FlowersManagement"
        QT_MOC_LITERAL(18, 14),  // "flowersChanged"
        QT_MOC_LITERAL(33, 0),  // ""
        QT_MOC_LITERAL(34, 11),  // "loadFlowers"
        QT_MOC_LITERAL(46, 9),  // "addFlower"
        QT_MOC_LITERAL(56, 12),  // "updateFlower"
        QT_MOC_LITERAL(69, 12),  // "deleteFlower"
        QT_MOC_LITERAL(82, 16)   // "onFlowerSelected"
    },
    "FlowersManagement",
    "flowersChanged",
    "",
    "loadFlowers",
    "addFlower",
    "updateFlower",
    "deleteFlower",
    "onFlowerSelected"
};
#undef QT_MOC_LITERAL
#endif // !QT_MOC_HAS_STRING_DATA
} // unnamed namespace

Q_CONSTINIT static const uint qt_meta_data_CLASSFlowersManagementENDCLASS[] = {

 // content:
      11,       // revision
       0,       // classname
       0,    0, // classinfo
       6,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       1,       // signalCount

 // signals: name, argc, parameters, tag, flags, initial metatype offsets
       1,    0,   50,    2, 0x06,    1 /* Public */,

 // slots: name, argc, parameters, tag, flags, initial metatype offsets
       3,    0,   51,    2, 0x0a,    2 /* Public */,
       4,    0,   52,    2, 0x0a,    3 /* Public */,
       5,    0,   53,    2, 0x0a,    4 /* Public */,
       6,    0,   54,    2, 0x0a,    5 /* Public */,
       7,    0,   55,    2, 0x0a,    6 /* Public */,

 // signals: parameters
    QMetaType::Void,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

Q_CONSTINIT const QMetaObject FlowersManagement::staticMetaObject = { {
    QMetaObject::SuperData::link<QWidget::staticMetaObject>(),
    qt_meta_stringdata_CLASSFlowersManagementENDCLASS.offsetsAndSizes,
    qt_meta_data_CLASSFlowersManagementENDCLASS,
    qt_static_metacall,
    nullptr,
    qt_incomplete_metaTypeArray<qt_meta_stringdata_CLASSFlowersManagementENDCLASS_t,
        // Q_OBJECT / Q_GADGET
        QtPrivate::TypeAndForceComplete<FlowersManagement, std::true_type>,
        // method 'flowersChanged'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'loadFlowers'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'addFlower'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'updateFlower'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'deleteFlower'
        QtPrivate::TypeAndForceComplete<void, std::false_type>,
        // method 'onFlowerSelected'
        QtPrivate::TypeAndForceComplete<void, std::false_type>
    >,
    nullptr
} };

void FlowersManagement::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<FlowersManagement *>(_o);
        (void)_t;
        switch (_id) {
        case 0: _t->flowersChanged(); break;
        case 1: _t->loadFlowers(); break;
        case 2: _t->addFlower(); break;
        case 3: _t->updateFlower(); break;
        case 4: _t->deleteFlower(); break;
        case 5: _t->onFlowerSelected(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            using _t = void (FlowersManagement::*)();
            if (_t _q_method = &FlowersManagement::flowersChanged; *reinterpret_cast<_t *>(_a[1]) == _q_method) {
                *result = 0;
                return;
            }
        }
    }
    (void)_a;
}

const QMetaObject *FlowersManagement::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *FlowersManagement::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_CLASSFlowersManagementENDCLASS.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int FlowersManagement::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 6)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 6;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 6)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 6;
    }
    return _id;
}

// SIGNAL 0
void FlowersManagement::flowersChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
