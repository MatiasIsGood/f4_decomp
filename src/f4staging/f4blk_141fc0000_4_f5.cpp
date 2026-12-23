// src/f4staging/f4blk_141fc0000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc4020
namespace f4m_141fc4020 {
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

        float point[4];
    };

private:
    static float Distance3D(const Point& a, const Point& b);
    static float GetRemovalBoundCurve(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                      const hkArray<Point, hkContainerHeapAllocator>& P, float u, int r, int s);
};

// The point operators of this unit, defined out of line as in the game; each body compiles to its kept copy
// (0x141fc0830-0x141fc0ad0, 0x141fc7090). They are defined here, not only declared, because the compiler then
// knows they leave the knot array alone and keeps its data pointer in a register across the loop, as the game does.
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

// src: PC_PDB_2019 0x141fc4020
float hkaNURBS::GetRemovalBoundCurve(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                                     const hkArray<Point, hkContainerHeapAllocator>& P, float u, int r, int s)
{
    Point temp[7];  // Reconstructed control points from both ends of the span.
    const Point* Pw = P.begin();

    int last = r - s;
    int first = r - p;
    int ord = p + 1;
    int off = first - 1;
    temp[0] = Pw[off];
    temp[last + 1 - off] = Pw[last + 1];

    int i = first;
    int j = last;
    int ii = 1;
    int jj = last - off;
    while (j - i > 0)
    {
        float alfi = (u - U[i]) / (U[i + ord] - U[i]);
        float alfj = (u - U[j]) / (U[j + ord] - U[j]);
        temp[ii] = (Pw[i] - FUN_141fc7090(1.0f - alfi, temp[ii - 1])) / alfi;
        temp[jj] = (Pw[j] - FUN_141fc7090(alfj, temp[jj + 1])) / (1.0f - alfj);
        i++;
        ii++;
        j--;
        jj--;
    }

    if (j - i < 0)
    {
        return Distance3D(temp[ii - 1], temp[jj + 1]);
    }

    float alfi = (u - U[i]) / (U[i + ord] - U[i]);
    return Distance3D(Pw[i], FUN_141fc7090(alfi, temp[ii + 1]) + FUN_141fc7090(1.0f - alfi, temp[ii - 1]));
}
}   // namespace f4m_141fc4020

// @f4 0x141fc4400
namespace f4m_141fc4400 {
extern const float DAT_142cbf224;

class hkaNURBS {
public:
    class Point;
    typedef hkArray<float> Knots;
    typedef hkArray<Point> Points;
private:
    friend void FUN_141fc5410(int, int, const Knots &, const Points &, Knots &, int, int);
    static hkBool IsUnique(int i, const Knots &U, int m);
    static int UniqueKnot(int i, const Knots &U, int m);
    static float GetRemovalBoundCurve(int n, int p, const Knots &U, const Points &P, float u, int r, int s);
    static int Multiplicity(int i, int m, const Knots &U);
    static int RemoveCurveKnot(int n, int p, Knots &U, Points &Pw, float u, int r, int s, int num, float TOL);
    static int RemoveKnotsBoundCurve(int &n, int p, Knots &U, Points &P, int mb,
                                     const Knots &ub, Knots &e, float E, const Points &Q_JUNK);
};

typedef hkArray<float> Knots;
typedef hkArray<hkaNURBS::Point> Points;

// ComputeBounds updates the bounds array. The call passes no object pointer.
// @f4-second-body 0x141fc5410
void FUN_141fc5410(int n, int p, const Knots &U, const Points &P, Knots &B, int lo, int hi) {
    int m = n + p + 1;
    for (int i = lo; i <= hi; ++i)
        B[i] = 3.40282e+38f;
    for (int i = lo; i <= hi; ++i)
        if (hkaNURBS::IsUnique(i, U, m))
            B[i] = hkaNURBS::GetRemovalBoundCurve(n, p, U, P, U[i], i, hkaNURBS::Multiplicity(i, m, U));
}

// MinIndex reads the bounds array. The call passes no object pointer.
// @f4-second-body 0x141fc6eb0
int FUN_141fc6eb0(const Knots &arr, int len) {
    if (len <= 0)
        return -1;
    int index = 0;
    float value = arr[0];
    for (int i = 1; i < len; ++i) {
        if (arr[i] < value) {
            value = arr[i];
            index = i;
        }
    }
    return index;
}

// Remove shifts the following bounds down. The call passes no object pointer.
// @f4-second-body 0x141fc6760
void FUN_141fc6760(int i, Knots &U, int m) {
    U.removeAtAndCopy(i);
}

// Find searches the parameter array. The call passes no object pointer.
// @f4-second-body 0x141fc5560
int FUN_141fc5560(float val, const Knots &arr, int m) {
    int lo = 0, hi = m;
    int mid = (lo + hi) / 2;
    if (val > arr[m])
        return m + 1;
    if (val <= arr[0])
        return 0;
    while (lo != mid) {
        if (val <= arr[mid])
            hi = mid;
        else
            lo = mid;
        mid = (lo + hi) / 2;
    }
    return hi;
}

// OneBasisFun is static. The call passes no object pointer.
// @f4-second-body 0x141fc32e0
float FUN_141fc32e0(int p, int m, const Knots &U, int i, float u) {
    if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))
        return 1.0f;
    const hkArray<float> &knots = U;
    if (u < knots[i] || u >= knots[i + p + 1])
        return 0.0f;
    float N[4];
    for (int j = 0; j <= p; ++j) {
        if (u >= knots[i + j] && u < knots[i + j + 1])
            N[j] = 1.0f;
        else
            N[j] = 0.0f;
    }
    for (int k = 1; k <= p; ++k) {
        float saved = N[0] == 0.0f ? 0.0f : (u - knots[i]) * N[0] / (knots[i + k] - knots[i]);
        for (int j = 0; j < p - k + 1; ++j) {
            float left = knots[i + j + 1], right = knots[i + j + k + 1];
            if (N[j + 1] == 0.0f) {
                N[j] = saved;
                saved = 0.0f;
            } else {
                float temp = N[j + 1] / (right - left);
                N[j] = saved + (right - u) * temp;
                saved = (u - left) * temp;
            }
        }
    }
    return N[0];
}

