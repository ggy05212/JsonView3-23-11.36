/****************************************************************************
** Meta object code from reading C++ file 'josnview.h'
**
** Created by: The Qt Meta Object Compiler version 67 (Qt 5.12.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../josnview.h"
#include <QtCore/qbytearray.h>
#include <QtCore/qmetatype.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'josnview.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 67
#error "This file was generated using the moc from 5.12.2. It"
#error "cannot be used with the include files from this version of Qt."
#error "(The moc has changed too much.)"
#endif

QT_BEGIN_MOC_NAMESPACE
QT_WARNING_PUSH
QT_WARNING_DISABLE_DEPRECATED
struct qt_meta_stringdata_josnview_t {
    QByteArrayData data[16];
    char stringdata0[241];
};
#define QT_MOC_LITERAL(idx, ofs, len) \
    Q_STATIC_BYTE_ARRAY_DATA_HEADER_INITIALIZER_WITH_OFFSET(len, \
    qptrdiff(offsetof(qt_meta_stringdata_josnview_t, stringdata0) + ofs \
        - idx * sizeof(QByteArrayData)) \
    )
static const qt_meta_stringdata_josnview_t qt_meta_stringdata_josnview = {
    {
QT_MOC_LITERAL(0, 0, 8), // "josnview"
QT_MOC_LITERAL(1, 9, 17), // "printDropAreaTree"
QT_MOC_LITERAL(2, 27, 0), // ""
QT_MOC_LITERAL(3, 28, 17), // "printTreeCopyTree"
QT_MOC_LITERAL(4, 46, 14), // "syncDropToCopy"
QT_MOC_LITERAL(5, 61, 18), // "deleteSelectedItem"
QT_MOC_LITERAL(6, 80, 20), // "saveTreeEditToStruct"
QT_MOC_LITERAL(7, 101, 17), // "updateJsonPreview"
QT_MOC_LITERAL(8, 119, 14), // "saveToJsonFile"
QT_MOC_LITERAL(9, 134, 23), // "syncDropSelectionToCopy"
QT_MOC_LITERAL(10, 158, 21), // "onTreeCopyItemChanged"
QT_MOC_LITERAL(11, 180, 16), // "QTreeWidgetItem*"
QT_MOC_LITERAL(12, 197, 4), // "item"
QT_MOC_LITERAL(13, 202, 6), // "column"
QT_MOC_LITERAL(14, 209, 27), // "onDropAreaCustomContextMenu"
QT_MOC_LITERAL(15, 237, 3) // "pos"

    },
    "josnview\0printDropAreaTree\0\0"
    "printTreeCopyTree\0syncDropToCopy\0"
    "deleteSelectedItem\0saveTreeEditToStruct\0"
    "updateJsonPreview\0saveToJsonFile\0"
    "syncDropSelectionToCopy\0onTreeCopyItemChanged\0"
    "QTreeWidgetItem*\0item\0column\0"
    "onDropAreaCustomContextMenu\0pos"
};
#undef QT_MOC_LITERAL

static const uint qt_meta_data_josnview[] = {

 // content:
       8,       // revision
       0,       // classname
       0,    0, // classinfo
      10,   14, // methods
       0,    0, // properties
       0,    0, // enums/sets
       0,    0, // constructors
       0,       // flags
       0,       // signalCount

 // slots: name, argc, parameters, tag, flags
       1,    0,   64,    2, 0x0a /* Public */,
       3,    0,   65,    2, 0x0a /* Public */,
       4,    0,   66,    2, 0x08 /* Private */,
       5,    0,   67,    2, 0x08 /* Private */,
       6,    0,   68,    2, 0x08 /* Private */,
       7,    0,   69,    2, 0x08 /* Private */,
       8,    0,   70,    2, 0x08 /* Private */,
       9,    0,   71,    2, 0x08 /* Private */,
      10,    2,   72,    2, 0x08 /* Private */,
      14,    1,   77,    2, 0x08 /* Private */,

 // slots: parameters
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void,
    QMetaType::Void, 0x80000000 | 11, QMetaType::Int,   12,   13,
    QMetaType::Void, QMetaType::QPoint,   15,

       0        // eod
};

void josnview::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    if (_c == QMetaObject::InvokeMetaMethod) {
        auto *_t = static_cast<josnview *>(_o);
        Q_UNUSED(_t)
        switch (_id) {
        case 0: _t->printDropAreaTree(); break;
        case 1: _t->printTreeCopyTree(); break;
        case 2: _t->syncDropToCopy(); break;
        case 3: _t->deleteSelectedItem(); break;
        case 4: _t->saveTreeEditToStruct(); break;
        case 5: _t->updateJsonPreview(); break;
        case 6: _t->saveToJsonFile(); break;
        case 7: _t->syncDropSelectionToCopy(); break;
        case 8: _t->onTreeCopyItemChanged((*reinterpret_cast< QTreeWidgetItem*(*)>(_a[1])),(*reinterpret_cast< int(*)>(_a[2]))); break;
        case 9: _t->onDropAreaCustomContextMenu((*reinterpret_cast< const QPoint(*)>(_a[1]))); break;
        default: ;
        }
    }
}

QT_INIT_METAOBJECT const QMetaObject josnview::staticMetaObject = { {
    &QWidget::staticMetaObject,
    qt_meta_stringdata_josnview.data,
    qt_meta_data_josnview,
    qt_static_metacall,
    nullptr,
    nullptr
} };


const QMetaObject *josnview::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *josnview::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_meta_stringdata_josnview.stringdata0))
        return static_cast<void*>(this);
    return QWidget::qt_metacast(_clname);
}

int josnview::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QWidget::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 10)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 10;
    } else if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 10)
            *reinterpret_cast<int*>(_a[0]) = -1;
        _id -= 10;
    }
    return _id;
}
QT_WARNING_POP
QT_END_MOC_NAMESPACE
