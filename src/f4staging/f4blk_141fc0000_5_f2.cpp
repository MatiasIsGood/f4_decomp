// src/f4staging/f4blk_141fc0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x141fc5520
namespace f4m_141fc5520 {
// Stand-in for the hkArray header: its first field is the pointer to contiguous
// element storage, which is all this routine reads (the length is passed in m).
// Counts runs of distinct knots: each differing neighbour pair adds one, and
// the first knot contributes the final one.
// src: PC_PDB_2019 0x141fc5520
int UniqueKnotCount(const BSTArrayHeapAllocator& U, int m)
{
    int unique = 0;
    for (int i = 0; i < m; ++i) {
        if (static_cast<const float*>(U.data)[i] != static_cast<const float*>(U.data)[i + 1]) {
            ++unique;
        }
    }
    return unique + 1;
}
}   // namespace f4m_141fc5520

// @f4 0x141fc5560
namespace f4m_141fc5560 {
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

// Index of the first entry of the sorted arr[0..m] that is not below val (0 or m+1 outside the range).
// src: PC_PDB_2019 0x141fc5560
int hkaNURBS::Find(hkReal val, const hkArray<hkReal, hkContainerHeapAllocator>& arr, int m)
{
    int low = 0;
    int high = m;
    int mid = (low + high) / 2;

    if (val > arr[m])
        return m + 1;
    if (val <= arr[0])
        return 0;

    while (low != mid)
    {
        if (val <= arr[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return high;
}
}   // namespace f4m_141fc5560

// @f4 0x141fc55c0
namespace f4m_141fc55c0 {
typedef float hkReal;

class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator DAT_14382a4d0;
};

struct hkResult
{
    hkResult() {}

    int m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template<typename T, typename Allocator>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void setSize(int n)
    {
        const int cap = getCapacity();
        if (cap < n)
        {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::DAT_14382a4d0, this, newSize, sizeof(T));
        }
        m_size = n;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNURBS
{
private:
    static int UniqueKnotCount(const hkArray<hkReal, hkContainerHeapAllocator>& U, int m);
    static int DegreeElevateKnotVector(hkArray<hkReal, hkContainerHeapAllocator>& U, int m);
};

// Raises the multiplicity of every distinct knot by one (in place, working down from the end). Returns the number of
// distinct knots minus 2.
// src: PC_PDB_2019 0x141fc55c0
int hkaNURBS::DegreeElevateKnotVector(hkArray<hkReal, hkContainerHeapAllocator>& U, int m)
{
    const int numUnique = UniqueKnotCount(U, m);
    const int newM = m + numUnique;
    U.setSize(newM + 1);

    int j = newM;
    for (int i = m; i > 0; i--)
    {
        if (U[i] != U[i - 1])
        {
            U[j] = U[i];
            j--;
        }
        U[j] = U[i];
        j--;
    }
    return numUnique - 2;
}
}   // namespace f4m_141fc55c0

// @f4 0x141fc5760
namespace f4m_141fc5760 {
// src: PC_PDB_2019 0x141fc5760
extern "C" unsigned char DAT_14382a4d0[];

struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};

class hkMemoryAllocator {};

struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};

class hkContainerHeapAllocator {};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline void setSize(int n) {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < n) {
            int cap2 = cap * 2;
            int newCap = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(*(hkMemoryAllocator*)DAT_14382a4d0, this, newCap, sizeof(T));
        }
        m_size = n;
    }
};

namespace hkaNURBS {
    int DegreeLowerKnotVector(hkArray<float>& knots, int numKnots) {
        int count = 0;
        for (int i = 0; i < numKnots; ++i) {
            if (knots.m_data[i] == knots.m_data[i + 1]) {
                knots.m_data[count++] = knots.m_data[i];
            }
        }
        knots.m_data[count] = knots.m_data[numKnots];
        knots.setSize(count + 1);
        return numKnots - count - 1;
    }
}
}   // namespace f4m_141fc5760
