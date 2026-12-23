// src/f4staging/f4blk_141fc0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141fc6600
namespace f4m_141fc6600 {
// src: PC_PDB_2019 0x141fc6600
// Binomial coefficient "i choose j", computed from factorials.
class hkaNURBS {
    static int Factorial(int n);
    static int Bin(int i, int j);
};

int hkaNURBS::Bin(int i, int j)
{
    return Factorial(i) / (Factorial(i - j) * Factorial(j));
}
}   // namespace f4m_141fc6600

// @f4 0x141fc6650
namespace f4m_141fc6650 {
uint32_t FUN_141fc6650(int32_t n)
{
    uint32_t table[12];
    table[0] = 1;
    table[1] = 1;
    table[2] = 2;
    table[3] = 6;
    table[4] = 24;
    table[5] = 120;
    table[6] = 720;
    table[7] = 5040;
    table[8] = 40320;
    table[9] = 362880;
    table[10] = 3628800;

    if (n <= 0)
        return 1;

    if (n <= 10)
        return table[n];

    uint32_t result = 3628800;
    for (int32_t i = 11; i <= n; ++i)
        result *= i;
    return result;
}
}   // namespace f4m_141fc6650

// @f4 0x141fc66f0
namespace f4m_141fc66f0 {
class hkBool
{
public:
    hkBool() {}
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

struct hkContainerHeapAllocator;

template <class T, class A> class hkArray
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaNURBS
{
private:
    static hkBool IsUnique(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
    static int UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m);
};

// src: PC_PDB_2019 0x141fc66f0
int hkaNURBS::UniqueKnot(int i, const hkArray<float, hkContainerHeapAllocator>& U, int m)
{
    while (!IsUnique(i, U, m))
        i++;
    return i;
}
}   // namespace f4m_141fc66f0

// @f4 0x141fc6760
namespace f4m_141fc6760 {
class hkaNURBS
{
private:
    static void Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int multiplicity);
};

// src: PC_PDB_2019 0x141fc6760
void hkaNURBS::Remove(int index, hkArray<float, hkContainerHeapAllocator>& knots, int)
{
    knots.removeAtAndCopy(index);
}
}   // namespace f4m_141fc6760

// @f4 0x141fc67b0
namespace f4m_141fc67b0 {
class hkaNURBS {static void RemoveSubtractOne(int,hkArray<int,hkContainerHeapAllocator>&,int);};
// src: PC_PDB_2019 0x141fc67b0
void hkaNURBS::RemoveSubtractOne(int i,hkArray<int,hkContainerHeapAllocator>& U,int m){U.removeAtAndCopy(i);for(int j=i;j<m;++j)--U[j];}
}   // namespace f4m_141fc67b0

// @f4 0x141fc6820
namespace f4m_141fc6820 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x, float y, float z, float w);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point operator*(float s) const;

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
                              float (* const ders)[4]);
    static void CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK);
};

// scalar * point (pdb lists it as a free operator; not bound in the symbol map)
hkaNURBS::Point FUN_141fc7090(float s, const hkaNURBS::Point& pt);

// src: PC_PDB_2019 0x141fc6820
void hkaNURBS::CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                           const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK)
{
    int nders = d < p ? d : p;
    for (int k = p + 1; k <= d; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
    }

    int span = FindSpan(n, p, u, U);
    float nd[4][4];
    DersBasisFuns(span, u, p, nders, U, nd);

    for (int k = 0; k <= nders; k++)
    {
        CK[k] = Point(0.0f, 0.0f, 0.0f, 0.0f);
        for (int j = 0; j <= p; j++)
        {
            CK[k] += FUN_141fc7090(nd[k][j], P[span - p + j]);
        }
    }
}
}   // namespace f4m_141fc6820

// @f4 0x141fc69f0
namespace f4m_141fc69f0 {
// src: PC_PDB_2019 0x141fc69f0
class hkaNURBS
{
public:
	class Point
	{
	public:
		float components[4];
		Point();
		// Q14: Point subtraction reads only its operands and returns a new point.
		__declspec(noalias) Point operator-(const Point& other) const;
		float mag() const;
	};

private:
	static void UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
		const hkArray<float>& U, const hkArray<Point>& P,
		hkArray<float>& e, hkArray<float>& ub,
		int density, int maxiter, float e1, float e2, hkBool project);
	static float ClosestPoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, const Point& q, int density, int maxiter, float e1, float e2);
	static Point CurvePoint(int n, int p, const hkArray<float>& U,
		const hkArray<Point>& P, float u);
};

void hkaNURBS::UpdateFit(int m, const hkArray<Point>& Q, int n, int p,
	const hkArray<float>& U, const hkArray<Point>& P,
	hkArray<float>& e, hkArray<float>& ub,
	int density, int maxiter, float e1, float e2, hkBool project)
{
	for (int i = 0; i <= m; ++i)
	{
		float u;
		if (project)
			u = ClosestPoint(n, p, U, P, Q[i], density, maxiter, e1, e2);
		else
			u = ub[i];
		Point R = CurvePoint(n, p, U, P, u);
		// Q14: Capture the parameter slot before the independent sample array.
		float& param = ub[i];
		const Point* __restrict sample = Q.begin();
		param = u;
		float dist = (sample[i] - R).mag();
		e[i] = dist;
	}
}
}   // namespace f4m_141fc69f0

// @f4 0x141fc6fa0
namespace f4m_141fc6fa0 {
struct FloatArrayHolder_141fc6fa0 {
    float* values;
};

int32_t FUN_141fc6fa0(FloatArrayHolder_141fc6fa0* holder, int32_t count)
{
    if (count <= 0)
        return -1;

    float* values = holder->values;
    float best = values[0];
    int32_t bestIndex = 0;

    for (int32_t i = 1; i < count; ++i) {
        if (values[i] > best) {
            best = values[i];
            bestIndex = i;
        }
    }

    return bestIndex;
}
}   // namespace f4m_141fc6fa0
