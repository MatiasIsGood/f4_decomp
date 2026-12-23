// src/f4staging/f4blk_141dc0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc7200
namespace f4m_141dc7200 {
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

void* FUN_141dc7200(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141dc7200

// @f4 0x141dc7250
namespace f4m_141dc7250 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, unsigned char);
void FUN_141b0f450(void*, void*);
void FUN_141dc2a90(void*, int);

void* FUN_141dc7250(void* apArg1, int apArg2)
{
    FUN_141dc2a90(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141dc7250

// @f4 0x141dc72b0
namespace f4m_141dc72b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x98];
    void* ma0; // +0xa0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142e43b78[];
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, unsigned char);
void* FUN_141b0f450(void*, void*);
void* FUN_141d966a0(Object*, int);

void* FUN_141dc72b0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e43b78;
    apArg1->ma0 = DAT_142c4a7c0;
    FUN_141d966a0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_141dc72b0

// @f4 0x141dc7320
namespace f4m_141dc7320 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141e1ce60(void*, int);

void* FUN_141dc7320(void* apArg1, int apArg2)
{
    FUN_141e1ce60(apArg1, apArg2);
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
}   // namespace f4m_141dc7320

// @f4 0x141dc7380
namespace f4m_141dc7380 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;   // memory router TLS slot

class hkMemoryAllocator_141dc7380
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter_141dc7380
{
    char pad00[0x58];
    hkMemoryAllocator_141dc7380* heap;   // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject_141dc7380 : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject_141dc7380* object = static_cast<hkReferencedObject_141dc7380*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter_141dc7380*>(TlsGetValue(DAT_145b02960))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

class hknpCharacterProxyListener_141dc7380 : public hkReferencedObject_141dc7380
{
public:
    void* FUN_141dc7380(uint32_t flags);

};

// Destroys the listener and returns its memory to the Havok heap when bit 0 of the flags is set.
void* hknpCharacterProxyListener_141dc7380::FUN_141dc7380(uint32_t flags)
{
    this->hknpCharacterProxyListener_141dc7380::~hknpCharacterProxyListener_141dc7380();
    if (flags & 1)
        operator delete(this, sizeof(hknpCharacterProxyListener_141dc7380));
    return this;
}
}   // namespace f4m_141dc7380

// @f4 0x141dc73e0
namespace f4m_141dc73e0 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBhkNonSupportContactEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::Add(BSTEventSinkBhkNonSupportContactEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBhkNonSupportContactEvent**>(data)[index]) BSTEventSinkBhkNonSupportContactEvent*(item);
    }
    return index;
}
}   // namespace f4m_141dc73e0

// @f4 0x141dc7440
namespace f4m_141dc7440 {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<160> SmallPointerStorage_141dc7440;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage_141dc7440> SmallPointerAllocator_141dc7440;

// An array of up to twenty pointers held inline, growing to a heap block as needed.
class SmallPointerArray_141dc7440 : public SmallPointerStorage_141dc7440
{
public:
    BSTArrayBase base;  // 0xa8
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_141dc7440(SmallPointerArray_141dc7440* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator_141dc7440 allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace f4m_141dc7440

// @f4 0x141dc74c0
namespace f4m_141dc74c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_141dc74c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_141dc74c0

// @f4 0x141dc7520
namespace f4m_141dc7520 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x50-byte item of the array.
struct ArrayItem150 {
    char unk[0x50];
};

void FUN_141dc6430(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem150& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x50-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t FUN_141dc7520(AlignedHeapArrayParts* array, const ArrayItem150& value)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x50);
    if (index != 0xffffffff) {
        FUN_141dc6430(array, index, 1, value);
    }
    return index;
}
}   // namespace f4m_141dc7520

// @f4 0x141dc7590
namespace f4m_141dc7590 {
// src: PC_PDB_2019 0x141dc7590 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142c496c8[];
extern uint8_t DAT_142c6b140[];
uint32_t FUN_141b10d80(uint8_t*, uint8_t*, uint32_t, uint32_t);
void FUN_141dd2330(uint8_t*, uint8_t*);

uint32_t FUN_141dc7590(uint8_t* self, uint8_t* a1)
{
    uint64_t l18[2];
    uint32_t t0;
    uint32_t r1;
    t0 = *(uint32_t*)(self + 0x8);
    *(uint64_t*)((uint8_t*)l18 + 0x8) = (uint64_t)self;
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c6b140;
    r1 = FUN_141b10d80((uint8_t*)((uint64_t)self + (uint64_t)0x10), ((uint8_t*)l18), t0, 0x18);
    *(uint64_t*)((uint8_t*)l18) = (uint64_t)DAT_142c496c8;
    if ((r1 != 0xffffffffu)) {
        if (((*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)) != (uint64_t)0)) {
            FUN_141dd2330((uint8_t*)(*(uint64_t*)(self) + (((uint64_t)r1 + ((uint64_t)r1 * (uint64_t)2)) * (uint64_t)8)), a1);
        }
    }
    return r1;
}
}   // namespace f4m_141dc7590

