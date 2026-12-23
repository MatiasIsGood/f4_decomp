#include "f4_common.h"
#include <dxgiformat.h>
#ifndef NDEBUG
#define NDEBUG
#endif
#include <DirectXMath.h>

// src: PC_PDB_2019 0x141b92840 (NiMatrix3::FromEulerAnglesZXY)
// src: fnv_decomp (CC0) nimatrix3.cpp NiMatrix3::FromEulerAnglesZXY (structure)
// src: DirectXMath (Windows 8 SDK) XMMatrixRotationX/Y/Z, XMMatrixMultiply (MIT licence, Microsoft Corporation)

using namespace DirectX;

extern const XMVECTORF32 DAT_142c5aeb0;   // g_XMIdentityR0
extern const XMVECTORF32 DAT_142c5aec0;   // g_XMIdentityR1
extern const XMVECTORF32 DAT_142c5aed0;   // g_XMIdentityR2
extern const XMVECTORF32 DAT_142c48f50;   // g_XMIdentityR3
extern const XMVECTORF32 DAT_142c5af30;   // g_XMNegateX
extern const XMVECTORF32 DAT_142c86a60;   // g_XMNegateY
extern const XMVECTORF32 DAT_142c6ae70;   // g_XMNegateZ

class NiMatrix3 {
public:
    XMVECTOR row[3];
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
};

static inline XMMATRIX RotX(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    XMMATRIX M;
    M.r[0] = DAT_142c5aeb0;
    vCos = _mm_shuffle_ps(vCos, vSin, _MM_SHUFFLE(3,0,0,3));
    M.r[1] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,1,2,0));
    vCos = _mm_mul_ps(vCos, DAT_142c86a60);
    M.r[2] = vCos;
    M.r[3] = DAT_142c48f50;
    return M;
}

static inline XMMATRIX RotY(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    XMMATRIX M;
    vSin = _mm_shuffle_ps(vSin, vCos, _MM_SHUFFLE(3,0,3,0));
    M.r[2] = vSin;
    M.r[1] = DAT_142c5aec0;
    vSin = XM_PERMUTE_PS(vSin, _MM_SHUFFLE(3,0,1,2));
    vSin = _mm_mul_ps(vSin, DAT_142c6ae70);
    M.r[0] = vSin;
    M.r[3] = DAT_142c48f50;
    return M;
}

static inline XMMATRIX RotZ(float Angle)
{
    float SinAngle, CosAngle;
    XMScalarSinCos(&SinAngle, &CosAngle, Angle);
    XMVECTOR vSin = _mm_set_ss(SinAngle);
    XMVECTOR vCos = _mm_set_ss(CosAngle);
    vCos = _mm_unpacklo_ps(vCos, vSin);
    XMMATRIX M;
    M.r[0] = vCos;
    vCos = XM_PERMUTE_PS(vCos, _MM_SHUFFLE(3,2,0,1));
    vCos = _mm_mul_ps(vCos, DAT_142c5af30);
    M.r[1] = vCos;
    M.r[2] = DAT_142c5aed0;
    M.r[3] = DAT_142c48f50;
    return M;
}

void NiMatrix3::FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle)
{
    XMMATRIX kX = RotX(-fXAngle);
    XMMATRIX kY = RotY(-fYAngle);
    XMMATRIX kZ = RotZ(-fZAngle);
    XMMATRIX kM = XMMatrixMultiply(kY, kX);
    kM = XMMatrixMultiply(kM, kZ);
    row[0] = kM.r[0];
    row[1] = kM.r[1];
    row[2] = kM.r[2];
}
