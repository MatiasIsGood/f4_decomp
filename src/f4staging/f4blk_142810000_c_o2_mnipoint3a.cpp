// src/f4staging/f4blk_142810000_c_o2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include <DirectXMath.h>

// @f4 0x14281cde0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_14281cde0 {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DAT_142c4a520;   // DirectX::g_XMInfinity (0x7f800000 x 4)

// Inlined body of NiMatrix3::MultiplyTranspose(const NiPoint3A&, NiPoint3A&) (kept copy 0x14055a5e0).
// Q14: explicit XMMATRIX transpose and named lane splats in (y*r1 + x*r0) + z*r2 order match the game's SSE schedule.
static inline void MultiplyTransposePoint3A(const NiMatrix3& aMatrix, const NiPoint3A& arSrc, NiPoint3A& arDest)
{
    DirectX::XMVECTOR v = arSrc;
    DirectX::XMMATRIX m(
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[0]),
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[1]),
        *reinterpret_cast<const DirectX::XMVECTOR*>(&aMatrix.m_pEntry[2]),
        DirectX::g_XMIdentityR3.v);
    m = DirectX::XMMatrixTranspose(m);
    DirectX::XMVECTOR x = _mm_shuffle_ps(v, v, 0x00);
    DirectX::XMVECTOR y = _mm_shuffle_ps(v, v, 0x55);
    DirectX::XMVECTOR z = _mm_shuffle_ps(v, v, 0xAA);
    arDest = _mm_add_ps(_mm_add_ps(_mm_mul_ps(y, m.r[1]), _mm_mul_ps(x, m.r[0])), _mm_mul_ps(z, m.r[2]));
}

// Inlined body of NiPoint3A::Unitize() (kept copy 0x140026a20).
// Q14: reloads via _mm_load_ps and computes the infinity mask before the zero mask to match the game's register assignment and memory comparison.
static inline void UnitizePoint3A(NiPoint3A& arVec)
{
    DirectX::XMVECTOR vec = _mm_load_ps(&arVec.x);
    DirectX::XMVECTOR vLengthSq = DirectX::XMVector3LengthSq(vec);
    DirectX::XMVECTOR vLen = _mm_sqrt_ps(vLengthSq);
    DirectX::XMVECTOR vZero = _mm_setzero_ps();
    DirectX::XMVECTOR vInfMask = _mm_cmpneq_ps(vLen, DAT_142c4a520);
    DirectX::XMVECTOR vZeroMask = _mm_cmpneq_ps(vLen, vZero);
    DirectX::XMVECTOR vResult = _mm_div_ps(vec, vLen);
    vResult = _mm_and_ps(vResult, vZeroMask);
    vResult = _mm_and_ps(vResult, vInfMask);
    arVec = vResult;
}

class BSShaderUtil
{
public:
    static void GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& avWorldVec, const NiMatrix3& aObjectWorldRot, NiPoint3A& arvOutModelVec);
};

// src: PC_PDB_2019 0x14281cde0
// Transforms avWorldVec into model space via aObjectWorldRot^T and normalizes it, zeroing zero- or infinite-length results.
void BSShaderUtil::GenerateModelSpaceFromWorldSpaceVector(const NiPoint3A& avWorldVec, const NiMatrix3& aObjectWorldRot, NiPoint3A& arvOutModelVec)
{
    MultiplyTransposePoint3A(aObjectWorldRot, avWorldVec, arvOutModelVec);
    UnitizePoint3A(arvOutModelVec);
}
}   // namespace f4m_14281cde0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
