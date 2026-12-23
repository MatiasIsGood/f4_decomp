// src/f4staging/f4blk_141fc0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141fc5c40
namespace f4m_141fc5c40 {
// Dense matrix stored row by row.  src: PC_PDB_2019 class name; members reasoned from the kept copies
template <typename T>
class hkaMatrix
{
public:
    hkaMatrix(int m, int n);
    hkaMatrix(int m, int n, T val);
    hkaMatrix(const hkaMatrix& other);
    ~hkaMatrix();
    int FUN_141fc7a40() const;  // number of rows (kept copy, no map name)
    int Width() const;
    int Size() const;
    T& operator()(int i);
    T& operator()(int i, int j);
    T operator()(int i) const;
    T operator()(int i, int j) const;
    hkaMatrix& FUN_141fc7940(const hkaMatrix& other);  // operator-= (kept copy, no map name)
    hkaMatrix operator-(const hkaMatrix& other) const;
    void SetAll(const T& val);

    hkArray<T, hkContainerHeapAllocator> m_data;
    int m_rows;
    int m_cols;
};

// Sparse matrix of the least-squares system (coordinate list).  src: PC_PDB_2019 class name; members reasoned
template <typename T>
class hkaSparseLSQMatrix
{
public:
    hkaSparseLSQMatrix(int m, int n);
    ~hkaSparseLSQMatrix();
    int FUN_141fc7a50() const;  // number of rows (kept copy, no map name)
    void Set(int i, int j, T v);
    hkaMatrix<T> operator*(const hkaMatrix<T>& x) const;
    void Multiply(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const;
    void MultiplyAdd(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const;

    hkArray<T, hkContainerHeapAllocator> m_values;
    hkArray<int, hkContainerHeapAllocator> m_rowIndices;
    hkArray<int, hkContainerHeapAllocator> m_colIndices;
    int m_rows;
    int m_cols;
};

// Conjugate gradient solver of the normal equations.  src: PC_PDB_2019 class name
template <typename T>
class hkaCGSolver
{
public:
    static hkBool Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxIter, T tol);
private:
    static hkBool SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxIter,
                                 T tol);
    static T InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b);
    static void ScaleAdd(hkaMatrix<T>& x, const T& alpha, const hkaMatrix<T>& d);
    static void ScaleAdd(hkaMatrix<T>& x, const hkaMatrix<T>& a, const T& beta, const hkaMatrix<T>& b);
    static void CopyNegative(hkaMatrix<T>& x, const hkaMatrix<T>& b);
    static void Negate(hkaMatrix<T>& x);
};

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
        float& FUN_141fc0b40(int i);  // operator[] (kept copy, no map name)
        float FUN_141fc0b50() const;  // mag2 (kept copy, no map name)
        float mag() const;
        static float Dist(const Point& a, const Point& b);
        static float Dot(const Point& a, const Point& b);

        float point[4];
    };

private:
    static int FindSpan(int n, int p, float u, const hkArray<float, hkContainerHeapAllocator>& U);
    static void BasisFuns(int i, float u, int p, const hkArray<float, hkContainerHeapAllocator>& U, float* const N);
    static Point CurvePoint(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U,
                            const hkArray<Point, hkContainerHeapAllocator>& P, float u);
    static float OneBasisFun(int p, int m, const hkArray<float, hkContainerHeapAllocator>& U, int i, float u);
    static hkBool IsUnique(int r, const hkArray<float, hkContainerHeapAllocator>& U, int m);
    static hkBool IsWellPosed(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, int mb,
                              const hkArray<float, hkContainerHeapAllocator>& ub, float tol);
    static hkBool WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<float, hkContainerHeapAllocator>& ub, float E);
    static hkBool LeastSquaresFit(int n, int p, hkArray<Point, hkContainerHeapAllocator>& P,
                                  const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                  const hkArray<Point, hkContainerHeapAllocator>& Q,
                                  const hkArray<float, hkContainerHeapAllocator>& ub, float numericalTolerance,
                                  float errorBound);
};

// The whole call tree of LeastSquaresFit in this unit (point operators, curve evaluation, the matrix classes and the
// conjugate gradient solver) is defined here, each body compiling to its kept copy, because the compiler uses the
// bodies to know what each call writes; with declarations only the fit's code differs.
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

