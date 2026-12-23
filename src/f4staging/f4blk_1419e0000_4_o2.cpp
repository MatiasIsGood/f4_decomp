// src/f4staging/f4blk_1419e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1419e4040
namespace f4m_1419e4040 {
// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h:105-108 (layout); body ported from the matched sibling scanListSIMD
struct hkAabb16 {
    __declspec(align(16)) hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 DAT_142df0130[4];

// The 32-bit key of a box: the low and high key halves.
static inline hkUint32 getKey(const hkAabb16& aabb)
{
    return hkUint32(aabb.m_key) | (hkUint32(aabb.m_key1) << 16);
}

static inline hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    const hkAabb16& a, const hkAabb16& b, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = getKey(a);
        pairsOut->m_keyB = getKey(b);
        ++pairsOut;
    } else {
        ++numPairsSkipped;
    }
    return pairsOut;
}

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e4040 (the 32-bit key instance of 0x1419e3ed0)
template <> hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<0, unsigned int, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(DAT_142df0130);
    const unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace f4m_1419e4040

// @f4 0x1419e4210
namespace f4m_1419e4210 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: Havok 2014.1.0 SDK
struct hkAabb24_16_24 {
    struct Coords {
        struct { unsigned int m_lyzzz; unsigned int m_xxxhy; } m_comp;
    };
    __declspec(align(16)) Coords m_min;
    Coords m_max;
};
struct hkAabb24_16_24_WithKey : hkAabb24_16_24 { unsigned int m_key; };
template <typename T, typename AABB> class hk1AxisSweepT {
public:
    struct KeyPair { T m_keyA; T m_keyB; };
};

extern __declspec(align(16)) const hkUint32 DAT_142df0130[4];

template <int direction, typename T, typename AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD_1419e4210(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e4210
template <> hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanListSIMD_1419e4210<1, unsigned int, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& query, const hkAabb24_16_24_WithKey* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair* end,
    hkPadSpu<int>& numPairsSkipped)
{
    hkIntVector bounds, yz, queryMax, queryMin;
    bounds.load<4>(reinterpret_cast<const hkUint32*>(&query));
    yz.setShiftLeft128<2>(bounds);
    queryMax.setBroadcast<2>(yz);
    queryMin.setBroadcast<0>(yz);
    hkIntVector andBits;
    andBits.load<4>(DAT_142df0130);
    const unsigned int maxX = query.m_max.m_comp.m_xxxhy;
    while (sxyz->m_min.m_comp.m_xxxhy <= maxX) {
        hkIntVector mins, maxs, zero;
        mins.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMin));
        maxs.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(yzMax));
        maxs.setSubU32(maxs, queryMin);
        mins.setSubU32(queryMax, mins);
        maxs.setOr(maxs, mins);
        maxs.setAnd(maxs, andBits);
        zero.setZero();
        const int mask = zero.compareEqualS32(maxs).getMask();
        if (mask) {
            if (mask & 1) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[0].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 2) && sxyz[1].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[1].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 4) && sxyz[2].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[2].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 8) && sxyz[3].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[3].m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace f4m_1419e4210

