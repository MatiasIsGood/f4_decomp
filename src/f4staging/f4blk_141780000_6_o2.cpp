// src/f4staging/f4blk_141780000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141786280
namespace f4m_141786280 {
// src: PC_PDB_2019 0x141786280

// src: PC_PDB_2019 0x141786280
namespace hkAlgorithm
{
    template <typename T, typename Less>
    void _explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        if (numMem <= 1)
        {
            return;
        }

        T* lbStack[64];
        T* ubStack[64];
        int stackPos = 0;

        lbStack[0] = base;
        ubStack[0] = base + (numMem - 1);

        while (stackPos >= 0)
        {
            T* lb = lbStack[stackPos];
            T* ub = ubStack[stackPos];

            while (true)
            {
                T* i = lb;
                T* j = ub;
                T pivot = lb[(ub - lb) >> 1];

                do
                {
                    while (cmpLess(*i, pivot))
                    {
                        ++i;
                    }
                    while (cmpLess(pivot, *j))
                    {
                        --j;
                    }
                    if (j >= i)
                    {
                        if (j != i)
                        {
                            T swap = *j;
                            *j = *i;
                            *i = swap;
                        }
                        --j;
                        ++i;
                    }
                }
                while (i <= j);

                if (lb < j)
                {
                    if (i < ub)
                    {
                        if ((ub - i) > (j - lb))
                        {
                            lbStack[stackPos] = i;
                            ubStack[stackPos] = ub;
                            ++stackPos;
                            ub = j;
                        }
                        else
                        {
                            lbStack[stackPos] = lb;
                            ubStack[stackPos] = j;
                            ++stackPos;
                            lb = i;
                        }
                        continue;
                    }
                    ub = j;
                }
                else if (i < ub)
                {
                    lb = i;
                }
                else
                {
                    --stackPos;
                    break;
                }
            }
        }
    }

    template void _explicitStackQuickSort<unsigned int, bool (__cdecl*)(unsigned int, unsigned int)>(
        unsigned int*, int, bool (__cdecl*)(unsigned int, unsigned int));
}
}   // namespace f4m_141786280

// @f4 0x141786580
namespace f4m_141786580 {
struct vc0 {
    virtual void s0();
    virtual void s1(void*, void*, void*, void*, void*, void*, int);
};

struct Manager {
    uint8_t m_modifiersPerFunction[0x550]; // +0x0
    vc0* m_neighborWeldingModifier; // +0x550
    vc0* m_motionWeldingModifier; // +0x558
    vc0* m_triangleWeldingModifier; // +0x560
    void FUN_141786580(void* tl, void* sharedData, uint32_t flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds);
};

void Manager::FUN_141786580(void* tl, void* sharedData, unsigned int flags, void* cdBodyA, void* cdBodyB, void* manifolds, int numManifolds)
{
    Manager& self = *this;
    if ((flags & 0x380u) != 0)
    {
        vc0* wInfo;
        wInfo = nullptr;
        if ((int8_t)flags < 0)
            wInfo = self.m_neighborWeldingModifier;
        else if ((flags & 0x100u) != 0)
            wInfo = self.m_motionWeldingModifier;
        else if ((flags & 0x200u) != 0)
            wInfo = self.m_triangleWeldingModifier;
        __declspec(align(16)) uint32_t flagsCopy;
        flagsCopy = flags;
        wInfo->s1(tl, sharedData, &flagsCopy, cdBodyA, cdBodyB, manifolds, numManifolds);
    }
}
}   // namespace f4m_141786580

// @f4 0x141786610
namespace f4m_141786610 {
uint32_t * FUN_141786610(int64_t argument1,uint32_t *argument2,int64_t argument3,int64_t *argument4, int64_t *argument5,int64_t argument6)
{
  *argument2 = *(uint32_t *)((uint64_t)*(uint16_t *)(argument4[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)((uint64_t)*(uint16_t *)(argument5[2] + 0x38) * 0x40 + 4 + argument6) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument5 + 0x70) * 0x50) |
             *(uint32_t *)(argument3 + 0xc + (uint64_t)*(uint16_t *)(*argument4 + 0x70) * 0x50) |
             *(uint32_t *)(*argument5 + 0x40) | *(uint32_t *)(*argument4 + 0x40) | *(uint32_t *)(argument1 + 0x5f0);
  return argument2;
}
}   // namespace f4m_141786610

