/****************************************************************************
** Meta object code from reading C++ file 'navigation.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "navigation.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'navigation.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Navigation_t {
    QByteArrayData data[11];
    char stringdata0[141];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Navigation_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Navigation_t qt_meta_stringdata_Navigation = {
    {
QT_MOC_LITERAL(0, 0, 10), // "Navigation"
QT_MOC_LITERAL(1, 11, 14), // "close_and_open"
QT_MOC_LITERAL(2, 26, 0), // ""
QT_MOC_LITERAL(3, 27, 14), // "QuitNavigation"
QT_MOC_LITERAL(4, 42, 10), // "modeFollow"
QT_MOC_LITERAL(5, 53, 7), // "modeNav"
QT_MOC_LITERAL(6, 61, 14), // "ChoosePosition"
QT_MOC_LITERAL(7, 76, 15), // "onChooseClothes"
QT_MOC_LITERAL(8, 92, 18), // "onChooseLivingTool"
QT_MOC_LITERAL(9, 111, 12), // "onChooseFood"
QT_MOC_LITERAL(10, 124, 16) // "onQuitNavigation"

    },
    "Navigation\0close_and_open\0\0QuitNavigation\0"
    "modeFollow\0modeNav\0ChoosePosition\0"
    "onChooseClothes\0onChooseLivingTool\0"
    "onChooseFood\0onQuitNavigation"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Navigation[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       7,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       3,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   49,    2, 0x06 /* Public */,
       3,    2,   50,    2, 0x06 /* Public */,
       6,    1,   55,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       7,    0,   58,    2, 0x0a /* Public */,
       8,    0,   59,    2, 0x0a /* Public */,
       9,    0,   60,    2, 0x0a /* Public */,
      10,    0,   61,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::UChar, QMetaType::UChar,    4,    5,
    QMetaType::Void, QMetaType::UChar,    6,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,

       0        // eod
};

void Navigation::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Navigation *_t = static_cast<Navigation *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->close_and_open(); break;
        case 1: _t->QuitNavigation((*reinterpret_cast< quint8(*)>(_a[1])),(*reinterpret_cast< quint8(*)>(_a[2]))); break;
        case 2: _t->ChoosePosition((*reinterpret_cast< quint8(*)>(_a[1]))); break;
        case 3: _t->onChooseClothes(); break;
        case 4: _t->onChooseLivingTool(); break;
        case 5: _t->onChooseFood(); break;
        case 6: _t->onQuitNavigation(); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (Navigation::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Navigation::close_and_open)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (Navigation::*_t)(quint8 , quint8 );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Navigation::QuitNavigation)) {
                *result = 1;
                return;
            }
        }
        {
            typedef void (Navigation::*_t)(quint8 );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Navigation::ChoosePosition)) {
                *result = 2;
                return;
            }
        }
    }
}

const QMetaObject Navigation::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_Navigation.data,
      qt_meta_data_Navigation,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *Navigation::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Navigation::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Navigation.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int Navigation::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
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
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 7;
    }
    return _id;
}

// SIGNAL 0
void Navigation::close_and_open()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Navigation::QuitNavigation(quint8 _t1, quint8 _t2)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)), const_cast<void*>(reinterpret_cast<const void*>(&_t2)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}

// SIGNAL 2
void Navigation::ChoosePosition(quint8 _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 2, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
