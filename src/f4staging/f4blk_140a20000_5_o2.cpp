// src/f4staging/f4blk_140a20000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>

// @f4 0x140a255b0
namespace f4m_140a255b0 {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a255b0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkHUDRolloverIsCrimePtrArray::FUN_140a255b0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a255b0

// @f4 0x140a255f0
namespace f4m_140a255f0 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140a255f0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::FUN_140a255f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140a255f0

// @f4 0x140a25660
namespace f4m_140a25660 {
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
    void FUN_140a25660();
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

void ObjectStub::FUN_140a25660()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a25660

// @f4 0x140a25700
namespace f4m_140a25700 {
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
    void FUN_140a25700();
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

void ObjectStub::FUN_140a25700()
{
    DestroyOne(&this->third);
    DestroyOne(&this->second);
    DestroyOne(&this->first);
}
}   // namespace f4m_140a25700

// @f4 0x140a25800
namespace f4m_140a25800 {
// BSTValueEventSink<HUDRolloverIsCrime>: an event sink that keeps the last value it was sent.  src: RTTI
struct BSTValueEventSink_HUDRolloverIsCrime {
    const void* const* vtable;
    bool value;
    bool hasValue;
};

// vtables of BSTValueEventSink<HUDRolloverIsCrime> and of its base BSTEventSink<HUDRolloverIsCrime> (src: RTTI)
extern const void* const DAT_142d150e0[];
extern const void* const DAT_142d150c8[];
// the value event source this sink registers with (null once it is gone); its BSTEventSource lives at +0x10
extern char* DAT_145a60d40;
// BSTEventSource<HUDRolloverIsCrime>::UnregisterSink
void FUN_140a269b0(void* source, void* sink);

// src: RTTI: destructor of BSTValueEventSink<HUDRolloverIsCrime> (unregisters itself, drops the cached value)
void DestroyBSTValueEventSink_HUDRolloverIsCrime(BSTValueEventSink_HUDRolloverIsCrime* sink)
{
    sink->vtable = DAT_142d150e0;
    if (DAT_145a60d40) {
        FUN_140a269b0(DAT_145a60d40 + 0x10, sink);
    }
    bool& has = sink->hasValue;
    if (has) {
        has = false;
    }
    sink->vtable = DAT_142d150c8;
}
}   // namespace f4m_140a25800

// @f4 0x140a25850
namespace f4m_140a25850 {
// The dispatch-table pointer of the KillSDMEvent event sink.
extern void* DAT_142c4b900;
// The global handler pointer cleared during construction.
extern void* DAT_145a60d40;

// The member initializer; lives in another unit.
void FUN_140a25660(void* member);

// An event sink with a dispatch-table slot, a base pointer, and a member object.
struct TheType {
    void* field00;           // +0x00 (the dispatch-table pointer slot)
    void* field08;           // +0x08
    void* field10;           // +0x10

    void FUN_140a25850();
};

// Constructs the event sink: initializes the member at +0x10, sets the dispatch table,
// and clears the global handler pointer. Returns the sink.
void TheType::FUN_140a25850() {
    FUN_140a25660(&field10);
    field00 = &DAT_142c4b900;
    DAT_145a60d40 = 0;
}
}   // namespace f4m_140a25850

// @f4 0x140a25880
namespace f4m_140a25880 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145a60d48;

struct EventSource140a25880 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_140a25880();
};
// BSTEventSource destructor.
void FUN_140a25700(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource140a25880::FUN_140a25880()
{
    FUN_140a25700(source);
    vftable = DAT_142c4b900;
    DAT_145a60d48 = NULL;
}
}   // namespace f4m_140a25880

// @f4 0x140a25930
namespace f4m_140a25930 {
// src: reasoned name. The object being torn down, seen as the members its destructor visits.
struct MemberChain_140a25930 {
    char unk0[0xb0];  // 0
    char partb0[8];    // b0
    char unkb8[0xa8];  // b8
    char part160[8];    // 160
    char unk168[0xa8];  // 168
    char part210[8];    // 210
    char unk218[0xa8];  // 218
    char part2c0[8];    // 2c0
};

void FUN_1420f16d0(void* part);  // destroys one member
void FUN_1420f16d0(MemberChain_140a25930* object);  // the rest of the teardown (base part)

// src: reasoned name (a destructor body, written out as a free function). Destroys the members in reverse order
// of declaration, then runs the base part's teardown.
void FUN_140a25930(MemberChain_140a25930* object)
{
    FUN_1420f16d0(object->part2c0);
    FUN_1420f16d0(object->part210);
    FUN_1420f16d0(object->part160);
    FUN_1420f16d0(object->partb0);
    FUN_1420f16d0(object);
}
}   // namespace f4m_140a25930

// @f4 0x140a25b00
namespace f4m_140a25b00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct HUDRolloverIsCrime;

template <class Event>
class BSTEventSource;

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Sink for crime-rollover HUD events.
class CrimeRolloverSink : public BSTEventSink<HUDRolloverIsCrime>
{
public:
    virtual int ProcessEvent(const HUDRolloverIsCrime& event, BSTEventSource<HUDRolloverIsCrime>* source);

