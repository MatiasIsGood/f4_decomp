// src/f4staging/f4blk_141980000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141984300
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141984300 {
// src: rebuilt from the listing and PDB layouts; hk1AxisSweep.h / hk1AxisSweep.inl in the Havok 2014 SDK (AabbInt::getKey, yzDisjoint HK_FORCE_INLINE at hk1AxisSweep.h:44-60 / 88-98)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
struct hkKeyPair;
struct hkKeyPair
{
    unsigned int m_keyA;
    unsigned int m_keyB;
};
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static int collide(hk1AxisSweep::AabbInt const * pa, int numA, hk1AxisSweep::AabbInt const * pb, int numB, hkKeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped);
};

template<int flip>
__forceinline hkKeyPair* hk1AxisSweep_appendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkKeyPair* __restrict pairOut, const hkKeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    if (pairOut < end)
    {
        if (!flip)
        {
            pairOut->m_keyA = aabb0.getKey();
            pairOut->m_keyB = aabb1.getKey();
        }
        else
        {
            pairOut->m_keyA = aabb1.getKey();
            pairOut->m_keyB = aabb0.getKey();
        }
        pairOut++;
    }
    else
    {
        numPairsSkipped = numPairsSkipped.val() + 1;
    }
    return pairOut;
}

template<int flipKeys>
__forceinline hkKeyPair* hk1AxisSweep_scanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkKeyPair* __restrict pairsOut, const hkKeyPair* __restrict end, hkPadSpu<int>& numPairsSkipped)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            {
                if (!ov0)
                {
                    pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[0], pairsOut, end, numPairsSkipped);
                }
                if (!ov1)
                {
                    if (sxyz[1].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[1], pairsOut, end, numPairsSkipped);
                    }
                }
            }

            {
                if (!ov2)
                {
                    if (sxyz[2].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[2], pairsOut, end, numPairsSkipped);
                    }
                }
                if (!ov3)
                {
                    if (sxyz[3].m_min[0] <= maxX)
                    {
                        pairsOut = hk1AxisSweep_appendPair<flipKeys>(query, sxyz[3], pairsOut, end, numPairsSkipped);
                    }
                }
            }
        }
        sxyz += 4;
    }
    return pairsOut;
}

int hk1AxisSweep::collide(hk1AxisSweep::AabbInt const * pa, int numA, hk1AxisSweep::AabbInt const * pb, int numB, hkKeyPair * __restrict pairsOut, int maxNumPairs, hkPadSpu<int> & numPairsSkipped)
{
    hkKeyPair* end = pairsOut + maxNumPairs;
    hkKeyPair* __restrict pairs = pairsOut;
    numPairsSkipped = 0;

    while (true)
    {
        if (pa->m_min[0] > pb->m_min[0])
        {
            if (numB-- <= 0) { break; }
            const bool flipKeys = true;
            pairs = hk1AxisSweep_scanList<flipKeys>(*pb, pa, pairs, end, numPairsSkipped);
            pb++;
        }
        else
        {
            if (numA-- <= 0) { break; }
            const bool dontflipKeys = false;
            pairs = hk1AxisSweep_scanList<dontflipKeys>(*pa, pb, pairs, end, numPairsSkipped);
            pa++;
        }
    }
    return int(pairs - pairsOut);
}
}   // namespace f4m_141984300
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419846d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1419846d0 {
// src: Havok 2013.2 hk1AxisSweep.cpp:38-102,206-233 (hk1AxisSweep_arrayAppendPair, hk1AxisSweep_arrayScanList, hk1AxisSweep::collide)
// src: Havok 2013.2 hk1AxisSweep.h (AabbInt::getKey, AabbInt::yzDisjoint HK_FORCE_INLINE)
// src: PC_PDB_2019 0x1419846d0 (signature, unit flags)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
struct hkKeyPair;
struct hkKeyPair
{
    unsigned int m_keyA;
    unsigned int m_keyB;
};
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static void collide(const AabbInt* pa, int numA, const AabbInt* pb, int numB, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);
};

template<int flip>
__forceinline void hk1AxisSweep_arrayAppendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    hkKeyPair& pairOut = pairsOut.expandOne();

    if (!flip)
    {
        pairOut.m_keyA = aabb0.getKey();
        pairOut.m_keyB = aabb1.getKey();
    }
    else
    {
        pairOut.m_keyA = aabb1.getKey();
        pairOut.m_keyB = aabb0.getKey();
    }
}

