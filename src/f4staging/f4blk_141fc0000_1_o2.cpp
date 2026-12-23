// src/f4staging/f4blk_141fc0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141fc1010
namespace f4m_141fc1010 {
float FUN_141fc0b60(const void* vector);
void FUN_141fc0ad0(const void* vector, void* out, float length);

// Stores the vector divided by its length (FUN_141fc0b60, then FUN_141fc0ad0) into the output; returns the output.
void* FUN_141fc1010(const void* vector, void* out)
{
    float length = FUN_141fc0b60(vector);
    FUN_141fc0ad0(vector, out, length);
    return out;
}
}   // namespace f4m_141fc1010

// @f4 0x141fc1050
namespace f4m_141fc1050 {
__m128* FUN_141fc0a10(void* object, __m128* out, const void* other);
float FUN_141fc0b60(const void* vector);

// Returns the length (FUN_141fc0b60) of the vector FUN_141fc0a10 builds from the two arguments.
float FUN_141fc1050(void* object, const void* other)
{
    __m128 difference;
    return FUN_141fc0b60(FUN_141fc0a10(object, &difference, other));
}
}   // namespace f4m_141fc1050

// @f4 0x141fc1080
namespace f4m_141fc1080 {
extern "C" float FUN_141fc0b30(const float*, int);

float FUN_141fc1080(const float* P, const float* Q)
{
    float sum = FUN_141fc0b30(P, 1) * FUN_141fc0b30(Q, 1);
    sum += FUN_141fc0b30(P, 0) * FUN_141fc0b30(Q, 0);
    sum += FUN_141fc0b30(P, 2) * FUN_141fc0b30(Q, 2);
    sum = sum + FUN_141fc0b30(P, 3) * FUN_141fc0b30(Q, 3);
    return (&sum)[0];
}
}   // namespace f4m_141fc1080

// @f4 0x141fc1140
namespace f4m_141fc1140 {
namespace hkaNURBS {
struct Point;
}

float FUN_141fc1080(hkaNURBS::Point const& P, hkaNURBS::Point const& Q);
float FUN_141fc0b60(hkaNURBS::Point const& P);

namespace hkaNURBS {

struct Point {
    float point[4];

    // src: PC_PDB_2019 0x141fc1140
    static float Cos(Point const& P, Point const& Q);
};

float Point::Cos(Point const& P, Point const& Q) {
    return FUN_141fc1080(P, Q) / (FUN_141fc0b60(P) * FUN_141fc0b60(Q));
}

} // namespace hkaNURBS
}   // namespace f4m_141fc1140

// @f4 0x141fc11a0
namespace f4m_141fc11a0 {
// src: PC_PDB_2019 0x141fc11a0
extern "C" float FUN_141fc0b30(const float* arr, int idx);
extern "C" float* FUN_141fc0b40(float* arr, int idx);

namespace hkaNURBS {
    struct Point {
        float m_data[4];

        Point(float x, float y, float z, float w);
        static Point Max(const Point& a, const Point& b);
    };
}

hkaNURBS::Point hkaNURBS::Point::Max(const hkaNURBS::Point& a, const hkaNURBS::Point& b) {
    Point res(0.0f, 0.0f, 0.0f, 0.0f);
    *FUN_141fc0b40(res.m_data, 0) =
        (FUN_141fc0b30(a.m_data, 0) > FUN_141fc0b30(b.m_data, 0)) ? FUN_141fc0b30(a.m_data, 0) : FUN_141fc0b30(b.m_data, 0);
    *FUN_141fc0b40(res.m_data, 1) =
        (FUN_141fc0b30(a.m_data, 1) > FUN_141fc0b30(b.m_data, 1)) ? FUN_141fc0b30(a.m_data, 1) : FUN_141fc0b30(b.m_data, 1);
    *FUN_141fc0b40(res.m_data, 2) =
        (FUN_141fc0b30(a.m_data, 2) > FUN_141fc0b30(b.m_data, 2)) ? FUN_141fc0b30(a.m_data, 2) : FUN_141fc0b30(b.m_data, 2);
    *FUN_141fc0b40(res.m_data, 3) =
        (FUN_141fc0b30(a.m_data, 3) > FUN_141fc0b30(b.m_data, 3)) ? FUN_141fc0b30(a.m_data, 3) : FUN_141fc0b30(b.m_data, 3);
    return res;
}
}   // namespace f4m_141fc11a0

