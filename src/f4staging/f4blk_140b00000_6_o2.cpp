// src/f4staging/f4blk_140b00000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"

// @f4 0x140b06030
namespace f4m_140b06030 {
struct Event_140b06030
{
    uint8_t  unk00[0x10];
    uint32_t type; // 0x10
};

struct Object_140b06030;
int FUN_14210ee50(Object_140b06030* object, const Event_140b06030* event);

struct Object_140b06030
{
    int FUN_140b06030(const Event_140b06030* event);

    uint8_t unk00[0x58];
    uint8_t flags; // 0x58
};

int Object_140b06030::FUN_140b06030(const Event_140b06030* event)
{
    switch (event->type)
    {
    case 1:
    case 3:
        return 0;
    case 5:
        if ((flags & 4) > 0)
        {
            FUN_14210ee50(this, event);
        }
        break;
    case 11:
        return FUN_14210ee50(this, event);
    }
    return 2;
}
}   // namespace f4m_140b06030

// @f4 0x140b062c0
namespace f4m_140b062c0 {
struct Owner_140b062c0;
void FUN_140b05de0(Owner_140b062c0* owner, void* data); // kind 0
void FUN_140b05ed0(Owner_140b062c0* owner, void* data); // kind 1


struct Event_140b062c0
{
    void*    data; // 0x00
    uint32_t kind; // 0x08
};

// The owner's event sink, embedded at 0xe0.
struct Sink_140b062c0
{
    int FUN_140b062c0(const Event_140b062c0* event);

    Owner_140b062c0* Owner() { return (Owner_140b062c0*)((char*)this - 0xe0); }
};

int Sink_140b062c0::FUN_140b062c0(const Event_140b062c0* event)
{
    switch (event->kind)
    {
    case 0:
        FUN_140b05de0(Owner(), event->data);
        break;
    case 1:
        FUN_140b05ed0(Owner(), event->data);
        break;
    }
    return 0;
}
}   // namespace f4m_140b062c0