// @f4 0x141dc7610
namespace f4m_141dc7610 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint32_t m8;
    uint8_t padc[0x4];
    uint8_t m10;
};

struct Object2
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    void* m28;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char DAT_142c6b140[];
uint32_t FUN_141b10d80(void*, void*, uint32_t, uint32_t);

uint32_t FUN_141dc7610(Object* aValue, Object2* apArg1)
{
    StackObj20 tmp;
    uint32_t value = aValue->m8;
    tmp.m8 = aValue;
    tmp.m0 = DAT_142c6b140;
    uint32_t result = FUN_141b10d80((uint8_t*)aValue + 0x10, &tmp, value, 0x30);
    if (result != 0xFFFFFFFF)
    {
        uint64_t offset = ((uint64_t)result + (uint64_t)result * 2) * 16;
        void* dst = (uint8_t*)aValue->m0 + offset;
        if (dst != 0)
        {
            Object3* sub = (Object3*)dst;
            sub->m0 = apArg1->m0;
            sub->m10 = apArg1->m10;
            sub->m20 = apArg1->m20;
            sub->m28 = apArg1->m28;
        }
    }
    return result;
}
}   // namespace f4m_141dc7610

// @f4 0x141dc7690
namespace f4m_141dc7690 {
namespace bhkCharProxyManager {
// A trigger-volume event command: 24 bytes.
struct TriggerVolumeEventCmd {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
};
}

// The heap block of a 16-byte-aligned BSTArray: data and capacity, the array's first subobject.
struct AlignedBlock141dc7690 : BSTArrayHeapAllocator {
};

// A 16-byte-aligned heap array allocator: its block is the array's first subobject, its functor is the
// allocator-side helper AddUninitialized grows through.  src: RTTI (vtable ??_7AllocatorFunctor@?$BSTAlignedHeapArrayAllocator@$0BA@@@6B@)
template <int Alignment>
struct BSTAlignedHeapArrayAllocator {
    typedef AlignedBlock141dc7690 Allocator;

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* apAllocator) : allocator(apAllocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    uint32_t Add(const T& item);
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
// src: PC_PDB_2019 0x141dc7690
template <class T, class Allocator>
uint32_t BSTArray<T, Allocator>::Add(const T& item)
{
    uint32_t currentCapacity = capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = BSTArrayBase::AddUninitialized(functor, currentCapacity, sizeof(T));
    if (index != (uint32_t)-1) {
        new (&static_cast<T*>(data)[index]) T(item);
    }
    return index;
}

template uint32_t BSTArray<bhkCharProxyManager::TriggerVolumeEventCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(
    const bhkCharProxyManager::TriggerVolumeEventCmd& item);
}   // namespace f4m_141dc7690

// @f4 0x141dc7730
namespace f4m_141dc7730 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkNonSupportContactEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace f4m_141dc7730

// @f4 0x141dc7770
namespace f4m_141dc7770 {
struct BhkCharProxyController;  // bhkCharProxyController

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>
struct BhkCharProxyControllerPtrArraySmall160 : BSTSmallArrayHeapAllocator<160>, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkCharProxyControllerPtrArraySmall160::AddUninitialized()
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<160>> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkCharProxyController*));
}
}   // namespace f4m_141dc7770

// @f4 0x141dc77b0
namespace f4m_141dc77b0 {
struct HknpBody;  // hknpBody
class ScrapHeap;

// BSTArray<hknpBody*, BSScrapArrayAllocator>
struct HknpBodyPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HknpBodyPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(HknpBody*));
}
}   // namespace f4m_141dc77b0

// @f4 0x141dc77f0
namespace f4m_141dc77f0 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141dc77f0(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x50);
    return result2;
}
}   // namespace f4m_141dc77f0

// @f4 0x141dc7830
namespace f4m_141dc7830 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141dc7830(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x18);
    return result2;
}
}   // namespace f4m_141dc7830

