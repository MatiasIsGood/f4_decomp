// src/f4staging/f4blk_141b90000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141b91340
namespace f4m_141b91340 {
class NiMatrix3
{
public:
    void FromEulerAnglesYXZ(float y, float x, float z);

private:
    DirectX::XMVECTOR columns[3];
};

// src: PC_PDB_2019 0x141b91340
void NiMatrix3::FromEulerAnglesYXZ(float y, float x, float z)
{
    using DirectX::XMMATRIX;
    using DirectX::XMVECTOR;

    const XMVECTOR basisX = _mm_setr_ps(1.0f, 0.0f, 0.0f, 0.0f);
    const XMVECTOR basisY = _mm_setr_ps(0.0f, 1.0f, 0.0f, 0.0f);
    const XMVECTOR basisZ = _mm_setr_ps(0.0f, 0.0f, 1.0f, 0.0f);
    const XMVECTOR basisW = _mm_setr_ps(0.0f, 0.0f, 0.0f, 1.0f);

    float sinX, cosX;
    DirectX::XMScalarSinCos(&sinX, &cosX, -x);
    const XMVECTOR xColY = _mm_shuffle_ps(_mm_set_ss(cosX), _mm_set_ss(sinX), _MM_SHUFFLE(3, 0, 0, 3));
    const XMVECTOR xColZ = _mm_mul_ps(_mm_shuffle_ps(xColY, xColY, _MM_SHUFFLE(3, 1, 2, 0)),
                                     _mm_setr_ps(1.0f, -1.0f, 1.0f, 1.0f));
    XMMATRIX rotationX;
    rotationX.r[0] = basisX;
    rotationX.r[1] = xColY;
    rotationX.r[2] = xColZ;
    rotationX.r[3] = basisW;

    float sinY, cosY;
    DirectX::XMScalarSinCos(&sinY, &cosY, -y);
    const XMVECTOR ySin = _mm_set_ss(sinY);
    const XMVECTOR yCos = _mm_set_ss(cosY);
    const XMVECTOR yColZ = _mm_shuffle_ps(ySin, yCos, _MM_SHUFFLE(3, 0, 3, 0));
    const XMVECTOR yColX = _mm_mul_ps(_mm_shuffle_ps(yColZ, yColZ, _MM_SHUFFLE(3, 0, 1, 2)),
                                     _mm_setr_ps(1.0f, 1.0f, -1.0f, 1.0f));
    XMMATRIX rotationY;
    rotationY.r[2] = yColZ;
    rotationY.r[1] = basisY;
    rotationY.r[0] = yColX;
    rotationY.r[3] = basisW;

    float sinZ, cosZ;
    DirectX::XMScalarSinCos(&sinZ, &cosZ, -z);
    const XMVECTOR zColX = _mm_unpacklo_ps(_mm_set_ss(cosZ), _mm_set_ss(sinZ));
    const XMVECTOR zColY = _mm_mul_ps(_mm_shuffle_ps(zColX, zColX, _MM_SHUFFLE(3, 2, 0, 1)),
                                     _mm_setr_ps(-1.0f, 1.0f, 1.0f, 1.0f));
    XMMATRIX rotationZ;
    rotationZ.r[0] = zColX;
    rotationZ.r[1] = zColY;
    rotationZ.r[2] = basisZ;
    rotationZ.r[3] = basisW;

    // DirectX uses row vectors; the three result rows become this matrix's columns.
    const XMMATRIX rotationZX = DirectX::XMMatrixMultiply(rotationZ, rotationX);
    const XMMATRIX rotationYXZ = DirectX::XMMatrixMultiply(rotationZX, rotationY);
    columns[0] = rotationYXZ.r[0];
    columns[1] = rotationYXZ.r[1];
    columns[2] = rotationYXZ.r[2];
}
}   // namespace f4m_141b91340

