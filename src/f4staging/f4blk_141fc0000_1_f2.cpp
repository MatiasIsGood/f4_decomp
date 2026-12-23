// src/f4staging/f4blk_141fc0000_1_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141fc1300
namespace f4m_141fc1300 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        // Point::Point(float, float, float, float); the symbol map only has a folded placeholder name for it
        void FUN_141fc0830(float x, float y, float z, float w);
        // Point::operator()(int) const and Point::operator()(int), both identical-code-folded with other accessors
        float FUN_141fc0b30(int i) const;
        float& FUN_141fc0b40(int i);

        static Point Min(const Point& P, const Point& Q);

        float point[4];
    };
};

// Component-wise minimum of two points.
// src: PC_PDB_2019 0x141fc1300
hkaNURBS::Point hkaNURBS::Point::Min(const Point& P, const Point& Q)
{
    Point R;
    R.FUN_141fc0830(0, 0, 0, 0);
    R.FUN_141fc0b40(0) = (P.FUN_141fc0b30(0) < Q.FUN_141fc0b30(0)) ? P.FUN_141fc0b30(0) : Q.FUN_141fc0b30(0);
    R.FUN_141fc0b40(1) = (P.FUN_141fc0b30(1) < Q.FUN_141fc0b30(1)) ? P.FUN_141fc0b30(1) : Q.FUN_141fc0b30(1);
    R.FUN_141fc0b40(2) = (P.FUN_141fc0b30(2) < Q.FUN_141fc0b30(2)) ? P.FUN_141fc0b30(2) : Q.FUN_141fc0b30(2);
    R.FUN_141fc0b40(3) = (P.FUN_141fc0b30(3) < Q.FUN_141fc0b30(3)) ? P.FUN_141fc0b30(3) : Q.FUN_141fc0b30(3);
    return R;
}
}   // namespace f4m_141fc1300

// @f4 0x141fc1f50
namespace f4m_141fc1f50 {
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

// Knot span index of u (binary search over U[p..n+1]).
// src: PC_PDB_2019 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, hkReal u, const hkArray<hkReal, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])
        return n;

    int low = p;
    int high = n + 1;
    int mid = (low + high) / 2;
    while (u < U[mid] || u >= U[mid + 1])
    {
        if (u < U[mid])
            high = mid;
        else
            low = mid;
        mid = (low + high) / 2;
    }
    return mid;
}
}   // namespace f4m_141fc1f50