// @f4 0x141dc7870
namespace f4m_141dc7870 {
uint32_t FUN_141b10d80(char*, void*, uint32_t, uint32_t);
extern char DAT_142c6b140[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_141dc7870(char* arg0)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c6b140;
    uint32_t result2 = FUN_141b10d80((arg0 + 0x10), &out1, value1, 0x30);
    return result2;
}
}   // namespace f4m_141dc7870

// @f4 0x141dc78b0
namespace f4m_141dc78b0 {
// Aligned heap allocator (16-byte alignment); the array's element data lives in front of the count.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;             // 0x00
    uint32_t capacity;      // 0x08
};

class AlignedArray_141dc78b0 : public BSTAlignedHeapArrayAllocator<16>
{
public:
    BSTArrayBase base;      // 0x10
};

uint32_t FUN_141dc78b0(AlignedArray_141dc78b0* array)
{
    uint32_t capacity = array->capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(array);
    return array->base.AddUninitialized(functor, capacity, 0x18);
}
}   // namespace f4m_141dc78b0

// @f4 0x141dc78f0
namespace f4m_141dc78f0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_141dc78f0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 160); }
}   // namespace f4m_141dc78f0

// @f4 0x141dc7900
namespace f4m_141dc7900 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_141dc7900(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0xa0);
}
}   // namespace f4m_141dc7900

// @f4 0x141dc7910
namespace f4m_141dc7910 {
class hkVector4f;
struct hknpCharacterSurfaceInfo;
class bhkCharacterProxy
{
public:
    void CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround);
};

extern "C" void* FUN_141e1d040(void* self);
extern "C" void FUN_141d6d8d0(void* world);
extern "C" void FUN_141d6d8f0(void* world);
extern "C" void FUN_141d6d8b0(void* world);
extern "C" void FUN_141e1ae70(void* collector, unsigned int bodyId, void* userData, void* ignored);
extern "C" void FUN_141e1af90(void* collector);
extern "C" void FUN_141a6c890(void* proxy, const hkVector4f* dir, hknpCharacterSurfaceInfo* ground, void* collector);

extern "C" __declspec(thread) unsigned char DAT_146a8d539;

// bhkCharacterProxy::CheckSupport  // src: PC_PDB_2019 0x141dc7910
void bhkCharacterProxy::CheckSupport(const hkVector4f& arDirection, hknpCharacterSurfaceInfo& arGround)
{
    char* self = (char*)this;
    void* sub = *(void**)(self + 0x10);
    if (sub == nullptr) return;
    void* owner = FUN_141e1d040(self);
    void* userData;
    if (owner != nullptr) userData = *(void**)((char*)owner + 0x6d0);
    else userData = nullptr;
    int state = 0;
    void* world;
    if (DAT_146a8d539 == 0) {
        if (userData != nullptr) {
            world = *(void**)((char*)userData + 0x60);
            if (world != nullptr) FUN_141d6d8d0(world);
            goto LABEL;
        }
    } else {
        state = 2;
    }
    world = nullptr;
LABEL:

    char collector[0x420];
    FUN_141e1ae70(collector, *(unsigned int*)((char*)sub + 0x30), userData, self + 0x20);
    *(void**)(self + 0x420) = userData;
    FUN_141a6c890(sub, &arDirection, &arGround, collector);
    *(void**)(self + 0x420) = nullptr;
    FUN_141e1af90(collector);
    if (world != nullptr) {
        if (state == 0) FUN_141d6d8f0(world);
        else FUN_141d6d8b0(world);
    }
}
}   // namespace f4m_141dc7910

// @f4 0x141dc7a30
namespace f4m_141dc7a30 {
// FUN_141dc7a30: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141dc7a30 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
};

struct SmallArray_141dc7a30 {
    void FUN_141dc7a30(bool a_freeMemory);

    SmallArrayAllocator_141dc7a30 allocator;  // 00
    BSTArrayBase              base;       // A8
};