// @f4 0x141b91600
namespace f4m_141b91600 {
// Subset of DirectXMath (SSE path) used by the engine's NiMatrix3 Euler-angle setter.
namespace DirectX
{
typedef __m128 XMVECTOR;

struct __declspec(align(16)) XMVECTORF32 {
    union {
        float f[4];
        XMVECTOR v;
    };
    operator XMVECTOR() const { return v; }
};

extern const XMVECTORF32 g_XMIdentityR3;
}

// DirectXMath constants without a name in the map
extern const DirectX::XMVECTORF32 DAT_142c5aeb0;  // g_XMIdentityR0
extern const DirectX::XMVECTORF32 DAT_142c5aec0;  // g_XMIdentityR1
extern const DirectX::XMVECTORF32 DAT_142c5aed0;  // g_XMIdentityR2
extern const DirectX::XMVECTORF32 DAT_142c5af30;  // g_XMNegateX
extern const DirectX::XMVECTORF32 DAT_142c86a60;  // g_XMNegateY
extern const DirectX::XMVECTORF32 DAT_142c6ae70;  // g_XMNegateZ

namespace DirectX
{
inline void XMScalarSinCos(float* pSin, float* pCos, float Value)
{
    // Map Value to y in [-pi,pi], x = 2*pi*quotient + remainder.
    float quotient = 0.159154943f * Value;
    if (Value >= 0.0f)
    {
        quotient = static_cast<float>(static_cast<int>(quotient + 0.5f));
    }
    else
    {
        quotient = static_cast<float>(static_cast<int>(quotient - 0.5f));
    }
    float y = Value - 6.283185307f * quotient;

    // Map y to [-pi/2,pi/2] with sin(y) = sin(Value).
    float sign;
    if (y > 1.570796327f)
    {
        y = 3.141592654f - y;
        sign = -1.0f;
    }
    else if (y < -1.570796327f)
    {
        y = -3.141592654f - y;
        sign = -1.0f;
    }
    else
    {
        sign = +1.0f;
    }

    float y2 = y * y;

    // 11-degree minimax approximation
    *pSin = ( ( ( ( (-2.3889859e-08f * y2 + 2.7525562e-06f) * y2 - 0.00019840874f ) * y2 + 0.0083333310f ) * y2 - 0.16666667f ) * y2 + 1.0f ) * y;

    // 10-degree minimax approximation
    float p = ( ( ( ( -2.6051615e-07f * y2 + 2.4760495e-05f ) * y2 - 0.0013888378f ) * y2 + 0.041666638f ) * y2 - 0.5f ) * y2 + 1.0f;
    *pCos = sign*p;
}

struct __declspec(align(16)) XMMATRIX;
typedef const XMMATRIX& CXMMATRIX;

struct __declspec(align(16)) XMMATRIX {
    XMVECTOR r[4];

    XMMATRIX() {}
    XMMATRIX& operator=(const XMMATRIX& M)
    {
        r[0] = M.r[0];
        r[1] = M.r[1];
        r[2] = M.r[2];
        r[3] = M.r[3];
        return *this;
    }
    XMMATRIX& operator*=(CXMMATRIX M);
    XMMATRIX operator*(CXMMATRIX M) const;
};

inline XMMATRIX XMMatrixMultiply(CXMMATRIX M1, CXMMATRIX M2)
{
    XMMATRIX mResult;
    XMVECTOR vW = M1.r[0];
    XMVECTOR vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    XMVECTOR vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[0] = vX;
    vW = M1.r[1];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[1] = vX;
    vW = M1.r[2];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[2] = vX;
    vW = M1.r[3];
    vX = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(0, 0, 0, 0));
    vY = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(1, 1, 1, 1));
    vZ = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(2, 2, 2, 2));
    vW = _mm_shuffle_ps(vW, vW, _MM_SHUFFLE(3, 3, 3, 3));
    vX = _mm_mul_ps(vX, M2.r[0]);
    vY = _mm_mul_ps(vY, M2.r[1]);
    vZ = _mm_mul_ps(vZ, M2.r[2]);
    vW = _mm_mul_ps(vW, M2.r[3]);
    vX = _mm_add_ps(vX, vZ);
    vY = _mm_add_ps(vY, vW);
    vX = _mm_add_ps(vX, vY);
    mResult.r[3] = vX;
    return mResult;
}

inline XMMATRIX& XMMATRIX::operator*=(CXMMATRIX M)
{
    *this = XMMatrixMultiply(*this, M);
    return *this;
}

inline XMMATRIX XMMATRIX::operator*(CXMMATRIX M) const
{
    return XMMatrixMultiply(*this, M);
}

inline XMMATRIX XMMatrixRotationX(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3, 0, 0, 3));
    XMMATRIX M;
    M.r[0] = DAT_142c5aeb0;
    M.r[1] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 1, 2, 0));
    vCos = _mm_mul_ps(vCos, DAT_142c86a60);
    M.r[2] = vCos;
    M.r[3] = g_XMIdentityR3;
    return M;
}

inline XMMATRIX XMMatrixRotationY(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3, 0, 3, 0));
    XMMATRIX M;
    M.r[2] = vSin;
    M.r[1] = DAT_142c5aec0;
    vSin = _mm_shuffle_ps(vSin, vSin, _MM_SHUFFLE(3, 0, 1, 2));
    vSin = _mm_mul_ps(vSin, DAT_142c6ae70);
    M.r[0] = vSin;
    M.r[3] = g_XMIdentityR3;
    return M;
}

