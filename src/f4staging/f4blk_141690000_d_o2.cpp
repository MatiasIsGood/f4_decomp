// src/f4staging/f4blk_141690000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x14169dc40
namespace f4m_14169dc40 {
struct Vector {
 __m128 packed;
 Vector() {}
 Vector(const Vector& other):packed(other.packed) {}
 template<int lane> void splat(const Vector& v) { packed=_mm_shuffle_ps(v.packed,v.packed,lane); }
 void multiply(const Vector& a,const Vector& b) { packed=_mm_mul_ps(a.packed,b.packed); }
 void addProduct(const Vector& a,const Vector& b) { packed=_mm_add_ps(packed,_mm_mul_ps(a.packed,b.packed)); }
 void operator=(const Vector& other) { packed=other.packed; }
};
struct Matrix {
 Vector columns[3];
 void FUN_14169dc40(const Matrix& left, const Matrix& right);
};
// Computes three column combinations, preserving the left input for aliasing.
void Matrix::FUN_14169dc40(const Matrix& left, const Matrix& right) {
 Matrix saved=left;
 for(int i=2;i>=0;--i) {
  const Vector& v=right.columns[i];
  Vector x,y,z,result;
  x.splat<0>(v); y.splat<85>(v); z.splat<170>(v);
  result.multiply(x,saved.columns[0]);
  result.addProduct(y,saved.columns[1]);
  result.addProduct(z,saved.columns[2]);
  columns[i]=result;
 }
}
}   // namespace f4m_14169dc40

// @f4 0x14169dca0
namespace f4m_14169dca0 {
void FUN_14169c810();

void FUN_14169dca0(void)
{
    FUN_14169c810();
    return;
}
}   // namespace f4m_14169dca0

// @f4 0x14169dd70
namespace f4m_14169dd70 {
extern float DAT_142c48d60;
extern __m128 DAT_142db9e80;

struct SchurMatrix
{
    double c;
    uint32_t p;
    uint32_t q;
    double s;
    
};

void FUN_14169dd70(const hkMatrix3f& M, int p, int q, SchurMatrix& S)
{
    float one = DAT_142c48d60;
    const float* matrix = (const float*)&M;
    S.q = q;
    S.p = p;
    S.q = q;

    
    float ratio =
        (matrix[(int64_t)q + (int64_t)q * 4] -
         matrix[(int64_t)p + (uint64_t)p * 4]) /
        (*(matrix + (int64_t)p + (int)q * 4) * 2.0f);

    float temp = ratio * ratio + one;
    __m128 rootVector = _mm_sqrt_ss(_mm_load_ss(&temp));
    float root = _mm_cvtss_f32(rootVector);

    float tangent;
    tangent = (ratio >= 0.0f) ? one / (root + ratio) : one / (ratio - root);
    float normTemp = tangent * tangent + one;
    __m128 normRootVector = _mm_sqrt_ss(_mm_load_ss(&normTemp));
    __m128 scaleVector = _mm_div_ss(DAT_142db9e80, normRootVector);
    float scale = _mm_cvtss_f32(scaleVector);

    *(float*)((uint8_t*)&S + 0x00) = scale;
    *(float*)((uint8_t*)&S + 0x04) = scale * tangent;
}
}   // namespace f4m_14169dd70

// @f4 0x14169de20
namespace f4m_14169de20 {
uint64_t FUN_14169de20(uint64_t arg1, uint64_t arg2)
{
    const __m128 value1 = _mm_load_ps(reinterpret_cast<const float*>(arg2));
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x10));
    const __m128 value3 = _mm_load_ps(reinterpret_cast<const float*>(arg2 + 0x20));
    _mm_store_ps(reinterpret_cast<float*>(arg1), _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 85), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 0)), _mm_shuffle_ps(_mm_mul_ps(value1, value1), _mm_mul_ps(value1, value1), 170)), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 85), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 0)), _mm_shuffle_ps(_mm_mul_ps(value2, value2), _mm_mul_ps(value2, value2), 170))), _mm_add_ps(_mm_add_ps(_mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 85), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 0)), _mm_shuffle_ps(_mm_mul_ps(value3, value3), _mm_mul_ps(value3, value3), 170))));
    return arg1;
}
}   // namespace f4m_14169de20

