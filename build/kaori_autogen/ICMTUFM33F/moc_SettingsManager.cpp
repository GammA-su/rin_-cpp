/****************************************************************************
** Meta object code from reading C++ file 'SettingsManager.h'
**
** Created by: The Qt Meta Object Compiler version 69 (Qt 6.10.2)
**
** WARNING! All changes made in this file will be lost!
*****************************************************************************/

#include "../../../src/settings/SettingsManager.h"
#include <QtCore/qmetatype.h>

#include <QtCore/qtmochelpers.h>

#include <memory>


#include <QtCore/qxptype_traits.h>
#if !defined(Q_MOC_OUTPUT_REVISION)
#error "The header file 'SettingsManager.h' doesn't include <QObject>."
#elif Q_MOC_OUTPUT_REVISION != 69
#error "This file was generated using the moc from 6.10.2. It"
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
struct qt_meta_tag_ZN15SettingsManagerE_t {};
} // unnamed namespace

template <> constexpr inline auto SettingsManager::qt_create_metaobjectdata<qt_meta_tag_ZN15SettingsManagerE_t>()
{
    namespace QMC = QtMocConstants;
    QtMocHelpers::StringRefStorage qt_stringData {
        "SettingsManager",
        "settingsChanged",
        "",
        "characterX",
        "characterY",
        "language",
        "startupWithOS",
        "cloudProvider",
        "cloudApiKey",
        "cloudModel",
        "cloudEndpoint",
        "localProvider",
        "localModel",
        "localEndpoint",
        "localVisionModel",
        "ocrEnabled",
        "screenshotIntervalSec",
        "screenshotBufferSize",
        "codingMode",
        "gamingMode",
        "workMode",
        "translationOverlay",
        "clipboardWatcher",
        "clipboardSensitiveGuard",
        "healthReminders",
        "healthIntervalMin",
        "musicService",
        "memoryEnabled",
        "proactiveHelp",
        "idleDetection",
        "idleThresholdSec",
        "contextSuggestions",
        "hotkeyAsk",
        "hotkeyToggleOverlay",
        "hotkeyToggleClipboard"
    };

    QtMocHelpers::UintData qt_methods {
        // Signal 'settingsChanged'
        QtMocHelpers::SignalData<void()>(1, 2, QMC::AccessPublic, QMetaType::Void),
    };
    QtMocHelpers::UintData qt_properties {
        // property 'characterX'
        QtMocHelpers::PropertyData<int>(3, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'characterY'
        QtMocHelpers::PropertyData<int>(4, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'language'
        QtMocHelpers::PropertyData<QString>(5, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'startupWithOS'
        QtMocHelpers::PropertyData<bool>(6, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'cloudProvider'
        QtMocHelpers::PropertyData<QString>(7, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'cloudApiKey'
        QtMocHelpers::PropertyData<QString>(8, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'cloudModel'
        QtMocHelpers::PropertyData<QString>(9, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'cloudEndpoint'
        QtMocHelpers::PropertyData<QString>(10, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'localProvider'
        QtMocHelpers::PropertyData<QString>(11, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'localModel'
        QtMocHelpers::PropertyData<QString>(12, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'localEndpoint'
        QtMocHelpers::PropertyData<QString>(13, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'localVisionModel'
        QtMocHelpers::PropertyData<QString>(14, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'ocrEnabled'
        QtMocHelpers::PropertyData<bool>(15, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'screenshotIntervalSec'
        QtMocHelpers::PropertyData<int>(16, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'screenshotBufferSize'
        QtMocHelpers::PropertyData<int>(17, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'codingMode'
        QtMocHelpers::PropertyData<bool>(18, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'gamingMode'
        QtMocHelpers::PropertyData<bool>(19, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'workMode'
        QtMocHelpers::PropertyData<bool>(20, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'translationOverlay'
        QtMocHelpers::PropertyData<bool>(21, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'clipboardWatcher'
        QtMocHelpers::PropertyData<bool>(22, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'clipboardSensitiveGuard'
        QtMocHelpers::PropertyData<bool>(23, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'healthReminders'
        QtMocHelpers::PropertyData<bool>(24, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'healthIntervalMin'
        QtMocHelpers::PropertyData<int>(25, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'musicService'
        QtMocHelpers::PropertyData<QString>(26, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'memoryEnabled'
        QtMocHelpers::PropertyData<bool>(27, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'proactiveHelp'
        QtMocHelpers::PropertyData<bool>(28, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'idleDetection'
        QtMocHelpers::PropertyData<bool>(29, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'idleThresholdSec'
        QtMocHelpers::PropertyData<int>(30, QMetaType::Int, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'contextSuggestions'
        QtMocHelpers::PropertyData<bool>(31, QMetaType::Bool, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'hotkeyAsk'
        QtMocHelpers::PropertyData<QString>(32, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'hotkeyToggleOverlay'
        QtMocHelpers::PropertyData<QString>(33, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
        // property 'hotkeyToggleClipboard'
        QtMocHelpers::PropertyData<QString>(34, QMetaType::QString, QMC::DefaultPropertyFlags | QMC::Writable, 0),
    };
    QtMocHelpers::UintData qt_enums {
    };
    return QtMocHelpers::metaObjectData<SettingsManager, qt_meta_tag_ZN15SettingsManagerE_t>(QMC::MetaObjectFlag{}, qt_stringData,
            qt_methods, qt_properties, qt_enums);
}
Q_CONSTINIT const QMetaObject SettingsManager::staticMetaObject = { {
    QMetaObject::SuperData::link<QObject::staticMetaObject>(),
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.stringdata,
    qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.data,
    qt_static_metacall,
    nullptr,
    qt_staticMetaObjectRelocatingContent<qt_meta_tag_ZN15SettingsManagerE_t>.metaTypes,
    nullptr
} };

void SettingsManager::qt_static_metacall(QObject *_o, QMetaObject::Call _c, int _id, void **_a)
{
    auto *_t = static_cast<SettingsManager *>(_o);
    if (_c == QMetaObject::InvokeMetaMethod) {
        switch (_id) {
        case 0: _t->settingsChanged(); break;
        default: ;
        }
    }
    if (_c == QMetaObject::IndexOfMethod) {
        if (QtMocHelpers::indexOfMethod<void (SettingsManager::*)()>(_a, &SettingsManager::settingsChanged, 0))
            return;
    }
    if (_c == QMetaObject::ReadProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: *reinterpret_cast<int*>(_v) = _t->characterX(); break;
        case 1: *reinterpret_cast<int*>(_v) = _t->characterY(); break;
        case 2: *reinterpret_cast<QString*>(_v) = _t->language(); break;
        case 3: *reinterpret_cast<bool*>(_v) = _t->startupWithOS(); break;
        case 4: *reinterpret_cast<QString*>(_v) = _t->cloudProvider(); break;
        case 5: *reinterpret_cast<QString*>(_v) = _t->cloudApiKey(); break;
        case 6: *reinterpret_cast<QString*>(_v) = _t->cloudModel(); break;
        case 7: *reinterpret_cast<QString*>(_v) = _t->cloudEndpoint(); break;
        case 8: *reinterpret_cast<QString*>(_v) = _t->localProvider(); break;
        case 9: *reinterpret_cast<QString*>(_v) = _t->localModel(); break;
        case 10: *reinterpret_cast<QString*>(_v) = _t->localEndpoint(); break;
        case 11: *reinterpret_cast<QString*>(_v) = _t->localVisionModel(); break;
        case 12: *reinterpret_cast<bool*>(_v) = _t->ocrEnabled(); break;
        case 13: *reinterpret_cast<int*>(_v) = _t->screenshotIntervalSec(); break;
        case 14: *reinterpret_cast<int*>(_v) = _t->screenshotBufferSize(); break;
        case 15: *reinterpret_cast<bool*>(_v) = _t->codingMode(); break;
        case 16: *reinterpret_cast<bool*>(_v) = _t->gamingMode(); break;
        case 17: *reinterpret_cast<bool*>(_v) = _t->workMode(); break;
        case 18: *reinterpret_cast<bool*>(_v) = _t->translationOverlay(); break;
        case 19: *reinterpret_cast<bool*>(_v) = _t->clipboardWatcher(); break;
        case 20: *reinterpret_cast<bool*>(_v) = _t->clipboardSensitiveGuard(); break;
        case 21: *reinterpret_cast<bool*>(_v) = _t->healthReminders(); break;
        case 22: *reinterpret_cast<int*>(_v) = _t->healthIntervalMin(); break;
        case 23: *reinterpret_cast<QString*>(_v) = _t->musicService(); break;
        case 24: *reinterpret_cast<bool*>(_v) = _t->memoryEnabled(); break;
        case 25: *reinterpret_cast<bool*>(_v) = _t->proactiveHelp(); break;
        case 26: *reinterpret_cast<bool*>(_v) = _t->idleDetection(); break;
        case 27: *reinterpret_cast<int*>(_v) = _t->idleThresholdSec(); break;
        case 28: *reinterpret_cast<bool*>(_v) = _t->contextSuggestions(); break;
        case 29: *reinterpret_cast<QString*>(_v) = _t->hotkeyAsk(); break;
        case 30: *reinterpret_cast<QString*>(_v) = _t->hotkeyToggleOverlay(); break;
        case 31: *reinterpret_cast<QString*>(_v) = _t->hotkeyToggleClipboard(); break;
        default: break;
        }
    }
    if (_c == QMetaObject::WriteProperty) {
        void *_v = _a[0];
        switch (_id) {
        case 0: _t->setcharacterX(*reinterpret_cast<int*>(_v)); break;
        case 1: _t->setcharacterY(*reinterpret_cast<int*>(_v)); break;
        case 2: _t->setlanguage(*reinterpret_cast<QString*>(_v)); break;
        case 3: _t->setstartupWithOS(*reinterpret_cast<bool*>(_v)); break;
        case 4: _t->setcloudProvider(*reinterpret_cast<QString*>(_v)); break;
        case 5: _t->setcloudApiKey(*reinterpret_cast<QString*>(_v)); break;
        case 6: _t->setcloudModel(*reinterpret_cast<QString*>(_v)); break;
        case 7: _t->setcloudEndpoint(*reinterpret_cast<QString*>(_v)); break;
        case 8: _t->setlocalProvider(*reinterpret_cast<QString*>(_v)); break;
        case 9: _t->setlocalModel(*reinterpret_cast<QString*>(_v)); break;
        case 10: _t->setlocalEndpoint(*reinterpret_cast<QString*>(_v)); break;
        case 11: _t->setlocalVisionModel(*reinterpret_cast<QString*>(_v)); break;
        case 12: _t->setocrEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 13: _t->setscreenshotIntervalSec(*reinterpret_cast<int*>(_v)); break;
        case 14: _t->setscreenshotBufferSize(*reinterpret_cast<int*>(_v)); break;
        case 15: _t->setcodingMode(*reinterpret_cast<bool*>(_v)); break;
        case 16: _t->setgamingMode(*reinterpret_cast<bool*>(_v)); break;
        case 17: _t->setworkMode(*reinterpret_cast<bool*>(_v)); break;
        case 18: _t->settranslationOverlay(*reinterpret_cast<bool*>(_v)); break;
        case 19: _t->setclipboardWatcher(*reinterpret_cast<bool*>(_v)); break;
        case 20: _t->setclipboardSensitiveGuard(*reinterpret_cast<bool*>(_v)); break;
        case 21: _t->sethealthReminders(*reinterpret_cast<bool*>(_v)); break;
        case 22: _t->sethealthIntervalMin(*reinterpret_cast<int*>(_v)); break;
        case 23: _t->setmusicService(*reinterpret_cast<QString*>(_v)); break;
        case 24: _t->setmemoryEnabled(*reinterpret_cast<bool*>(_v)); break;
        case 25: _t->setproactiveHelp(*reinterpret_cast<bool*>(_v)); break;
        case 26: _t->setidleDetection(*reinterpret_cast<bool*>(_v)); break;
        case 27: _t->setidleThresholdSec(*reinterpret_cast<int*>(_v)); break;
        case 28: _t->setcontextSuggestions(*reinterpret_cast<bool*>(_v)); break;
        case 29: _t->sethotkeyAsk(*reinterpret_cast<QString*>(_v)); break;
        case 30: _t->sethotkeyToggleOverlay(*reinterpret_cast<QString*>(_v)); break;
        case 31: _t->sethotkeyToggleClipboard(*reinterpret_cast<QString*>(_v)); break;
        default: break;
        }
    }
}

const QMetaObject *SettingsManager::metaObject() const
{
    return QObject::d_ptr->metaObject ? QObject::d_ptr->dynamicMetaObject() : &staticMetaObject;
}

void *SettingsManager::qt_metacast(const char *_clname)
{
    if (!_clname) return nullptr;
    if (!strcmp(_clname, qt_staticMetaObjectStaticContent<qt_meta_tag_ZN15SettingsManagerE_t>.strings))
        return static_cast<void*>(this);
    return QObject::qt_metacast(_clname);
}

int SettingsManager::qt_metacall(QMetaObject::Call _c, int _id, void **_a)
{
    _id = QObject::qt_metacall(_c, _id, _a);
    if (_id < 0)
        return _id;
    if (_c == QMetaObject::InvokeMetaMethod) {
        if (_id < 1)
            qt_static_metacall(this, _c, _id, _a);
        _id -= 1;
    }
    if (_c == QMetaObject::RegisterMethodArgumentMetaType) {
        if (_id < 1)
            *reinterpret_cast<QMetaType *>(_a[0]) = QMetaType();
        _id -= 1;
    }
    if (_c == QMetaObject::ReadProperty || _c == QMetaObject::WriteProperty
            || _c == QMetaObject::ResetProperty || _c == QMetaObject::BindableProperty
            || _c == QMetaObject::RegisterPropertyMetaType) {
        qt_static_metacall(this, _c, _id, _a);
        _id -= 32;
    }
    return _id;
}

// SIGNAL 0
void SettingsManager::settingsChanged()
{
    QMetaObject::activate(this, &staticMetaObject, 0, nullptr);
}
QT_WARNING_POP
