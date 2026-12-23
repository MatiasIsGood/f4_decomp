// src/f4staging/f4blk_1419e0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419e3160
namespace f4m_1419e3160 {
struct hkAabb16_1419e3160 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e3160 {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint32_t getKey_1419e3160(const hkAabb16_1419e3160& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint_1419e3160(const hkAabb16_1419e3160& a, const hkAabb16_1419e3160& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 4-way unrolled 1-axis sweep scan against hkAabb16 list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3160
KeyPair_1419e3160* hk1AxisSweepT_scanList_1419e3160(
    const hkAabb16_1419e3160& pa,
    const hkAabb16_1419e3160* __restrict pb,
    KeyPair_1419e3160* __restrict pairsOut,
    const KeyPair_1419e3160* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e3160(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e3160(pa, pb[1]);
        uint64_t t2 = yzDisjoint_1419e3160(pa, pb[2]);
        uint64_t t3 = yzDisjoint_1419e3160(pa, pb[3]);
        if ((t0 & t1 & t2 & t3) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3160(pa);
                    pairsOut->m_keyB = getKey_1419e3160(pb[0]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3160(pa);
                    pairsOut->m_keyB = getKey_1419e3160(pb[1]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t2 == 0 && pb[2].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3160(pa);
                    pairsOut->m_keyB = getKey_1419e3160(pb[2]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t3 == 0 && pb[3].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3160(pa);
                    pairsOut->m_keyB = getKey_1419e3160(pb[3]);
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
}   // namespace f4m_1419e3160

// @f4 0x1419e3330
namespace f4m_1419e3330 {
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

// src: PC_PDB_2019 0x1419e3330 (the Order 0 instance; sibling 0x1419e2e70 is Order 1)
template <>
hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanList<0, unsigned int, hkAabb24_16_24_WithKey>(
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
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[0], numPairsSkipped);
            }
            if (second == 0 && sxyz[1].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[1], numPairsSkipped);
            }
            if (third == 0 && sxyz[2].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[2], numPairsSkipped);
            }
            if (fourth == 0 && sxyz[3].m_minSweep <= queryMaxSweep)
            {
                pairsOut = hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::template AddPair<0>(
                    pairsOut, end, query, sxyz[3], numPairsSkipped);
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3330

// @f4 0x1419e34a0
namespace f4m_1419e34a0 {
struct hkAabb16_1419e34a0 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e34a0 {
    uint16_t m_keyA;
    uint16_t m_keyB;
};

static __forceinline uint64_t yzDisjoint_1419e34a0(const hkAabb16_1419e34a0& a, const hkAabb16_1419e34a0& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 16-bit key pairs.
// src: PC_PDB_2019 0x1419e34a0
KeyPair_1419e34a0* hk1AxisSweepT_scanListPadding2_1419e34a0(
    const hkAabb16_1419e34a0& pa,
    const hkAabb16_1419e34a0* __restrict pb,
    KeyPair_1419e34a0* __restrict pairsOut,
    const KeyPair_1419e34a0* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e34a0(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e34a0(pa, pb[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pb[0].m_key;
                    pairsOut->m_keyB = pa.m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pb[1].m_key;
                    pairsOut->m_keyB = pa.m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 2;
    }
    return pairsOut;
}
}   // namespace f4m_1419e34a0

// @f4 0x1419e3580
namespace f4m_1419e3580 {
struct hkAabb16_1419e3580 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e3580 {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint32_t getKey_1419e3580(const hkAabb16_1419e3580& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint_1419e3580(const hkAabb16_1419e3580& a, const hkAabb16_1419e3580& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting swapped 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3580
KeyPair_1419e3580* hk1AxisSweepT_scanListPadding2_1419e3580(
    const hkAabb16_1419e3580& pa,
    const hkAabb16_1419e3580* __restrict pb,
    KeyPair_1419e3580* __restrict pairsOut,
    const KeyPair_1419e3580* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e3580(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e3580(pa, pb[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3580(pb[0]);
                    pairsOut->m_keyB = getKey_1419e3580(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3580(pb[1]);
                    pairsOut->m_keyB = getKey_1419e3580(pa);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 2;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3580

// @f4 0x1419e3690
namespace f4m_1419e3690 {
// src: symbol map (??$hk1AxisSweepT_scanListPadding2@$00IUhkAabb24_16_24_WithKey@@@@...); body reasoned from Havok's 1-axis sweep.

typedef unsigned int hkUint32;
typedef unsigned __int64 hkUint64;

// src: Havok (hkPadSpu<T>, reduced)
template <class T>
class hkPadSpu
{
public:
    void operator++() { ++m_storage; }

    T m_storage;
};

// src: Havok (hkAabb24_16_24: min and max packed as 24/16/24 bits in 64-bit words; x is in the high word)
struct hkAabb24_16_24
{
    // nonzero when the two boxes are disjoint along y or z (the guard bits of the packed differences)
    hkUint64 yzDisjoint(const hkAabb24_16_24& other) const
    {
        return ((m_max - other.m_min) | (other.m_max - m_min)) & 0x8000800000ull;
    }
    hkUint32 getMinX() const { return ((const hkUint32*)&m_min)[1]; }
    hkUint32 getMaxX() const { return ((const hkUint32*)&m_max)[1]; }

    hkUint64 m_min;   // 00
    hkUint64 m_max;   // 08
};

struct hkAabb24_16_24_WithKey : public hkAabb24_16_24
{
    hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;   // 10
    hkUint32 m_pad[3];
};

// src: Havok (hk1AxisSweepT<T, AABB>, reduced)
template <class T, class AABB>
struct hk1AxisSweepT
{
    struct KeyPair
    {
        T m_keyA;
        T m_keyB;
    };
};

template <bool flip, class T, class AABB>
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AABB& aabb, const AABB* __restrict pa, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    hkUint32 maxX = aabb.getMaxX();
    while (pa[0].getMinX() <= maxX)
    {
        hkUint64 ov0 = aabb.yzDisjoint(pa[0]);
        hkUint64 ov1 = aabb.yzDisjoint(pa[1]);
        if (!(ov0 & ov1))
        {
            if (!ov0)
            {
                if (pairsOut < end)
                {
                    if (flip)
                    {
                        pairsOut->m_keyA = pa[0].getKey();
                        pairsOut->m_keyB = aabb.getKey();
                    }
                    else
                    {
                        pairsOut->m_keyA = aabb.getKey();
                        pairsOut->m_keyB = pa[0].getKey();
                    }
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
            if (!ov1 && pa[1].getMinX() <= maxX)
            {
                if (pairsOut < end)
                {
                    if (flip)
                    {
                        pairsOut->m_keyA = pa[1].getKey();
                        pairsOut->m_keyB = aabb.getKey();
                    }
                    else
                    {
                        pairsOut->m_keyA = aabb.getKey();
                        pairsOut->m_keyB = pa[1].getKey();
                    }
                    pairsOut++;
                }
                else
                {
                    ++numPairsSkipped;
                }
            }
        }
        pa += 2;
    }
    return pairsOut;
}

template hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* hk1AxisSweepT_scanListPadding2<true, hkUint32, hkAabb24_16_24_WithKey>(
    const hkAabb24_16_24_WithKey& aabb, const hkAabb24_16_24_WithKey* __restrict pa,
    hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<hkUint32, hkAabb24_16_24_WithKey>::KeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped);
}   // namespace f4m_1419e3690

// @f4 0x1419e3770
namespace f4m_1419e3770 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;

    static uint64_t yzDisjoint(const hkAabb16& a, const hkAabb16& b) {
        uint32_t x = *reinterpret_cast<const uint32_t*>(&a.m_max[1]) - *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
        uint32_t y = *reinterpret_cast<const uint32_t*>(&b.m_max[1]) - *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
        return (static_cast<uint64_t>(x) | static_cast<uint64_t>(y)) & 0x80008000u;
    }
};

template <typename KeyType, typename AabbType>
struct hk1AxisSweepT {
    struct KeyPair {
        KeyType m_keyA;
        KeyType m_keyB;
    };
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
};

// src: PC_PDB_2019 0x1419e3770
template <int T, typename KeyType, typename AabbType>
typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* hk1AxisSweepT_scanListPadding2(
    const AabbType& query,
    const AabbType* __restrict sxyz,
    typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<KeyType, AabbType>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped)
{
    uint32_t maxX = query.m_max[0];
    while (sxyz[0].m_min[0] <= maxX) {
        uint64_t d0 = hkAabb16::yzDisjoint(query, sxyz[0]);
        uint64_t d1 = hkAabb16::yzDisjoint(query, sxyz[1]);
        if ((d0 & d1) == 0) {
            if (d0 == 0) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped.m_storage++;
                }
            }
            if (d1 == 0 && sxyz[1].m_min[0] <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = query.m_key;
                    pairsOut->m_keyB = sxyz[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped.m_storage++;
                }
            }
        }
        sxyz += 2;
    }
    return pairsOut;
}

template hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListPadding2<0, unsigned short, hkAabb16>(
    const hkAabb16& query,
    const hkAabb16* __restrict sxyz,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict end,
    hkPadSpu<int>& numPairsSkipped);
}   // namespace f4m_1419e3770

// @f4 0x1419e3850
namespace f4m_1419e3850 {
struct hkAabb16_1419e3850 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_keyHi;
};

struct KeyPair_1419e3850 {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint32_t getKey_1419e3850(const hkAabb16_1419e3850& a) {
    return static_cast<uint32_t>(a.m_key) | (static_cast<uint32_t>(a.m_keyHi) << 16);
}
static __forceinline uint64_t yzDisjoint_1419e3850(const hkAabb16_1419e3850& a, const hkAabb16_1419e3850& b) {
    uint32_t amin = *reinterpret_cast<const uint32_t*>(&a.m_min[1]);
    uint32_t amax = *reinterpret_cast<const uint32_t*>(&a.m_max[1]);
    uint32_t bmin = *reinterpret_cast<const uint32_t*>(&b.m_min[1]);
    uint32_t bmax = *reinterpret_cast<const uint32_t*>(&b.m_max[1]);
    return (static_cast<uint64_t>(amax - bmin) | static_cast<uint64_t>(bmax - amin)) & 0x80008000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb16 list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3850
KeyPair_1419e3850* hk1AxisSweepT_scanListPadding2_1419e3850(
    const hkAabb16_1419e3850& pa,
    const hkAabb16_1419e3850* __restrict pb,
    KeyPair_1419e3850* __restrict pairsOut,
    const KeyPair_1419e3850* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[0];
    while (pb[0].m_min[0] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e3850(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e3850(pa, pb[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3850(pa);
                    pairsOut->m_keyB = getKey_1419e3850(pb[0]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[0] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = getKey_1419e3850(pa);
                    pairsOut->m_keyB = getKey_1419e3850(pb[1]);
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 2;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3850

// @f4 0x1419e3960
namespace f4m_1419e3960 {
struct hkAabb24_16_24_WithKey_1419e3960 {
    uint32_t m_min[2];
    uint32_t m_max[2];
    uint32_t m_key;
    uint32_t m_pad[3];
};

struct KeyPair_1419e3960 {
    uint32_t m_keyA;
    uint32_t m_keyB;
};

static __forceinline uint64_t yzDisjoint_1419e3960(const hkAabb24_16_24_WithKey_1419e3960& a, const hkAabb24_16_24_WithKey_1419e3960& b) {
    uint64_t amin = *reinterpret_cast<const uint64_t*>(&a.m_min[0]);
    uint64_t amax = *reinterpret_cast<const uint64_t*>(&a.m_max[0]);
    uint64_t bmin = *reinterpret_cast<const uint64_t*>(&b.m_min[0]);
    uint64_t bmax = *reinterpret_cast<const uint64_t*>(&b.m_max[0]);
    return ((amax - bmin) | (bmax - amin)) & 0x0000008000800000ULL;
}

// 2-way unrolled 1-axis sweep scan against hkAabb24_16_24_WithKey list emitting 32-bit key pairs.
// src: PC_PDB_2019 0x1419e3960
KeyPair_1419e3960* hk1AxisSweepT_scanListPadding2_1419e3960(
    const hkAabb24_16_24_WithKey_1419e3960& pa,
    const hkAabb24_16_24_WithKey_1419e3960* __restrict pb,
    KeyPair_1419e3960* __restrict pairsOut,
    const KeyPair_1419e3960* __restrict pairsEnd,
    int& numPairsSkipped)
{
    uint32_t maxX = pa.m_max[1];
    while (pb[0].m_min[1] <= maxX) {
        uint64_t t0 = yzDisjoint_1419e3960(pa, pb[0]);
        uint64_t t1 = yzDisjoint_1419e3960(pa, pb[1]);
        if ((t0 & t1) == 0) {
            if (t0 == 0) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[0].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
            if (t1 == 0 && pb[1].m_min[1] <= maxX) {
                if (pairsOut < pairsEnd) {
                    pairsOut->m_keyA = pa.m_key;
                    pairsOut->m_keyB = pb[1].m_key;
                    pairsOut++;
                } else {
                    numPairsSkipped++;
                }
            }
        }
        pb += 2;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3960

// @f4 0x1419e3a40
namespace f4m_1419e3a40 {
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

static inline hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    unsigned short keyA, unsigned short keyB, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = keyA;
        pairsOut->m_keyB = keyB;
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

// src: PC_PDB_2019 0x1419e3a40 (the direction 1 instance of 0x1419e3ed0: the pair keys swap)
template <> hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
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
                pairsOut = outputPair(pairsOut, end, sxyz[0].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[1].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[2].m_key, query.m_key, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[3].m_key, query.m_key, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3a40

// @f4 0x1419e3bb0
namespace f4m_1419e3bb0 {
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

// src: PC_PDB_2019 0x1419e3bb0 (the 32-bit key, direction 1 instance of 0x1419e3ed0)
template <> hk1AxisSweepT<unsigned int, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned int, hkAabb16>(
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
                pairsOut = outputPair(pairsOut, end, sxyz[0], query, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[1], query, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[2], query, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, sxyz[3], query, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3bb0

// @f4 0x1419e3d80
namespace f4m_1419e3d80 {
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
typename hk1AxisSweepT<T, AABB>::KeyPair* hk1AxisSweepT_scanListSIMD(
    const AABB& query, const AABB* __restrict sxyz, const unsigned short* yzMin,
    const unsigned short* yzMax, typename hk1AxisSweepT<T, AABB>::KeyPair* __restrict pairsOut,
    const typename hk1AxisSweepT<T, AABB>::KeyPair* end, hkPadSpu<int>& numPairsSkipped);

// src: PC_PDB_2019 0x1419e3d80
template <> hk1AxisSweepT<unsigned int, hkAabb24_16_24_WithKey>::KeyPair*
hk1AxisSweepT_scanListSIMD<1, unsigned int, hkAabb24_16_24_WithKey>(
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
                    pairsOut->m_keyA = sxyz[0].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 2) && sxyz[1].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[1].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 4) && sxyz[2].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[2].m_key;
                    pairsOut->m_keyB = query.m_key;
                    ++pairsOut;
                } else {
                    ++numPairsSkipped;
                }
            }
            if ((mask & 8) && sxyz[3].m_min.m_comp.m_xxxhy <= maxX) {
                if (pairsOut < end) {
                    pairsOut->m_keyA = sxyz[3].m_key;
                    pairsOut->m_keyB = query.m_key;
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
}   // namespace f4m_1419e3d80

// @f4 0x1419e3ed0
namespace f4m_1419e3ed0 {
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

static inline hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* outputPair(
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
    unsigned short keyA, unsigned short keyB, hkPadSpu<int>& numPairsSkipped)
{
    if (pairsOut < end) {
        pairsOut->m_keyA = keyA;
        pairsOut->m_keyB = keyB;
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

// src: PC_PDB_2019 0x1419e3ed0
template <> hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair*
hk1AxisSweepT_scanListSIMD<0, unsigned short, hkAabb16>(
    const hkAabb16& query, const hkAabb16* __restrict sxyz,
    const unsigned short* yzMin, const unsigned short* yzMax,
    hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* __restrict pairsOut,
    const hk1AxisSweepT<unsigned short, hkAabb16>::KeyPair* end,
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
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[0].m_key, numPairsSkipped);
            }
            if ((mask & 2) && sxyz[1].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[1].m_key, numPairsSkipped);
            }
            if ((mask & 4) && sxyz[2].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[2].m_key, numPairsSkipped);
            }
            if ((mask & 8) && sxyz[3].m_min[0] <= maxX) {
                pairsOut = outputPair(pairsOut, end, query.m_key, sxyz[3].m_key, numPairsSkipped);
            }
        }
        sxyz += 4;
        yzMin += 8;
        yzMax += 8;
    }
    return pairsOut;
}
}   // namespace f4m_1419e3ed0
