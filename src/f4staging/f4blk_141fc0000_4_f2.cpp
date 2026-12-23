// src/f4staging/f4blk_141fc0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc4380
namespace f4m_141fc4380 {
typedef float hkReal;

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

class hkaNURBS
{
public:
    static int FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U);
    static int Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m);
};

// Multiplicity of knot U[i] (counting equal knots on both sides, up to index m).
// src: PC_PDB_2019 0x141fc4380
int hkaNURBS::Multiplicity(int i, int m, const hkArray<hkReal, hkContainerHeapAllocator>& U)
{
    int multRight = 0;
    while (i + multRight <= m && U[i + multRight] == U[i])
        multRight++;

    int multLeft = 1;
    while (i - multLeft >= 0 && U[i - multLeft] == U[i])
        multLeft++;

    return multRight + multLeft - 1;
}
}   // namespace f4m_141fc4380