// src: PC_PDB_2019 0x141fc4400
int hkaNURBS::RemoveKnotsBoundCurve(int &n, int p, Knots &U, Points &P, int mb,
                                    const Knots &ub, Knots &e, float E, const Points &Q_JUNK) {
    const int originalCount = n;
    int m = n + p + 1;
    hkArray<float> B(m + 1, 3.40282e+38f);
    hkArray<float> increment(mb + 1, 0.0f);
    hkArray<float> newError(mb + 1, 0.0f);
    // Two additional scratch arrays are allocated and released without any element access.
    hkArray<float> left(mb + 1);
    hkArray<float> right(mb + 1);

    FUN_141fc5410(n, p, U, P, B, p + 1, m - p - 1);
    int r = FUN_141fc6eb0(B, m + 1);
    int s = Multiplicity(r, m, U);
    while (B[r] != DAT_142cbf224) {
        int i;
        float alpha;
        if ((p + s) % 2 == 0) {
            i = r - (p + s) / 2;
            alpha = 0.0f;
        } else {
            int half = (p + s + 1) / 2;
            ptrdiff_t leftIndex = ptrdiff_t(r) - half;
            alpha = (U[r] - U.begin()[leftIndex + 1]) /
                    (U.begin()[leftIndex + p + 2] - U.begin()[leftIndex + 1]);
            i = r - half + 1;
        }
        const Knots &params = ub;
        int first = FUN_141fc5560(U[i], params, mb);
        int last = FUN_141fc5560(U[i + p + 1], params, mb) - 1;
        const Knots &oldError = e;
        float maxError = 0.0f;
        for (int j = first; j <= last; ++j) {
            increment[j] = (1.0f - alpha) * B[r] * FUN_141fc32e0(p, m, U, i, params[j]);
            newError[j] = oldError[j] + increment[j];
            maxError = hkMath::max2(maxError, newError[j]);
        }
        if (maxError <= E) {
            hkArray<float> previousError;
            previousError = oldError;
            for (int j = first; j <= last; ++j)
                e[j] = newError[j];
            RemoveCurveKnot(n, p, U, P, U[r], r, s, 1, DAT_142cbf224);
            --n;
            --m;
            if (m + 1 <= 2 * (p + 1))
                break;
            FUN_141fc6760(r, B, m + 1);
            const int order = p + 1;
            int lo = hkMath::max2(r - p, order);
            const int count = n;
            int hi = hkMath::min2(r - s + p, count);
            FUN_141fc5410(count, p, U, P, B, UniqueKnot(lo, U, m), UniqueKnot(hi, U, m));
        } else {
            B[r] = 3.40282e+38f;
        }
        r = FUN_141fc6eb0(B, m + 1);
        s = Multiplicity(r, m, U);
    }
    return originalCount - n;
}
}   // namespace f4m_141fc4400