void SmallArray_141dc7a30::FUN_141dc7a30(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141dc7a30

// @f4 0x141dc7ab0
namespace f4m_141dc7ab0 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_141dc7ab0();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_141dc7ab0()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_141dc7ab0

// @f4 0x141dc7ac0
namespace f4m_141dc7ac0 {
void FUN_141b11be0();

void FUN_141dc7ac0(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_141dc7ac0

// @f4 0x141dc7ad0
namespace f4m_141dc7ad0 {
// Does nothing (an empty override or callback).
void FUN_141dc7ad0()
{
}
}   // namespace f4m_141dc7ad0

// @f4 0x141dc7ae0
namespace f4m_141dc7ae0 {
struct NiRTTI;
extern const NiRTTI DAT_146577338;

class bhkCharacterProxy {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* bhkCharacterProxy::GetRTTI() const
{
    return &DAT_146577338;
}
}   // namespace f4m_141dc7ae0

// @f4 0x141dc7af0
namespace f4m_141dc7af0 {
struct Obj { char m_pad[1]; };
Obj* FUN_141dc7af0(Obj* self) { return (Obj*)((char*)self + 0x1d0); }
}   // namespace f4m_141dc7af0

// @f4 0x141dc7b00
namespace f4m_141dc7b00 {
// mov rax, qword ptr [rcx + 0x10]. // src: reasoned name

void* FUN_141dc7b00(void* self, void* a2)
{
    return *(void**)((char*)self + 0x10);
}
}   // namespace f4m_141dc7b00

// @f4 0x141dc7b10
namespace f4m_141dc7b10 {
class hknpBodyId
{
public:
    hknpBodyId() : m_value(0x7FFFFFFF)
    {
    }

    explicit hknpBodyId(unsigned int auiValue) : m_value(auiValue)
    {
    }

    unsigned int m_value;                                   // +0x00
};

class bhkCharacterProxy
{
public:
    unsigned char m_pad_0000[0x30];                         // +0x00
    unsigned int m_uiBodyId;                                // +0x30
};

class bhkCharacterProxyOwner
{
public:
    hknpBodyId GethkBodyId() const;

    unsigned char m_pad_0000[0x10];                         // +0x00
    bhkCharacterProxy* m_pProxy;                            // +0x10
};

// src: PC_PDB_2019 0x141dc7b10
hknpBodyId bhkCharacterProxyOwner::GethkBodyId() const
{
    return m_pProxy ? hknpBodyId(m_pProxy->m_uiBodyId) : hknpBodyId();
}
}   // namespace f4m_141dc7b10

// @f4 0x141dc7b50
namespace f4m_141dc7b50 {
extern char DAT_143828470;  // the default value

// Returns the part at +0xA0 of the object's target (+0x10), or the default DAT_143828470 without a target.
char* FUN_141dc7b50(const char* object)
{
    char* target = *reinterpret_cast<char* const*>(object + 0x10);
    if (target) {
        return target + 0xA0;
    }
    return &DAT_143828470;
}
}   // namespace f4m_141dc7b50

// @f4 0x141dc7b70
namespace f4m_141dc7b70 {
struct Data70
{
    uint64_t unk00;
};

struct Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Data70 unk70;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    Target* target;
};

extern Data70 DAT_143828470;

Data70* FUN_141dc7b70(Holder* holder)
{
    if (holder->target)
        return &holder->target->unk70;
    return &DAT_143828470;
}
}   // namespace f4m_141dc7b70

// @f4 0x141dc7d00
namespace f4m_141dc7d00 {
struct BSTEventSinkBhkNonSupportContactEvent;  // BSTEventSink<bhkNonSupportContactEvent>

// BSTArray<BSTEventSink<bhkNonSupportContactEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkNonSupportContactEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkNonSupportContactEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkNonSupportContactEvent*));
}
}   // namespace f4m_141dc7d00

// @f4 0x141dc7d30
namespace f4m_141dc7d30 {
struct BhkCharProxyController;  // bhkCharProxyController

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<bhkCharProxyController*, BSTSmallArrayHeapAllocator<160>>
struct BhkCharProxyControllerPtrArraySmall160 : BSTSmallArrayHeapAllocator<160>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkCharProxyControllerPtrArraySmall160::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, sizeof(BhkCharProxyController*));
}
}   // namespace f4m_141dc7d30

// @f4 0x141dc7d70
namespace f4m_141dc7d70 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown141dc7d70Functor {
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
        Unknown141dc7d70Functor functor;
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

class UnknownEvent141dc7d70;
class Unknown141dc7d70;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink141dc7d70 {
public:
    virtual ~UnknownSink141dc7d70();
    virtual int ProcessEvent(const UnknownEvent141dc7d70* event, Unknown141dc7d70* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown141dc7d70 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink141dc7d70*> sinks;
    BSTArray<UnknownSink141dc7d70*> pendingRegisters;
    BSTArray<UnknownSink141dc7d70*> pendingUnregisters;
    int8_t notifying;

    void FUN_141dc7d70(const UnknownEvent141dc7d70* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown141dc7d70::FUN_141dc7d70(const UnknownEvent141dc7d70* event)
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
}   // namespace f4m_141dc7d70
