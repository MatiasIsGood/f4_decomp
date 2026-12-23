// src/f4staging/f4blk_141cf0000_b_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141cfb120
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141cfb120 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct NiTransform
{
    char m_Rotate[0x30];
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiAVObject
{
public:
    char m_Pad00[0x70];
    NiTransform m_kWorld;
};

static inline float SquaredLength(const NiPoint3& arPoint)
{
    return arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z;
}

static inline bool NearlyEqual(float afFirst, float afSecond)
{
    if (afFirst > afSecond)
    {
        return (afFirst - afSecond) < 0.001f;
    }
    else
    {
        return (afSecond - afFirst) < 0.001f;
    }
}

namespace
{
    struct SortFunctor
    {
        NiPoint3 kCameraLoc;

        // src: PC_PDB_2019 0x141cfb120
        int operator()(const NiAVObject* apFirst, const NiAVObject* apSecond) const;
    };

    int SortFunctor::operator()(const NiAVObject* apFirst, const NiAVObject* apSecond) const
    {
        int iResult = 0;
        if (apFirst != apSecond)
        {
            if (apFirst)
            {
                if (apSecond)
                {
                    float fDist1 = SquaredLength(apFirst->m_kWorld.m_Translate - kCameraLoc);
                    float fDist2 = SquaredLength(apSecond->m_kWorld.m_Translate - kCameraLoc);
                    if (!NearlyEqual(fDist1, fDist2))
                    {
                        iResult = fDist1 > fDist2 ? 1 : -1;
                    }
                }
                else
                {
                    iResult = -1;
                }
            }
            else if (apSecond)
            {
                iResult = 1;
            }
        }
        return iResult;
    }
}
}   // namespace f4m_141cfb120
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
