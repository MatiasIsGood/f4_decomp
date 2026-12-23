// src/f4staging/f4blk_1418c0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1418c9110
namespace f4m_1418c9110 {
extern void FUN_1418ca890(void);

void FUN_1418c9110(int64_t argument1,int argument2,int argument3)
{
  if ((argument3 == *(int *)(argument1 + 0x14)) && (argument2 == *(int *)(argument1 + 0x10))) {
    return;
  }
  FUN_1418ca890();
  return;
}
}   // namespace f4m_1418c9110

// @f4 0x1418c9230
namespace f4m_1418c9230 {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isSymmetric(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and each element differs from its transposed partner by at most threshold.
// src: PC_PDB_2019 0x1418c9230
hkBool hkMatrixfNm::isSymmetric(hkReal threshold) const
{
    if (m_numCols != m_numRows)
    {
        return false;
    }
    const int stride = (m_numRows + 3) & ~3;
    const hkReal* base = reinterpret_cast<const hkReal*>(m_elements.begin());
    const hkReal* column = base + 1;
    const hkReal* row = base + stride;
    for (int i = 1; i < m_numCols; i++)
    {
        const hkReal* a = column;
        const hkReal* b = row;
        for (int j = i; j < m_numCols; j++)
        {
            if (hkMath::fabs(*a - *b) > threshold)
            {
                return false;
            }
            a++;
            b += stride;
        }
        column += stride + 1;
        row += stride + 1;
    }
    return true;
}
}   // namespace f4m_1418c9230

// @f4 0x1418c9310
namespace f4m_1418c9310 {
// src: PC_PDB_2019 0x1418c9310
extern "C" void FUN_1414d7140(void* result, void* alloc, void* array, int want, int itemSize);
extern "C" void FUN_1418ca960(int rows, int cols, const float* v, void* vectors);
extern "C" unsigned char DAT_14382a4d0[];
class hkMatrixfNm {
public:
    void* vectors;
    int vecCount;
    int capFlags;
    int numRows;
    int numCols;
    void set(int numRows, int numCols, const float* v);
};
void hkMatrixfNm::set(int rows, int cols, const float* v) {
    if (cols != numCols || rows != numRows) {
        int cap = capFlags & 0x3fffffff;
        int need = ((rows + 3) >> 2) * cols;
        if (cap < need) {
            int doubled = cap + cap;
            int want = need < doubled ? doubled : need;
            int result;
            FUN_1414d7140(&result, DAT_14382a4d0, this, want, 0x10);
        }
        vecCount = need;
        numRows = rows;
        numCols = cols;
    }
    FUN_1418ca960(rows, cols, v, vectors);
}
}   // namespace f4m_1418c9310

// @f4 0x1418c93b0
namespace f4m_1418c93b0 {
class hkVector4f { public: float m_f[4]; };

struct hkArrayVec4
{
    hkVector4f* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);
    void setTranspose(const hkMatrixfNm& rhs);

    hkArrayVec4 m_elements;
    int m_numRows;
    int m_numCols;
};

// src: PC_PDB_2019 0x1418c93b0
void hkMatrixfNm::setTranspose(const hkMatrixfNm& rhs)
{
    setSize(rhs.m_numCols, rhs.m_numRows);
    float* dst = (float*)m_elements.m_data;
    int dstStride = (m_numRows + 3) & ~3;
    int srcStride = (rhs.m_numRows + 3) & ~3;
    for (int c = 0; c < m_numCols; c++)
    {
        const float* src = (const float*)rhs.m_elements.m_data + c;
        for (int r = 0; r < m_numRows; r++)
        {
            dst[r] = *src;
            src += srcStride;
        }
        dst += dstStride;
    }
}
}   // namespace f4m_1418c93b0

// @f4 0x1418c9480
namespace f4m_1418c9480 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void add(const hkVector4f& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void add(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Adds a (of the same size) to this matrix.
// src: PC_PDB_2019 0x1418c9480
void hkMatrixfNm::add(const hkMatrixfNm& a)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->add(*src);
    }
}
}   // namespace f4m_1418c9480

// @f4 0x1418c94c0
namespace f4m_1418c94c0 {
void FUN_1418c9480(void*, void*);
void FUN_1418cac70(void*, void*, void*);

void FUN_1418c94c0(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        FUN_1418cac70(apArg1, apArg2, apArg3);
    }
    FUN_1418c9480(apArg1, apArg3);
}
}   // namespace f4m_1418c94c0

// @f4 0x1418c9500
namespace f4m_1418c9500 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void sub(const hkVector4f& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void sub(const hkMatrixfNm& a);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Subtracts a (of the same size) from this matrix.
// src: PC_PDB_2019 0x1418c9500
void hkMatrixfNm::sub(const hkMatrixfNm& a)
{
    hkVector4f* dst = m_elements.begin();
    hkVector4f* end = m_elements.begin() + m_elements.getSize();
    const hkVector4f* src = a.m_elements.begin();
    for (; dst != end; dst++, src++)
    {
        dst->sub(*src);
    }
}
}   // namespace f4m_1418c9500

// @f4 0x1418c9540
namespace f4m_1418c9540 {
void FUN_1418c9500(void*, void*);
void FUN_1418cac70(void*, void*, void*);

void FUN_1418c9540(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg1 != apArg2)
    {
        FUN_1418cac70(apArg1, apArg2, apArg3);
    }
    FUN_1418c9500(apArg1, apArg3);
}
}   // namespace f4m_1418c9540

