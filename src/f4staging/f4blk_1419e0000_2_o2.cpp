// src/f4staging/f4blk_1419e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include "BSTArray.h"

// @f4 0x1419e2140
namespace f4m_1419e2140 {
extern unsigned long DAT_145b07bd4, DAT_145b02f18;
class hkMonitorStream
{
    struct TimerCommand {const char* command;unsigned int time0,time1;};
public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
    bool memoryAvailable() const {return m_end.val()<m_capacityMinus16.val();}
    char* getEnd() const {return m_end.val();}
    void setEnd(char* end) {m_end=end;}
    void TimerBegin(const char* name)
    {
        {
            TimerCommand* timer=reinterpret_cast<TimerCommand*>(getEnd());
            timer->command=name;
            timer->time0=static_cast<unsigned int>(__rdtsc());
            setEnd(reinterpret_cast<char*>(timer+1));
        }
    }
};
struct hknpSolveTaskContext
{
    const int m_threadIndex;
    hkMonitorStream& m_monitorStream;
    hknpSolveTaskContext();
};
// src: PC_PDB_2019 0x1419e2140
hknpSolveTaskContext::hknpSolveTaskContext() : m_threadIndex(static_cast<int>(reinterpret_cast<intptr_t>(TlsGetValue(DAT_145b07bd4)))), m_monitorStream(*static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)))
{
    if(m_threadIndex>0) {
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtPhysics");
        if(m_monitorStream.memoryAvailable()) m_monitorStream.TimerBegin("TtSolve");
    }
}
}   // namespace f4m_1419e2140

// @f4 0x1419e2290
namespace f4m_1419e2290 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2290)

struct hkMemoryAllocator_1419e2290 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419e2290 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419e2290 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e2290*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e2290<Elem_1419e2290>;
}   // namespace f4m_1419e2290

// @f4 0x1419e2300
namespace f4m_1419e2300 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e2300)

struct hkMemoryAllocator_1419e2300 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419e2300 {
    uint64_t f;
};

template <typename T>
struct hkArray_1419e2300 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e2300*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e2300<Elem_1419e2300>;
}   // namespace f4m_1419e2300

// @f4 0x1419e2540
namespace f4m_1419e2540 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" void* DAT_142c4a7c0;

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_1419e2540(hkObj* self, uint32_t flags) {
    self->vtbl = &DAT_142c4a7c0;
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x30 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(DAT_145b02960));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_1419e2540

