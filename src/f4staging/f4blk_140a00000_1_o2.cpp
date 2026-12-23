// src/f4staging/f4blk_140a00000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x140a010f0
namespace f4m_140a010f0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct CompanionMenuEnabled;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<CompanionMenuEnabled >* g_145a60070;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<CompanionMenuEnabled >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a60070) {
        g_145a60070->~EventSource();
        g_145a60070 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a010f0

// @f4 0x140a011b0
namespace f4m_140a011b0 {
void FUN_140a011b0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a011b0

// @f4 0x140a01280
namespace f4m_140a01280 {
struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        const long count = lockCount;
        const long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

void FUN_1400244d0(SpinLock* lock, uint32_t spins);

struct LockScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Unlock();
    }
};

struct CachedByte
{
    const void* dispatch;
    uint8_t value;
    bool initialized;
    SpinLock lock;

    bool FUN_140a01280(const uint8_t& incoming);
};

void FUN_140a00c10(CachedByte* value);

bool CachedByte::FUN_140a01280(const uint8_t& incoming)
{
    LockScope scope;
    scope.Enter(&lock);
    const uint32_t unchanged = initialized && value == incoming ? 1u : 0u;
    const bool changed = !static_cast<uint8_t>(unchanged);
    if (changed)
    {
        value = incoming;
        if (!initialized)
            initialized = true;
        FUN_140a00c10(this);
    }
    scope.Leave();
    return changed;
}
}   // namespace f4m_140a01280

// @f4 0x140a013e0
namespace f4m_140a013e0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned __int64 ub0;
	unsigned int ub8;
	char padbc[0x14];
	unsigned short ud0;
};
extern void* DAT_142d13268[];
void FUN_1420f1770(Object* apThis);
extern void* DAT_142d13280[];