// @f4 0x140b06320
namespace f4m_140b06320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b06320(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b06320

// @f4 0x140b063a0
namespace f4m_140b063a0 {
struct TrackedObject;
struct ObjectTracker;

// Singleton holding the tracker at 0x200.
struct TrackerOwner
{
    uint8_t pad000[0x200];
    uint8_t tracker[8];  // 0x200
};

extern TrackerOwner* DAT_1438ccfd8;

void FUN_140006840(void* tracker, TrackedObject* object, uint32_t value);

// Visitor that hands every object to the global tracker with a fixed value.
struct TrackObjectVisitor
{
    uint32_t value;

    bool FUN_140b063a0(TrackedObject* const& object);
};

// Tracks one object (if any); never stops the walk.
bool TrackObjectVisitor::FUN_140b063a0(TrackedObject* const& object)
{
    if (object)
        FUN_140006840(DAT_1438ccfd8->tracker, object, value);
    return false;
}
}   // namespace f4m_140b063a0

// @f4 0x140b06430
namespace f4m_140b06430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b06430(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140b06430

// @f4 0x140b06480
namespace f4m_140b06480 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140b06480(ManagedObject* const& object)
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
}   // namespace f4m_140b06480

// @f4 0x140b06500
namespace f4m_140b06500 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140b06500(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140b06500

// @f4 0x140b06520
namespace f4m_140b06520 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140b06520(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140b06520

// @f4 0x140b06550
namespace f4m_140b06550 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140b06550(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b06550

// @f4 0x140b065b0
namespace f4m_140b065b0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b065b0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140b065b0(PointerArray_140b065b0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b065b0

// @f4 0x140b06610
namespace f4m_140b06610 {
namespace Scaleform { namespace GFx {
class Value
{
public:
    void* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
class FunctionHandler { public: struct Params; };
} }

class BSFixedStringCS
{
public:
    void* pData;
};

extern char DAT_1438cc980;      // the memory manager
extern unsigned int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, unsigned int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSGFxObject
{
public:
    Scaleform::GFx::Value value;
};

class BSGFxFunctionBase;

class UsesBSGFXFunctionHandler : public BSTArrayHeapAllocator
{
public:
    template <class T>
    void AddFunction(T& arOwner, void (T::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&), const BSFixedStringCS& arFuncName);

    BSTArrayBase base;      // 0x10
};

class BSGFxFunctionBase
{
public:
    BSGFxFunctionBase(UsesBSGFXFunctionHandler& arOwner, const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashObject) throw();
    virtual void Call(void* params);

    char pad[0x18];
};

class ButtonHintData : public BSGFxObject, public UsesBSGFXFunctionHandler
{
public:
    char pad[0x78];
};

class ButtonHintDataWithClone : public ButtonHintData
{
public:
    void Dummy(const Scaleform::GFx::FunctionHandler::Params& params);
    ButtonHintData ClonedButton;
};

template <class T>
class BSTFunction : public BSGFxFunctionBase
{
public:
    typedef void (T::*Fn)(const Scaleform::GFx::FunctionHandler::Params&);

    BSTFunction(T* apOwner, Fn aFunc, const BSFixedStringCS& arFuncName)
        : BSGFxFunctionBase(*apOwner, arFuncName, apOwner->value), pFunc(aFunc), pOwner(apOwner)
    {
    }

    virtual void Call(void* params);

    static void* operator new(size_t size)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    Fn pFunc;       // 0x20
    T* pOwner;      // 0x30
};

// src: PC_PDB_2019 0x140b06610
template <>
void UsesBSGFXFunctionHandler::AddFunction<ButtonHintDataWithClone>(ButtonHintDataWithClone& arOwner,
    void (ButtonHintDataWithClone::*pMemberFunc)(const Scaleform::GFx::FunctionHandler::Params&),
    const BSFixedStringCS& arFuncName)
{
    BSGFxFunctionBase* pFunc;
    {
        pFunc = new BSTFunction<ButtonHintDataWithClone>(&arOwner, pMemberFunc, arFuncName);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), capacity, 8);
    if (index != 0xffffffff)
    {
        BSGFxFunctionBase** slot = (BSGFxFunctionBase**)data + index;
        if (slot)
            *slot = pFunc;
    }
}
}   // namespace f4m_140b06610

// @f4 0x140b06710
namespace f4m_140b06710 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

// First base of the hint data: 0x20 bytes with its own vtable.
struct HintPrimaryBase140b06710 {
    virtual void Unk00();
    uint8_t unk08[0x18];
};

// Second base of the hint at +0x20; the callback base keeps a pointer to it.
struct HintCallbackTarget140b06710 {
    uint64_t unk00;
};

// src: RTTI
class ButtonHintDataWithClone : public HintPrimaryBase140b06710, public HintCallbackTarget140b06710 {
};

// Shared part of every bound callback; built by its own constructor.
struct FunctionBase140b06710 {
    uint8_t unk08[0x18];
};

void FUN_1420f0490(void* function, HintCallbackTarget140b06710* target, void* arg1, void* arg2);

// A member function of an object, called back later.  src: RTTI (class key)
template <class T>
class BSTFunction : public FunctionBase140b06710 {
public:
    typedef void (T::*Method)();

    BSTFunction(T* object, Method method) : method(method), object(object) {}
    virtual void Invoke();

    Method method;
    T* object;
};

typedef BSTFunction<ButtonHintDataWithClone> HintFunction140b06710;

// Builds the shared part with its constructor, then the bound method on top of it.
inline HintFunction140b06710* ConstructHintFunction140b06710(void* memory, ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2)
{
    FUN_1420f0490(memory, hint, arg1, arg2);
    return new (memory) HintFunction140b06710(hint, method);
}

// Array of the hint's bound callbacks.
struct HintFunctionArray140b06710 : BSTArrayHeapAllocator, BSTArrayBase {
    // Appends one callback pointer.
    void PushBack(HintFunction140b06710* function)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(HintFunction140b06710*));
        if (index != 0xFFFFFFFF)
            new (static_cast<HintFunction140b06710**>(data) + index) HintFunction140b06710*(function);
    }

    void FUN_140b06710(ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2);
};

// Binds a method of the hint into a new callback and appends it to the array (a null entry when allocation fails).
void HintFunctionArray140b06710::FUN_140b06710(ButtonHintDataWithClone* hint, HintFunction140b06710::Method method, void* arg1, void* arg2)
{
    void* memory = FUN_141b0efd0(GetMemoryManager(), sizeof(HintFunction140b06710), 0, false);
    HintFunction140b06710* function = memory ? ConstructHintFunction140b06710(memory, hint, method, arg1, arg2) : 0;
    PushBack(function);
}
}   // namespace f4m_140b06710

// @f4 0x140b068b0
namespace f4m_140b068b0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140b068b0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b068b0

// @f4 0x140b06900
namespace f4m_140b06900 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140b06900(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140b06900

// @f4 0x140b06950
namespace f4m_140b06950 {
struct GlobalEventRegistry;
struct ButtonBarMenuUpdateEventSource
{
    ButtonBarMenuUpdateEventSource* FUN_140b07200(GlobalEventRegistry* registry);
};

extern ButtonBarMenuUpdateEventSource* DAT_145a67030;
extern ButtonBarMenuUpdateEventSource DAT_145a67040;

void FUN_140b06950(GlobalEventRegistry* registry)
{
    if (!DAT_145a67030)
        DAT_145a67030 = DAT_145a67040.FUN_140b07200(registry);
}
}   // namespace f4m_140b06950

// @f4 0x140b06980
namespace f4m_140b06980 {
extern unsigned char DAT_145a67040[];
extern void* DAT_145a67030;
void* FUN_140b07200(void*, void*);

void FUN_140b06980(void* apArg1)
{
    if (DAT_145a67030 == 0)
    {
        DAT_145a67030 = FUN_140b07200(DAT_145a67040, apArg1);
    }
}
}   // namespace f4m_140b06980

// @f4 0x140b069b0
namespace f4m_140b069b0 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTEventSink<ButtonBarMenuUpdateEvent>*>: tells whether two items are the same.
struct BSTEventSinkButtonBarMenuUpdateEventEqualFunctor {
    bool operator()(const BSTEventSinkButtonBarMenuUpdateEvent* a, const BSTEventSinkButtonBarMenuUpdateEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key, BSTEventSinkButtonBarMenuUpdateEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b069b0

// @f4 0x140b06a10
namespace f4m_140b06a10 {
struct BSTEventSinkButtonBarMenuUpdateEvent;  // BSTEventSink<ButtonBarMenuUpdateEvent>

// BSTArray<BSTEventSink<ButtonBarMenuUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkButtonBarMenuUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkButtonBarMenuUpdateEventPtrArray& array, BSTEventSinkButtonBarMenuUpdateEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkButtonBarMenuUpdateEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140b06a10

// @f4 0x140b06a70
namespace f4m_140b06a70 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a64360;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a649b0;
Owner* FUN_140a572d0(Pool* pool, Part* part);
void FUN_140b08450(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140b06a70(Item* item)
{
    if (!DAT_145a64360)
        DAT_145a64360 = FUN_140a572d0(&DAT_145a649b0, &DAT_1458cec18->part);
    FUN_140b08450(&DAT_145a64360->part, item);
}
}   // namespace f4m_140b06a70

// @f4 0x140b06ac0
namespace f4m_140b06ac0 {
struct Pool;
struct Item;

struct Part {
    char unknown000[1];
};

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* DAT_145a67030;
extern Owner* DAT_1458cec18;
extern Pool DAT_145a67040;
Owner* FUN_140b07200(Pool* pool, Part* part);
void FUN_140b08750(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void FUN_140b06ac0(Item* item)
{
    if (!DAT_145a67030)
        DAT_145a67030 = FUN_140b07200(&DAT_145a67040, &DAT_1458cec18->part);
    FUN_140b08750(&DAT_145a67030->part, item);
}
}   // namespace f4m_140b06ac0

// @f4 0x140b06b10
namespace f4m_140b06b10 {
struct BSTEventSink;

struct BSTEventSource {
    void RegisterSink(BSTEventSink* sink);
};

struct EventHolder {
    uint8_t header[0x10];
    BSTEventSource source;
};

extern EventHolder* DAT_145a67030;
extern EventHolder DAT_145a67040;
// The object whose member at +0x10 is handed to the holder when it is first created.
struct HolderOwner {
    uint8_t header[0x10];
    uint8_t member;
};

extern HolderOwner* DAT_1458cec18;

EventHolder* FUN_140b07200(EventHolder* holder, void* arg);

void FUN_140b06b10(BSTEventSink* sink)
{
    if (!DAT_145a67030) {
        DAT_145a67030 = FUN_140b07200(&DAT_145a67040, &DAT_1458cec18->member);
    }
    DAT_145a67030->source.RegisterSink(sink);
}
}   // namespace f4m_140b06b10

// @f4 0x140b06cd0
namespace f4m_140b06cd0 {
struct Object {
    virtual void* Destroy(unsigned int flags);
};

Object* FUN_1420f1890(void* memory, void* source, void* argument);
void* FUN_141b0efd0(void* heap, unsigned __int64 size, unsigned int alignment, bool flag);
void FUN_141b0f450(void* heap, void* state);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Constructs a new object from a source and stores it in a smart-pointer slot, releasing the old one.
void FUN_140b06cd0(Object** slot, char* source, void* argument)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    Object* created;
    if (memory) {
        if (source)
            source += 8;
        created = FUN_1420f1890(memory, source, argument);
    } else {
        created = 0;
    }
    void* self = &slot;
    if (slot != self) {
        if (created != *slot) {
            if (*slot)
                (*slot)->Destroy(1);
            *slot = created;
        }
    } else if (created) {
        created->Destroy(1);
    }
}
}   // namespace f4m_140b06cd0

// @f4 0x140b06f10
namespace f4m_140b06f10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b06f10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b06f10

// @f4 0x140b06f30
namespace f4m_140b06f30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b06f30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b06f30

// @f4 0x140b06fb0
namespace f4m_140b06fb0 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140B06FB0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140B06FB0();
};

// Starts unlocked with empty lists.
LockedLists140B06FB0::LockedLists140B06FB0() : flag(false)
{
}
}   // namespace f4m_140b06fb0