    CrimeRolloverSink* FUN_140a25b00(uint32_t flags);
};

// Deleting destructor: destroys the sink and frees it when asked to.
CrimeRolloverSink* CrimeRolloverSink::FUN_140a25b00(uint32_t flags)
{
    this->CrimeRolloverSink::~CrimeRolloverSink();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a25b00

// @f4 0x140a25b50
namespace f4m_140a25b50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

template <class Event> class BSTEventSource;

// src: RTTI (BSTEventSink<Event>): receives events of one type.
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// src: reasoned name. The singleton that sends a value event (its event source is at +0x10).
template <class Event>
class BSTValueEventSourceSingleton {
public:
    char unk00[0x10];
    char eventSource[8];  // 10
};

// src: RTTI (BSTValueEventSink<Event>, a BSTEventSink<Event>): a sink that keeps the latest value it was sent and
// takes itself off the value source when destroyed (the destructor is specialized per event below).
template <class Event>
class BSTValueEventSink : public BSTEventSink<Event> {
public:
    ~BSTValueEventSink();
    uint32_t ProcessEvent(const Event& event, BSTEventSource<Event>* source);

    Event value;    // 08
    bool hasValue;  // 09
};

// src: RTTI (HUDRolloverIsCrime): the event; its value is one byte.
struct HUDRolloverIsCrime {
    uint8_t value;
};

extern BSTValueEventSourceSingleton<HUDRolloverIsCrime>* DAT_145a60d40;  // the event's value source

void FUN_140a269b0(void* eventSource, void* sink) throw();  // removes the sink from the event source

// Takes the sink off the value source and forgets the value it holds.
template <>
inline BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink()
{
    if (DAT_145a60d40) {
        FUN_140a269b0(DAT_145a60d40->eventSource, this);
    }
    if (hasValue) {
        hasValue = false;
    }
}

// src: RTTI (slot 0 of BSTValueEventSink<HUDRolloverIsCrime>'s vtable: its scalar deleting destructor, written out).
// Destroys the sink and returns its memory to the engine heap when bit 0 of flags is set.
BSTValueEventSink<HUDRolloverIsCrime>* FUN_140a25b50(BSTValueEventSink<HUDRolloverIsCrime>* sink, uint32_t flags)
{
    sink->BSTValueEventSink<HUDRolloverIsCrime>::~BSTValueEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(sink, false);
    }
    return sink;
}
}   // namespace f4m_140a25b50