// @f4 0x14169de90
namespace f4m_14169de90 {
struct hkSimdFloat32
{
    __m128 m_real;
};

struct hkVector4f
{
    __m128 m_quad;
};

struct hkMatrix3f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

extern __m128 DAT_143828490;

hkSimdFloat32 *offDiagNormSqr(hkSimdFloat32 *result, const hkMatrix3f *M) // src: PDB 1.10.155
{
    __m128 v4 = _mm_shuffle_ps(M->m_col1.m_quad, M->m_col1.m_quad, 0);
    __m128 v2 = M->m_col2.m_quad;
    __m128 v5 = _mm_shuffle_ps(v2, v2, 0);
    __m128 v6 = _mm_shuffle_ps(v2, v2, 0x55);
    v4 = _mm_mul_ps(v4, v4);
    v5 = _mm_mul_ps(v5, v5);
    v6 = _mm_mul_ps(v6, v6);
    v5 = _mm_add_ps(v5, v4);
    v5 = _mm_add_ps(v5, v6);
    v5 = _mm_mul_ps(v5, DAT_143828490);
    result->m_real = v5;
    return result;
}
}   // namespace f4m_14169de90

// @f4 0x14169ded0
namespace f4m_14169ded0 {
// src: PC_PDB_2019 0x14169ded0
// _findLargestOffDiagEntry (Havok/Common/Base/Math/Matrix/hkMatrix3f.cpp): the largest off-diagonal entry of a
// symmetric 3x3 matrix (by magnitude) and its row/column, for the Jacobi eigen solver.

// src: PC_PDB_2019 (hkMatrix3f: three column vectors, element (row, col) at col * 16 + row * 4)
class hkMatrix3f
{
public:
    const float& operator()(int row, int col) const { return m_col[col].m_quad[row]; }

    struct Column
    {
        float m_quad[4];
    };

    Column m_col[3];
};

namespace hkMath
{
    // src: Havok hkMath (absolute value by clearing the sign bit)
    inline float fabs(const float r)
    {
        __m128i bits = _mm_castps_si128(_mm_load_ss(&r));
        bits = _mm_srli_epi32(_mm_slli_epi32(bits, 1), 1);
        return _mm_cvtss_f32(_mm_castsi128_ps(bits));
    }
}

float _findLargestOffDiagEntry(const hkMatrix3f& M, int& p, int& q)
{
    p = 0;
    q = 1;
    float maxOff = hkMath::fabs(M(0, 1));
    float m02 = hkMath::fabs(M(0, 2));
    float m12 = hkMath::fabs(M(1, 2));
    if (m02 > maxOff) {
        p = 0;
        q = 2;
        maxOff = m02;
    }
    if (m12 > maxOff) {
        p = 1;
        q = 2;
        maxOff = m12;
    }
    return maxOff;
}
}   // namespace f4m_14169ded0

// @f4 0x14169df60
namespace f4m_14169df60 {
struct RotationParams
{
    float cosine;
    float sine;
    int32_t indexA;
    int32_t indexB;
};

extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern __m128 DAT_142c49190;

void FUN_14169df60(__m128* result, const RotationParams* params)
{
    result[0] = DAT_143828620;
    result[1] = DAT_143828630;
    result[2] = DAT_143828640;

    result[params->indexA].m128_f32[params->indexA] = params->cosine;
    result[params->indexB].m128_f32[params->indexA] = params->sine;
    result[params->indexA].m128_f32[params->indexB] =
        _mm_cvtss_f32(_mm_xor_ps(_mm_load_ss(&params->sine), DAT_142c49190));
    result[params->indexB].m128_f32[params->indexB] = params->cosine;
}
}   // namespace f4m_14169df60

// @f4 0x14169dfe0
namespace f4m_14169dfe0 {
extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;

struct hkMatrix3f_14169dfe0
{
    __m128 col0;
    __m128 col1;
    __m128 col2;
};

struct JacobiRotation_14169dfe0
{
    float c;        // 0x00
    float s;        // 0x04
    int p;          // 0x08
    int q;          // 0x0c
};

// src: PC_PDB_2019 0x14169dfe0
void FUN_14169dfe0(hkMatrix3f_14169dfe0* J, const JacobiRotation_14169dfe0* S)
{
    J->col0 = DAT_143828620;
    J->col1 = DAT_143828630;
    J->col2 = DAT_143828640;
    float* m = (float*)J;
    m[S->p * 5] = S->c;
    m[S->p + S->q * 4] = -S->s;
    m[S->q + S->p * 4] = S->s;
    m[S->q * 5] = S->c;
}
}   // namespace f4m_14169dfe0