// @f4 0x1418c9640
namespace f4m_1418c9640 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getColumn(int col, hkVectorNf& colOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies column col into colOut, resizing it to the number of rows.
// src: PC_PDB_2019 0x1418c9640
void hkMatrixfNm::getColumn(int col, hkVectorNf& colOut) const
{
    if (colOut.m_size != m_numRows)
    {
        colOut._setSize(m_numRows);
    }
    const int numVecs = (m_numRows + 3) >> 2;
    const hkVector4f* src = m_elements.begin() + numVecs * col;
    hkVector4f* dst = colOut.m_elements;
    for (int i = 0; i < numVecs; i++)
    {
        dst[i] = src[i];
    }
}
}   // namespace f4m_1418c9640

// @f4 0x1418c96d0
namespace f4m_1418c96d0 {
typedef float hkReal;

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void getRow(int row, hkVectorNf& rowOut) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Copies row (one value per column) into rowOut, resizing it to the number of columns.
// src: PC_PDB_2019 0x1418c96d0
void hkMatrixfNm::getRow(int row, hkVectorNf& rowOut) const
{
    if (m_numCols != rowOut.m_size)
    {
        rowOut._setSizeAndZeroLast(m_numCols);
    }
    const hkReal* src = reinterpret_cast<const hkReal*>(m_elements.begin()) + row;
    hkReal* dst = reinterpret_cast<hkReal*>(rowOut.m_elements);
    const int stride = (m_numRows + 3) & ~3;
    for (int i = 0; i < m_numCols; i++)
    {
        *dst++ = *src;
        src += stride;
    }
}
}   // namespace f4m_1418c96d0

// @f4 0x1418c9780
namespace f4m_1418c9780 {
// Lane masks (four 32-bit words each), indexed by their lane bit pattern.
extern const unsigned int DAT_142dcff10[64];

typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setMul(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_mul_ps(a.m_quad, b.m_quad); }

    // Sets all lanes to lane i of v (i known only at run time).
    void setBroadcast(const hkVector4f& v, int i)
    {
        const __m128 mask = _mm_load_ps(reinterpret_cast<const float*>(&DAT_142dcff10[(1 << i) * 4]));
        __m128 t = _mm_and_ps(mask, v.m_quad);
        t = _mm_or_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 0, 3, 2)), t);
        m_quad = _mm_or_ps(_mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 3, 0, 1)), t);
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setSize(int numRows, int numCols);

    void setOuterProduct(const hkVectorNf& a, const hkVectorNf& b);

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets this to the outer product a * b^T (a.size rows, b.size columns).
// src: PC_PDB_2019 0x1418c9780
void hkMatrixfNm::setOuterProduct(const hkVectorNf& a, const hkVectorNf& b)
{
    setSize(a.m_size, b.m_size);
    const int numVecs = (a.m_size + 3) >> 2;
    hkVector4f* dst = m_elements.begin();
    for (int j = 0; j < b.m_size; j++)
    {
        hkVector4f bj;
        bj.setBroadcast(b.m_elements[j >> 2], j & 3);
        const hkVector4f* src = a.m_elements;
        const hkVector4f* end = dst + numVecs;
        for (; dst < end; dst++, src++)
        {
            dst->setMul(bj, *src);
        }
    }
}
}   // namespace f4m_1418c9780

// @f4 0x1418c9860
namespace f4m_1418c9860 {
typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    // this += a * b
    void addMul(const __m128 a, const hkVector4f& b) { m_quad = _mm_add_ps(m_quad, _mm_mul_ps(a, b.m_quad)); }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSizeAndZeroLast(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void multiply(const hkVectorNf& v, hkVectorNf& out) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Broadcasts lane I of v.
template<int I>
static inline __m128 broadcast(const hkVector4f& v)
{
    return _mm_shuffle_ps(v.m_quad, v.m_quad, _MM_SHUFFLE(I, I, I, I));
}

// out = this * v (out is resized to the number of rows).
// src: PC_PDB_2019 0x1418c9860
void hkMatrixfNm::multiply(const hkVectorNf& v, hkVectorNf& out) const
{
    if (m_numRows != out.m_size)
    {
        out._setSizeAndZeroLast(m_numRows);
    }
    const int numCols = m_numCols;
    const int numRowVecs = (m_numRows + 3) >> 2;
    const int numColBlocks = numCols >> 2;
    const int remainder = numCols & 3;
    hkVector4f* dst = out.m_elements;
    for (int i = 0; i < numRowVecs; i++)
    {
        const hkVector4f* col = m_elements.begin() + i;
        const hkVector4f* src = v.m_elements;
        hkVector4f total;
        total.setZero();
        for (int j = 0; j < numColBlocks; j++)
        {
            const hkVector4f b = *src++;
            total.addMul(broadcast<0>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<1>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<2>(b), *col);
            col += numRowVecs;
            total.addMul(broadcast<3>(b), *col);
            col += numRowVecs;
        }
        switch (remainder)
        {
        case 3:
            total.addMul(broadcast<2>(*src), col[numRowVecs * 2]);
        case 2:
            total.addMul(broadcast<1>(*src), col[numRowVecs]);
        case 1:
            total.addMul(broadcast<0>(*src), col[0]);
        default:
            break;
        }
        *dst++ = total;
    }
}
}   // namespace f4m_1418c9860
