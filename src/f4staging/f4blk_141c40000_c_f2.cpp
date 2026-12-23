// src/f4staging/f4blk_141c40000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141c4c2e0
namespace f4m_141c4c2e0 {
// src: PDB 1.10.155
struct NiPoint3
{
    float x;
    float y;
    float z;

    bool operator==(const NiPoint3 &pnt) const
    {
        return x == pnt.x && y == pnt.y && z == pnt.z;
    }
};

struct NiAnimationKey
{
    float m_fTime;
};

struct NiPosKey : NiAnimationKey
{
    NiPoint3 m_Pos;
};

struct NiBezPosKey : NiPosKey
{
    NiPoint3 m_InTan;
    NiPoint3 m_OutTan;
    NiPoint3 m_A;
    NiPoint3 m_B;
};

bool FUN_141c2e680(const NiPosKey *key0, const NiPosKey *key1);

// NiBezPosKey::Equal  // src: PDB 1.10.155
bool FUN_141c4c2e0(const NiBezPosKey *key0, const NiBezPosKey *key1)
{
    bool result = FUN_141c2e680(key0, key1);
    if (!result)
        return result;
    return key0->m_InTan == key1->m_InTan && key0->m_OutTan == key1->m_OutTan;
}
}   // namespace f4m_141c4c2e0

// @f4 0x141c4cc90
namespace f4m_141c4cc90 {
extern "C" bool FUN_141c2de10(const float* key0, const float* key1); // NiRotKey::Equal  // src: PDB 1.10.155

namespace NiBezRotKey // src: PDB 1.10.155
{
    bool Equal(const float* key0, const float* key1);
}

bool NiBezRotKey::Equal(const float* key0, const float* key1) // src: PDB 1.10.155
{
    if (!FUN_141c2de10(key0, key1))
        return false;
    return key0[5] == key1[5] && key0[6] == key1[6] && key0[7] == key1[7] && key0[8] == key1[8];
}
}   // namespace f4m_141c4cc90
