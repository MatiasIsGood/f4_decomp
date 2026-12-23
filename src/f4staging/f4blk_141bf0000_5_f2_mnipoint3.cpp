// src/f4staging/f4blk_141bf0000_5_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141bf5560
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141bf5560 {
#define NIPOINT3_SPECIAL_MEMBERS

struct NiTriIntersect
{
    const NiPoint3* m_apkP[3];
    const NiPoint3& m_rkV0;
    const NiPoint3* m_apkQ[3];
    const NiPoint3& m_rkV1;
    NiPoint3 m_kD;
    NiPoint3 m_kW;
    NiPoint3 m_kNxM;
    float m_fNxMdNxM;
    NiPoint3 m_kE0xF0;
    NiPoint3 m_kE0xF1;
    NiPoint3 m_kE1xF0;
    NiPoint3 m_kE1xF1;
    float m_fE0xF0dD;
    float m_fE0xF1dD;
    float m_fE0xF2dD;
    float m_fE1xF0dD;
    float m_fE1xF1dD;
    float m_fE1xF2dD;
    float m_fE2xF0dD;
    float m_fE2xF1dD;
    float m_fE2xF2dD;
    float m_fE0xF0dW;
    float m_fE0xF1dW;
    float m_fE0xF2dW;
    float m_fE1xF0dW;
    float m_fE1xF1dW;
    float m_fE1xF2dW;
    float m_fE2xF0dW;
    float m_fE2xF1dW;
    float m_fE2xF2dW;
    NiPoint3 m_kE0;
    NiPoint3 m_kE1;
    NiPoint3 m_kN;
    NiPoint3 m_kNxE0;
    NiPoint3 m_kNxE1;
    NiPoint3 m_kNxE2;
    float m_fNdN;
    float m_fNdF0;
    float m_fNdF1;
    float m_fNdF2;
    float m_fNdD;
    float m_fNdW;
    float m_fNxE0dD;
    float m_fNxE1dD;
    float m_fNxE2dD;
    float m_fNxE0dW;
    float m_fNxE1dW;
    float m_fNxE2dW;
    float m_fNxE0dF0;
    float m_fNxE0dF1;
    float m_fNxE0dF2;
    float m_fNxE1dF0;
    float m_fNxE1dF1;
    float m_fNxE1dF2;
    float m_fNxE2dF0;
    float m_fNxE2dF1;
    float m_fNxE2dF2;
    NiPoint3 m_kF0;
    NiPoint3 m_kF1;
    NiPoint3 m_kM;
    NiPoint3 m_kMxF0;
    NiPoint3 m_kMxF1;
    NiPoint3 m_kMxF2;
    float m_fMdM;
    float m_fMdE0;
    float m_fMdE1;
    float m_fMdE2;
    float m_fMdD;
    float m_fMdW;
    float m_fMxF0dD;
    float m_fMxF1dD;
    float m_fMxF2dD;
    float m_fMxF0dW;
    float m_fMxF1dW;
    float m_fMxF2dW;
    float m_fMxF0dE0;
    float m_fMxF0dE1;
    float m_fMxF0dE2;
    float m_fMxF1dE0;
    float m_fMxF1dE1;
    float m_fMxF1dE2;
    float m_fMxF2dE0;
    float m_fMxF2dE1;
    float m_fMxF2dE2;
    uint32_t m_uiAxis;
    float m_afPSort[3];
    float m_afQSort[3];
    int32_t m_aiPIndex[3];
    int32_t m_aiQIndex[3];
    float m_fTime;
    float m_fIntrTime;
    NiPoint3 m_kIntrPt;

    bool FUN_141bf5560();
};

static inline float Dot(const NiPoint3& a, const NiPoint3& b)
{
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

bool NiTriIntersect::FUN_141bf5560()
{
    NiPoint3 kE1xF1;
    kE1xF1.x = m_kE1.y * m_kF1.z - m_kE1.z * m_kF1.y;
    kE1xF1.y = m_kE1.z * m_kF1.x - m_kE1.x * m_kF1.z;
    kE1xF1.z = m_kE1.x * m_kF1.y - m_kE1.y * m_kF1.x;
    m_kE1xF1.x = kE1xF1.x;
    m_kE1xF1.z = kE1xF1.z;
    (&m_kE1xF1.y)[0] = kE1xF1.y;
    m_fE1xF1dD = Dot(kE1xF1, m_kD);
    m_fE1xF1dW = Dot(m_kE1xF1, m_kW);

    float fMin0, fMax0;
    if (m_fNdF1 >= 0.0f)
    {
        fMin0 = 0.0f;
        fMax0 = m_fNdF1;
    }
    else
    {
        fMin0 = m_fNdF1;
        fMax0 = 0.0f;
    }

    float fMin1, fMax1;
    float fTemp = m_fE1xF1dD - m_fMdE1;
    if (fTemp >= m_fE1xF1dD)
    {
        fMin1 = m_fE1xF1dD;
        fMax1 = fTemp;
    }
    else
    {
        fMin1 = fTemp;
        fMax1 = m_fE1xF1dD;
    }

    if (fMin1 > fMax0)
    {
        if (m_fE1xF1dW * m_fTime + fMin1 > fMax0)
            return false;
    }
    else if (fMax1 < fMin0)
    {
        if (m_fE1xF1dW * m_fTime + fMax1 < fMin0)
            return false;
    }

    return true;
}
}   // namespace f4m_141bf5560
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
