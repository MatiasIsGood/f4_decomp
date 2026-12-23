// src/f4staging/f4blk_1428a0000_0_f1.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <DirectXMath.h>

// @f4 0x1428a09f0
namespace f4m_1428a09f0 {
using namespace DirectX;

struct __declspec(align(16)) NiPoint3A : NiPoint3 {};

class NiMatrix3
{
public:
    NiPoint3A entry[3]; // three aligned matrix rows
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

extern const __m128 DAT_142c48f50; // g_XMIdentityR3 (0, 0, 0, 1)
extern const __m128 DAT_142d39380; // g_XMNegIdentityR1 (0, -1, 0, 0)
extern const __m128 DAT_142c5aeb0; // g_XMIdentityR0 (1, 0, 0, 0)
extern const __m128 DAT_142c5aed0; // g_XMIdentityR2 (0, 0, 1, 0)
extern const __m128 DAT_142c49380; // g_XMMask3 (x, y, z bits set, w clear)

class BSShaderUtil
{
public:
    // Same body as the game copy at 0x142835090.
    static XMMATRIX GetXMFromNiNoAdjust(const NiTransform& arTransform)
    {
        XMVECTOR vTranslateScale = _mm_load_ps(&arTransform.m_Translate.x);
        XMVECTOR vScale = XMVectorSplatW(vTranslateScale);
        return XMMATRIX(XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[0].x), vScale),
                        XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[1].x), vScale),
                        XMVectorMultiply(_mm_load_ps(&arTransform.m_Rotate.entry[2].x), vScale),
                        XMVectorOrInt(XMVectorAndInt(vTranslateScale, DAT_142c49380), DAT_142c48f50));
    }
};

namespace
{
    // src: PC_PDB_2019 0x1428a09f0
    void GenerateProjectionMatrix(const NiTransform& aObjectWorldTrans, XMMATRIX& arOutProjection, bool abModelSpace)
    {
        XMMATRIX kProjection(DAT_142d39380, DAT_142c5aeb0, DAT_142c5aed0, DAT_142c48f50);
        if (abModelSpace)
        {
            arOutProjection = kProjection;
        }
        else
        {
            arOutProjection = BSShaderUtil::GetXMFromNiNoAdjust(aObjectWorldTrans);
            arOutProjection *= kProjection;
        }
    }
}
}   // namespace f4m_1428a09f0
