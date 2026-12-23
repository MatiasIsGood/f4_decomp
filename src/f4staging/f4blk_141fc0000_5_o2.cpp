// src/f4staging/f4blk_141fc0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fc5410
namespace f4m_141fc5410 {
// Array of floats (data pointer first).
struct FloatArray
{
    float* data;
    int size;
    int capacityAndFlags;
};

struct CostTable;

// Boolean with a constructor, returned through memory.
struct Flag
{
    char value;

    Flag(bool set) : value(set) {}
};

Flag FUN_141fc6b90(int index, const FloatArray& costs, int limit);
int FUN_141fc4380(int index, int limit, const FloatArray& costs);
float FUN_141fc4020(int start, int count, const FloatArray& costs, CostTable* table, float cost, int index, int next);

// Resets the results in [first, last] to the largest cost, then recomputes each index the cost array marks.
void FUN_141fc5410(int start, int count, const FloatArray& costs, CostTable* table, FloatArray& results, int first,
                   int last)
{
    int limit = start + count;
    for (int i = first; i <= last; ++i)
        results.data[i] = 3.40282e38f;
    for (int i = first; i <= last; ++i)
    {
        if (FUN_141fc6b90(i, costs, limit + 1).value)
        {
            float* costData = costs.data;
            float* resultData = results.data;
            int next = FUN_141fc4380(i, limit + 1, costs);
            resultData[i] = FUN_141fc4020(start, count, costs, table, costData[i], i, next);
        }
    }
}
}   // namespace f4m_141fc5410

// @f4 0x141fc58c0
namespace f4m_141fc58c0 {
extern const float DAT_142c5a81c;

class hkaNURBS
{
public:
    struct Point
    {
        hkReal m_x;
        hkReal m_y;
        hkReal m_z;
        hkReal m_w;
    };

    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E);
};

hkReal FUN_141fc1050(const hkaNURBS::Point& a, const hkaNURBS::Point& b);
void FUN_141fc1d90(hkaNURBS::Point& B, int n, int p,
                   const hkArray<hkReal, hkContainerHeapAllocator>& U,
                   const hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& P, hkReal u);

// src: PC_PDB_2019 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<hkReal, hkContainerHeapAllocator>& ub, hkReal E)
{
    hkBool inTolerance(true);
    hkInt64 lastIndex = m;
    if ( lastIndex >= 0 )
    {
        hkReal tolerance = E * 1.1f;
        const hkReal* u = ub.begin();
        const Point* q = Q.begin();
        hkInt64 samples = lastIndex + 1;
        do
        {
            Point A = *q;
            Point B;
            FUN_141fc1d90(B, n, p, U, P, *u);
            if ( FUN_141fc1050(A, B) > tolerance )
            {
                inTolerance = false;
            }
            ++q;
            ++u;
        } while ( --samples != 0 );
    }
    return inTolerance;
}
}   // namespace f4m_141fc58c0

// @f4 0x141fc59d0
namespace f4m_141fc59d0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        static float Dist(const Point& a, const Point& b);
        Point(float x, float y, float z, float w);
        float point[4];
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E);
};

// src: PC_PDB_2019 0x141fc59d0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P, const hkArray<float, hkContainerHeapAllocator>& U, int m, const hkArray<Point, hkContainerHeapAllocator>& Q, const hkArray<float, hkContainerHeapAllocator>& ub, const hkArray<float, hkContainerHeapAllocator>& E)
{
    int64_t index = 0;
    if (index <= m)
    {
        const float* errors = E.begin();
        const Point* points = Q.begin();
        const float* parameters = ub.begin();
        for (; index <= m; ++index)
        {
            Point A = points[index];
            Point B = CurvePoint(n, p, U, P, parameters[index]);
            if (Point::Dist(A, B) > errors[index] + 0.001f)
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141fc59d0

// @f4 0x141fc5af0
namespace f4m_141fc5af0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        ~Point() {}
        float x;
        float y;
        float z;
        float w;
        static float Dist(const Point& a, const Point& b);
    };

private:
    static float ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, const Point& point,
        int maximumIterations, int refinementSteps, float parameterTolerance, float distanceTolerance);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
        const hkArray<Point, hkContainerHeapAllocator>& P, float parameter);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
        const hkArray<float, hkContainerHeapAllocator>& U, int m,
        const hkArray<Point, hkContainerHeapAllocator>& Q, float E);
};

// src: PC_PDB_2019 0x141fc5af0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
    const hkArray<float, hkContainerHeapAllocator>& U, int m,
    const hkArray<Point, hkContainerHeapAllocator>& Q, float E)
{
    for (int index = 0; index <= m; ++index)
    {
        Point A = Q[index];
        const float parameter = ClosestPoint(n, p, U, P, Q[index], 100, 10, 0.0001f, 0.0001f);
        Point B = CurvePoint(n, p, U, P, parameter);
        if (Point::Dist(A, B) > E)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141fc5af0