Object* FUN_140a013e0(Object* apThis)
{
	FUN_1420f1770(apThis);
	apThis->pVtable = DAT_142d13268;
	apThis->pVtable50 = DAT_142d13280;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_140a013e0

// @f4 0x140a01510
namespace f4m_140a01510 {
// src: reasoned name. An object with an active flag at +0xd0 and a requested state at +0xd1.
class SwitchedObject {
public:
    void FUN_140b04cd0();  // switches on
    void FUN_140b04d30();  // switches off
    void FUN_140a01510(bool on);

    char unk00[0xd0];
    bool active;     // d0
    bool requested;  // d1
};

// Records the requested state and, while active, switches on or off accordingly.
void SwitchedObject::FUN_140a01510(bool on)
{
    requested = on;
    if (active) {
        if (on) {
            FUN_140b04cd0();
        } else {
            FUN_140b04d30();
        }
    }
}
}   // namespace f4m_140a01510

// @f4 0x140a01540
namespace f4m_140a01540 {
// src: reasoned name. What arrives: a value at +0x20.
struct ArrivedEvent {
    char unk00[0x20];
    void* value;  // 20
};

// src: reasoned name. An object with a part at +0xb0 and a mode byte at +0xd1.
struct TwoWayUpdater {
    char unk00[0xb0];
    char part[0x21];  // B0
    bool alternate;   // D1
};

void FUN_140a01aa0(void* part, void* value);  // updates the part
void FUN_140b04cd0(TwoWayUpdater* updater);   // the alternate step
void FUN_140b04d30(TwoWayUpdater* updater);   // the normal step

// src: reasoned name. Updates the part with the event's value, then runs the alternate or the normal step.
void FUN_140a01540(TwoWayUpdater* updater, const ArrivedEvent* event)
{
    FUN_140a01aa0(updater->part, event->value);
    if (updater->alternate) {
        FUN_140b04cd0(updater);
    } else {
        FUN_140b04d30(updater);
    }
}
}   // namespace f4m_140a01540

// @f4 0x140a01590
namespace f4m_140a01590 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a01590(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a01590

// @f4 0x140a01610
namespace f4m_140a01610 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a01610(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a01610

// @f4 0x140a016a0
namespace f4m_140a016a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a016a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a016a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a016a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140a016a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a016a0(void* context, Entry140a016a0** item)
{
    EntryManager140a016a0* manager = DAT_1438ccfd0;
    Entry140a016a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a016a0

// @f4 0x140a016f0
namespace f4m_140a016f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140a016f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a016f0

// @f4 0x140a01770
namespace f4m_140a01770 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140a01770(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a01770

// @f4 0x140a01790
namespace f4m_140a01790 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_140a01790(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a01790

// @f4 0x140a017c0
namespace f4m_140a017c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140a017c0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a017c0

// @f4 0x140a01950
namespace f4m_140a01950 {
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
    uint64_t extra;
};

class UsesBSGFXFunctionHandler
{
public:
    void* handlers[5];
};

class ButtonHintBar : public BSGFxShaderFXTarget, public UsesBSGFXFunctionHandler
{
public:
};

typedef void (ButtonHintBar::*ButtonHintBarCallback)(const void* params);

extern const void* DAT_142d132b8[];

void* FUN_1420f0490(void* self, UsesBSGFXFunctionHandler* handler, const char* name, void* target);

struct ButtonHintBarFunction
{
    const void* const* vtable;
    void* handler;
    void* name;
    void* owner;
    ButtonHintBarCallback callback;
    ButtonHintBar* object;
};

// Constructor of BSTFunction<ButtonHintBar>: builds the BSGFxFunctionBase part, then stores the bound
// member function and its object.
ButtonHintBarFunction* BSTFunction_ButtonHintBar(ButtonHintBarFunction* self, ButtonHintBar* bar, const ButtonHintBarCallback& method, const char* functionName, void* target)  // src: RTTI
{
    FUN_1420f0490(self, bar, functionName, target);
    self->vtable = DAT_142d132b8;
    self->callback = method;
    self->object = bar;
    return self;
}
}   // namespace f4m_140a01950

// @f4 0x140a01a10
namespace f4m_140a01a10 {
struct GFxValue;
struct ObjectInterface { void FUN_1420b9c80(GFxValue*, void*); };
struct GFxValue {
    ObjectInterface* objectInterface; unsigned int type; char pad[4]; void* data;
    void Release() {
        if (static_cast<unsigned char>(type >> 6) & 1) {
            objectInterface->FUN_1420b9c80(this, data);
            objectInterface = 0;
        }
        type = 0;
    }
};
struct Menu {
    char pad[0xb0]; GFxValue value;
    void FUN_1420f16d0();
    void FUN_140a01a10();
};
void Menu::FUN_140a01a10() {
    value.Release();
    FUN_1420f16d0();
}
}   // namespace f4m_140a01a10

// @f4 0x140a01a60
namespace f4m_140a01a60 {
void FUN_1420b9c80(void* manager, void* value, void* data);  // releases a managed value

// src: reasoned name (a Scaleform GFx::Value-like holder: its manager, a type word and its data). The type's bit 6
// marks a managed value.
struct ManagedValue {
    void* manager;  // 00
    uint32_t type;  // 08
    char unk0C[4];
    void* data;     // 10

    bool IsManaged() const { return (type >> 6) & 1; }
};

// src: reasoned name. Releases the value if it is managed, then makes it undefined.
void FUN_140a01a60(ManagedValue* value)
{
    if (value->IsManaged()) {
        FUN_1420b9c80(value->manager, value, value->data);
        value->manager = 0;
    }
    value->type = 0;
}
}   // namespace f4m_140a01a60

// @f4 0x140a01aa0
namespace f4m_140a01aa0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    // Scaleform::GFx::Value::operator=  // src: modding community (Buffout 4 PDB)
    Value& FUN_140a01aa0(const Value& src);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// Copies a value; a managed value takes a reference.  src: modding community (Buffout 4 PDB)
Scaleform::GFx::Value& Scaleform::GFx::Value::FUN_140a01aa0(const Value& src)
{
    if (this != &src) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = src.Type;
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    return *this;
}
}   // namespace f4m_140a01aa0

// @f4 0x140a01b30
namespace f4m_140a01b30 {
extern const void* const DAT_142d132b8[];
void FUN_1420f0560(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintBar; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintBar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d132b8;
    FUN_1420f0560(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a01b30

// @f4 0x140a01b90
namespace f4m_140a01b90 {
struct Object_140a04fa0;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct SubObject_140a01b90
{
    void* unk00;     
    uint32_t flags;  
    uint32_t unk0c;  
    void* unk10;     
};

struct Object_140a01b90
{
    uint64_t unk000; 
    uint64_t unk008; 
    uint64_t unk010; 
    uint64_t unk018; 
    uint64_t unk020; 
    uint64_t unk028; 
    uint64_t unk030; 
    uint64_t unk038; 
    uint64_t unk040; 
    uint64_t unk048; 
    uint64_t unk050; 
    uint64_t unk058; 
    uint64_t unk060; 
    uint64_t unk068; 
    uint64_t unk070; 
    uint64_t unk078; 
    uint64_t unk080; 
    uint64_t unk088; 
    uint64_t unk090; 
    uint64_t unk098; 
    uint64_t unk0A0; 
    uint64_t unk0A8; 
    SubObject_140a01b90 subobject; 
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, Object_140a01b90* object, int mode);
void FUN_1420b9c80(void* target, SubObject_140a01b90* sub, void* context);
void FUN_1420f16d0(Object_140a04fa0*);

void* FUN_140a01b90(Object_140a01b90* object, uint32_t flags)
{
    SubObject_140a01b90* sub = &object->subobject;
    uint32_t state = sub->flags;

    if (((uint8_t)(state >> 6) & 1) != 0)
    {
        FUN_1420b9c80(sub->unk00, sub, sub->unk10);
        sub->unk00 = 0;
    }

    sub->flags = 0;
    FUN_1420f16d0((Object_140a04fa0*)object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140a01b90

// @f4 0x140a01c50
namespace f4m_140a01c50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a01c50(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a01c50

// @f4 0x140a01ca0
namespace f4m_140a01ca0 {
// src: reasoned name. A bound member call: the function at +0x20, the object at +0x30 and its adjustment at +0x28.
struct BoundMemberCall {
    char unk00[0x20];
    void (*function)(void* object);  // 20
    int32_t adjustment;              // 28
    char unk2C[4];                   // 2C
    char* object;                    // 30
};

// src: reasoned name (one instance of a delegate template). Calls the bound function on the adjusted object.
void FUN_140a01ca0(BoundMemberCall* call)
{
    call->function(call->object + call->adjustment);
}
}   // namespace f4m_140a01ca0

// @f4 0x140a01cb0
namespace f4m_140a01cb0 {
struct Object_140a01cb0
{
    uint32_t FUN_140a01cb0() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 6; // 0x08
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_140a01cb0::FUN_140a01cb0() const
{
    return flag;
}
}   // namespace f4m_140a01cb0

// @f4 0x140a01cc0
namespace f4m_140a01cc0 {
// src: reasoned name. An object with a uint8_t field at +0xd1.
struct FieldHolder_u8_d1 {
    char unk00[0xd1];
    uint8_t field;  // d1
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a01cc0(const FieldHolder_u8_d1* holder)
{
    return holder->field;
}
}   // namespace f4m_140a01cc0

// @f4 0x140a01cd0
namespace f4m_140a01cd0 {
// src: reasoned name. The fields this function touches.
struct Record_140a01cd0 {
    void* handle;  // 0
    char unk8[0x8];
    void* context;  // 10
};

void FUN_1420b9c80(void* handle, Record_140a01cd0* record, void* context);  // closes the handle

// src: reasoned name. Closes the handle with the record and its context, then forgets it.
void FUN_140a01cd0(Record_140a01cd0* record)
{
    FUN_1420b9c80(record->handle, record, record->context);
    record->handle = 0;
}
}   // namespace f4m_140a01cd0

// @f4 0x140a01e60
namespace f4m_140a01e60 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern "C" void* DAT_142d13320;
extern "C" void* DAT_142d13308;
extern "C" void* DAT_145a600f8;
extern "C" void* DAT_1458cd0a0;
extern "C" void* DAT_145a600f0;
extern "C" void FUN_140a02c50(void* source, void* sink);
extern "C" void* FUN_140ae5ca0(void* name);
extern "C" void FUN_140ae5ad0(void* renderer);
extern "C" bool FUN_141b6e100(void* entry);
extern "C" void FUN_14000e6f0(void* queue, void* entry);
extern "C" void FUN_141b41e60(void* str);

// src: PC_PDB_2019 0x140a02f50
struct FlatScreenModel
{
    ~FlatScreenModel();
};

// src: PC_PDB_2019 0x140a01e60
FlatScreenModel::~FlatScreenModel()
{
    *(void**)this = &DAT_142d13320;

    void* source = DAT_145a600f8;
    if (source)
        FUN_140a02c50((char*)source + 0x10, this);

    void* name = (char*)this + 0x10;
    void* renderer = FUN_140ae5ca0(name);
    if (renderer)
        FUN_140ae5ad0(renderer);

    void* entry = *(void**)((char*)this + 0x18);
    if (entry) {
        void* db = DAT_1458cd0a0;
        if (FUN_141b6e100(entry)) {
            uint32_t current = *(uint32_t*)((char*)db + 0x8b700);
            const uint32_t* pCurrent = &current;
            const uint32_t& previous = *pCurrent + 0x1ff;
            void* queue = (char*)db + 0x88700 + (size_t)(previous % 0x200) * 24;
            FUN_14000e6f0(queue, entry);
        }
    }

    FUN_141b41e60(name);
    *(void**)this = &DAT_142d13308;
    DAT_145a600f0 = 0;
}
}   // namespace f4m_140a01e60

// @f4 0x140a01f30
namespace f4m_140a01f30 {
// A named render target of the interface (enabled flag at +0x4c).
class UIRenderTarget
{
public:
    char m_pad[0x4c];
    bool enabled;  // +0x4c
};

class UI;

UIRenderTarget* FUN_140ae5ca0(const BSFixedString& name);
bool FUN_142043830(UI* ui, const BSFixedString& menuName);
void FUN_140ae5bc0(UIRenderTarget* target, bool flag);
void FUN_140ae5c10(UIRenderTarget* target);

extern UI* DAT_1458d0898;

// src: RTTI (FlatScreenModel vtable, slot 1)
class FlatScreenModel
{
public:
    int ProcessEvent(const void* event, void* source);

    char m_pad[0x10];
    BSFixedString menuName;  // +0x10
};

// src: reasoned name (event sink slot). Turns the menu's render target on or off to follow whether the menu is open.
int FlatScreenModel::ProcessEvent(const void* event, void* source)
{
    UIRenderTarget* target = FUN_140ae5ca0(menuName);
    if (target)
    {
        bool open = FUN_142043830(DAT_1458d0898, menuName);
        if (open != target->enabled)
        {
            if (open)
                FUN_140ae5bc0(target, false);
            else
                FUN_140ae5c10(target);
        }
    }
    return 0;
}
}   // namespace f4m_140a01f30

// @f4 0x140a01fb0
namespace f4m_140a01fb0 {
class NiNode;

// src: modding community (NiPoint3)
struct NiPoint3
{
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// src: RTTI (NiAVObject); layout src: modding community. Only the members used here are named.
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void    DeleteThis();
    virtual void    Unk02();
    virtual void    Unk03();
    virtual NiNode* IsNode();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0)
            DeleteThis();
    }

    volatile long refCount;     // 0x08
    uint8_t       unk0C[0x54];
    NiPoint3      translate;    // 0x60, local translation
};

// src: RTTI (NiNode)
class NiNode : public NiAVObject
{
};

// src: modding community (NiUpdateData)
struct NiUpdateData
{
    NiUpdateData() : time(0.0f), camera(NULL), unk10(NULL), flags(0) {}

    float    time;
    void*    camera;
    void*    unk10;
    uint32_t flags;
};

void FUN_141ba3be0(NiAVObject* object, NiUpdateData* data); // updates the object's world data

struct AttachedEffect
{
    uint8_t unk00[0x53];
    bool    unk53;
};

// Holds the attached effect; its layout is not known yet.
struct EffectSlot
{
    uint64_t unk00;
};

AttachedEffect* FUN_140ae5ca0(EffectSlot* slot);
void            FUN_140ae5ec0(AttachedEffect* effect, NiNode* target);
void            FUN_140ae6420(AttachedEffect* effect, uint32_t unk1, uint32_t unk2, const char* name);
void            FUN_140ae6350(AttachedEffect* effect, const char* first, const char* second);
void            FUN_140ae6470(AttachedEffect* effect, uint32_t unk);
void            FUN_140ae5eb0(AttachedEffect* effect, bool unk);
void            FUN_140ae63d0(AttachedEffect* effect, uint32_t unk);

// Setting values (the value fields of consecutive game settings).
extern float       DAT_14375abe8;
extern float       DAT_14375ac00;
extern float       DAT_14375ac18;
extern const char* DAT_14375abb8;
extern const char* DAT_14375abd0;
extern const char* DAT_14375aba0;

struct EffectRoot
{
    uint8_t     unk00[0x20];
    NiAVObject* object; // 0x20
};

struct EffectOwner
{
    void FUN_140a01fb0();

    uint8_t     unk00[0x10];
    EffectSlot  slot;  // 0x10
    EffectRoot* root;  // 0x18
};

// Positions the root node from the settings and configures the effect attached to it.
void EffectOwner::FUN_140a01fb0()
{
    NiNode* node = root->object->IsNode();
    if (node)
        node->IncRefCount();

    node->translate = NiPoint3(DAT_14375abe8, DAT_14375ac00, DAT_14375ac18);

    NiUpdateData updateData;
    FUN_141ba3be0(node, &updateData);

    AttachedEffect* effect = FUN_140ae5ca0(&slot);
    FUN_140ae5ec0(effect, node);
    FUN_140ae6420(effect, 2, 0, DAT_14375abb8);
    FUN_140ae6350(effect, DAT_14375aba0, DAT_14375abd0);
    FUN_140ae6470(effect, 2);
    effect->unk53 = true;
    FUN_140ae5eb0(effect, false);
    FUN_140ae63d0(effect, 1);

    node->DecRefCount();
}
}   // namespace f4m_140a01fb0
