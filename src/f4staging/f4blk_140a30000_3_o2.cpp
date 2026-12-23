// src/f4staging/f4blk_140a30000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140a331c0
namespace f4m_140a331c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d15968[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140a331c0(void** self, uint32_t flags) {
    *self = DAT_142d15968;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140a331c0

// @f4 0x140a33210
namespace f4m_140a33210 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a32eb0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a33210(void* apArg1, int apArg2)
{
    FUN_140a32eb0(apArg1, apArg2);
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
}   // namespace f4m_140a33210

// @f4 0x140a33270
namespace f4m_140a33270 {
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

class BSTGlobalEvent
{
public:
    struct KillSDMEvent;
};

// Receiver of events of one type.
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

// The event source's sink and request bookkeeping (0x10 onwards).
struct EventSourceData
{
    uint8_t data[0x60];
};

void FUN_140a32c90(EventSourceData* data);

// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: a global singleton that is
// torn down when the singleton manager is killed.
class ExplosiveIndicatorEventSource : public BSTEventSink<BSTGlobalEvent::KillSDMEvent>
{
public:
    ExplosiveIndicatorEventSource* FUN_140a33270(uint32_t flags);

    uint64_t unk08;
    EventSourceData source;  // 0x10
};

extern ExplosiveIndicatorEventSource* DAT_145a61240;

// Deleting destructor: destroys the source, then the sink base, clears the singleton, and frees the object when asked to.
ExplosiveIndicatorEventSource* ExplosiveIndicatorEventSource::FUN_140a33270(uint32_t flags)
{
    FUN_140a32c90(&source);
    this->BSTEventSink<BSTGlobalEvent::KillSDMEvent>::~BSTEventSink();
    DAT_145a61240 = 0;
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace f4m_140a33270

// @f4 0x140a332e0
namespace f4m_140a332e0 {
extern void* DAT_145a61248;
extern const void* const DAT_142c4b900[];
void FUN_140a32d30(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfExplosiveIndicatorResultEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfExplosiveIndicatorResultEvent(void* object, uint32_t flags) {
    FUN_140a32d30(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a61248 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a332e0

// @f4 0x140a33350
namespace f4m_140a33350 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b10fc0(void* object);
void FUN_141b11250(void* object);
void FUN_141b0f450(void* context, void* kind);
void FUN_141b0f2e0(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* FUN_140a33350(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    FUN_141b10fc0(&object->size);
    FUN_141b11250(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140a33350

// @f4 0x140a333d0
namespace f4m_140a333d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a30ae0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140a333d0(void* apArg1, int apArg2)
{
    FUN_140a30ae0(apArg1, apArg2);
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
}   // namespace f4m_140a333d0

// @f4 0x140a33430
namespace f4m_140a33430 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a33430(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a33430

// @f4 0x140a33490
namespace f4m_140a33490 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140a33490(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140a33490

// @f4 0x140a334f0
namespace f4m_140a334f0 {
// HUDExplosiveIndicatorData
struct HUDExplosiveIndicatorData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const HUDExplosiveIndicatorData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t HUDExplosiveIndicatorDataArray::Add(const HUDExplosiveIndicatorData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HUDExplosiveIndicatorData));
    if (index != (uint32_t)-1) {
        new (&static_cast<HUDExplosiveIndicatorData*>(data)[index]) HUDExplosiveIndicatorData(item);
    }
    return index;
}
}   // namespace f4m_140a334f0

// @f4 0x140a33570
namespace f4m_140a33570 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33570

// @f4 0x140a335b0
namespace f4m_140a335b0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkExplosiveIndicatorResultEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a335b0

// @f4 0x140a335f0
namespace f4m_140a335f0 {
// A BSTArray of 0xc-byte items on the engine heap (allocator at +0, count at +0x10).
struct HeapArrayC : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0xc-byte item through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_140a335f0(HeapArrayC* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0xc);
}
}   // namespace f4m_140a335f0

// @f4 0x140a33630
namespace f4m_140a33630 {
extern __int64 DAT_1458cec18;
extern __int64 DAT_145a61248;
extern unsigned char DAT_145a612c0[];
void FUN_1400244d0(__int64, int);
void FUN_140a32570(__int64, __int64);
__int64 FUN_140a32a30(__int64, __int64);
void FUN_140a33b80(__int64, __int64);
void FUN_141b10fc0(__int64);
void FUN_141b111f0(__int64);
void FUN_141b11250(__int64);

void FUN_140a33630(__int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        int third;
        int fourth;
        unsigned char fifth;
        char sixth;
        char seventh;
        char eighth;
        int ninth;
        __int64 tenth;
        __int64 eleventh;
        int twelfth;
        int item13;
        unsigned char item14;
        char item15;
        char item16;
        char item17;
        int item18;
    } locals;
    __int64 ptr;
    __int64 value;
    __int64 value2;
    __int64 value3;
    __int64 value4;
    __int64 value5;
    unsigned int value6;
    ptr = obj + 40;
    FUN_1400244d0(ptr, 0);
    if (*(unsigned char*)((char*)obj + 0x20) != 0) {
        value = obj + 8;
        value2 = (__int64)&locals;
        locals.fifth = (unsigned char)0;
        FUN_140a32570(value2, value);
        value3 = DAT_145a61248;
        locals.fifth = 1;
        if (value3 == 0) {
            value3 = FUN_140a32a30((__int64)DAT_145a612c0, DAT_1458cec18 + 16);
            DAT_145a61248 = value3;
        }
        FUN_140a33b80(value3 + 16, (__int64)&locals);
        if (locals.fifth == (unsigned char)0) goto done;
        if (locals.first != 0) {
            FUN_141b111f0((__int64)&locals);
            locals.third = (unsigned int)0;
        }
        FUN_141b10fc0((__int64)&locals.third);
        value4 = (__int64)&locals;
    } else {
        value5 = DAT_145a61248;
        locals.item14 = (unsigned char)0;
        if (value5 == 0) {
            value5 = FUN_140a32a30((__int64)DAT_145a612c0, DAT_1458cec18 + 16);
            DAT_145a61248 = value5;
        }
        FUN_140a33b80(value5 + 16, (__int64)&locals.tenth);
        if (locals.item14 == (unsigned char)0) goto done;
        if (locals.tenth != 0) {
            FUN_141b111f0((__int64)&locals.tenth);
            locals.twelfth = (unsigned int)0;
        }
        FUN_141b10fc0((__int64)&locals.twelfth);
        value4 = (__int64)&locals.tenth;
    }
    FUN_141b11250(value4);
    done:
    if (ptr != 0) {
        value6 = *(int*)((char*)ptr + 4);
        if (value6 + -1 == 0) {
            *(int*)ptr = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr + 4), (long)0, (long)(int)value6);
            return;
        }
        _InterlockedDecrement((long*)((char*)ptr + 4));
    }
}
}   // namespace f4m_140a33630

// @f4 0x140a33790
namespace f4m_140a33790 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a33790

// @f4 0x140a337c0
namespace f4m_140a337c0 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a337c0

// @f4 0x140a337f0
namespace f4m_140a337f0 {
struct HUDExplosiveIndicatorData;  // HUDExplosiveIndicatorData

// BSTArray<HUDExplosiveIndicatorData, BSTArrayHeapAllocator>
struct HUDExplosiveIndicatorDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void HUDExplosiveIndicatorDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a337f0

// @f4 0x140a33820
namespace f4m_140a33820 {
void FUN_141b10fc0(BSTArrayBase* base);                // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// A BSTArray on the engine heap (one instance of the template; items are trivially destructible).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one.
struct OptionalHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

// src: reasoned name (one instance of an optional reset template). Destroys the held array (freeing its block)
// and clears the flag.
void FUN_140a33820(OptionalHeapArray* optional)
{
    if (optional->present) {
        if (optional->array.data) {
            optional->array.Deallocate();
            optional->array.size = 0;
        }
        FUN_141b10fc0(&optional->array);
        FUN_141b11250(&optional->array);
        optional->present = false;
    }
}
}   // namespace f4m_140a33820

// @f4 0x140a33930
namespace f4m_140a33930 {
// src: reasoned name. An optional value constructed in place, with its flag at +0x18.
struct OptionalPlacedF18 {
    char value[0x18];  // 00
    bool present;       // 18
};

void FUN_140a32570(OptionalPlacedF18* optional);  // constructs the value in place

// src: reasoned name (one instance of an optional emplace template, written out). Constructs the value in place
// (the placement new skips a null target) and marks it held.
void FUN_140a33930(OptionalPlacedF18* optional)
{
    if (optional) {
        FUN_140a32570(optional);
    }
    optional->present = true;
}
}   // namespace f4m_140a33930

// @f4 0x140a339b0
namespace f4m_140a339b0 {
// A BSTArray on the engine heap (items need no destructor).
struct PlainHeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name. An optional BSTArray: the array and whether there is one (+0x18).
struct OptionalPlainHeapArray {
    PlainHeapArray array;  // 00
    bool present;          // 18
};

void FUN_141b10fc0(BSTArrayBase* base);                  // BSTArrayBase's destructor
void FUN_141b11250(BSTArrayHeapAllocator* allocator);  // BSTArrayHeapAllocator's destructor

// src: reasoned name (one instance of an optional's destructor, written out as a free function). Frees the
// array's block, runs its base destructors and marks the optional empty.
void FUN_140a339b0(OptionalPlainHeapArray* optional)
{
    PlainHeapArray* array = &optional->array;
    if (array->data) {
        array->Deallocate();
        array->size = 0;
    }
    FUN_141b10fc0(array);
    FUN_141b11250(array);
    optional->present = false;
}
}   // namespace f4m_140a339b0

// @f4 0x140a339f0
namespace f4m_140a339f0 {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void FUN_141b10d50(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0xc bytes
// through a temporary heap-allocator functor.
void FUN_140a339f0(HeapArrayParts* array, uint32_t count)
{
    FUN_141b10d50(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0xc);
}
}   // namespace f4m_140a339f0

// @f4 0x140a33a30
namespace f4m_140a33a30 {
// src: reasoned name. What the check fills in (unused here).
struct CheckScratch {
    void* value;  // 00
};

// src: reasoned name. A checker enabled by the flag at +0x18.
struct EnabledChecker {
    char unk00[0x18];
    bool enabled;  // 18
};

bool FUN_140a318f0(void* subject, EnabledChecker* checker, CheckScratch* scratch);  // the check

// src: reasoned name (one instance of a template). Whether the checker is enabled and the subject passes its check.
bool FUN_140a33a30(EnabledChecker* checker, void* subject)
{
    if (checker->enabled) {
        CheckScratch scratch;
        if (FUN_140a318f0(subject, checker, &scratch)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_140a33a30

// @f4 0x140a33a60
namespace f4m_140a33a60 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a61240;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_140a33a60() {
    if (DAT_145a61240) {
        DAT_145a61240->Destroy(false);
        DAT_145a61240 = nullptr;
    }
}
}   // namespace f4m_140a33a60

// @f4 0x140a33a90
namespace f4m_140a33a90 {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* g_145a61248;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a61248) {
        g_145a61248->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        g_145a61248 = nullptr;
    }
}
}   // namespace f4m_140a33a90

// @f4 0x140a33ac0
namespace f4m_140a33ac0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent* g_145a61240;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEventSingleton::KillSDM()
{
    if (g_145a61240) {
        g_145a61240->~BSTGlobalEvent_EventSourceBSTValueRequestEventExplosiveIndicatorResultEvent();
        g_145a61240 = nullptr;
    }
}
}   // namespace f4m_140a33ac0

// @f4 0x140a33af0
namespace f4m_140a33af0 {
// BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
};

extern BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent* g_145a61248;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent>>>>
struct BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceExplosiveIndicatorResultEventSDMBase::KillSDM()
{
    if (g_145a61248) {
        g_145a61248->~BSTGlobalEvent_EventSourceExplosiveIndicatorResultEvent();
        g_145a61248 = nullptr;
    }
}
}   // namespace f4m_140a33af0

// @f4 0x140a33b20
namespace f4m_140a33b20 {
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent;  // BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ExplosiveIndicatorResultEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33b20

// @f4 0x140a33b50
namespace f4m_140a33b50 {
struct BSTEventSinkExplosiveIndicatorResultEvent;  // BSTEventSink<ExplosiveIndicatorResultEvent>

// BSTArray<BSTEventSink<ExplosiveIndicatorResultEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkExplosiveIndicatorResultEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkExplosiveIndicatorResultEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkExplosiveIndicatorResultEvent*));
}
}   // namespace f4m_140a33b50

// @f4 0x140a33b80
namespace f4m_140a33b80 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a33b80Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown140a33b80Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent140a33b80;
class Unknown140a33b80;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a33b80 {
public:
    virtual ~UnknownSink140a33b80();
    virtual int ProcessEvent(const UnknownEvent140a33b80* event, Unknown140a33b80* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a33b80 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a33b80*> sinks;
    BSTArray<UnknownSink140a33b80*> pendingRegisters;
    BSTArray<UnknownSink140a33b80*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a33b80(const UnknownEvent140a33b80* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a33b80::FUN_140a33b80(const UnknownEvent140a33b80* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_140a33b80

// @f4 0x140a33fb0
namespace f4m_140a33fb0 {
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

template <class T0>
class BSTValueRequestEvent;
class ExplosiveIndicatorResultEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >* g_145a61240;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExplosiveIndicatorResultEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a61240) {
        g_145a61240->~EventSource();
        g_145a61240 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a33fb0

// @f4 0x140a33ff0
namespace f4m_140a33ff0 {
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

class ExplosiveIndicatorResultEvent;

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

extern BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >* g_145a61248;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<ExplosiveIndicatorResultEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a61248) {
        g_145a61248->~EventSource();
        g_145a61248 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a33ff0
