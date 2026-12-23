// src/f4staging/f4blk_141e10000_7_f2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <float.h>
#include <math.h>

// @f4 0x141e17120
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141e17120 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class bhkCharacterController
{
public:
    unsigned char pad000[0x300];
    unsigned int iFlags;            // 0x300
    unsigned char pad304[0x48];
    float fSpeedPct;                // 0x34c
};

class bhkICharOrientationController
{
public:
    unsigned char pad00[0x10];
};

class bhkQuadOrientationController : public bhkICharOrientationController
{
public:
    float ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int aiSupportIdx0, int aiSupportIdx1, float afPrevAngle, float afTiltMult, float afClamp);

private:
    bool FindSupportPoint(bhkCharacterController& arCharCon, unsigned int auiSupportIdx, const hkVector4f& arQueryPos, hkVector4f& arContact);

public:
    hkVector4f SupportQueryPosA_WS[4];      // 0x10
    hkVector4f SupportQueryPosA_BS[4];      // 0x50
    hkVector4f SupportHeight[4];            // 0x90
    unsigned int SupportHeightCount[4];     // 0xd0
};

extern const float DAT_1438637c8;

// src: PC_PDB_2019 0x141e17120
float bhkQuadOrientationController::ComputeTiltUsingSupport(bhkCharacterController& arCharCon, int aiSupportIdx0, int aiSupportIdx1, float afPrevAngle, float afTiltMult, float afClamp)
{
    hkVector4f contact;
    bool bUseAverage = ((arCharCon.iFlags >> 18) & 1) != 0;
    float fAngle = 0.0f;
    float fResult = afPrevAngle;

    hkVector4f height0;
    hkVector4f height1;
    height0.setAll(FLT_MIN);
    height1.setAll(FLT_MIN);

    if (bUseAverage) {
        height0 = SupportHeight[(unsigned int)aiSupportIdx0];
        unsigned int uiCount = SupportHeightCount[(unsigned int)aiSupportIdx0];
        if (uiCount > 1)
            height0.mul(hkSimdFloat32(1.0f / uiCount));
    }
    bool bHave0 = bUseAverage && SupportHeightCount[(unsigned int)aiSupportIdx0] != 0;
    if (bUseAverage) {
        height1 = SupportHeight[(unsigned int)aiSupportIdx1];
        unsigned int uiCount = SupportHeightCount[(unsigned int)aiSupportIdx1];
        if (uiCount > 1)
            height1.mul(hkSimdFloat32(1.0f / uiCount));
    }
    bool bHave1 = bUseAverage && SupportHeightCount[(unsigned int)aiSupportIdx1] != 0;

    float fHeight0 = height0.getComponent<2>();
    float fHeight1 = height1.getComponent<2>();

    if (!bHave0) {
        hkVector4f pos;
        pos.setAll(FLT_MIN);
        if (FindSupportPoint(arCharCon, aiSupportIdx0, pos, contact))
            fHeight0 = contact.getComponent<2>();
    }
    if (!bHave1) {
        hkVector4f pos;
        pos.setAll(FLT_MIN);
        if (FindSupportPoint(arCharCon, aiSupportIdx1, pos, contact))
            fHeight1 = contact.getComponent<2>();
    }

    if (fHeight0 != FLT_MIN && fHeight1 != FLT_MIN) {
        hkVector4f delta;
        float fDeltaZ = fHeight1 - fHeight0;
        delta.setSub(SupportQueryPosA_BS[aiSupportIdx0], SupportQueryPosA_BS[aiSupportIdx1]);
        float fDist = delta.length<2>();
        if (fDeltaZ != 0.0f && fDist != 0.0f) {
            fAngle = atanf(fDeltaZ / fDist);
            float fMax = DAT_1438637c8 * afClamp;
            float fMin = -fMax;
            if (fAngle > fMax)
                fAngle = fMax;
            else if (fAngle < fMin)
                fAngle = fMin;
        }
    }

    float fDelta = fAngle - afPrevAngle;
    if (fDelta != 0.0f) {
        float fSpeed = arCharCon.fSpeedPct;
        float fClamped = fSpeed > 1.0f ? 1.0f : fSpeed;
        float fBlend = fClamped < 0.25f ? 0.25f : fClamped;
        fResult = fResult + fDelta * afTiltMult * fBlend;
    }
    return fResult;
}
}   // namespace f4m_141e17120
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