// @f4 0x1417866b0
namespace f4m_1417866b0 {
// src: PC_PDB_2019 0x1417866b0
// hknpCompositeShape::getEdgeWeldingInfo: look up the welding info of a child key in the sparse map.

template <typename T>
struct hkArray
{
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    const T& operator[](int i) const { return m_data[i]; }
};

template <typename StoreT>
struct hknpSparseCompactMap
{
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short> m_primaryKeyToIndex;
    hkArray<StoreT> m_valueAndSecondaryKeys;

    __forceinline unsigned int lookup(unsigned int key) const
    {
        if (m_secondaryKeyMask != 0xFFFFFFFF)
        {
            unsigned int secondaryKey = key & m_secondaryKeyMask;
            unsigned int primaryKey = key >> m_sencondaryKeyBits;
            unsigned int lo = m_primaryKeyToIndex[primaryKey];
            unsigned int hi = m_primaryKeyToIndex[primaryKey + 1];
            while (lo < hi)
            {
                unsigned int mid = (lo + hi) >> 1;
                unsigned int entry = m_valueAndSecondaryKeys[mid];
                unsigned int entryKey = entry & m_secondaryKeyMask;
                if (entryKey > secondaryKey)
                {
                    hi = mid;
                }
                else if (entryKey < secondaryKey)
                {
                    lo = mid + 1;
                }
                else
                {
                    return entry >> m_sencondaryKeyBits;
                }
            }
        }
        return 0xFFFFFFFF;
    }
};

class hknpCompositeShape
{
public:
    unsigned char getEdgeWeldingInfo(unsigned int key) const;

    char m_pad0[0x12];
    unsigned char m_numShapeKeyBits;  // 0x12
    char m_pad13[0x30 - 0x13];
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;  // 0x30
};

unsigned char hknpCompositeShape::getEdgeWeldingInfo(unsigned int key) const
{
    unsigned char shift = 32 - m_numShapeKeyBits;
    unsigned int childKey = key >> shift;
    unsigned int info = m_edgeWeldingMap.lookup(childKey);
    if (info != 0xFFFFFFFF)
    {
        return (unsigned char)info;
    }
    return 0;
}
}   // namespace f4m_1417866b0

// @f4 0x141786fb0
namespace f4m_141786fb0 {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T>
class hknpSparseCompactMap
{
public:
    hkUint32 lookup(hkUint32 key) const;

    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<T, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// Looks the key up: its high bits pick a range of sorted entries, a binary search on the low bits finds the value.
// src: PC_PDB_2019 0x141786fb0
template<typename T>
hkUint32 hknpSparseCompactMap<T>::lookup(hkUint32 key) const
{
    if (m_secondaryKeyMask == 0xffffffff)
        return 0xffffffff;

    const hkUint32 secondaryKey = key & m_secondaryKeyMask;
    const hkUint32 primaryKey = key >> m_sencondaryKeyBits;

    hkUint32 start = m_primaryKeyToIndex[primaryKey];
    hkUint32 end = m_primaryKeyToIndex[primaryKey + 1];
    while (start < end)
    {
        const hkUint32 mid = (start + end) >> 1;
        const hkUint32 entry = m_valueAndSecondaryKeys[mid];
        const hkUint32 entryKey = m_secondaryKeyMask & entry;
        if (entryKey > secondaryKey)
            end = mid;
        else if (entryKey < secondaryKey)
            start = mid + 1;
        else
            return entry >> m_sencondaryKeyBits;
    }
    return 0xffffffff;
}

template hkUint32 hknpSparseCompactMap<hkUint16>::lookup(hkUint32 key) const;
}   // namespace f4m_141786fb0
