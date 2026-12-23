// src/f4staging/f4blk_1409e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1409e32a0
namespace f4m_1409e32a0 {
extern "C" void* DAT_142d115c0[];
extern "C" uint8_t* DAT_145a5f750;
extern "C" uint8_t* DAT_1458cec18;
extern "C" uint8_t DAT_145a5f760[];
extern "C" uint8_t* FUN_1409e3310(void* guard, uint8_t* arg);
extern "C" void FUN_1409e4ab0(void* mgrPlus10, void* self);
extern "C" void FUN_1409e3e80(void* self);

struct LockFields_1409e32a0 {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
    LockFields_1409e32a0() : owningThread(0), lockCount(0) {}
};

struct PadBase_1409e32a0 {
    uint8_t pad00[0x38];
    uint8_t flag;
    PadBase_1409e32a0() { flag = 0; }
};

struct EventSink_1409e32a0 {
    void* vtbl;
    EventSink_1409e32a0() { vtbl = DAT_142d115c0; }
};

struct EventSource_1409e32a0 : EventSink_1409e32a0, PadBase_1409e32a0 {
    uint8_t pad_mid[0x7];
    LockFields_1409e32a0 lock;
    EventSource_1409e32a0();
};

// Constructs the 7_BSTValueEventSource_VViewCasterUpdateEvent_6B value event source and registers it with its manager.
// src: reasoned name
EventSource_1409e32a0::EventSource_1409e32a0()
{
    if (!DAT_145a5f750) {
        DAT_145a5f750 = FUN_1409e3310(DAT_145a5f760, DAT_1458cec18 + 0x10);
    }
    FUN_1409e4ab0(DAT_145a5f750 + 0x10, this);
    FUN_1409e3e80(this);
}
}   // namespace f4m_1409e32a0

// @f4 0x1409e3580
namespace f4m_1409e3580 {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409e3580();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::FUN_1409e3580()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409e3580

// @f4 0x1409e35c0
namespace f4m_1409e35c0 {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1409e35c0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkViewCasterUpdateEventPtrArray::FUN_1409e35c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1409e35c0

// @f4 0x1409e3630
namespace f4m_1409e3630 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_1409e3630();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_1409e3630()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1409e3630

// @f4 0x1409e36d0
namespace f4m_1409e36d0 {
extern "C" void FUN_141b10fc0(void *base);
extern "C" void FUN_141b11250(void *allocator);

struct ArrayStub
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ObjectStub
{
    void *unk00;
    ArrayStub first;
    ArrayStub second;
    ArrayStub third;

    // src: reasoned name - releases and reinitialises the three array members from last to first.
    void FUN_1409e36d0();
};

static void DestroyOne(ArrayStub *array)
{
    if (array->allocator.data != 0) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }

    FUN_141b10fc0(&array->base);
    FUN_141b11250(&array->allocator);
}

void ObjectStub::FUN_1409e36d0()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_1409e36d0

// @f4 0x1409e3860
namespace f4m_1409e3860 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x30];
	unsigned char u38;
	char pad39[0x7];
	unsigned char u40;
};

extern unsigned __int64 DAT_145a5f750;
extern void* DAT_142d115c0[];
extern void* DAT_142d115a8[];
void FUN_1409e4f40(unsigned __int64, Object*);
void FUN_1409e4060(Object*);

void FUN_1409e3860(Object* apThis)
{
	apThis->pVtable = DAT_142d115c0;
	unsigned __int64 v0 = DAT_145a5f750;
	if (v0)
	{
	FUN_1409e4f40(v0 + 0x10, apThis);
	}
	FUN_1409e4060(apThis);
	if (apThis->u40)
	{
	if (apThis->u38)
	{
	apThis->u38 = 0;
	}
	apThis->u40 = 0;
	}
	apThis->pVtable = DAT_142d115a8;
}
}   // namespace f4m_1409e3860

