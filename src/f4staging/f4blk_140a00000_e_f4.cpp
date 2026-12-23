// src/f4staging/f4blk_140a00000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "Setting.h"

// @f4 0x140a0e530
namespace f4m_140a0e530 {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
    const HUDModeInitParams& QAmmoTextModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& FUN_140a4f7e0();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& FUN_140a4fa40();

// A sink that keeps the last value of an event.  src: PC_PDB_2019 (class name); size src: reasoned (0x18 between
// the sinks)
template <class Event>
class BSTValueEventSink {
public:
    // BSTValueEventSink::BSTValueEventSink  src: PC_PDB_2019 (bound name)
    BSTValueEventSink();

    uint8_t pad00[0x18];
};

class PlayerWeaponReloadEvent;
class PlayerCrosshairModeEvent;
class PlayerSetWeaponStateEvent;
// The crosshair mode sink holds a larger value.  src: reasoned (0x20 between the sinks)
template <>
class BSTValueEventSink<PlayerCrosshairModeEvent> {
public:
    BSTValueEventSink();
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x1D8)
class BSTValueEventSink_PlayerAmmoCountEvent {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink_PlayerAmmoCountEvent();
    uint8_t pad00[0x20];
};

// HUDComponentBase::DisableWidgetDisplay  src: PC_PDB_2019 0x140a22ce0
void FUN_140a22ce0(HUDComponentBase* component);

// A value that may be unset.  src: PC_PDB_2019 (class name); layout src: reasoned (the value, then the flag at +4)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}

    T value;
    bool hasValue;
};

enum CrosshairMode {};
enum WEAPON_STATE {};

namespace nsUIDebug {
    // A debug logger that does nothing (empty).  src: PC_PDB_2019 (class name)
    class UIDebugLogger_NoOp {};
}

// The HUD's ammo counter.  src: PC_PDB_2019 (class name, layout)
class HUDAmmoCounter : public HUDComponentBase, public nsUIDebug::UIDebugLogger_NoOp {
public:
    HUDAmmoCounter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    BSGFxDisplayObject ClipCount_tf;                              // +0F8
    BSGFxDisplayObject ReserveCount_tf;                           // +148
    BSTOptional<uint32_t> CurrentClipCount;                       // +198
    BSTOptional<uint32_t> CurrentReserveCount;                    // +1A0
    BSTOptional<CrosshairMode> CurrentCrosshairMode;              // +1A8
    BSTOptional<WEAPON_STATE> CurrentWeaponState;                 // +1B0
    BSTValueEventSink_PlayerAmmoCountEvent NextAmmoCount;          // +1B8
    BSTValueEventSink<PlayerWeaponReloadEvent> PlayerReloadedEvent;  // +1D8
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;  // +1F0
    BSTValueEventSink<PlayerSetWeaponStateEvent> WeaponStateEvent;   // +210
};

// Builds the counter's texts, hides the counter and blanks both counts.  src: PC_PDB_2019 0x140a0e530
HUDAmmoCounter::HUDAmmoCounter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, nsHUDModes::QAmmoTextModesA()),
      ClipCount_tf(*GetChildElement(this, GFxValue(), "ClipCount_tf")),
      ReserveCount_tf(*GetChildElement(this, GFxValue(), "ReserveCount_tf"))
{
    FUN_140a22ce0(this);
    ClipCount_tf.SetText(" ");
    ReserveCount_tf.SetText(" ");
}
}   // namespace f4m_140a0e530

