// src/f4staging/f4blk_140aa0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140aae000
namespace f4m_140aae000 {
// The source the byte is computed from.  src: reasoned name
struct Source {
    char unknown000[1];
};

// A lazily computed byte: value, a ready flag, then the source at +0x08.  src: reasoned name
struct CachedByte {
    uint8_t value;
    bool ready;
    char unknown002[6];
    Source source;

    CachedByte* FUN_140aae000();
};

uint8_t FUN_140aab600(Source* source);

// Computes the value the first time only.
CachedByte* CachedByte::FUN_140aae000()
{
    if (!ready) {
        value = FUN_140aab600(&source);
        if (!ready)
            ready = true;
    }
    return this;
}
}   // namespace f4m_140aae000

// @f4 0x140aae040
namespace f4m_140aae040 {
struct CachedFloat_140aae040
{
    float value;        // 0x00
    bool valid;         // 0x04
};

float FUN_140bc4c00(CachedFloat_140aae040* self);

CachedFloat_140aae040* FUN_140aae040(CachedFloat_140aae040* self)
{
    if (!self->valid)
    {
        self->value = FUN_140bc4c00(self);
        if (!self->valid)
            self->valid = true;
    }
    return self;
}
}   // namespace f4m_140aae040

// @f4 0x140aae080
namespace f4m_140aae080 {
class LazySource;

float FUN_140aab080(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* FUN_140aae080(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140aab080(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aae080

// @f4 0x140aae0c0
namespace f4m_140aae0c0 {
// _lambda_96e7210c7f41e1c5837e7c8a343bafaa_: computes the value (its type has no name in C++).
struct Calculation96e7210c7f41e1c5837e7c8a343bafaa {
    void* owner;  // the captured object

    // _lambda_96e7210c7f41e1c5837e7c8a343bafaa_::operator()  // src: modding community (Buffout 4 PDB)
    bool FUN_140aab4b0();
};

// BSTCachedCalculation<_lambda_96e7210c7f41e1c5837e7c8a343bafaa_>: a value computed on first use.
struct CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa {
    bool value;
    bool cached;
    Calculation96e7210c7f41e1c5837e7c8a343bafaa calculation;

    // BSTCachedCalculation::operator()  // src: modding community (Buffout 4 PDB)
    bool& FUN_140aae0c0();
};

// Computes the value the first time and returns it.
bool& CachedCalculation96e7210c7f41e1c5837e7c8a343bafaa::FUN_140aae0c0()
{
    if (!cached) {
        value = calculation.FUN_140aab4b0();
        if (!cached) {
            cached = true;
        }
    }
    return value;
}
}   // namespace f4m_140aae0c0

// @f4 0x140aae120
namespace f4m_140aae120 {
class LazySource;

float FUN_140aab690(LazySource* source);  // computes the value

// src: reasoned name. A value computed on first use, and whether it has been.
struct LazyValue_f32_4_ptr8 {
    float value;  // 00
    bool present;  // 4
    char unk5[0x3];
    LazySource* source;  // 8
};

// Stores the value into the cache, constructing it when it was empty (an optional-style assignment).
inline void AssignCached(LazyValue_f32_4_ptr8* cache, float const& value)
{
    if (cache->present) {
        cache->value = value;
    } else {
        cache->value = value;
        cache->present = true;
    }
}

// src: reasoned name (one instance of a lazy cache template). Computes the value the first time and returns the
// cache.
LazyValue_f32_4_ptr8* FUN_140aae120(LazyValue_f32_4_ptr8* cache)
{
    if (!cache->present) {
        AssignCached(cache, FUN_140aab690(cache->source));
    }
    return cache;
}
}   // namespace f4m_140aae120

// @f4 0x140aae190
namespace f4m_140aae190 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c496c8[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140aae190(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae190

// @f4 0x140aae1e0
namespace f4m_140aae1e0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142c496c8[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void FUN_141b0f450(void* heap, int* state);
// Free a block: heap, block, aligned.
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink140aae1e0 {
    const void* const* vftable;

    EventSink140aae1e0* FUN_140aae1e0(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink140aae1e0* EventSink140aae1e0::FUN_140aae1e0(uint32_t flags)
{
    vftable = DAT_142c496c8;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140aae1e0

// @f4 0x140aae230
namespace f4m_140aae230 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140aae230(void** self, uint32_t flags) {
    *self = DAT_142d19068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae230

// @f4 0x140aae280
namespace f4m_140aae280 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19008[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140aae280(void** self, uint32_t flags) {
    *self = DAT_142d19008;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae280

// @f4 0x140aae2d0
namespace f4m_140aae2d0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d19038[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140aae2d0(void** self, uint32_t flags) {
    *self = DAT_142d19038;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140aae2d0

// @f4 0x140aae320
namespace f4m_140aae320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140aadaf0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aae320(void* apArg1, int apArg2)
{
    FUN_140aadaf0(apArg1, apArg2);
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
}   // namespace f4m_140aae320

// @f4 0x140aae380
namespace f4m_140aae380 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140aadb80(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aae380(void* apArg1, int apArg2)
{
    FUN_140aadb80(apArg1, apArg2);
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
}   // namespace f4m_140aae380

// @f4 0x140aae3e0
namespace f4m_140aae3e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140aadc10(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aae3e0(void* apArg1, int apArg2)
{
    FUN_140aadc10(apArg1, apArg2);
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
}   // namespace f4m_140aae3e0

// @f4 0x140aae440
namespace f4m_140aae440 {
extern void* DAT_145a66008;
extern const void* const DAT_142c4b900[];
void FUN_140aad8e0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfCurrentRadiationSourceCount(void* object, uint32_t flags) {
    FUN_140aad8e0(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66008 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aae440

// @f4 0x140aae4b0
namespace f4m_140aae4b0 {
extern void* DAT_145a66000;
extern const void* const DAT_142c4b900[];
void FUN_140aad980(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI BSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTGlobalEventEventSourceBSTValueRequestEventCurrentRadiationSourceCount(void* object, uint32_t flags) {
    FUN_140aad980(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a66000 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aae4b0

// @f4 0x140aae520
namespace f4m_140aae520 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140aaa290(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aae520(void* apArg1, int apArg2)
{
    FUN_140aaa290(apArg1, apArg2);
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
}   // namespace f4m_140aae520

// @f4 0x140aae580
namespace f4m_140aae580 {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* FUN_140aae580(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_140aae580

// @f4 0x140aae5f0
namespace f4m_140aae5f0 {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray140aae5f0 {
    BSTSmallArrayHeapAllocator<0x68> allocator;  // 00
    BSTArrayBase base;                        // 70

    uint32_t FUN_140aae5f0(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray140aae5f0::FUN_140aae5f0(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace f4m_140aae5f0

// @f4 0x140aae670
namespace f4m_140aae670 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aae670(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140aae670

// @f4 0x140aae6d0
namespace f4m_140aae6d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aae6d0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140aae6d0

// @f4 0x140aae730
namespace f4m_140aae730 {
extern void* DAT_142d19240;
extern uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

struct Functor_140aae730 {
    void* m_o0;
    void* m_o8;
};

uint32_t FUN_140aae730(void* pThis, void** a2) {
    Functor_140aae730 functor;
    functor.m_o0 = &DAT_142d19240;
    functor.m_o8 = pThis;
    uint32_t cap = *(uint32_t*)pThis & 0x7FFFFFFFU;
    uint32_t idx = FUN_141b10d80((char*)pThis + 0x88, &functor, cap, 8);
    if (idx != 0xFFFFFFFFU) {
        void** arr = (*(uint32_t*)pThis & 0x80000000U) ? (void**)((char*)pThis + 8) : *(void***)((char*)pThis + 8);
        void** slot = &arr[idx];
        if (slot) {
            *slot = *a2;
            void* obj = *a2;
            if (obj) {
                _InterlockedIncrement((long*)((char*)obj + 8));
            }
        }
    }
    return idx;
}
}   // namespace f4m_140aae730

// @f4 0x140aae7c0
namespace f4m_140aae7c0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x4-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140aae7c0(SmallArray68* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x4);
}
}   // namespace f4m_140aae7c0

// @f4 0x140aae800
namespace f4m_140aae800 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aae800

// @f4 0x140aae840
namespace f4m_140aae840 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount*));
}
}   // namespace f4m_140aae840

// @f4 0x140aae880
namespace f4m_140aae880 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x80 bytes inline (count after the inline space).
struct SmallArray80 : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x8-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_140aae880(SmallArray80* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x8);
}
}   // namespace f4m_140aae880

// @f4 0x140aae8c0
namespace f4m_140aae8c0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140aae8c0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 104); }
}   // namespace f4m_140aae8c0

// @f4 0x140aae8d0
namespace f4m_140aae8d0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140aae8d0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 128); }
}   // namespace f4m_140aae8d0

// @f4 0x140aae8e0
namespace f4m_140aae8e0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140aae8e0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x68);
}
}   // namespace f4m_140aae8e0

// @f4 0x140aae8f0
namespace f4m_140aae8f0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140aae8f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x80);
}
}   // namespace f4m_140aae8f0

// @f4 0x140aae900
namespace f4m_140aae900 {
// src: reasoned name. Hands the value back and returns 0x16.
uint32_t FUN_140aae900(void* value, void* unused, void** result)
{
    *result = value;
    return 0x16;
}
}   // namespace f4m_140aae900

// @f4 0x140aae910
namespace f4m_140aae910 {
extern void (*DAT_142c17a98)(void);

void FUN_140aae910(void)
{
    DAT_142c17a98();
    return;
}
}   // namespace f4m_140aae910

// @f4 0x140aaeac0
namespace f4m_140aaeac0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140aaeac0
{
    explicit BSAutoLock_140aaeac0(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140aaeac0() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Optional_140aaeac0
{
    Optional_140aaeac0() : has(false) {}
    explicit Optional_140aaeac0(float v) : value(v), has(true) {}
    float value;
    bool has;
};

struct Manager_140aaeac0
{
    char pad0[0x10];
    char sub[1];   // 0x10
};

extern Manager_140aaeac0* DAT_145a65618;
extern char DAT_145a65690;
extern char* DAT_1458cec18;

Manager_140aaeac0* FUN_140a825a0(void* a, void* b) throw();
void FUN_140aaf710(void* sub, Optional_140aaeac0* opt) throw();

struct Owner_140aaeac0
{
    void FUN_140aaeac0() throw();

    char pad0[8];
    float value;                // 0x08
    bool hasValue;              // 0x0c
    char pad0d[3];
    BSSpinLock lock;            // 0x10
};

void Owner_140aaeac0::FUN_140aaeac0() throw()
{
    BSAutoLock_140aaeac0 guard(&lock);
    if (hasValue)
    {
        Optional_140aaeac0 opt(value);
        if (!DAT_145a65618)
            DAT_145a65618 = FUN_140a825a0(&DAT_145a65690, DAT_1458cec18 + 0x10);
        FUN_140aaf710(DAT_145a65618->sub, &opt);
    }
    else
    {
        Optional_140aaeac0 opt;
        if (!DAT_145a65618)
            DAT_145a65618 = FUN_140a825a0(&DAT_145a65690, DAT_1458cec18 + 0x10);
        FUN_140aaf710(DAT_145a65618->sub, &opt);
    }
}
}   // namespace f4m_140aaeac0

// @f4 0x140aaeb90
namespace f4m_140aaeb90 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x68 bytes inline (count after the inline space).
struct SmallArray68 : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
};

void FUN_141b11be0(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void FUN_140aaeb90(SmallArray68* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            FUN_141b11be0(array);
        }
        array->size = 0;
    }
}
}   // namespace f4m_140aaeb90

// @f4 0x140aaebd0
namespace f4m_140aaebd0 {
struct BSTEventSinkCurrentRadiationSourceCount;  // BSTEventSink<CurrentRadiationSourceCount>

// BSTArray<BSTEventSink<CurrentRadiationSourceCount>*, BSTArrayHeapAllocator>
struct BSTEventSinkCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkCurrentRadiationSourceCountPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aaebd0

// @f4 0x140aaec00
namespace f4m_140aaec00 {
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCount;  // BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<CurrentRadiationSourceCount>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventCurrentRadiationSourceCountPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140aaec00

// @f4 0x140aaec30
namespace f4m_140aaec30 {
// src: PC_PDB_2019 0x140aaec30
// void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDRadiationModel.cpp): destroys the entries and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// The damage source an entry holds (reduced: reference count at +8).
class RadiationSource140aaec30
{
public:
    virtual ~RadiationSource140aaec30();

    volatile long uiRefCount;   // 08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, reduced)
struct PlayerRadiationDamageData
{
    BSTSmartPointer<RadiationSource140aaec30, BSTSmartPointerIntrusiveRefCount> spSource;   // 00
};

template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::Clear(bool abFreeMemory);
}   // namespace f4m_140aaec30

// @f4 0x140aaecd0
namespace f4m_140aaecd0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void FUN_140aae920(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140aaecd0(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140aae920(source);
}
}   // namespace f4m_140aaecd0

// @f4 0x140aaed30
namespace f4m_140aaed30 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void FUN_140aae9f0(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140aaed30(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140aae9f0(source);
}
}   // namespace f4m_140aaed30

// @f4 0x140aaed90
namespace f4m_140aaed90 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x4-byte held value, its flag at
// +0xc and the lock at +0x10.
struct ValueSourceFieldsFCL10 {
    void* vtable;            // 00
    char value[0x4];        // 08
    bool present;            // c
    char padd[0x3];     // d
    BSSpinLock lock;         // 10
};

void FUN_140aaeac0(ValueSourceFieldsFCL10* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140aaed90(ValueSourceFieldsFCL10* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140aaeac0(source);
}
}   // namespace f4m_140aaed90

// @f4 0x140aaee30
namespace f4m_140aaee30 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_140aaee30(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_140aaee30

// @f4 0x140aaee40
namespace f4m_140aaee40 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_140aaee40(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_140aaee40

// @f4 0x140aaee50
namespace f4m_140aaee50 {
void FUN_141b11be0();

void FUN_140aaee50(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_140aaee50

// @f4 0x140aaee60
namespace f4m_140aaee60 {
// mov qword ptr [rdx], 0. // src: reasoned name

void FUN_140aaee60(void* self, void* a2, void* a3, void* a4)
{
    *(unsigned long long*)((char*)a2 + 0) = 0;
}
}   // namespace f4m_140aaee60

// @f4 0x140aaee70
namespace f4m_140aaee70 {
// FUN_140aaee70: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aaee70 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aaee70();
};

void Object_140aaee70::FUN_140aaee70()
{
    Unk00(0);
}
}   // namespace f4m_140aaee70

// @f4 0x140aaee80
namespace f4m_140aaee80 {
// FUN_140aaee80: calls the object's first virtual function with 0.
// src: reasoned (name unknown)
class Object_140aaee80 {
public:
    virtual void Unk00(uint32_t a_arg);

    void FUN_140aaee80();
};

void Object_140aaee80::FUN_140aaee80()
{
    Unk00(0);
}
}   // namespace f4m_140aaee80

// @f4 0x140aaee90
namespace f4m_140aaee90 {
// Does nothing (an empty override or callback).
void FUN_140aaee90()
{
}
}   // namespace f4m_140aaee90

// @f4 0x140aaeea0
namespace f4m_140aaeea0 {
// Does nothing (an empty override or callback).
void FUN_140aaeea0()
{
}
}   // namespace f4m_140aaeea0

// @f4 0x140aaeeb0
namespace f4m_140aaeeb0 {
// Does nothing (an empty override or callback).
void FUN_140aaeeb0()
{
}
}   // namespace f4m_140aaeeb0

// @f4 0x140aaeec0
namespace f4m_140aaeec0 {
struct RefObj_140aaeec0 {
    virtual ~RefObj_140aaeec0();
    volatile long refCount;
};

struct SmartPtr_140aaeec0 {
    RefObj_140aaeec0* ptr;
    ~SmartPtr_140aaeec0() {
        RefObj_140aaeec0* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct InlineArr_140aaeec0 {
    uint32_t flags;
    uint32_t unk04;
    union {
        SmartPtr_140aaeec0* ptr;
        uint8_t inlineBuf[8];
    };
};

void FUN_140aaeec0(InlineArr_140aaeec0* self, uint32_t startIdx, uint32_t count) {
    SmartPtr_140aaeec0* base = (self->flags & 0x80000000u) ? (SmartPtr_140aaeec0*)self->inlineBuf : self->ptr;
    SmartPtr_140aaeec0* it = base + startIdx;
    if (count) {
        uint64_t n = count;
        do {
            it->~SmartPtr_140aaeec0();
            ++it;
        } while (--n);
    }
}
}   // namespace f4m_140aaeec0

// @f4 0x140aaefb0
namespace f4m_140aaefb0 {
// BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceCurrentRadiationSourceCount* g_145a66008;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<CurrentRadiationSourceCount>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceCurrentRadiationSourceCountSDM::KillSDM()
{
    if (g_145a66008) {
        g_145a66008->~BSTGlobalEvent_EventSourceCurrentRadiationSourceCount();
        g_145a66008 = nullptr;
    }
}
}   // namespace f4m_140aaefb0

// @f4 0x140aaefe0
namespace f4m_140aaefe0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount* g_145a66000;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadiationSourceCount>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCountSDM::KillSDM()
{
    if (g_145a66000) {
        g_145a66000->~BSTGlobalEvent_EventSourceBSTValueRequestEventCurrentRadiationSourceCount();
        g_145a66000 = nullptr;
    }
}
}   // namespace f4m_140aaefe0