// @f4 0x140a25be0
namespace f4m_140a25be0 {
extern void* DAT_145a60d40;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a25660(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a25be0(EventSinkObject* object, uint32_t flags)
{
    FUN_140a25660(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60d40 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a25be0

// @f4 0x140a25c50
namespace f4m_140a25c50 {
extern void* DAT_145a60d48;
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern char DAT_142c4b900;

void FUN_140a25700(void* registration);
void FUN_141b0f450(void* heap, uint32_t* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

struct EventSinkObject {
    void* vtable;
    uint64_t field_08;
    uint64_t registration;
};

// Deleting destructor: tears down the registration, clears the global
// instance pointer and frees the object when bit 0 of flags is set.
void* FUN_140a25c50(EventSinkObject* object, uint32_t flags)
{
    FUN_140a25700(&object->registration);
    object->vtable = &DAT_142c4b900;
    DAT_145a60d48 = 0;
    if ((flags & 1) != 0) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a25c50

// @f4 0x140a25cc0
namespace f4m_140a25cc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a258c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a25cc0(void* apArg1, int apArg2)
{
    FUN_140a258c0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a25cc0

// @f4 0x140a25d20
namespace f4m_140a25d20 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Memberb0
{
	char data[0xb0];
};

struct Member160
{
	char data[0xb0];
};

struct Member210
{
	char data[0xb0];
};

struct Member2c0
{
	char data[0x8];
};

struct Object
{
	char pad00[0xb0];
	Memberb0 kb0;
	Member160 k160;
	Member210 k210;
	Member2c0 k2c0;
};
void FUN_1420f16d0(void* apThis);

Object* FUN_140a25d20(Object* apThis, unsigned int auiFlags)
{
	FUN_1420f16d0(&apThis->k2c0);
	FUN_1420f16d0(&apThis->k210);
	FUN_1420f16d0(&apThis->k160);
	FUN_1420f16d0(&apThis->kb0);
	FUN_1420f16d0(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140a25d20

// @f4 0x140a25db0
namespace f4m_140a25db0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a25980(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a25db0(void* apArg1, int apArg2)
{
    FUN_140a25980(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140a25db0

// @f4 0x140a25e10
namespace f4m_140a25e10 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a25e10(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a25e10

// @f4 0x140a25e70
namespace f4m_140a25e70 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a25e70(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a25e70

// @f4 0x140a25ed0
namespace f4m_140a25ed0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a25ed0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a25ed0

// @f4 0x140a25f10
namespace f4m_140a25f10 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a25f10(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a25f10

// @f4 0x140a25f50
namespace f4m_140a25f50 {
struct BSTEventSinkHUDRolloverIsCrime;  // BSTEventSink<HUDRolloverIsCrime>

// BSTArray<BSTEventSink<HUDRolloverIsCrime>*, BSTArrayHeapAllocator>
struct BSTEventSinkHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkHUDRolloverIsCrimePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a25f50

// @f4 0x140a25f80
namespace f4m_140a25f80 {
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrime;  // BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<HUDRolloverIsCrime>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventHUDRolloverIsCrimePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a25f80

// @f4 0x140a25fb0
namespace f4m_140a25fb0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void FUN_1400244d0(BSSpinLock* apLock, const char* apId);

struct BSTOptionalBool {
    char value;
    bool hasValue;
};

struct BSTEventValueData {
    BSTOptionalBool OptionalValue;
    bool EventReceived;
};

// BSTValueEventSink_140a25fb0<PlayerWeaponReloadEvent>  // src: PDB 1.10.155
struct BSTValueEventSink_140a25fb0 {
    void* vftable;
    BSTEventValueData EventDataStruct;
    BSSpinLock DataLock;

    BSTEventValueData* CopyEventData(BSTEventValueData* result, int eActionFlag);
};

BSTEventValueData* BSTValueEventSink_140a25fb0::CopyEventData(BSTEventValueData* result, int eActionFlag)
{
    BSSpinLock* p_DataLock = &DataLock;
    FUN_1400244d0(p_DataLock, nullptr);
    result->OptionalValue.hasValue = false;
    if (EventDataStruct.OptionalValue.hasValue)
    {
        result->OptionalValue.value = EventDataStruct.OptionalValue.value;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        result->OptionalValue.hasValue = true;
    }
    result->EventReceived = EventDataStruct.EventReceived;
    if (0 != (eActionFlag & 1))
        EventDataStruct.EventReceived = false;
    if (0 != (eActionFlag & 2) && EventDataStruct.OptionalValue.hasValue)
        EventDataStruct.OptionalValue.hasValue = false;
    if (p_DataLock != nullptr)
    {
        long lockCount = (long)p_DataLock->lockCount;
        long last = lockCount - 1;
        if (last == 0)
        {
            p_DataLock->owningThread = (unsigned)last;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p_DataLock->lockCount, last, lockCount);
        }
        else
        {
            _InterlockedDecrement((long*)&p_DataLock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_140a25fb0