// operator[]  src: reasoned name (kept copy 0x141fc0b40, no map name)
// @f4-second-body 0x141fc0b40
float& hkaNURBS::Point::FUN_141fc0b40(int i)
{
    return point[i];
}

// src: PC_PDB_2019 0x141fc1050
// @f4-second-body 0x141fc1050
float hkaNURBS::Point::Dist(const Point& a, const Point& b)
{
    return (a - b).mag();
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

// src: PC_PDB_2019 0x141fc32e0
// @f4-second-body 0x141fc32e0
float hkaNURBS::OneBasisFun(int p, int m, const hkArray<float, hkContainerHeapAllocator>& U, int i, float u)
{
    float N[4];
    if ((i == 0 && u == U[0]) || (i == m - p - 1 && u == U[m]))  // special cases
        return 1.0f;
    if (u < U[i] || u >= U[i + p + 1])  // local property
        return 0.0f;
    for (int j = 0; j <= p; j++)  // initialize zeroth-degree functions
    {
        if (u >= U[i + j] && u < U[i + j + 1])
            N[j] = 1.0f;
        else
            N[j] = 0.0f;
    }
    for (int k = 1; k <= p; k++)  // compute the triangular table
    {
        float saved;
        if (N[0] == 0.0f)
            saved = 0.0f;
        else
            saved = ((u - U[i]) * N[0]) / (U[i + k] - U[i]);
        for (int j = 0; j < p - k + 1; j++)
        {
            float Uleft = U[i + j + 1];
            float Uright = U[i + j + k + 1];
            if (N[j + 1] == 0.0f)
            {
                N[j] = saved;
                saved = 0.0f;
            }
            else
            {
                float temp = N[j + 1] / (Uright - Uleft);
                N[j] = saved + (Uright - u) * temp;
                saved = (u - Uleft) * temp;
            }
        }
    }
    return N[0];
}

// src: PC_PDB_2019 0x141fc74b0
// @f4-second-body 0x141fc74b0
template <typename T>
hkaMatrix<T>::hkaMatrix(int m, int n)
    : m_rows(m), m_cols(n)
{
    m_data.setSize(m * n);
}

// src: PC_PDB_2019 0x141fc7530
// @f4-second-body 0x141fc7530
template <typename T>
hkaMatrix<T>::hkaMatrix(int m, int n, T val)
    : m_rows(m), m_cols(n)
{
    m_data.setSize(m * n);
    for (int i = 0; i < m * n; i++)
        m_data[i] = val;
}

// src: PC_PDB_2019 0x141fc73f0
// @f4-second-body 0x141fc73f0
template <typename T>
hkaMatrix<T>::hkaMatrix(const hkaMatrix& other)
    : m_rows(other.m_rows), m_cols(other.m_cols)
{
    m_data.setSize(Size());
    for (int i = 0; i < m_rows * m_cols; i++)
        m_data[i] = other.m_data[i];
}

// src: PC_PDB_2019 0x141fc76c0
// @f4-second-body 0x141fc76c0
template <typename T>
hkaMatrix<T>::~hkaMatrix()
{
}

// Number of rows.  src: reasoned name (kept copy 0x141fc7a40, no map name)
// @f4-second-body 0x141fc7a40
template <typename T>
int hkaMatrix<T>::FUN_141fc7a40() const
{
    return m_rows;
}

// src: PC_PDB_2019 0x141fc83a0
// @f4-second-body 0x141fc83a0
template <typename T>
int hkaMatrix<T>::Width() const
{
    return m_cols;
}

// src: PC_PDB_2019 0x141fc7fa0
// @f4-second-body 0x141fc7fa0
template <typename T>
int hkaMatrix<T>::Size() const
{
    return m_rows * m_cols;
}

// src: PC_PDB_2019 0x141fc78e0
// @f4-second-body 0x141fc78e0
template <typename T>
T& hkaMatrix<T>::operator()(int i)
{
    return m_data[i];
}

// src: PC_PDB_2019 0x141fc78f0
// @f4-second-body 0x141fc78f0
template <typename T>
T& hkaMatrix<T>::operator()(int i, int j)
{
    return m_data[i * m_cols + j];
}

// src: PC_PDB_2019 0x141fc7910
// @f4-second-body 0x141fc7910
template <typename T>
T hkaMatrix<T>::operator()(int i) const
{
    return m_data[i];
}

// src: PC_PDB_2019 0x141fc7920
// @f4-second-body 0x141fc7920
template <typename T>
T hkaMatrix<T>::operator()(int i, int j) const
{
    return m_data[i * m_cols + j];
}

// operator-=  src: reasoned name (kept copy 0x141fc7940, no map name)
// @f4-second-body 0x141fc7940
template <typename T>
hkaMatrix<T>& hkaMatrix<T>::FUN_141fc7940(const hkaMatrix& other)
{
    for (int i = 0; i < m_rows * m_cols; i++)
        m_data[i] -= other.m_data[i];
    return *this;
}

// src: PC_PDB_2019 0x141fc78a0
// @f4-second-body 0x141fc78a0
template <typename T>
hkaMatrix<T> hkaMatrix<T>::operator-(const hkaMatrix& other) const
{
    hkaMatrix result(*this);
    result.FUN_141fc7940(other);
    return result;
}

// src: PC_PDB_2019 0x141fc7f10
// @f4-second-body 0x141fc7f10
template <typename T>
void hkaMatrix<T>::SetAll(const T& val)
{
    const int size = m_rows * m_cols;
    for (int i = 0; i < size; i++)
        m_data[i] = val;
}

// src: PC_PDB_2019 0x141fc7610
// @f4-second-body 0x141fc7610
template <typename T>
hkaSparseLSQMatrix<T>::hkaSparseLSQMatrix(int m, int n)
    : m_rows(m), m_cols(n)
{
}

// src: PC_PDB_2019 0x141fc7720
// @f4-second-body 0x141fc7720
template <typename T>
hkaSparseLSQMatrix<T>::~hkaSparseLSQMatrix()
{
}

// Number of rows.  src: reasoned name (kept copy 0x141fc7a50, no map name)
// @f4-second-body 0x141fc7a50
template <typename T>
int hkaSparseLSQMatrix<T>::FUN_141fc7a50() const
{
    return m_rows;
}

// src: PC_PDB_2019 0x141fc7e30
// @f4-second-body 0x141fc7e30
template <typename T>
void hkaSparseLSQMatrix<T>::Set(int i, int j, T v)
{
    if (v != 0.0f)
    {
        m_rowIndices.pushBack(i);
        m_colIndices.pushBack(j);
        m_values.pushBack(v);
    }
}

// src: PC_PDB_2019 0x141fc7800
// @f4-second-body 0x141fc7800
template <typename T>
hkaMatrix<T> hkaSparseLSQMatrix<T>::operator*(const hkaMatrix<T>& x) const
{
    hkaMatrix<T> y(x.FUN_141fc7a40(), x.Width(), 0.0f);
    hkaMatrix<T> s(FUN_141fc7a50(), x.Width(), 0.0f);
    MultiplyAdd(y, x, s);
    return y;
}

// src: PC_PDB_2019 0x141fc7ae0
// @f4-second-body 0x141fc7ae0
template <typename T>
void hkaSparseLSQMatrix<T>::Multiply(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const
{
    y.SetAll(0.0f);
    MultiplyAdd(y, x, s);
}

// y += A^T A x, with s = A x as scratch.  src: PC_PDB_2019 0x141fc7b40
// @f4-second-body 0x141fc7b40
template <typename T>
void hkaSparseLSQMatrix<T>::MultiplyAdd(hkaMatrix<T>& y, const hkaMatrix<T>& x, hkaMatrix<T>& s) const
{
    s.SetAll(0.0f);
    for (int j = 0; j < y.Width(); j++)
    {
        for (int k = 0; k < m_values.getSize(); k++)
            s(m_rowIndices[k], j) += x(m_colIndices[k], j) * m_values[k];
    }
    for (int j = 0; j < y.Width(); j++)
    {
        for (int k = 0; k < m_values.getSize(); k++)
            y(m_colIndices[k], j) += m_values[k] * s(m_rowIndices[k], j);
    }
}

// src: PC_PDB_2019 0x141fc7fb0
// @f4-second-body 0x141fc7fb0
template <typename T>
hkBool hkaCGSolver<T>::Solve(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& X, const hkaMatrix<T>& B, int maxIter, T tol)
{
    hkaMatrix<T> x(X.FUN_141fc7a40(), 1);
    hkaMatrix<T> b(B.FUN_141fc7a40(), 1);
    for (int j = 0; j < X.Width(); j++)
    {
        for (int i = 0; i < X.FUN_141fc7a40(); i++)
        {
            x(i) = X(i, j);
            b(i) = B(i, j);
        }
        if (!SolveOneColumn(A, x, b, maxIter, tol))
            return false;
        for (int i = 0; i < X.FUN_141fc7a40(); i++)
            X(i, j) = x(i);
    }
    return true;
}

// src: PC_PDB_2019 0x141fc8170
// @f4-second-body 0x141fc8170
template <typename T>
hkBool hkaCGSolver<T>::SolveOneColumn(const hkaSparseLSQMatrix<T>& A, hkaMatrix<T>& x, const hkaMatrix<T>& b, int maxIter,
                                      T tol)
{
    const int n = x.FUN_141fc7a40();
    hkaMatrix<T> r = b - A * x;
    hkaMatrix<T> d(r);
    hkaMatrix<T> q(n, 1);
    hkaMatrix<T> s(A.FUN_141fc7a50(), 1);
    T deltaNew = InnerProduct(r, r);
    const T tol2 = tol * tol;
    int i = 0;
    while (i < maxIter)
    {
        if (deltaNew < tol2)
            return true;
        A.Multiply(q, d, s);
        T alpha = deltaNew / InnerProduct(d, q);
        ScaleAdd(x, alpha, d);
        i++;
        if (i % 50 == 0)
        {
            CopyNegative(r, b);
            A.MultiplyAdd(r, x, s);
            Negate(r);
        }
        else
        {
            alpha = -alpha;
            ScaleAdd(r, alpha, q);
        }
        const T deltaOld = deltaNew;
        deltaNew = InnerProduct(r, r);
        T beta = deltaNew / deltaOld;
        ScaleAdd(d, r, beta, d);
    }
    return false;
}

// src: PC_PDB_2019 0x141fc7a60
// @f4-second-body 0x141fc7a60
template <typename T>
T hkaCGSolver<T>::InnerProduct(const hkaMatrix<T>& a, const hkaMatrix<T>& b)
{
    const int n = a.Size();
    T sum = 0.0f;
    for (int i = 0; i < n; i++)
        sum += a(i) * b(i);
    return sum;
}

// x += alpha d.  src: PC_PDB_2019 0x141fc7d10
// @f4-second-body 0x141fc7d10
template <typename T>
void hkaCGSolver<T>::ScaleAdd(hkaMatrix<T>& x, const T& alpha, const hkaMatrix<T>& d)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) += d(i) * alpha;
}

