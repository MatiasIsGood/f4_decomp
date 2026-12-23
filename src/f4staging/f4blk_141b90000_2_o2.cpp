// src/f4staging/f4blk_141b90000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <DirectXMath.h>
#include <math.h>

// @f4 0x141b92030
namespace f4m_141b92030 {
struct NiMatrix3 {
  __m128 rows[3];
};

void FUN_141b92030(const NiMatrix3 &basis, const NiPoint3 &offset,
                   unsigned count, const NiPoint3 *input, NiPoint3 *output) {
  for (unsigned i = 0; i < count; ++i) {
    output[i].x = offset.x + basis.rows[0].m128_f32[0] * input[i].x +
                  basis.rows[1].m128_f32[0] * input[i].y +
                  basis.rows[2].m128_f32[0] * input[i].z;
    output[i].y = offset.y + basis.rows[0].m128_f32[1] * input[i].x +
                  basis.rows[1].m128_f32[1] * input[i].y +
                  basis.rows[2].m128_f32[1] * input[i].z;
    output[i].z = offset.z + basis.rows[0].m128_f32[2] * input[i].x +
                  basis.rows[1].m128_f32[2] * input[i].y +
                  basis.rows[2].m128_f32[2] * input[i].z;
  }
}
}   // namespace f4m_141b92030

// @f4 0x141b923e0
namespace f4m_141b923e0 {
inline __m128 XMLoadFloat3_(const float* p)
{
    __m128 x = _mm_load_ss(&p[0]);
    __m128 y = _mm_load_ss(&p[1]);
    __m128 z = _mm_load_ss(&p[2]);
    __m128 xy = _mm_unpacklo_ps(x, y);
    return _mm_movelh_ps(xy, z);
}

inline void XMStoreFloat3_(float* p, __m128 V)
{
    __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&p[0], V);
    _mm_store_ss(&p[1], T1);
    _mm_store_ss(&p[2], T2);
}

struct XMMATRIX_ { __m128 r[4]; };

