// src/f4staging/f4blk_141ba0000_d_o2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>

// @f4 0x141bad6a0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bad6a0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

class NiPoint2
{
public:
    float x;
    float y;
};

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
    NiPoint3 GetCol(unsigned int uiCol) const
    {
        NiPoint3 kCol;
        kCol.x = m_pEntry[uiCol].x;
        kCol.y = m_pEntry[uiCol].y;
        kCol.z = m_pEntry[uiCol].z;
        return kCol;
    }

    NiPoint4 m_pEntry[3];
};

class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

class NiBound
{
public:
    NiPoint3 m_kCenter;
    float m_fRadius;
};

class NiFrustum
{
public:
    float m_fLeft;
    float m_fRight;
    float m_fTop;
    float m_fBottom;
    float m_fNear;
    float m_fFar;
    bool m_bOrtho;
};

class NiAVObject
{
public:
    char pad00[0x70];
    NiTransform m_kWorld;        // 0x70
    char pad_b0[0x70];
};

class NiCamera : public NiAVObject
{
public:
    void ScreenSpaceBoundSize(const NiBound& kSBound, NiPoint2& kBoundSize, float fZeroTolerance) const;

    float m_aafWorldToCam[4][4];   // 0x120
    NiFrustum m_kViewFrustum;      // 0x160
    float m_fMinNearPlaneDist;
    float m_fMaxFarNearRatio;
    float m_kPort[4];
    float m_fLODAdjust;
};

// src: PC_PDB_2019 0x141bad6a0
void NiCamera::ScreenSpaceBoundSize(const NiBound& kSBound, NiPoint2& kBoundSize, float fZeroTolerance) const
{
    NiPoint3 kRelative = kSBound.m_kCenter;
    kRelative -= m_kWorld.m_Translate;
    NiPoint3 kDir = m_kWorld.m_Rotate.GetCol(0);
    float fDistance = kRelative.x * kDir.x + kRelative.y * kDir.y + kRelative.z * kDir.z;
    if (!(fDistance >= fZeroTolerance))
    {
        if (fDistance > -fZeroTolerance)
        {
            kBoundSize.x = FLT_MAX;
            kBoundSize.y = FLT_MAX;
            return;
        }
        fDistance = -fDistance;
    }
    float fRadius = kSBound.m_fRadius;
    if (!m_kViewFrustum.m_bOrtho)
        fRadius /= fDistance;
    fRadius *= 2.0f;
    kBoundSize.x = fRadius / (m_kViewFrustum.m_fRight - m_kViewFrustum.m_fLeft);
    kBoundSize.y = fRadius / (m_kViewFrustum.m_fTop - m_kViewFrustum.m_fBottom);
}
}   // namespace f4m_141bad6a0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