// x = a + beta b.  src: PC_PDB_2019 0x141fc7d90
// @f4-second-body 0x141fc7d90
template <typename T>
void hkaCGSolver<T>::ScaleAdd(hkaMatrix<T>& x, const hkaMatrix<T>& a, const T& beta, const hkaMatrix<T>& b)
{
    const int n = a.Size();
    for (int i = 0; i < n; i++)
        x(i) = b(i) * beta + a(i);
}

// src: PC_PDB_2019 0x141fc79b0
// @f4-second-body 0x141fc79b0
template <typename T>
void hkaCGSolver<T>::CopyNegative(hkaMatrix<T>& x, const hkaMatrix<T>& b)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) = -b(i);
}

// src: PC_PDB_2019 0x141fc7c90
// @f4-second-body 0x141fc7c90
template <typename T>
void hkaCGSolver<T>::Negate(hkaMatrix<T>& x)
{
    const int n = x.Size();
    for (int i = 0; i < n; i++)
        x(i) = -x(i);
}

// hkArray<hkaNURBS::Point, hkContainerHeapAllocator>::swap  src: reasoned name (kept copy 0x141fc8700, no map name)
void FUN_141fc8700(hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& a, hkArray<hkaNURBS::Point, hkContainerHeapAllocator>& b);