// @f4 0x1409e38c0
namespace f4m_1409e38c0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a5f750;

struct EventSource1409e38c0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_1409e38c0();
};
// BSTEventSource destructor.
void FUN_1409e3630(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38c0::FUN_1409e38c0()
{
    FUN_1409e3630(source);
    vftable = DAT_142c4b900;
    DAT_145a5f750 = NULL;
}
}   // namespace f4m_1409e38c0

// @f4 0x1409e38f0
namespace f4m_1409e38f0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a5f758;

struct EventSource1409e38f0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_1409e38f0();
};
// BSTEventSource destructor.
void FUN_1409e36d0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1409e38f0::FUN_1409e38f0()
{
    FUN_1409e36d0(source);
    vftable = DAT_142c4b900;
    DAT_145a5f758 = NULL;
}
}   // namespace f4m_1409e38f0

// @f4 0x1409e3980
namespace f4m_1409e3980 {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void FUN_1409e3980(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace f4m_1409e3980

// @f4 0x1409e3a40
namespace f4m_1409e3a40 {
template <class T>
struct Optional
{
    T value;
    bool engaged;

    void Reset()
    {
        if (engaged)
            engaged = false;
    }

    Optional& operator=(const Optional& other)
    {
        if (&other != this)
        {
            if (other.engaged)
            {
                if (engaged)
                {
                    value = other.value;
                }
                else
                {
                    value = other.value;
                    engaged = true;
                }
            }
            else
            {
                Reset();
            }
        }
        return *this;
    }
};

struct SnapshotData
{
    float unk00;
    float unk04;
    float unk08;
    float unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
    uint32_t unk24;
    uint8_t unk28;
    Optional<uint32_t> unk2C;

    SnapshotData& FUN_1409e3a40(const SnapshotData& other);
};

SnapshotData& SnapshotData::FUN_1409e3a40(const SnapshotData& other)
{
    unk00 = other.unk00;
    unk04 = other.unk04;
    unk08 = other.unk08;
    unk0C = other.unk0C;
    unk10 = other.unk10;
    unk18 = other.unk18;
    unk20 = other.unk20;
    unk28 = other.unk28;
    unk2C = other.unk2C;
    return *this;
}
}   // namespace f4m_1409e3a40

// @f4 0x1409e3ab0
namespace f4m_1409e3ab0 {
class NiObject {
public:
    bool FUN_1409e3ab0(const NiObject* other);

    void* vtable;
};

bool NiObject::FUN_1409e3ab0(const NiObject* other)
{
    return vtable != other->vtable;
}
}   // namespace f4m_1409e3ab0

// @f4 0x1409e3ac0
namespace f4m_1409e3ac0 {
// FUN_1409e3ac0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1409e3ac0 {
    uint64_t* data;  // 00

    uint64_t* FUN_1409e3ac0(uint32_t a_index);
};

uint64_t* Object_1409e3ac0::FUN_1409e3ac0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1409e3ac0

// @f4 0x1409e3ad0
namespace f4m_1409e3ad0 {
// FUN_1409e3ad0: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_1409e3ad0 {
    uint64_t* data;  // 00

    uint64_t* FUN_1409e3ad0(uint32_t a_index);
};

uint64_t* Object_1409e3ad0::FUN_1409e3ad0(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_1409e3ad0

// @f4 0x1409e3ae0
namespace f4m_1409e3ae0 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* FUN_1409e3ae0(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace f4m_1409e3ae0

// @f4 0x1409e3af0
namespace f4m_1409e3af0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_1409e3af0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_1409e3af0

// @f4 0x1409e3b00
namespace f4m_1409e3b00 {
bool FUN_1409e3b00(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1409e3b00

// @f4 0x1409e3b10
namespace f4m_1409e3b10 {
bool FUN_1409e3b10(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_1409e3b10

// @f4 0x1409e3b20
namespace f4m_1409e3b20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d115a8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1409e3b20(void** self, uint32_t flags) {
    *self = DAT_142d115a8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409e3b20

// @f4 0x1409e3b70
namespace f4m_1409e3b70 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

class ViewCasterUpdateEvent;

struct EventSourceOwner
{
    uint8_t unk00[0x10];
    uint64_t sinkList;
};
extern EventSourceOwner* DAT_145a5f750;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* object, bool aligned);
void FUN_1409e4f40(void* sinkList, void* sink) throw();

template <class T>
class BSTValueRequestEvent
{
public:
    T* value;
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const T& event) = 0;
};

template <class T>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<T> >
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    bool hasPending;
    uint8_t unk39[7];
    bool hasValue;

    virtual ~BSTValueEventSource();
    virtual void ProcessEvent(const BSTValueRequestEvent<T>& event) {}
};

void FUN_1409e4060(void* source) throw();

template <class T>
BSTValueEventSource<T>::~BSTValueEventSource()
{
    if (DAT_145a5f750)
    {
        FUN_1409e4f40(&DAT_145a5f750->sinkList, this);
    }
    FUN_1409e4060(this);
    if (hasValue)
    {
        if (hasPending)
        {
            hasPending = false;
        }
        hasValue = false;
    }
}

BSTValueEventSource<ViewCasterUpdateEvent>* FUN_1409e3b70(BSTValueEventSource<ViewCasterUpdateEvent>* source, unsigned int flags)
{
    source->BSTValueEventSource<ViewCasterUpdateEvent>::~BSTValueEventSource();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, source, false);
    }
    return source;
}
}   // namespace f4m_1409e3b70

// @f4 0x1409e3c10
namespace f4m_1409e3c10 {
extern void* DAT_145a5f750;
extern const void* const DAT_142c4b900[];
void FUN_1409e3630(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventViewCasterUpdateEvent(void* object, uint32_t flags) {
    FUN_1409e3630(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a5f750 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409e3c10

// @f4 0x1409e3c80
namespace f4m_1409e3c80 {
extern void* DAT_145a5f758;
extern const void* const DAT_142c4b900[];
void FUN_1409e36d0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfViewCasterUpdateEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfViewCasterUpdateEvent(void* object, uint32_t flags) {
    FUN_1409e36d0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a5f758 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1409e3c80

// @f4 0x1409e3cf0
namespace f4m_1409e3cf0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. A heap object whose only non-trivial member is an optional value with its flag at +0x30.
struct OptionalHolderF30 {
    char unk00[0x30];
    bool present;  // 30
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Clears the optional's flag
// and returns the memory to the engine heap when bit 0 of flags is set.
OptionalHolderF30* FUN_1409e3cf0(OptionalHolderF30* holder, uint32_t flags)
{
    if (holder->present) {
        holder->present = false;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1409e3cf0

// @f4 0x1409e3d40
namespace f4m_1409e3d40 {
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a copy of the pointer at item to the end of the array and returns its index, or 0xFFFFFFFF when it could not grow.
uint32_t FUN_1409e3d40(PointerArray* array, void* const* item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *item;
        }
    }
    return index;
}
}   // namespace f4m_1409e3d40

// @f4 0x1409e3da0
namespace f4m_1409e3da0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1409e3da0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_1409e3da0

// @f4 0x1409e3e00
namespace f4m_1409e3e00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409e3e00(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409e3e00

// @f4 0x1409e3e40
namespace f4m_1409e3e40 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1409e3e40(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1409e3e40

// @f4 0x1409e3fc0
namespace f4m_1409e3fc0 {
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEvent;  // BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ViewCasterUpdateEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409e3fc0

// @f4 0x1409e3ff0
namespace f4m_1409e3ff0 {
struct BSTEventSinkViewCasterUpdateEvent;  // BSTEventSink<ViewCasterUpdateEvent>

// BSTArray<BSTEventSink<ViewCasterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkViewCasterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkViewCasterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1409e3ff0