template<int flipKeys>
__forceinline void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            if (!ov0)
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[0], pairsOut);
            }
            if (!ov1 && (sxyz[1].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[1], pairsOut);
            }

            if (!ov2 && (sxyz[2].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[2], pairsOut);
            }
            if (!ov3 && (sxyz[3].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[3], pairsOut);
            }
        }

        sxyz += 4;
    }
}

void hk1AxisSweep::collide(const AabbInt* pa, int numA, const AabbInt* pb, int numB, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    while (true)
    {
        if (pa->m_min[0] > pb->m_min[0])
        {
            if (numB-- <= 0) { break; }
            hk1AxisSweep_arrayScanList<true>(*pb, pa, pairsOut);
            pb++;
        }
        else
        {
            if (numA-- <= 0) { break; }
            hk1AxisSweep_arrayScanList<false>(*pa, pb, pairsOut);
            pa++;
        }
    }
}
}   // namespace f4m_1419846d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141984dc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141984dc0 {
// src: Havok 2013.2 hk1AxisSweep.cpp:38-102,259-273 (hk1AxisSweep_arrayAppendPair, hk1AxisSweep_arrayScanList, hk1AxisSweep::collide)
// src: Havok 2013.2 hk1AxisSweep.h (AabbInt::getKey, AabbInt::yzDisjoint HK_FORCE_INLINE)
// src: PC_PDB_2019 0x141984dc0 (signature, params pa/numA/pairsOut, unit flags)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

class hk1AxisSweep;
struct hkKeyPair;
struct hkKeyPair
{
    unsigned int m_keyA;
    unsigned int m_keyB;
};
class hk1AxisSweep
{
public:
    struct AabbInt;
    struct AabbInt : public hkAabbUint32
    {
        const unsigned int& getKey() const
        {
            const unsigned int* minP = m_min;
            return minP[3];
        }
        static __forceinline unsigned int yzDisjoint(const hk1AxisSweep::AabbInt& aabb, const hk1AxisSweep::AabbInt& other)
        {
            unsigned int yab = aabb.m_max[1] - other.m_min[1];
            unsigned int yba = other.m_max[1] - aabb.m_min[1];
            unsigned int zab = aabb.m_max[2] - other.m_min[2];
            unsigned int zba = other.m_max[2] - aabb.m_min[2];
            unsigned int combined = (yab | yba) | (zab | zba);
            return combined & 0x80000000;
        }
    };
    static void collide(const AabbInt* pa, int numA, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut);
};

template<int flip>
__forceinline void hk1AxisSweep_arrayAppendPair(const hk1AxisSweep::AabbInt& aabb0, const hk1AxisSweep::AabbInt& aabb1, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    hkKeyPair& pairOut = pairsOut.expandOne();

    if (!flip)
    {
        pairOut.m_keyA = aabb0.getKey();
        pairOut.m_keyB = aabb1.getKey();
    }
    else
    {
        pairOut.m_keyA = aabb1.getKey();
        pairOut.m_keyB = aabb0.getKey();
    }
}

template<int flipKeys>
__forceinline void hk1AxisSweep_arrayScanList(const hk1AxisSweep::AabbInt& query, const hk1AxisSweep::AabbInt* __restrict sxyz, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    unsigned int maxX = query.m_max[0];
    while (sxyz->m_min[0] <= maxX)
    {
        int ov0 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[0]);
        int ov1 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[1]);
        int ov2 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[2]);
        int ov3 = hk1AxisSweep::AabbInt::yzDisjoint(query, sxyz[3]);

        if (!((ov0 & ov1) & (ov2 & ov3)))
        {
            if (!ov0)
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[0], pairsOut);
            }
            if (!ov1 && (sxyz[1].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[1], pairsOut);
            }

            if (!ov2 && (sxyz[2].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[2], pairsOut);
            }
            if (!ov3 && (sxyz[3].m_min[0] <= maxX))
            {
                hk1AxisSweep_arrayAppendPair<flipKeys>(query, sxyz[3], pairsOut);
            }
        }

        sxyz += 4;
    }
}

void hk1AxisSweep::collide(const AabbInt* pa, int numA, hkArray<hkKeyPair, hkContainerHeapAllocator>& pairsOut)
{
    while (--numA > 0)    // this iterates numA-1
    {
        hk1AxisSweep_arrayScanList<false>(*pa, pa + 1, pairsOut);
        pa++;
    }
}
}   // namespace f4m_141984dc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