// src: PC_PDB_2019 0x141fc6b90
// @f4-second-body 0x141fc6b90
hkBool hkaNURBS::IsUnique(int r, const hkArray<float, hkContainerHeapAllocator>& U, int m)
{
    return r == m || U[r] != U[r + 1];
}

// Schoenberg-Whitney check: every non-empty knot span holds a parameter.  src: PC_PDB_2019 0x141fc6440
// @f4-second-body 0x141fc6440
hkBool hkaNURBS::IsWellPosed(int n, int p, const hkArray<float, hkContainerHeapAllocator>& U, int mb,
                             const hkArray<float, hkContainerHeapAllocator>& ub, float tol)
{
    const int m = n + p + 1;
    hkArray<hkBool, hkContainerHeapAllocator> spanUsed(n + 1, false);
    for (int k = 0; k <= mb; k++)
    {
        const float u = ub[k];
        const int span = FindSpan(n, p, u, U);
        const float lo = U[span] + tol;
        const int next = (span == m) ? m : span + 1;
        if (u >= lo && u <= U[next] - tol)
            spanUsed[span - p] = true;
    }
    for (int i = 0; i <= n; i++)
    {
        if (IsUnique(i + p, U, m) && !spanUsed[i])
            return false;
    }
    return true;
}

// src: PC_PDB_2019 0x141fc58c0
// @f4-second-body 0x141fc58c0
hkBool hkaNURBS::WithinTolerance(int n, int p, const hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<float, hkContainerHeapAllocator>& ub, float E)
{
    hkBool within = true;
    for (int i = 0; i <= m; i++)
    {
        Point q = Q[i];
        Point c = CurvePoint(n, p, U, P, ub[i]);
        if (Point::Dist(q, c) > E * 1.1f)
            within = false;
    }
    return within;
}

