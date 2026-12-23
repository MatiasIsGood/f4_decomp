// src/f4staging/f4blk_141fc0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc6bc0
namespace f4m_141fc6bc0 {
class hkaNURBS
{
public:
    class Point
    {
    public:
        Point(float x = 0.0f, float y = 0.0f, float z = 0.0f, float w = 0.0f);
        Point& operator=(const Point& other);
        Point& operator+=(const Point& other);
        Point& operator-=(const Point& other);
        Point& operator*=(float s);
        Point& FUN_141fc0960(float s);   // operator/= (kept copy, no map name)
        Point operator+(const Point& other) const;
        Point operator-(const Point& other) const;
        Point operator*(float s) const;
        Point operator/(float s) const;
        float operator[](int i) const;
        float FUN_141fc0b50() const;  // mag2 (kept copy, no map name)
        float mag() const;
        static float Dist(const Point& a, const Point& b);
        static float Dot(const Point& a, const Point& b);
        static float Cos(const Point& a, const Point& b);

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
    static void DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
                              float (* const ders)[4]);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static void CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK);
    static float ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                              const hkArray<Point, hkContainerHeapAllocator>& P, const Point& Q, int d, int maxiter,
                              float e1, float e2);
};

// src: PC_PDB_2019 0x141fc0830
// @f4-second-body 0x141fc0830
hkaNURBS::Point::Point(float x, float y, float z, float w)
{
    point[0] = x;
    point[1] = y;
    point[2] = z;
    point[3] = w;
}

// src: PC_PDB_2019 0x141fc0860
// @f4-second-body 0x141fc0860
hkaNURBS::Point& hkaNURBS::Point::operator=(const Point& other)
{
    point[0] = other.point[0];
    point[1] = other.point[1];
    point[2] = other.point[2];
    point[3] = other.point[3];
    return *this;
}