// @f4 0x1419e4370
namespace f4m_1419e4370 {
// The heap every buffer's block comes from.
class Allocator;

extern void* DAT_14382a4d0;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap_1419e4370 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray_1419e4370 {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap_1419e4370& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray_1419e4370* FUN_1419e4370(ItemArray_1419e4370* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray_1419e4370::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray_1419e4370::Allocate(*reinterpret_cast<BufferHeap_1419e4370*>(reinterpret_cast<Allocator*>(&DAT_14382a4d0)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray_1419e4370::kNotOwned);
    return array;
}
}   // namespace f4m_1419e4370

// @f4 0x1419e43f0
namespace f4m_1419e43f0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1419e43f0()
{
    return DAT_14382a4d0;
}

struct Element_1419e43f0 {
    char bytes[0x10];
};

struct Array_1419e43f0 {
    Element_1419e43f0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1419e43f0 (hkArray<hkAabb16,hkContainerHeapAllocator>::hkArray<hkAabb16,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1419e43f0* FUN_1419e43f0(Array_1419e43f0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1419e43f0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1419e43f0);
        data = (Element_1419e43f0*)getAllocator_1419e43f0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1419e43f0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1419e43f0

// @f4 0x1419e4470
namespace f4m_1419e4470 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4d0;  // hkContainerHeapAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1419e4470()
{
    return DAT_14382a4d0;
}

struct Element_1419e4470 {
    char bytes[0x20];
};

struct Array_1419e4470 {
    Element_1419e4470* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1419e4470 (hkArray<hkAabb24_16_24_WithKey,hkContainerHeapAllocator>::hkArray<hkAabb24_16_24_WithKey,hkContainerHeapAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1419e4470* FUN_1419e4470(Array_1419e4470* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1419e4470* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1419e4470);
        data = (Element_1419e4470*)getAllocator_1419e4470().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1419e4470);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1419e4470

// @f4 0x1419e4530
namespace f4m_1419e4530 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_1419e4530(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1419e4530

// @f4 0x1419e4590
namespace f4m_1419e4590 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e4590)

struct hkMemoryAllocator_1419e4590 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419e4590 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1419e4590 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e4590*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e4590<Elem_1419e4590>;
}   // namespace f4m_1419e4590

// @f4 0x1419e4630
namespace f4m_1419e4630 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419e4630)

struct hkMemoryAllocator_1419e4630 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419e4630 {
    uint32_t f;
};

template <typename T>
struct hkArrayBase_1419e4630 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419e4630& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419e4630<Elem_1419e4630>;
}   // namespace f4m_1419e4630

// @f4 0x1419e4690
namespace f4m_1419e4690 {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x1419e4690)

struct hkMemoryAllocator_1419e4690 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem_1419e4690 {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase_1419e4690 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator_1419e4690& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase_1419e4690<Elem_1419e4690>;
}   // namespace f4m_1419e4690

// @f4 0x1419e4750
namespace f4m_1419e4750 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e4750)

struct hkMemoryAllocator_1419e4750 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419e4750 {
    uint32_t f;
};

template <typename T>
struct hkArray_1419e4750 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e4750*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e4750<Elem_1419e4750>;
}   // namespace f4m_1419e4750

// @f4 0x1419e47b0
namespace f4m_1419e47b0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1419e47b0)

struct hkMemoryAllocator_1419e47b0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1419e47b0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_1419e47b0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1419e47b0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1419e47b0<Elem_1419e47b0>;
}   // namespace f4m_1419e47b0

// @f4 0x1419e4b40
namespace f4m_1419e4b40 {
struct hkAabb16_1419e4b40 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e4b40 {
    uint16_t m_keyA;
    uint16_t m_keyB;
};

static __forceinline uint64_t yzDisjoint_1419e4b40(const hkAabb16_1419e4b40& a, const hkAabb16_1419e4b40& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

static __forceinline KeyPair_1419e4b40* scanList_1419e4b40(
    const hkAabb16_1419e4b40& pa,
    const hkAabb16_1419e4b40* __restrict pb,
    KeyPair_1419e4b40* __restrict pairsOut,
    const KeyPair_1419e4b40* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e4b40(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e4b40(pa, pb[1]);
        uint64_t t2 = yzDisjoint_1419e4b40(pa, pb[2]);
        uint64_t t3 = yzDisjoint_1419e4b40(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[2].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[3].m_key;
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

// Single-list 1-axis sweep-and-prune collision test over sorted hkAabb16 entries with 16-bit keys.
// src: PC_PDB_2019 0x1419e4b40
int collide_1419e4b40(
    const hkAabb16_1419e4b40* pa,
    int numA,
    KeyPair_1419e4b40* __restrict pairsOut,
    int maxNumPairs,
    int& numPairsSkipped)
{
    const KeyPair_1419e4b40* pairsEnd = pairsOut + maxNumPairs;
    numPairsSkipped = 0;
    KeyPair_1419e4b40* cur = pairsOut;
    for (int i = numA - 1; i > 0; --i, ++pa) {
        cur = scanList_1419e4b40(*pa, pa + 1, cur, pairsEnd, numPairsSkipped);
    }
    return static_cast<int>(cur - pairsOut);
}
}   // namespace f4m_1419e4b40
