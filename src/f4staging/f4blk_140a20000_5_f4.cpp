// src/f4staging/f4blk_140a20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <type_traits>

// @f4 0x140a25080
namespace f4m_140a25080 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDRolloverIsCrime;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* DAT_145a60d40;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDRolloverIsCrime> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDRolloverIsCrime> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60d40 = static_cast<BSTGlobalEvent::EventSource<HUDRolloverIsCrime>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDRolloverIsCrime>::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a25080

// @f4 0x140a25130
namespace f4m_140a25130 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_14002f4c0(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDRolloverIsCrime;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >* DAT_145a60d48;

struct EventSinkArray {
    EventSinkArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDRolloverIsCrime> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    DAT_145a60d48 = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverIsCrime> >::EventSource(void* manager) {
    FUN_14002f4c0(manager, this);
}
}   // namespace f4m_140a25130

// @f4 0x140a25210
namespace f4m_140a25210 {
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

    virtual ~BSGFxDisplayObject();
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

    uint8_t padB0[0x48];
};

// The HUD's crosshair.  src: PC_PDB_2019 (class name)
class HUDCrosshair {
public:
    // The crosshair's movie clip.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
    class FXCrosshairBase : public BSGFxShaderFXTarget {
    public:
        // The crosshair's ticks.  src: PC_PDB_2019 (class name); size src: reasoned (the next member at +0x420)
        class FXCrosshairTicks : public BSGFxShaderFXTarget {
        public:
            // src: PC_PDB_2019 (bound name)
            FXCrosshairTicks(const GFxValue& value);

            uint8_t padB0[0x2c0];
        };

        FXCrosshairBase(const Scaleform::GFx::Value& value);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        FXCrosshairTicks CrosshairTicks_mc;          // +0B0
        BSGFxShaderFXTarget CrosshairClips_mc;       // +420
    };
};

// Builds the crosshair's ticks and clips and registers them for the shader effects.  src: PC_PDB_2019 0x140a25210
HUDCrosshair::FXCrosshairBase::FXCrosshairBase(const Scaleform::GFx::Value& arValue)
    : BSGFxShaderFXTarget(arValue),
      CrosshairTicks_mc(*GetChildElement(this, GFxValue(), "CrosshairTicks_mc")),
      CrosshairClips_mc(*GetChildElement(this, GFxValue(), "CrosshairClips_mc"))
{
    shaderFXObjects.Add(&CrosshairTicks_mc);
    shaderFXObjects.Add(&CrosshairClips_mc);
}
}   // namespace f4m_140a25210

// @f4 0x140a25370
namespace f4m_140a25370 {
class GFxObjectInterface;

class GFxValue {
public:
    GFxValue() throw() {}
    ~GFxValue() throw();
    GFxValue& Storage() throw() { return *this; }

private:
    GFxObjectInterface* interface;
    uint32_t type;
    bool IsManaged() const { return (type >> 6) & 1; }
    void* object;
};

void FUN_1420b9c80(GFxObjectInterface*, GFxValue*, void*) throw();

inline GFxValue::~GFxValue() throw() {
    if (IsManaged())
        FUN_1420b9c80(interface, this, object);
}

GFxValue* FUN_1420f0dc0(GFxValue*, GFxValue&, const char*) throw();

class __declspec(novtable) BSGFxDisplayObject {
public:
    virtual void UpdateDisplay() = 0;
protected:
    GFxValue value;
    unsigned char displayState[0x30];
};

struct ApplyColorUpdateEvent;

template <class Event>
class __declspec(novtable) BSTEventSink {
public:
    virtual void ProcessEvent() = 0;
};

class BSGFxShaderFXTarget_FUN_1420f1770;

struct DisplayChildren {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase entries;

    void Add(BSGFxShaderFXTarget_FUN_1420f1770* display) {
        const uint32_t capacity = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocate(&allocator);
        const uint32_t index = entries.AddUninitialized(allocate, capacity, sizeof(display));
        BSGFxShaderFXTarget_FUN_1420f1770** data =
            static_cast<BSGFxShaderFXTarget_FUN_1420f1770**>(allocator.data);
        BSGFxShaderFXTarget_FUN_1420f1770** slot = data + index;
        if (slot)
            *slot = display;
    }
};

class __declspec(novtable) BSGFxShaderFXTarget_FUN_1420f1770
    : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    BSGFxShaderFXTarget_FUN_1420f1770(const GFxValue&) throw();

    virtual void UpdateDisplay();
    virtual void ProcessEvent();

protected:
    unsigned char effects[0x38];
    DisplayChildren children;
    void* effectOwner;
};


extern const char DAT_142d15058[];