// @f4 0x141fc1d90
namespace f4m_141fc1d90 {
struct hkContainerHeapAllocator
{
};

template <class T>
class hkArrayBase
{
public:
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0C
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
};

class hkaNURBS
{
public:
    // A control point of the curve.
    class Point
    {
    public:
        Point() {}

        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];   // 0x00
    };

private:
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
};

// Scales a control point by a basis weight.
hkaNURBS::Point FUN_141fc7090(float s, const hkaNURBS::Point& pt);

// Evaluates the curve at u: the weighted sum of the p + 1 control points of the knot span holding u.
// src: PC_PDB_2019 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    float N[4];
    int span = FindSpan(n, p, u, U);
    BasisFuns(span, u, p, U, N);
    Point C = FUN_141fc7090(N[0], P[span - p]);
    for (int i = 1; i <= p; ++i)
        C += FUN_141fc7090(N[i], P[span - p + i]);
    return C;
}
}   // namespace f4m_141fc1d90

// @f4 0x141fc1e80
namespace f4m_141fc1e80 {
struct SplineValue
{
    float x;
    float y;
    float z;
    float w;
};

struct SplineValueArray
{
    SplineValue* values;
};

struct SplineTimeArray
{
    const float* times;
};

SplineValue* FUN_141fc1d90(SplineValue* result, int degree, int lastControlPoint, const SplineTimeArray* knots, const SplineValueArray* controlPoints, float time);
SplineValue* FUN_141fc0860(SplineValue* destination, const SplineValue* source);

void FUN_141fc1e80(int degree, int lastControlPoint, const SplineTimeArray* knots,
                  const SplineValueArray* controlPoints, int lastSample,
                  const SplineTimeArray* sampleTimes, SplineValueArray* samples)
{
    if (lastSample >= 0)
    {
        size_t remaining = static_cast<unsigned int>(lastSample) + 1;
        size_t timeOffset = 0;
        size_t sampleIndex = 0;
        do
        {
            SplineValue value;
            FUN_141fc0860(&samples->values[sampleIndex],
                FUN_141fc1d90(&value, degree, lastControlPoint, knots, controlPoints, *reinterpret_cast<const float*>(reinterpret_cast<const char*>(sampleTimes->times) + timeOffset)));
            ++sampleIndex;
            timeOffset += sizeof(float);
        } while (--remaining);
    }
}
}   // namespace f4m_141fc1e80

// @f4 0x141fc1fb0
namespace f4m_141fc1fb0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point operator-(const Point& p) const;
        hkReal mag() const;

    private:
        hkReal point[4];
    };

private:
    static void ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U);
};

// src: PC_PDB_2019 0x141fc1fb0
void hkaNURBS::ChordLengthParameterization(int m, const hkArray<Point>& Q, hkArray<hkReal>& U)
{
    U.setSize(m + 1);
    U[0] = 0.0f;
    if (m >= 1)
    {
        const Point* cursor = Q.begin() + 1;
        uint64_t remaining = static_cast<uint32_t>(m); // Q14: Preserve the zero-extended 64-bit loop counter.
        int k = 1;
        do
        {
            U[k] = U[k - 1] + (*cursor - cursor[-1]).mag();
            ++cursor;
            ++k;
        } while (--remaining != 0);
    }
    for (int k = 1; k < m; ++k)
    {
        U[k] /= U[m];
    }
    U[m] = 1.0f;
}
}   // namespace f4m_141fc1fb0