// @f4 0x141fc4ca0
namespace f4m_141fc4ca0 {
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
        static float Dot(const Point& a, const Point& b);

        float point[4];
    };

private:
    static float Distance3D(const Point& a, const Point& b);
    static int RemoveCurveKnot(int n, int p, hkArray<float, hkContainerHeapAllocator>& U,
                               hkArray<Point, hkContainerHeapAllocator>& Pw, float u, int r, int s, int num, float TOL);
};

// The point operators of this unit and the Distance3D call tree (operator[] const, Dot, mag2, mag), defined out of
// line as in the game; each body compiles to its kept copy (0x141fc0830-0x141fc0b60, 0x141fc1080, 0x141fc4350,
// 0x141fc7090). They are defined here, not only declared, because the compiler then knows they leave the arrays
// alone and allocates the knot-removal loops as the game does.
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

// src: PC_PDB_2019 0x141fc4350
// @f4-second-body 0x141fc4350
float hkaNURBS::Distance3D(const Point& a, const Point& b)
{
    return (b - a).mag();
}

// Removes the knot u (index r, multiplicity s) up to num times within the tolerance TOL (The NURBS Book,
// algorithm A5.8). Returns the number of removals.
// src: PC_PDB_2019 0x141fc4ca0
int hkaNURBS::RemoveCurveKnot(int n, int p, hkArray<float, hkContainerHeapAllocator>& U,
                              hkArray<Point, hkContainerHeapAllocator>& Pw, float u, int r, int s, int num, float TOL)
{
    int m = n + p + 1;
    int ord = p + 1;
    int fout = (2 * r - s - p) / 2;  // first control point out
    int last = r - s;
    int first = r - p;
    Point temp[7];
    int i;
    int j;

    int t;
    for (t = 0; t < num; t++)
    {
        // Eq. (5.28)
        int off = first - 1;  // difference in index between temp and Pw
        temp[0] = Pw[off];
        temp[last + 1 - off] = Pw[last + 1];
        i = first;
        j = last;
        int ii = 1;
        int jj = last - off;
        int remflag = 0;
        while (j - i > t)
        {
            // new control points for one removal step
            float alfi = (u - U[i]) / (U[i + ord + t] - U[i]);
            float alfj = (u - U[j - t]) / (U[j + ord] - U[j - t]);
            temp[ii] = (Pw[i] - FUN_141fc7090(1.0f - alfi, temp[ii - 1])) / alfi;
            temp[jj] = (Pw[j] - FUN_141fc7090(alfj, temp[jj + 1])) / (1.0f - alfj);
            i++;
            ii++;
            j--;
            jj--;
        }
        if (j - i < t)  // check whether the knot is removable
        {
            if (Distance3D(temp[ii - 1], temp[jj + 1]) <= TOL)
                remflag = 1;
        }
        else
        {
            float alfi = (u - U[i]) / (U[i + ord + t] - U[i]);
            if (Distance3D(Pw[i], FUN_141fc7090(alfi, temp[ii + t + 1]) + FUN_141fc7090(1.0f - alfi, temp[ii - 1])) <= TOL)
                remflag = 1;
        }
        if (remflag == 0)  // cannot remove any more knots
            break;

        // successful removal: save the new control points
        i = first;
        j = last;
        while (j - i > t)
        {
            Pw[i] = temp[i - off];
            Pw[j] = temp[j - off];
            i++;
            j--;
        }
        first--;
        last++;
    }
    if (t == 0)
        return 0;

    for (int k = r + 1; k <= m; k++)  // shift knots
        U[k - t] = U[k];
    j = fout;  // Pj through Pi will be overwritten
    i = j;
    for (int k = 1; k < t; k++)
    {
        if (k % 2 == 1)
            i++;
        else
            j--;
    }
    for (int k = i + 1; k <= n; k++)  // shift
    {
        Pw[j] = Pw[k];
        j++;
    }
    Pw.setSize(Pw.getSize() - num);
    U.setSize(U.getSize() - num);
    return t;
}
}   // namespace f4m_141fc4ca0