// src: PC_PDB_2019 0x141fc0880
// @f4-second-body 0x141fc0880
hkaNURBS::Point& hkaNURBS::Point::operator+=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] += other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc08d0
// @f4-second-body 0x141fc08d0
hkaNURBS::Point& hkaNURBS::Point::operator-=(const Point& other)
{
    for (int i = 0; i < 4; i++)
        point[i] -= other.point[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc0920
// @f4-second-body 0x141fc0920
hkaNURBS::Point& hkaNURBS::Point::operator*=(float s)
{
    for (int i = 0; i < 4; i++)
        point[i] *= s;
    return *this;
}

// operator/=  src: reasoned name (kept copy 0x141fc0960, no map name)
// @f4-second-body 0x141fc0960
hkaNURBS::Point& hkaNURBS::Point::FUN_141fc0960(float s)
{
    const float inv = 1.0f / s;
    for (int i = 0; i < 4; i++)
        point[i] *= inv;
    return *this;
}

// src: PC_PDB_2019 0x141fc09b0
// @f4-second-body 0x141fc09b0
hkaNURBS::Point hkaNURBS::Point::operator+(const Point& other) const
{
    Point result(*this);
    return result += other;
}

// src: PC_PDB_2019 0x141fc0a10
// @f4-second-body 0x141fc0a10
hkaNURBS::Point hkaNURBS::Point::operator-(const Point& other) const
{
    Point result(*this);
    return result -= other;
}

// src: PC_PDB_2019 0x141fc0a70
// @f4-second-body 0x141fc0a70
hkaNURBS::Point hkaNURBS::Point::operator*(float s) const
{
    Point result(*this);
    return result *= s;
}

// src: PC_PDB_2019 0x141fc0ad0
// @f4-second-body 0x141fc0ad0
hkaNURBS::Point hkaNURBS::Point::operator/(float s) const
{
    Point result(*this);
    return result.FUN_141fc0960(s);
}

// Returns the scaled control point (scalar on the left).  src: reasoned name (kept copy 0x141fc7090, no map name;
// the PDB callee name is operator/, the code calls Point::operator*)
// @f4-second-body 0x141fc7090
hkaNURBS::Point FUN_141fc7090(float s, const hkaNURBS::Point& pt)
{
    return pt * s;
}

// src: PC_PDB_2019 0x141fc0b30
// @f4-second-body 0x141fc0b30
float hkaNURBS::Point::operator[](int i) const
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1080
// @f4-second-body 0x141fc1080
float hkaNURBS::Point::Dot(const Point& a, const Point& b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

// mag2  src: reasoned name (kept copy 0x141fc0b50, no map name)
// @f4-second-body 0x141fc0b50
float hkaNURBS::Point::FUN_141fc0b50() const
{
    return Dot(*this, *this);
}

// src: PC_PDB_2019 0x141fc0b60
// @f4-second-body 0x141fc0b60
float hkaNURBS::Point::mag() const
{
    return hkMath::sqrt(FUN_141fc0b50());
}

// src: PC_PDB_2019 0x141fc1050
// @f4-second-body 0x141fc1050
float hkaNURBS::Point::Dist(const Point& a, const Point& b)
{
    return (a - b).mag();
}

// src: PC_PDB_2019 0x141fc1140
// @f4-second-body 0x141fc1140
float hkaNURBS::Point::Cos(const Point& a, const Point& b)
{
    return Dot(a, b) / (a.mag() * b.mag());
}

// Basis functions and their derivatives (The NURBS Book, algorithm A2.3).
// src: PC_PDB_2019 0x141fc36e0
// @f4-second-body 0x141fc36e0
void hkaNURBS::DersBasisFuns(int i, float u, int p, int n, const hkArray<float, hkContainerHeapAllocator>& U,
    float (* const ders)[4])
{
    float right[4];
    float left[4];
    float ndu[4][4];
    float a[2][4];
    ndu[0][0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            // lower triangle
            ndu[j][r] = right[r + 1] + left[j - r];
            float temp = ndu[r][j - 1] / ndu[j][r];
            // upper triangle
            ndu[r][j] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        ndu[j][j] = saved;
    }
    for (int j = 0; j <= p; j++)
        ders[0][j] = ndu[j][p];

    // derivatives
    for (int r = 0; r <= p; r++)
    {
        int s1 = 0;
        int s2 = 1;
        a[0][0] = 1.0f;
        for (int k = 1; k <= n; k++)
        {
            float d = 0.0f;
            int rk = r - k;
            int pk = p - k;
            if (r >= k)
            {
                a[s2][0] = a[s1][0] / ndu[pk + 1][rk];
                d = a[s2][0] * ndu[rk][pk];
            }
            int j1;
            if (rk >= -1)
                j1 = 1;
            else
                j1 = -rk;
            int j2;
            if (r - 1 <= pk)
                j2 = k - 1;
            else
                j2 = p - r;
            for (int j = j1; j <= j2; j++)
            {
                a[s2][j] = (a[s1][j] - a[s1][j - 1]) / ndu[pk + 1][rk + j];
                d += a[s2][j] * ndu[rk + j][pk];
            }
            if (r <= pk)
            {
                a[s2][k] = -a[s1][k - 1] / ndu[pk + 1][r];
                d += a[s2][k] * ndu[r][pk];
            }
            ders[k][r] = d;
            int j = s1;
            s1 = s2;
            s2 = j;
        }
    }

    // multiply through by the correct factors
    int r = p;
    for (int k = 1; k <= n; k++)
    {
        for (int j = 0; j <= p; j++)
            ders[k][j] *= r;
        r *= p - k;
    }
}

// Knot span index (The NURBS Book, algorithm A2.1).
// src: PC_PDB_2019 0x141fc1f50
// @f4-second-body 0x141fc1f50
int hkaNURBS::FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U)
{
    if (u == U[n + 1])  // special case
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

// Nonvanishing basis functions (The NURBS Book, algorithm A2.2).
// src: PC_PDB_2019 0x141fc3090
// @f4-second-body 0x141fc3090
void hkaNURBS::BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N)
{
    float right[4];
    float left[4];
    N[0] = 1.0f;
    for (int j = 1; j <= p; j++)
    {
        left[j] = u - U[i + 1 - j];
        right[j] = U[i + j] - u;
        float saved = 0.0f;
        for (int r = 0; r < j; r++)
        {
            float temp = N[r] / (right[r + 1] + left[j - r]);
            N[r] = saved + right[r + 1] * temp;
            saved = left[j - r] * temp;
        }
        N[j] = saved;
    }
}

// Point on a B-spline curve (The NURBS Book, algorithm A3.1).
// src: PC_PDB_2019 0x141fc1d90
// @f4-second-body 0x141fc1d90
hkaNURBS::Point hkaNURBS::CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                    const hkArray<Point, hkContainerHeapAllocator>& P, float u)
{
    int span = FindSpan(n, p, u, U);
    float N[4];
    BasisFuns(span, u, p, U, N);
    Point C = FUN_141fc7090(N[0], P[span - p]);
    for (int i = 1; i <= p; i++)
        C += FUN_141fc7090(N[i], P[span - p + i]);
    return C;
}

// Curve derivatives (The NURBS Book, algorithm A3.2).
// src: PC_PDB_2019 0x141fc6820
// @f4-second-body 0x141fc6820
void hkaNURBS::CurveDerivs(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                           const hkArray<Point, hkContainerHeapAllocator>& P, float u, int d, Point* const CK)
{
    int du = hkMath::min2(d, p);
    for (int k = p + 1; k <= d; k++)
        CK[k] = Point();
    int span = FindSpan(n, p, u, U);
    float nders[4][4];
    DersBasisFuns(span, u, p, du, U, nders);
    for (int k = 0; k <= du; k++)
    {
        CK[k] = Point();
        for (int j = 0; j <= p; j++)
            CK[k] += FUN_141fc7090(nders[k][j], P[span - p + j]);
    }
}

// Point inversion by Newton iteration (The NURBS Book, section 6.1): the start value is the closest of d + 1
// equally spaced curve points; the iteration stops on point coincidence (e1), zero cosine (e2) or no progress.
// src: PC_PDB_2019 0x141fc6bc0
float hkaNURBS::ClosestPoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                             const hkArray<Point, hkContainerHeapAllocator>& P, const Point& Q, int d, int maxiter,
                             float e1, float e2)
{
    float minDist = 3.40282e+38f;  // HK_REAL_MAX
    const int m = n + p + 1;
    float u = U[0];
    for (int i = 0; i <= d; i++)
    {
        const float ui = U[0] + (float)i / (float)d * (U[m] - U[0]);
        Point R = CurvePoint(n, p, U, P, ui);
        const float dist = Point::Dist(R, Q);
        if (dist < minDist)
        {
            minDist = dist;
            u = ui;
        }
    }

    for (int iter = 0; iter < maxiter; iter++)
    {
        Point CK[3];
        CurveDerivs(n, p, U, P, u, 2, CK);
        CK[0] -= Q;  // C(u) - Q
        const bool pointCoincidence = CK[0].mag() <= e1;
        const bool zeroCosine = Point::Cos(CK[1], CK[0]) <= e2;
        if (pointCoincidence && zeroCosine)
            break;
        const float uPrev = u;
        u = u - Point::Dot(CK[1], CK[0]) / (Point::Dot(CK[2], CK[0]) + CK[1].FUN_141fc0b50());
        u = hkMath::max2(u, U[0]);
        u = hkMath::min2(u, U[m]);
        const float delta = hkMath::fabs(u - uPrev);
        if (pointCoincidence || zeroCosine || CK[1].mag() * delta <= e1)
            break;
    }
    return u;
}
}   // namespace f4m_141fc6bc0