// @f4 0x140a0eae0
namespace f4m_140a0eae0 {
namespace Scaleform {
namespace GFx {

// A movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateString  src: PC_PDB_2019 (bound name)
    void CreateString(class Value* value, const char* string);
};

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Number = 5,
        VTC_ManagedBit = 0x40,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;

protected:
    // Leaves the value unset, for the game's GFxValue, whose constructor does not initialise it.  src: reasoned
    // (the game's code stores nothing before passing a new GFxValue to GetChildElement)
    struct NoInit {};
    Value(NoInit) {}
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() : Scaleform::GFx::Value(NoInit()) {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds (0x38 bytes: the value and its display data).  src: PC_PDB_2019 (class name);
// size src: reasoned (BSTSmallArrayHeapAllocator<0x118> holds five)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::BSGFxObject  // src: PC_PDB_2019 (bound name)
    BSGFxObject(const Scaleform::GFx::Value& value);
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
    // BSGFxObject::GetMemberFloat  // src: PC_PDB_2019 0x1420f1020
    float GetMemberFloat(const char* name) const;
    // BSGFxObject::GetParentMovie  // src: PC_PDB_2019 (bound name)
    Scaleform::GFx::Movie& GetParentMovie();
    // BSGFxObject::Invoke  src: PC_PDB_2019 (bound name)
    bool Invoke(const char* name, Scaleform::GFx::Value* result, const Scaleform::GFx::Value* args, uint32_t argCount);

    uint8_t displayData[0x18];
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // How a display object is created inside its parent.  src: PC_PDB_2019 (struct name); size src: reasoned
    struct DisplayObjectInit {
        uint8_t pad00[0x110];
    };

    // BSGFxDisplayObject::BSGFxDisplayObject  src: PC_PDB_2019 (bound name)
    BSGFxDisplayObject(const Scaleform::GFx::Value& value);
    virtual ~BSGFxDisplayObject();
    // BSGFxDisplayObject::SetText  src: PC_PDB_2019 (bound name)
    bool SetText(const char* text);
    uint8_t pad40[0x10];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// The HUD colours.  src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
    kPlayerSetColor = 3,
    kPowerArmorColorOnly = 4,
    kWarningColor = 5,
    kAltWarningColor = 6,
    kCustomColor = 7,
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    template <class U>
    uint32_t Add(const U& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    // src: PC_PDB_2019 (bound name)
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const BSGFxDisplayObject::DisplayObjectInit& init);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    // BSGFxShaderFXTarget::CreateAndSetFiltersToHUD  src: PC_PDB_2019 (bound name)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// The HUD modes a HUD part shows in.  src: PC_PDB_2019 (struct name)
struct HUDModeInitParams;

// One part of the HUD.  src: PC_PDB_2019 (class name); size src: reasoned (the first member of each part at +0xF8)
class HUDComponentBase : public BSGFxShaderFXTarget {
public:
    // HUDComponentBase::HUDComponentBase  // src: PC_PDB_2019 0x140a22a70
    HUDComponentBase(const Scaleform::GFx::Value& value, const char* name, const HUDModeInitParams& params);

protected:
    // HUDComponentBase::SetDisplayWarningColor  src: PC_PDB_2019 (bound name)
    void SetDisplayWarningColor(bool warning);

public:

    uint8_t padB0[0x48];
};

// The HUD modes of each HUD part.  src: PC_PDB_2019 (namespace name)
namespace nsHUDModes {
    // src: PC_PDB_2019 (bound names)
    const HUDModeInitParams& QActionPointsMeterModesA();
}
// nsHUDModes::QExperienceMeterModesA  src: PC_PDB_2019 0x140a4f7e0
const HUDModeInitParams& FUN_140a4f7e0();
// nsHUDModes::QQuestUpdateModesA  src: PC_PDB_2019 0x140a4fa40
const HUDModeInitParams& FUN_140a4fa40();

// A sink that keeps the last value of an event.  src: PC_PDB_2019 (class name); size src: reasoned (0x18 between
// the sinks)
template <class Event>
class BSTValueEventSink {
public:
    // BSTValueEventSink::BSTValueEventSink  src: PC_PDB_2019 (bound name)
    BSTValueEventSink();

    uint8_t pad00[0x18];
};

// nsHUDModes::QExplosiveAmmoTextModesA  src: PC_PDB_2019 0x140a4f860
const HUDModeInitParams& FUN_140a4f860();

// The explosive ammo counter's data.  src: PC_PDB_2019 (struct name)
struct HUDExplosiveAmmoCounterData;

// The sinks of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    // BSTEventSource::RegisterSink  src: PC_PDB_2019 (bound name)
    void RegisterSink(BSTEventSink<Event>* sink);
};

// Global events: one source for each event type.  src: PC_PDB_2019 (class name); layout src: RTTI (the KillSDM
// source at +0x10)
class BSTGlobalEvent {
public:
    // The source of one event type, made the first time a sink registers.  src: PC_PDB_2019 (class name); layout
    // src: RTTI (the event source at +0x10)
    template <class Event>
    class EventSource {
    public:
        // src: PC_PDB_2019 (bound name)
        EventSource(void* killSDMSource);

        uint8_t pad00[0x10];
        BSTEventSource<Event> source;   // +10
    };

    // Adds a sink to the global source of its event type, making the source first if needed.  src: PC_PDB_2019
    // (class name, template)
    template <class Event>
    static void RegisterSink(BSTEventSink<Event>* sink);

    virtual ~BSTGlobalEvent();
    uint8_t pad08[0x8];
    uint8_t killSDMSource[0x58];   // +10
};

// The global event singleton.  src: reasoned
extern BSTGlobalEvent* DAT_1458cec18;
// The source of HUDExplosiveAmmoCounterData events, and the static buffer it is made in.  src: reasoned
extern BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>* DAT_145a60558;
extern uint64_t DAT_145a605a0[13];

template <>
inline void BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(BSTEventSink<HUDExplosiveAmmoCounterData>* sink)
{
    if (!DAT_145a60558) {
        DAT_145a60558 = new (DAT_145a605a0) EventSource<HUDExplosiveAmmoCounterData>(DAT_1458cec18->killSDMSource);
    }
    DAT_145a60558->source.RegisterSink(sink);
}

// The kind of explosive the counter shows.  src: PC_PDB_2019 (enum name)
enum ExplosiveAmmoType {};

// The HUD's counter for the selected explosive.  src: PC_PDB_2019 (class name, layout)
class HUDExplosiveAmmoCounter : public HUDComponentBase, public BSTEventSink<HUDExplosiveAmmoCounterData> {
public:
    HUDExplosiveAmmoCounter(const Scaleform::GFx::Value& value, const char* name);
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);
    BSEventNotifyControl ProcessEvent(const HUDExplosiveAmmoCounterData& event, BSTEventSource<HUDExplosiveAmmoCounterData>* source);

    uint32_t ExplosiveCount;               // +100
    ExplosiveAmmoType ExplosiveType;       // +104
    bool ShowCount;                        // +108
    BSGFxDisplayObject AvailableCount_tf;  // +110
    BSGFxDisplayObject TypeIcon_mc;        // +160
};

// Builds the counter's text and icon and registers it for the counter's data.  src: PC_PDB_2019 0x140a0eae0
HUDExplosiveAmmoCounter::HUDExplosiveAmmoCounter(const Scaleform::GFx::Value& arFlashObject, const char* apMemberName)
    : HUDComponentBase(arFlashObject, apMemberName, FUN_140a4f860()),
      ExplosiveCount((uint32_t)-1),
      ExplosiveType(static_cast<ExplosiveAmmoType>(1)),
      ShowCount(false),
      AvailableCount_tf(*GetChildElement(this, GFxValue(), "AvailableCount_tf")),
      TypeIcon_mc(*GetChildElement(this, GFxValue(), "TypeIcon_mc"))
{
    BSTGlobalEvent::RegisterSink<HUDExplosiveAmmoCounterData>(this);
}
}   // namespace f4m_140a0eae0