// Least squares fit of the n + 1 control points to the m + 1 data points Q with the end points interpolated
// (The NURBS Book, section 9.4.1); the normal equations are solved by conjugate gradients.
// src: PC_PDB_2019 0x141fc5c40
hkBool hkaNURBS::LeastSquaresFit(int n, int p, hkArray<Point, hkContainerHeapAllocator>& P,
                                 const hkArray<float, hkContainerHeapAllocator>& U, int m,
                                 const hkArray<Point, hkContainerHeapAllocator>& Q,
                                 const hkArray<float, hkContainerHeapAllocator>& ub, float numericalTolerance,
                                 float errorBound)
{
    if (n > m)
        return false;

    hkaSparseLSQMatrix<float> AA(m - 1, n - 1);
    for (int i = 1; i < m; i++)
    {
        for (int j = 1; j < n; j++)
            AA.Set(i - 1, j - 1, OneBasisFun(p, n + p + 1, U, j, ub[i]));
    }

    hkaMatrix<float> b(n - 1, 4, 0.0f);
    hkArray<Point, hkContainerHeapAllocator> S(m + 1);
    S[0] = S[m] = Point();
    for (int k = 1; k < m; k++)
        S[k] = Q[k] - FUN_141fc7090(OneBasisFun(p, n + p + 1, U, 0, ub[k]), Q[0])
                    - FUN_141fc7090(OneBasisFun(p, n + p + 1, U, n, ub[k]), Q[m]);

    for (int i = 1; i < n; i++)
    {
        Point sum;
        for (int k = 1; k < m; k++)
            sum += FUN_141fc7090(OneBasisFun(p, n + p + 1, U, i, ub[k]), S[k]);
        for (int j = 0; j < 4; j++)
            b(i - 1, j) = sum.FUN_141fc0b40(j);
    }

    if (!IsWellPosed(n, p, U, ub.getSize() - 1, ub, numericalTolerance))
        return false;

    hkaMatrix<float> xx(b.FUN_141fc7a40(), b.Width());
    for (int i = 0; i < xx.FUN_141fc7a40(); i++)
    {
        for (int j = 0; j < xx.Width(); j++)
            xx(i, j) = Q[i + 1][j];
    }

    hkBool status = hkaCGSolver<float>::Solve(AA, xx, b, 50, numericalTolerance);
    if (!status)
        return false;

    hkArray<Point, hkContainerHeapAllocator> PP;
    PP.setSize(n + 1);
    PP[0] = Q[0];
    PP[n] = Q[m];
    for (int i = 1; i < n; i++)
    {
        for (int j = 0; j < 4; j++)
            PP[i].FUN_141fc0b40(j) = xx(i - 1, j);
    }

    if (WithinTolerance(n, p, PP, U, m, Q, ub, errorBound))
    {
        FUN_141fc8700(P, PP);
        return true;
    }
    return false;
}
}   // namespace f4m_141fc5c40