// @f4 0x1419e25a0
namespace f4m_1419e25a0 {
// addr: 0x141505ed0
// src: reasoned name

class Allocator_141505ed0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer_141505ed0 {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void FUN_1419e25a0(ValueBuffer_141505ed0* buffer, Allocator_141505ed0* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419e25a0

// @f4 0x1419e2600
namespace f4m_1419e2600 {
struct TaskEntry_1419e2600
{
    void* vtable;              
    uint32_t flags;            
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray_1419e2600
{
    TaskEntry_1419e2600* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* DAT_14382a4d0;
extern uint8_t DAT_142deffe8;

void FUN_1414d7200(void* lock, void* owner, int size);

TaskEntry_1419e2600* FUN_1419e2600(TaskEntryArray_1419e2600* array, void* lock)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(lock, array, 0x30);

    TaskEntry_1419e2600* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->vtable = &DAT_142deffe8;
        slot->flags = 0xffff0001;
    }

    return array->data + array->size++;
}
}   // namespace f4m_1419e2600

// @f4 0x1419e2670
namespace f4m_1419e2670 {
struct HashSlot_1419e2670
{
    uint32_t value;
};

struct HashTable_1419e2670
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void FUN_1414d7140(HashSlot_1419e2670* slot, void* key, HashTable_1419e2670* table, int capacity, int mode);

HashSlot_1419e2670* FUN_1419e2670(HashTable_1419e2670* table, HashSlot_1419e2670* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419e2670

// @f4 0x1419e26f0
namespace f4m_1419e26f0 {
// src: PC_PDB_2019 0x1419e26f0

extern char DAT_14382a4d0[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class CellInfo {
public:
    char m_pad[8];
};

class CellInfoArray {
public:
    CellInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1419e26f0(CellInfoArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(DAT_14382a4d0);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(CellInfo)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace f4m_1419e26f0

// @f4 0x1419e2750
namespace f4m_1419e2750 {
struct TaskEntry_1419e2750
{
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct TaskEntryArray_1419e2750
{
    TaskEntry_1419e2750* data;
    int32_t size;
    uint32_t capacityBits;
};

extern void* DAT_14382a4d0;
extern uint8_t DAT_142deffe8;

void FUN_1414d7200(void* lock, void* owner, int size);

TaskEntry_1419e2750* FUN_1419e2750(TaskEntryArray_1419e2750* array)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x30);

    TaskEntry_1419e2750* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk08 = 0xffff0001;
        slot->vtable = &DAT_142deffe8;
    }

    return array->data + array->size++;
}
}   // namespace f4m_1419e2750

// @f4 0x1419e2840
namespace f4m_1419e2840 {
struct HashSlot_1419e2670;
struct HashTable_1419e2670;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* DAT_14382a4d0;
void FUN_1414d7140(HashSlot_1419e2670*,void*,HashTable_1419e2670*,int,int);

HashSlot* FUN_1419e2840(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140((HashSlot_1419e2670*)slot, &DAT_14382a4d0, (HashTable_1419e2670*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1419e2840

// @f4 0x1419e28e0
namespace f4m_1419e28e0 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_1419e28e0(Object* object, int& value)
{
    int scaled = value * 4;
    void* result = object->unknown018(&scaled);
    value = scaled / 4;
    return result;
}
}   // namespace f4m_1419e28e0

// @f4 0x1419e2920
namespace f4m_1419e2920 {
class hkMemoryAllocator {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);   // src: reasoned (slot 3)

    template <class T> T* _bufAlloc(int& numElemsInOut);
};

struct hkAabb16 {
    char d[16];   // src: reasoned
};

// src: PC_PDB_2019 0x14193b610
template <class T>
T* hkMemoryAllocator::_bufAlloc(int& numElemsInOut)
{
    int numBytes = numElemsInOut * (int)sizeof(T);
    T* p = (T*)bufAlloc(numBytes);
    numElemsInOut = numBytes / (int)sizeof(T);
    return p;
}

template hkAabb16* hkMemoryAllocator::_bufAlloc<hkAabb16>(int&);
}   // namespace f4m_1419e2920

// @f4 0x1419e2960
namespace f4m_1419e2960 {
struct Object {
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void* unknown018(int* value);
};

void* FUN_1419e2960(Object* object, uint32_t& value)
{
    int scaled = value << 5;
    void* result = object->unknown018(&scaled);
    value = scaled / 32;
    return result;
}
}   // namespace f4m_1419e2960

// @f4 0x1419e2b20
namespace f4m_1419e2b20 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2b20 (the Order 1 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<1>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace f4m_1419e2b20

// @f4 0x1419e2ca0
namespace f4m_1419e2ca0 {
struct hkAabb16_1419e2ca0 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e2ca0 {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint32_t getKey_1419e2ca0(const hkAabb16_1419e2ca0& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint_1419e2ca0(const hkAabb16_1419e2ca0& a, const hkAabb16_1419e2ca0& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 4-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 32-bit key pairs.
// src: PC_PDB_2019 0x1419e2ca0
KeyPair_1419e2ca0* hk1AxisSweepT_scanList_1419e2ca0(
    const hkAabb16_1419e2ca0& pa,
    const hkAabb16_1419e2ca0* __restrict pb,
    KeyPair_1419e2ca0* __restrict pairsOut,
    const KeyPair_1419e2ca0* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e2ca0(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e2ca0(pa, pb[1]);
        uint64_t t2 = yzDisjoint_1419e2ca0(pa, pb[2]);
        uint64_t t3 = yzDisjoint_1419e2ca0(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e2ca0(pb[0]);
                    pairsOut->m_keyB = getKey_1419e2ca0(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e2ca0(pb[1]);
                    pairsOut->m_keyB = getKey_1419e2ca0(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e2ca0(pb[2]);
                    pairsOut->m_keyB = getKey_1419e2ca0(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e2ca0(pb[3]);
                    pairsOut->m_keyB = getKey_1419e2ca0(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 4;
    }
    return pairsOut;
}
}   // namespace f4m_1419e2ca0

// @f4 0x1419e2e70
namespace f4m_1419e2e70 {
// src: PC_PDB_2019 for the bounds and key layout. Packed field names describe their contents.
struct hkAabb24_16_24
{
    union
    {
        uint64_t m_min;
        struct
        {
            uint32_t m_minLow;
            uint32_t m_minSweep;
        };
    };

    union
    {
        uint64_t m_max;
        struct
        {
            uint32_t m_maxLow;
            uint32_t m_maxSweep;
        };
    };

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb24_16_24& other) const
    {
        const uint64_t separationMask = (uint64_t(1) << 39) | (uint64_t(1) << 23);
        return ((m_max - other.m_min) | (other.m_max - m_min)) & separationMask;
    }
};

struct __declspec(align(16)) hkAabb24_16_24_WithKey : hkAabb24_16_24
{
    unsigned int m_key;
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair.
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            pairsOut->m_keyA = candidate.m_key;
            pairsOut->m_keyB = query.m_key;
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2e70
template <>
hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanList<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const uint32_t queryMaxSweep = query.m_maxSweep;
    while (sxyz[0].m_minSweep <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::AddPair(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace f4m_1419e2e70

// @f4 0x1419e2fe0
namespace f4m_1419e2fe0 {
// src: PC_PDB_2019 for the type and field names. Sixteen-bit bounds: the sweep axis is element 0, and the other
// two axes of min and max are read as one packed dword each.
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;

    // src: reasoned name; the packed y/z pair of the min or max corner
    unsigned int GetMinYz() const { return *reinterpret_cast<const unsigned int*>(&m_min[1]); }
    unsigned int GetMaxYz() const { return *reinterpret_cast<const unsigned int*>(&m_max[1]); }

    // src: reasoned name for the packed overlap test.
    uint64_t GetYzSeparation(const hkAabb16& other) const
    {
        return (uint64_t(GetMaxYz() - other.GetMinYz()) | uint64_t(other.GetMaxYz() - GetMinYz())) & 0x80008000u;
    }
};

// src: PC_PDB_2019 for the type names. The pair fields identify the two bounds.
template <typename Key, typename Bounds>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        Key m_keyA;
        Key m_keyB;
    };

    // src: reasoned name for appending a collision pair; Order 1 puts the candidate's key first, Order 0 the query's.
    template <int Order>
    static KeyPair* AddPair(KeyPair* pairsOut, const KeyPair* end, const Bounds& query,
        const Bounds& candidate, hkPadSpu<int>& numPairsSkipped)
    {
        if (pairsOut < end)
        {
            if (Order)
            {
                pairsOut->m_keyA = candidate.m_key;
                pairsOut->m_keyB = query.m_key;
            }
            else
            {
                pairsOut->m_keyA = query.m_key;
                pairsOut->m_keyB = candidate.m_key;
            }
            ++pairsOut;
        }
        else
            ++numPairsSkipped;

        return pairsOut;
    }
};

template <int Order, typename Key, typename Bounds>
typename hk1AxisSweepT<Key, Bounds>::KeyPair* hk1AxisSweepT_scanList(
    const Bounds& query, const Bounds* __restrict sxyz,
    typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<Key, Bounds>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e2fe0 (the Order 0 instance for 16-bit bounds)
template <>
hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanList<0, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    const unsigned int queryMaxSweep = query.m_max[0];
    while (sxyz[0].m_min[0] <= queryMaxSweep)
    {
        const uint64_t first = query.GetYzSeparation(sxyz[0]);
        const uint64_t second = query.GetYzSeparation(sxyz[1]);
        const uint64_t third = query.GetYzSeparation(sxyz[2]);
        const uint64_t fourth = query.GetYzSeparation(sxyz[3]);

        if ((first & second & third & fourth) == 0)
        {
            if (first == 0)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_min[0] <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned short, hkAabb16>::template AddPair<0>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace f4m_1419e2fe0