inline __m128 XMVector3TransformNormal_(__m128 V, const XMMATRIX_& M)
{
    __m128 vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
    vResult = _mm_mul_ps(vResult, M.r[0]);
    __m128 vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    vTemp = _mm_mul_ps(vTemp, M.r[1]);
    vResult = _mm_add_ps(vResult, vTemp);
    vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    vTemp = _mm_mul_ps(vTemp, M.r[2]);
    vResult = _mm_add_ps(vResult, vTemp);
    return vResult;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    static void TransformNormals(const NiMatrix3& kMat, unsigned int uiVerts, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b923e0
void NiMatrix3::TransformNormals(const NiMatrix3& kMat, unsigned int uiVerts, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal)
{
    XMMATRIX_ M;
    M.r[0] = kMat.m_pEntry[0].m_kVector;
    M.r[1] = kMat.m_pEntry[1].m_kVector;
    M.r[2] = kMat.m_pEntry[2].m_kVector;
    for (unsigned int i = 0; i < uiVerts; i++) {
        __m128 V = XMLoadFloat3_(&pkInNormal[i].x);
        V = XMVector3TransformNormal_(V, M);
        XMStoreFloat3_(&pkOutNormal[i].x, V);
    }
}
}   // namespace f4m_141b923e0

// @f4 0x141b92470
#pragma push_macro("F4_NI_MATRIX_NORMAL_TRANSFORMS")
#pragma push_macro("NDEBUG")
namespace f4m_141b92470 {
#define NDEBUG

#ifndef F4_NI_MATRIX_NORMAL_TRANSFORMS
#define F4_NI_MATRIX_NORMAL_TRANSFORMS
class NiPoint3;

class NiPoint3A
{
public:
    __m128 vector;
};

class NiMatrix3
{
public:
    static void TransformNormals(const NiMatrix3&, unsigned int, const NiPoint3*, NiPoint3*);
    static void TransformNormals(const NiMatrix3&, unsigned int, const NiPoint3A*, NiPoint3A*);

private:
    __m128 rows[3];
};

#endif

// src: PC_PDB_2019 0x141b92470
void NiMatrix3::TransformNormals(const NiMatrix3& transform, unsigned int count,
                                 const NiPoint3A* source, NiPoint3A* dest)
{
    DirectX::XMMATRIX matrix;
    matrix.r[0] = transform.rows[0];
    matrix.r[1] = transform.rows[1];
    matrix.r[2] = transform.rows[2];
    for (unsigned int i = 0; i < count; ++i)
    {
        const __m128 normal = source->vector;
        const __m128 rotated = DirectX::XMVector3TransformNormal(normal, matrix);
        dest->vector = rotated;
        ++dest;
    }
}
}   // namespace f4m_141b92470
#pragma pop_macro("F4_NI_MATRIX_NORMAL_TRANSFORMS")
#pragma pop_macro("NDEBUG")

// @f4 0x141b924c0
namespace f4m_141b924c0 {
inline __m128 XMLoadFloat3_(const float* p)
{
    __m128 x = _mm_load_ss(&p[0]);
    __m128 y = _mm_load_ss(&p[1]);
    __m128 z = _mm_load_ss(&p[2]);
    __m128 xy = _mm_unpacklo_ps(x, y);
    return _mm_movelh_ps(xy, z);
}

inline void XMStoreFloat3_(float* p, __m128 V)
{
    __m128 T1 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 T2 = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    _mm_store_ss(&p[0], V);
    _mm_store_ss(&p[1], T1);
    _mm_store_ss(&p[2], T2);
}

struct XMMATRIX_ { __m128 r[4]; };

inline __m128 XMVector3TransformNormal_(__m128 V, const XMMATRIX_& M)
{
    __m128 vResult = _mm_shuffle_ps(V, V, _MM_SHUFFLE(0, 0, 0, 0));
    vResult = _mm_mul_ps(vResult, M.r[0]);
    __m128 vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(1, 1, 1, 1));
    vTemp = _mm_mul_ps(vTemp, M.r[1]);
    vResult = _mm_add_ps(vResult, vTemp);
    vTemp = _mm_shuffle_ps(V, V, _MM_SHUFFLE(2, 2, 2, 2));
    vTemp = _mm_mul_ps(vTemp, M.r[2]);
    vResult = _mm_add_ps(vResult, vTemp);
    return vResult;
}

class NiPoint4 {
public:
    __m128 m_kVector;
};

class NiMatrix3 {
public:
    static void TransformVerticesAndNormals(const NiMatrix3& kMat, const NiPoint3& kTrans, unsigned int uiVerts, const NiPoint3* pkInVertex, NiPoint3* pkOutVertex, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal);
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b924c0
void NiMatrix3::TransformVerticesAndNormals(const NiMatrix3& kMat, const NiPoint3& kTrans, unsigned int uiVerts, const NiPoint3* pkInVertex, NiPoint3* pkOutVertex, const NiPoint3* pkInNormal, NiPoint3* pkOutNormal)
{
    XMMATRIX_ M;
    M.r[0] = kMat.m_pEntry[0].m_kVector;
    M.r[1] = kMat.m_pEntry[1].m_kVector;
    M.r[2] = kMat.m_pEntry[2].m_kVector;
    __m128 T = XMLoadFloat3_(&kTrans.x);
    for (unsigned int i = 0; i < uiVerts; i++) {
        __m128 V = XMLoadFloat3_(&pkInVertex[i].x);
        V = _mm_add_ps(XMVector3TransformNormal_(V, M), T);
        XMStoreFloat3_(&pkOutVertex[i].x, V);
        __m128 N = XMLoadFloat3_(&pkInNormal[i].x);
        N = XMVector3TransformNormal_(N, M);
        XMStoreFloat3_(&pkOutNormal[i].x, N);
    }
}
}   // namespace f4m_141b924c0

// @f4 0x141b92600
namespace f4m_141b92600 {
// Rotates an array of 3-component vectors by the three rows of a matrix.
void FUN_141b923e0(const float* rows, unsigned int count, const float* src, float* dst);

// 16-bit count variant; widens the count and forwards to the full version.
void FUN_141b92600(const float* rows, unsigned short count, const float* src, float* dst)
{
    FUN_141b923e0(rows, count, src, dst);
}
}   // namespace f4m_141b92600

// @f4 0x141b92610
namespace f4m_141b92610 {
// A row-major 3x4 transform matrix: src: layout inferred from the 48-byte copy in the disassembly.
__declspec(align(16)) struct Matrix3x4 {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
};

// A column-major 3x3 matrix.
struct Matrix3x3 {
    float m00, m10, m20;
    float m01, m11, m21;
    float m02, m12, m22;
};

// Scratch block used by the matrix helper.
struct MatrixScratch {
    uint64_t unk00;
};

bool FUN_141b92d80(Matrix3x4* matrix, void* arg, MatrixScratch* scratch);

void FUN_141b92610(const Matrix3x4* src, void* arg, Matrix3x3* out)
{
    MatrixScratch scratch;
    Matrix3x4 local = *src;
    bool flip = FUN_141b92d80(&local, arg, &scratch);

    out->m00 = local.m00;
    out->m10 = local.m10;
    out->m20 = local.m20;
    out->m01 = local.m01;
    out->m11 = local.m11;
    out->m21 = local.m21;
    if (flip) {
        out->m02 = -local.m02;
        out->m12 = -local.m12;
        out->m22 = -local.m22;
    } else {
        out->m02 = local.m02;
        out->m12 = local.m12;
        out->m22 = local.m22;
    }
}
}   // namespace f4m_141b92610

// @f4 0x141b926f0
namespace f4m_141b926f0 {
class NiPoint3
{
public:
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    bool IsOk() const;

    float x;
    float y;
    float z;
};

class NiPoint4
{
public:
    __m128 m_kVector;
};

class NiMatrix3
{
public:
    bool ToEulerAnglesZXY(float& z, float& x, float& y) const;

private:
    NiPoint4 m_pEntry[3];
};

float NiFastATan2(float y, float x);
extern const float DAT_143848800;

// src: PC_PDB_2019 0x141b926f0
bool NiMatrix3::ToEulerAnglesZXY(float& z, float& x, float& y) const
{
    const float halfPi = DAT_143848800;
    const float sinX = m_pEntry[1].m_kVector.m128_f32[2];
    const float angle = sinX > -1.0f ? (!(sinX >= 1.0f) ? asinf(sinX) : halfPi) : -halfPi;
    x = -angle;

    if (!(x >= halfPi)) {
        if (x > -halfPi) {
            z = -NiFastATan2(-m_pEntry[1].m_kVector.m128_f32[0], m_pEntry[1].m_kVector.m128_f32[1]);
            y = -NiFastATan2(-m_pEntry[0].m_kVector.m128_f32[2], m_pEntry[2].m_kVector.m128_f32[2]);
            NiPoint3(x, y, z).IsOk();
            return true;
        }
        const float rotation = NiFastATan2(m_pEntry[2].m_kVector.m128_f32[0], m_pEntry[0].m_kVector.m128_f32[0]);
        y = 0.0f;
        z = rotation;
        NiPoint3(x, y, z).IsOk();
        return false;
    } else {
        const float rotation = NiFastATan2(m_pEntry[2].m_kVector.m128_f32[0], m_pEntry[0].m_kVector.m128_f32[0]);
        y = 0.0f;
        z = -rotation;
        NiPoint3(x, y, z).IsOk();
        return false;
    }
}
}   // namespace f4m_141b926f0

// @f4 0x141b92b00
namespace f4m_141b92b00 {
// src: PC_PDB_2019 0x141b92b00

class NiBinaryStream
{
public:
    struct BufferInfo;
    virtual ~NiBinaryStream();
    virtual operator bool() const;
    virtual void Seek(ptrdiff_t offset);
    virtual size_t GetPosition() const;
    virtual void GetBufferInfo(BufferInfo& info);
    virtual size_t DoRead(void* buffer, size_t bytes);

    void ReadFloat(float& value)
    {
        absoluteCurrentPos += DoRead(&value, sizeof(value));
    }

    size_t absoluteCurrentPos;
};

class NiStream
{
public:
    unsigned char state[0x398];
    NiBinaryStream* m_pkIstr;
    unsigned char remaining[0x358];
};

class NiPoint4
{
public:
    float x, y, z, w;
    void Set(float a, float b, float c, float d)
    {
        x = a;
        y = b;
        z = c;
        w = d;
    }
};

class NiMatrix3
{
public:
    void LoadBinary(NiStream& stream);
    NiPoint4 m_pEntry[3];
};

static_assert(sizeof(NiMatrix3) == 48, "matrix layout");
static_assert(sizeof(NiStream) == 1784, "stream layout");

void NiMatrix3::LoadBinary(NiStream& stream)
{
    float p[9];
    for (unsigned int i = 0; i < 9; ++i)
        stream.m_pkIstr->ReadFloat(p[i]);

    m_pEntry[0].Set(p[0], p[3], p[6], 0.0f);
    m_pEntry[1].Set(p[1], p[4], p[7], 0.0f);
    m_pEntry[2].Set(p[2], p[5], p[8], 0.0f);
}
}   // namespace f4m_141b92b00

// @f4 0x141b92bf0
namespace f4m_141b92bf0 {
struct Cls_141b92bf0 {
    uint8_t unk00[0x3a0];
    void* unk3a0;
};

extern "C" void FUN_141b92bf0(float* data, Cls_141b92bf0* self)
{
    for (int i = 0; i < 3; ++i) {
        float* row = data + i;
        for (int j = 0; j < 3; ++j) {
            void* obj = self->unk3a0;
            float value = *row;
            void** vtbl = *reinterpret_cast<void***>(obj);
            uint64_t r = reinterpret_cast<uint64_t(*)(void*, float*, int)>(vtbl[6])(obj, &value, 4);
            row += 4;
            *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(obj) + 8) += r;
        }
    }
}
}   // namespace f4m_141b92bf0

// @f4 0x141b92c90
namespace f4m_141b92c90 {
// NiPoint4 and NiMatrix3 (Gamebryo/CoreLibs/NiMain): PC_PDB_2019 layouts. NiMatrix3 is 48 bytes: three rows of four
// floats (the fourth row of the 4x4 used below is the identity). Neither is a shared header yet.
class NiPoint4
{
public:
    float x;
    float y;
    float z;
    float w;
};

class NiMatrix3
{
public:
    float Determinant();

    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 0x141b92c90
float NiMatrix3::Determinant()
{
    using namespace DirectX;
    return XMVectorGetX(XMMatrixDeterminant(
        XMMATRIX(_mm_load_ps(&m_pEntry[0].x), _mm_load_ps(&m_pEntry[1].x), _mm_load_ps(&m_pEntry[2].x), g_XMIdentityR3.v)));
}
}   // namespace f4m_141b92c90