namespace HUDCrosshair { namespace FXCrosshairBase {
class FXCrosshairTicks : public BSGFxShaderFXTarget_FUN_1420f1770 { // src: named vtables
public:
    FXCrosshairTicks(const GFxValue& parent);
    virtual void UpdateDisplay();
    virtual void ProcessEvent();

private:
    BSGFxShaderFXTarget_FUN_1420f1770 up;
    BSGFxShaderFXTarget_FUN_1420f1770 down;
    BSGFxShaderFXTarget_FUN_1420f1770 left;
    BSGFxShaderFXTarget_FUN_1420f1770 right;
};

FXCrosshairTicks::FXCrosshairTicks(const GFxValue& parent)
    : BSGFxShaderFXTarget_FUN_1420f1770(parent),
      up(*FUN_1420f0dc0(&value, GFxValue().Storage(), DAT_142d15058)),
      down(*FUN_1420f0dc0(&value, GFxValue().Storage(), "Down")),
      left(*FUN_1420f0dc0(&value, GFxValue().Storage(), "Left")),
      right(*FUN_1420f0dc0(&value, GFxValue().Storage(), "Right")) {
    children.Add(&up);
    children.Add(&down);
    children.Add(&left);
    children.Add(&right);
}
}
}
}   // namespace f4m_140a25370

// @f4 0x140a258c0
namespace f4m_140a258c0 {
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();

    char pad08[0xa8];
};

struct CrosshairArms
{
    BSGFxShaderFXTarget first;
    BSGFxShaderFXTarget second;
    BSGFxShaderFXTarget third;
};

class HUDCrosshair
{
public:
    class __declspec(novtable) FXCrosshairBase : public BSGFxShaderFXTarget
    {
    public:
        virtual ~FXCrosshairBase();

        CrosshairArms armsA;
        CrosshairArms armsB;
    };
};

// src: PC_PDB_2019 0x140a258c0
HUDCrosshair::FXCrosshairBase::~FXCrosshairBase()
{
}
}   // namespace f4m_140a258c0

// @f4 0x140a25980
namespace f4m_140a25980 {
class BSFixedStringCS {const char* data;public:~BSFixedStringCS();};
template<class T>class BSTOptional {
    typename std::aligned_storage<sizeof(T),__alignof(T)>::type storage;
    bool initialized;
public:~BSTOptional(){if(initialized){reinterpret_cast<T*>(&storage)->~T();initialized=false;}}
};
template<class T>class BSTValueEvent {public:typedef T Value;private:BSTOptional<T> OptionalValue;};
enum CrosshairMode { UnknownCrosshairMode=0 };
class PlayerCrosshairModeEvent:public BSTValueEvent<CrosshairMode> {};
struct HUDRolloverIsCrime:public BSTValueEvent<bool> {};
template<class T>class BSTEventSink {public:virtual ~BSTEventSink(){}};
template<class T>class BSTEventSource {public:void UnregisterSink(BSTEventSink<T>*);};
namespace BSTGlobalEvent {template<class T>class EventSource {unsigned char base[16];public:BSTEventSource<T> source;};}
extern BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>* DAT_145a60580;
extern BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* DAT_145a60d40;
template<class T>BSTGlobalEvent::EventSource<T>* GlobalSource();
template<>inline BSTGlobalEvent::EventSource<PlayerCrosshairModeEvent>* GlobalSource<PlayerCrosshairModeEvent>(){return DAT_145a60580;}
template<>inline BSTGlobalEvent::EventSource<HUDRolloverIsCrime>* GlobalSource<HUDRolloverIsCrime>(){return DAT_145a60d40;}
template<class T>class BSTValueEventSink:public BSTEventSink<T> {
public:
    struct BSTEventValueData {BSTOptional<typename T::Value> OptionalValue;bool EventReceived;} EventDataStruct;
    BSSpinLock DataLock;
    virtual ~BSTValueEventSink(){BSTGlobalEvent::EventSource<T>* source=GlobalSource<T>();if(source)source->source.UnregisterSink(this);}
};
struct ApplyColorUpdateEvent;
class BSGFxDisplayObject {unsigned char storage[72];public:virtual ~BSGFxDisplayObject();};
class BSGFxShaderFXTarget:public BSGFxDisplayObject,public BSTEventSink<ApplyColorUpdateEvent> {unsigned char storage[88];public:virtual ~BSGFxShaderFXTarget();};
class HUDComponentBase:public BSGFxShaderFXTarget {unsigned char storage[72];public:virtual ~HUDComponentBase();};
class NiPoint2 {public:float x,y;};
class HUDCrosshair:public HUDComponentBase {
public:
    class FXCrosshairBase:public BSGFxShaderFXTarget {
    public:
        class FXCrosshairTicks:public BSGFxShaderFXTarget {BSGFxShaderFXTarget Tick_Up_mc,Tick_Down_mc,Tick_Left_mc,Tick_Right_mc;};
        FXCrosshairTicks CrosshairTicks_mc;
        BSGFxShaderFXTarget CrosshairClips_mc;
        virtual ~FXCrosshairBase();
    };
private:
    FXCrosshairBase CrosshairBase_mc;
    BSTValueEventSink<PlayerCrosshairModeEvent> CrosshairModeEvent;
    BSTValueEventSink<HUDRolloverIsCrime> RolloverIsCrime;
    BSFixedStringCS CurrentReticleState;
    NiPoint2 TopLeft,BottomRight;
    float fScreenWidth,fMinRadius,fMaxRadius,fOldRadius,CrosshairAlphaPercent;
    bool CrosshairSettingEnabled;
public:virtual ~HUDCrosshair();
};
// src: PC_PDB_2019 0x140a25980
HUDCrosshair::~HUDCrosshair() {}
}   // namespace f4m_140a25980