inline XMMATRIX XMMatrixRotationZ(float Angle)
{
    float SinAngle;
    float CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);

    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = _mm_shuffle_ps(vCos, vCos, _MM_SHUFFLE(3, 2, 0, 1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    M.r[3] = g_XMIdentityR3;
    return M;
}

}

// src: PC_PDB_2019 (NiMatrix3: three 16-byte rows)
struct NiMatrix3 {
    DirectX::XMVECTOR rows[3];

    explicit NiMatrix3(const DirectX::XMMATRIX& matrix)
    {
        rows[0] = matrix.r[0];
        rows[1] = matrix.r[1];
        rows[2] = matrix.r[2];
    }

    void FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle);
};

// src: PC_PDB_2019 0x141b91600
void NiMatrix3::FromEulerAnglesYZX(float fYAngle, float fZAngle, float fXAngle)
{
    DirectX::XMMATRIX aroundX = DirectX::XMMatrixRotationX(-fXAngle);
    DirectX::XMMATRIX aroundY = DirectX::XMMatrixRotationY(-fYAngle);
    DirectX::XMMATRIX aroundZ = DirectX::XMMatrixRotationZ(-fZAngle);
    aroundX *= aroundZ;
    aroundX = aroundX * aroundY;
    *this = NiMatrix3(aroundX);
}
}   // namespace f4m_141b91600

// @f4 0x141b91df0
namespace f4m_141b91df0 {
struct PackedFloat4 {
    __m128 value;
    PackedFloat4(__m128 v) { _mm_store_ps(value.m128_f32, v); }
    operator __m128() const { return value; }
};

template <int order>
static __m128 permute(PackedFloat4 v)
{
    return _mm_shuffle_ps(v, v, order);
}

struct PackedBasis {
    __m128 axis[3];
};

extern __declspec(align(16)) const float DAT_142e14250[4];

static inline __m128 dotBasisXYZ(__m128 a, __m128 b)
{
    PackedFloat4 product = _mm_mul_ps(a, b);
    PackedFloat4 yz = permute<_MM_SHUFFLE(2, 1, 2, 1)>(product);
    PackedFloat4 sum = _mm_add_ss(product, yz);
    sum = _mm_add_ss(sum, permute<_MM_SHUFFLE(1, 1, 1, 1)>(yz));
    return sum;
}

static inline __m128 packBasisXYZ(__m128 x, __m128 y, __m128 z, __m128 xyz, __m128 alternating)
{
    const int laneOrder = _MM_SHUFFLE(3, 2, 1, 0);
    x = permute<laneOrder>(x);
    y = permute<laneOrder>(y);
    // Take X and Y from alternating lanes, then fill Z and clear W.
    __m128 xy = _mm_or_ps(_mm_andnot_ps(alternating, x), _mm_and_ps(y, alternating));
    return _mm_and_ps(_mm_shuffle_ps(xy, permute<0>(z), laneOrder), xyz);
}

// Project each axis of the right basis onto the three axes of the left basis.
PackedBasis* FUN_141b91df0(const PackedBasis* left, PackedBasis* result, const PackedBasis* right)
{
    __m128 leftX = left->axis[0];
    __m128 leftY = left->axis[1];
    __m128 leftZ = left->axis[2];
    __m128 rightX = right->axis[0];
    __m128 rightY = right->axis[1];
    __m128 rightZ = right->axis[2];

    __m128 xyz;
    xyz.m128_u64[0] = ~0ull;
    xyz.m128_u32[2] = ~0u;
    xyz.m128_u32[3] = 0;

    PackedBasis product;
    PackedFloat4 xX = permute<0>(dotBasisXYZ(rightX, leftX));
    PackedFloat4 xY = permute<0>(dotBasisXYZ(rightX, leftY));
    PackedFloat4 xZ = dotBasisXYZ(rightX, leftZ);

    PackedFloat4 yX = permute<0>(dotBasisXYZ(rightY, leftX));
    PackedFloat4 yY = permute<0>(dotBasisXYZ(rightY, leftY));
    PackedFloat4 yZ = dotBasisXYZ(rightY, leftZ);

    PackedFloat4 zX = permute<0>(dotBasisXYZ(rightZ, leftX));
    PackedFloat4 zY = permute<0>(dotBasisXYZ(rightZ, leftY));
    PackedFloat4 zZ = dotBasisXYZ(rightZ, leftZ);

    __m128 alternating = _mm_load_ps(DAT_142e14250);
    product.axis[0] = packBasisXYZ(xX, xY, xZ, xyz, alternating);
    product.axis[1] = packBasisXYZ(yX, yY, yZ, xyz, alternating);
    product.axis[2] = packBasisXYZ(zX, zY, zZ, xyz, alternating);
    *result = product;
    return result;
}
}   // namespace f4m_141b91df0
