/****************************************************************************
** Meta object code from reading C++ file 'checkout.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.9.5)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "checkout.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'checkout.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.9.5. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_Checkout_t {
    QByteArrayData data[12];
    char stringdata0[135];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_Checkout_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_Checkout_t qt_meta_stringdata_Checkout = {
    {
QT_MOC_LITERAL(0, 0, 8), // "Checkout"
QT_MOC_LITERAL(1, 9, 14), // "close_and_open"
QT_MOC_LITERAL(2, 24, 0), // ""
QT_MOC_LITERAL(3, 25, 11), // "SendCommand"
QT_MOC_LITERAL(4, 37, 7), // "Command"
QT_MOC_LITERAL(5, 45, 11), // "onCoderScan"
QT_MOC_LITERAL(6, 57, 10), // "onYoloScan"
QT_MOC_LITERAL(7, 68, 10), // "onStopScan"
QT_MOC_LITERAL(8, 79, 14), // "onQuitCheckout"
QT_MOC_LITERAL(9, 94, 21), // "showSplashAndAutoQuit"
QT_MOC_LITERAL(10, 116, 13), // "onScannerCode"
QT_MOC_LITERAL(11, 130, 4) // "code"

    },
    "Checkout\0close_and_open\0\0SendCommand\0"
    "Command\0onCoderScan\0onYoloScan\0"
    "onStopScan\0onQuitCheckout\0"
    "showSplashAndAutoQuit\0onScannerCode\0"
    "code"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_Checkout[] = {

 // content:
       7,       // revision
       0,       // classname
       0,    0, // classinfo
       8,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       2,       // signalCount

 // signals: name, argc, parameters, tag, flags
       1,    0,   54,    2, 0x06 /* Public */,
       3,    1,   55,    2, 0x06 /* Public */,

 // slots: name, argc, parameters, tag, flags
       5,    0,   58,    2, 0x0a /* Public */,
       6,    0,   59,    2, 0x0a /* Public */,
       7,    0,   60,    2, 0x0a /* Public */,
       8,    0,   61,    2, 0x0a /* Public */,
       9,    0,   62,    2, 0x0a /* Public */,
      10,    1,   63,    2, 0x0a /* Public */,

 // signals: parameters
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,    4,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, QMetaType::QString,   11,

       0        // eod
};

void Checkout::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        Checkout *_t = static_cast<Checkout *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->close_and_open(); break;
        case 1: _t->SendCommand((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        case 2: _t->onCoderScan(); break;
        case 3: _t->onYoloScan(); break;
        case 4: _t->onStopScan(); break;
        case 5: _t->onQuitCheckout(); break;
        case 6: _t->showSplashAndAutoQuit(); break;
        case 7: _t->onScannerCode((*reinterpret_cast< const QString(*)>(_a[1]))); break;
        default: ;
        }
    } else if (_c == QMetaObject::IndexOfMethod) {
        int *result = reinterpret_cast<int *>(_a[0]);
        {
            typedef void (Checkout::*_t)();
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Checkout::close_and_open)) {
                *result = 0;
                return;
            }
        }
        {
            typedef void (Checkout::*_t)(const QString & );
            if (*reinterpret_cast<_t *>(_a[1]) == static_cast<_t>(&Checkout::SendCommand)) {
                *result = 1;
                return;
            }
        }
    }
}

const QMetaObject Checkout::staticMetaObject = {
    { &QWidget::staticMetaObject, qt_meta_stringdata_Checkout.data,
      qt_meta_data_Checkout,  qt_static_metacall, nullptr, nullptr}
};


const QMetaObject *Checkout::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *Checkout::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_Checkout.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int Checkout::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 8)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 8;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 8)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 8;
    }
    return _id;
}

// SIGNAL 0
void Checkout::close_and_open()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}

// SIGNAL 1
void Checkout::SendCommand(const QString & _t1)
{
    void *_a[] = { nullptr, const_cast<void*>(reinterpret_cast<const void*>(&_t1)) };
    QMetaObject::activate(this, &staticMetaObject, 1, _a);
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
