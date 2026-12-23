// src/f4staging/f4blk_141b10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <random>

// @f4 0x141b12450
namespace f4m_141b12450 {
void FUN_141b10d00(void*);

void* FUN_141b12450(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_141b12450

// @f4 0x141b124a0
namespace f4m_141b124a0 {
void FUN_141b10d00(void*);

void* FUN_141b124a0(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    FUN_141b10d00(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace f4m_141b124a0

// @f4 0x141b124e0
namespace f4m_141b124e0 {
// FUN_141b124e0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b124e0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141b124e0 {
    void FUN_141b124e0();

    SmallArrayAllocator_141b124e0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b124e0::FUN_141b124e0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141b124e0

// @f4 0x141b12530
namespace f4m_141b12530 {
// FUN_141b12530: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b12530 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_141b12530 {
    void FUN_141b12530();

    SmallArrayAllocator_141b12530 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b12530::FUN_141b12530()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_141b12530

// @f4 0x141b12590
namespace f4m_141b12590 {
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

void* FUN_141b12590(void** self, uint32_t flags) {
    *self = DAT_142c496c8;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b12590

// @f4 0x141b125e0
namespace f4m_141b125e0 {
// FUN_141b125e0: BSTSmallArray<uint32_t, 3>::push_back: makes room for one more element
// (inline buffer or heap block) and copies the value in. Returns the new index.

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t Capacity() const { return capacityAndFlag & 0x7fffffff; }
    void* Buffer() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(storage.local) : storage.heap; }

    uint32_t capacityAndFlag;
    unsigned char pad04[0x4];
    union
    {
        void* heap;
        unsigned char local[N];
    } storage;
};

struct SmallUIntArray
{
    uint32_t FUN_141b125e0(const uint32_t& a_value);

    BSTSmallArrayHeapAllocator<12> allocator;
    BSTArrayBase base;
};

uint32_t SmallUIntArray::FUN_141b125e0(const uint32_t& a_value)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.Capacity(), sizeof(uint32_t));
    new (static_cast<uint32_t*>(allocator.Buffer()) + index) uint32_t(a_value);
    return index;
}
}   // namespace f4m_141b125e0

// @f4 0x141b12650
namespace f4m_141b12650 {
// The heap-or-inline block of a BSTSmallArray: the top bit of the capacity word marks the inline buffer.
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > vtable)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    void* data;
    uint32_t localTail;
};

bool FUN_141b10f40(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// A BSTSmallArray of 4-byte items with 12 bytes of inline storage.
class BSTSmallArrayU32 : public BSTSmallArrayHeapAllocator<12>, public BSTArrayBase {
public:
    uint32_t Append(const uint32_t* items, uint32_t count);
};

void FUN_141b123b0(BSTSmallArrayU32* array, uint32_t index, uint32_t count, const uint32_t* items);

// Reasoned name: grows the array by count items, copies them in at the end and returns the index of the first one,
// or -1 if the block could not grow.
uint32_t BSTSmallArrayU32::Append(const uint32_t* items, uint32_t count)
{
    uint32_t index = size;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor(this);
    if (!FUN_141b10f40(this, functor, capacity & 0x7FFFFFFF, index + count, sizeof(uint32_t)))
        return (uint32_t)-1;
    FUN_141b123b0(this, size, count, items);
    size += count;
    return index;
}
}   // namespace f4m_141b12650

// @f4 0x141b126f0
namespace f4m_141b126f0 {
extern const void* const DAT_142e0ad38[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4_141b126f0(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e0ad38, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x18)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace f4m_141b126f0

// @f4 0x141b12730
namespace f4m_141b12730 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_141b12730(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 12); }
}   // namespace f4m_141b12730

// @f4 0x141b12740
namespace f4m_141b12740 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_141b12740(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0xc);
}
}   // namespace f4m_141b12740

// @f4 0x141b12750
namespace f4m_141b12750 {
// FUN_141b12750: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_141b12750 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

struct SmallArray_141b12750 {
    void FUN_141b12750(bool a_freeMemory);

    SmallArrayAllocator_141b12750 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_141b12750::FUN_141b12750(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_141b12750

// @f4 0x141b12790
namespace f4m_141b12790 {
class PinnedArrayAllocator;
void FUN_141b11be0(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void FUN_141b12790();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::FUN_141b12790()
{
    FUN_141b11be0(allocator);
}
}   // namespace f4m_141b12790

// @f4 0x141b127a0
namespace f4m_141b127a0 {
void FUN_141b11be0();

void FUN_141b127a0(void)
{
    FUN_141b11be0();
    return;
}
}   // namespace f4m_141b127a0

// @f4 0x141b127b0
namespace f4m_141b127b0 {
// Does nothing (an empty override or callback).
void FUN_141b127b0()
{
}
}   // namespace f4m_141b127b0

// @f4 0x141b12860
namespace f4m_141b12860 {
// Grows the array at self + 0x18 by one item.  src: traced callee
extern "C" void FUN_141b10e10(void* base, void* functor, void* data, uint32_t size, uint32_t a2, uint32_t itemSize);

// The small-buffer allocator; only its address is used here.  src: RTTI (template argument $0M = 12)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* m_pData;
};

// Appends one item to the small array.  src: reasoned name
void FUN_141b12860(char* self, uint32_t a2)
{
    uint32_t flags = *(uint32_t*)self;
    uint32_t size = flags & 0x7fffffffu;
    void* data = (flags & 0x80000000u) ? self + 8 : *(void**)(self + 8);

    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12> > functor((BSTSmallArrayHeapAllocator<12>*)self);

    FUN_141b10e10(self + 0x18, &functor, data, size, a2, 4);
}
}   // namespace f4m_141b12860

// @f4 0x141b128b0
namespace f4m_141b128b0 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::MoveItems  // src: PDB 1.10.155
void FUN_141b128b0(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;
    pThis->Base.MoveItems(pBuffer, aiDestIndex, aiSrcIndex, aiCount, 4u);
}
}   // namespace f4m_141b128b0

// @f4 0x141b12980
namespace f4m_141b12980 {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize4(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x4);
    entries->size -= count;
}
}   // namespace f4m_141b12980

// @f4 0x141b12a00
namespace f4m_141b12a00 {
struct BSTSmallArrayCore {
    uint32_t uiUsingInternalBuffer;
    union {
        void* pExternal;
        float Buffer[1];
    } Buffer;
};

struct BSTSmallArrayExtendedBuffer {
    BSTSmallArrayCore Core;
    char pad[0x8];
    BSTArrayBase Base;
};

// BSTArray<float,BSTSmallArrayHeapAllocator<12> >::RemoveFast  // src: PDB 1.10.155
void FUN_141b12a00(BSTSmallArrayExtendedBuffer* pThis, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t uOriginalCount = aiHowMany;
    uint32_t uRemaining = pThis->Base.size - aiIndex;
    uint32_t uAvailable = uRemaining - aiHowMany;
    if (uAvailable < aiHowMany)
        aiHowMany = uAvailable;
    uint32_t uSrcIndex = pThis->Base.size - aiHowMany;

    void* pBuffer;
    if (pThis->Core.uiUsingInternalBuffer & 0x80000000)
        pBuffer = (void*)&pThis->Core.Buffer;
    else
        pBuffer = pThis->Core.Buffer.pExternal;

    pThis->Base.MoveItems(pBuffer, aiIndex, uSrcIndex, aiHowMany, 4u);
    pThis->Base.size -= uOriginalCount;
}
}   // namespace f4m_141b12a00

// @f4 0x141b12a70
namespace f4m_141b12a70 {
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
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<float, BSTSmallArrayHeapAllocator<12>>
struct FloatArraySmall12 : BSTSmallArrayHeapAllocator<12>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void FloatArraySmall12::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<12>> allocator(this);
    FUN_141b10f40(*this, allocator, currentCapacity, newSize, 4  /* sizeof(float) */);
}
}   // namespace f4m_141b12a70

// @f4 0x141b12b10
namespace f4m_141b12b10 {
// src: PC_PDB_2019 0x141b12b10

extern std::mt19937 DAT_143844430;
extern const float DAT_1438457c0;
extern const float DAT_1438457c4;
extern const float DAT_142dcb030;
extern float DAT_145b5aea0[512];
extern bool DAT_145b5ae90;

namespace BSRandom {
void Init(unsigned int aSeed);
}

void BSRandom::Init(unsigned int aSeed)
{
    if (!DAT_145b5ae90) {
        DAT_143844430.seed(1);
        float fRange = DAT_1438457c4 - DAT_1438457c0;
        for (float* pValue = DAT_145b5aea0; pValue != DAT_145b5aea0 + 512; ++pValue)
            *pValue = static_cast<float>(DAT_143844430()) * DAT_142dcb030 * fRange + DAT_1438457c0;
        DAT_145b5ae90 = true;
    }
    DAT_143844430.seed(aSeed ? aSeed : 1);
}
}   // namespace f4m_141b12b10

// @f4 0x141b12c80
namespace f4m_141b12c80 {
extern char DAT_143844430;
extern float DAT_1438457c4;
extern float DAT_1438457c0;
extern float DAT_142dcb030;
extern uint32_t FUN_141b13390(char* generator);

uint32_t FUN_141b12c80(uint32_t count)
{
    if (count <= 1)
        return 0;
    float f = ((DAT_1438457c4 - DAT_1438457c0) * ((float)(uint64_t)FUN_141b13390(&DAT_143844430) * DAT_142dcb030) + DAT_1438457c0) * (float)(uint64_t)count;
    return (uint32_t)(int64_t)f;
}
}   // namespace f4m_141b12c80

// @f4 0x141b12cf0
namespace f4m_141b12cf0 {
extern int DAT_1438457b8;
extern int DAT_1438457bc;
extern unsigned char DAT_143844430[];
void FUN_141b13070(void*, void*, int, int);

void FUN_141b12cf0()
{
    FUN_141b13070(&DAT_1438457b8, DAT_143844430, DAT_1438457b8, DAT_1438457bc);
}
}   // namespace f4m_141b12cf0

// @f4 0x141b12d20
namespace f4m_141b12d20 {
extern char DAT_143844430;
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern float DAT_142dcb030;
uint32_t FUN_141b13390(void* generator);

int FUN_141b12d20(int low, int high)
{
    if (high == 0)
        return 0;
    uint32_t range = high - low;
    float scale = (float)(FUN_141b13390(&DAT_143844430)) * DAT_142dcb030 * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
    return (int)(int64_t)(scale * (float)range) + low;
}
}   // namespace f4m_141b12d20

// @f4 0x141b12db0
namespace f4m_141b12db0 {
extern unsigned char DAT_143844430[];
extern uint32_t DAT_1438457b8;
extern uint32_t DAT_1438457bc;

void FUN_141b13070(void*, void*, uint32_t, uint32_t);

void FUN_141b12db0()
{
    FUN_141b13070(&DAT_1438457b8, DAT_143844430, DAT_1438457b8, DAT_1438457bc);
}
}   // namespace f4m_141b12db0

// @f4 0x141b12de0
namespace f4m_141b12de0 {
// src: reasoned name -- RNG-driven interpolation of an integer interval
extern "C" {
extern unsigned char DAT_143844430[];
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern float DAT_142dcb030;
unsigned int FUN_141b13390(void* state);
}

int FUN_141b12de0(int a, int b)
{
    int64_t r = FUN_141b13390(DAT_143844430);
    float f = (float)r * DAT_142dcb030;
    f = f * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
    return a + (int)(f * (float)(b - a));
}
}   // namespace f4m_141b12de0

// @f4 0x141b12e50
namespace f4m_141b12e50 {
extern uint8_t DAT_143844430[];
extern float DAT_142dcb030;
extern float DAT_1438457c0;
extern float DAT_1438457c4;
uint64_t FUN_141b13390(uint64_t);

float FUN_141b12e50(float arg1,float arg2)
{
  uint32_t value1;

  value1 = (uint32_t)(FUN_141b13390((uint64_t)(DAT_143844430)));
  return ((DAT_1438457c4 - DAT_1438457c0) * ((float)value1 * DAT_142dcb030) + DAT_1438457c0) *
         (arg2 - arg1) + arg1;
}
}   // namespace f4m_141b12e50

// @f4 0x141b12ec0
namespace f4m_141b12ec0 {
struct RandomGenerator;
extern RandomGenerator DAT_143844430;
uint32_t FUN_141b13390(RandomGenerator* generator);
extern float DAT_1438457c0;
extern float DAT_1438457c4;
extern const float DAT_142dcb030;

// A random float in the configured [min, max) range.
float FUN_141b12ec0() {
    return static_cast<float>(FUN_141b13390(&DAT_143844430)) * DAT_142dcb030 * (DAT_1438457c4 - DAT_1438457c0) + DAT_1438457c0;
}
}   // namespace f4m_141b12ec0

// @f4 0x141b12f10
namespace f4m_141b12f10 {
// src: reasoned name — indexed float table lookup, target index masked to 9 bits.
extern "C" {
    extern float DAT_145b5aea0[];
}

float FUN_141b12f10(int index)
{
    return DAT_145b5aea0[index & 0x1ff];
}
}   // namespace f4m_141b12f10

// @f4 0x141b12f30
namespace f4m_141b12f30 {
extern "C" uint32_t FUN_141b13390(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_1438457cc;
extern "C" float DAT_1438457c8;
extern "C" float DAT_142dcb030;

extern "C" float FUN_141b12f30()
{
    uint32_t n = FUN_141b13390(&DAT_143844430);
    float a = DAT_1438457cc;
    float b = DAT_1438457c8;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace f4m_141b12f30

// @f4 0x141b12f80
namespace f4m_141b12f80 {
extern "C" uint32_t FUN_141b13390(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_145b5b6a4;
extern "C" float DAT_145b5b6a0;
extern "C" float DAT_142dcb030;

extern "C" float FUN_141b12f80()
{
    uint32_t n = FUN_141b13390(&DAT_143844430);
    float a = DAT_145b5b6a4;
    float b = DAT_145b5b6a0;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    return x;
}
}   // namespace f4m_141b12f80

// @f4 0x141b12fd0
namespace f4m_141b12fd0 {
extern "C" uint32_t FUN_141b13390(void* self);
extern "C" char DAT_143844430;
extern "C" float DAT_145b5b6a4;
extern "C" float DAT_145b5b6a0;
extern "C" float DAT_142dcb030;
extern "C" float DAT_142c49dd8;

extern "C" float FUN_141b12fd0()
{
    uint32_t n = FUN_141b13390(&DAT_143844430);
    float a = DAT_145b5b6a4;
    float b = DAT_145b5b6a0;
    float x = static_cast<float>(n);
    x = x * DAT_142dcb030;
    x = x * (a - b);
    x = x + b;
    x = x - DAT_142c49dd8;
    return x;
}
}   // namespace f4m_141b12fd0
