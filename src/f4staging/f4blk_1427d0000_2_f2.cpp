// src/f4staging/f4blk_1427d0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1427d2470
namespace f4m_1427d2470 {
extern float DAT_142c4b1f0;
extern float DAT_1438c4eb8;
extern float DAT_146721948[];

void FUN_1427d2470(float value, int index)
{
    float* slot = &DAT_146721948[index];
    if (value == DAT_142c4b1f0)
        value = DAT_1438c4eb8;
    *slot = value;
}
}   // namespace f4m_1427d2470

// @f4 0x1427d24a0
namespace f4m_1427d24a0 {
extern float DAT_142c4b1f0;
extern float DAT_1438c4ed0;
extern float DAT_146721978[];

void FUN_1427d24a0(float value, int index)
{
    float* slot = &DAT_146721978[index];
    if (value == DAT_142c4b1f0)
        value = DAT_1438c4ed0;
    *slot = value;
}
}   // namespace f4m_1427d24a0

// @f4 0x1427d2530
namespace f4m_1427d2530 {
extern "C" float DAT_142c4b1f0;
extern "C" float DAT_1438c4f90;
extern "C" float DAT_1438c4e58;
extern "C" float DAT_142c4b194;

extern "C" void FUN_1427d2530(float value)
{
    float v = value;
    if (v == DAT_142c4b1f0) {
        v = DAT_1438c4f90;
    }
    DAT_1438c4e58 = v;
    if (!(v > 0.0f)) {
        DAT_1438c4e58 = DAT_142c4b194;
    }
}
}   // namespace f4m_1427d2530

// @f4 0x1427d2710
namespace f4m_1427d2710 {
extern float DAT_1438c4e18[];   // fade distance multiplier per fade type
extern bool DAT_1438c4e44;      // fading enabled
extern float DAT_1438c4e64;     // fade distance scale
extern float DAT_146721974;     // forced fade value (-1 when unset)

// src: PC_PDB_2019 (BSFadeNode: a NiNode that fades with distance; the NiNode part is not declared here)
// src: Gamebryo (NiTFlags: a flag word with bit helpers)
class NiTFlags
{
public:
    void SetBit(bool abSet, uint64_t auiMask)
    {
        if (abSet)
            uiFlags |= auiMask;
        else
            uiFlags &= ~auiMask;
    }

    uint64_t uiFlags;
};

class BSFadeNode
{
public:
    struct FadeUpdateData
    {
        NiPoint3 Pos;         // 0x00
        float fFadeAdjust;    // 0x0c
    };

protected:
    float ComputeFadeAmount(const FadeUpdateData& arData, float& afDist);

    char cData000[0xb0];
    NiPoint3 kWorldBoundCenter;  // 0xb0 (NiAVObject world bound)
    char cData0bc[0x108 - 0xbc];
    NiTFlags kFlags;             // 0x108
    char cData110[0x11c - 0x110];
    uint8_t ucFadeType;          // 0x11c
    char cData11d[0x198 - 0x11d];
    float fNearDistSqr;          // 0x198
    float fFarDistSqr;           // 0x19c
    float fCurrentFade;          // 0x1a0
    float fCurrentDecalFade;     // 0x1a4
    char cData1a8[0x1b4 - 0x1a8];
    float fPreviousMaxA;         // 0x1b4
    float fCurrentShaderLODLevel;    // 0x1b8
    float fPreviousShaderLODLevel;   // 0x1bc
};

// src: PC_PDB_2019 0x1427d2710
float BSFadeNode::ComputeFadeAmount(const FadeUpdateData& arData, float& afDist)
{
    const float fMult = DAT_1438c4e18[ucFadeType];
    float fScale;
    if (fMult > 0.0f)
        fScale = arData.fFadeAdjust / fMult;
    else
    {
        fScale = 0.2f;
        if (ucFadeType != 6)
        {
            fPreviousMaxA = 1.0f;
            fCurrentDecalFade = 1.0f;
            fCurrentFade = 1.0f;
            kFlags.SetBit(true, 0x2000000000ULL);
        }
    }

    const float fDX = kWorldBoundCenter.x - arData.Pos.x;
    const float fDY = kWorldBoundCenter.y - arData.Pos.y;
    const float fDZ = kWorldBoundCenter.z - arData.Pos.z;
    float fDistance = sqrtf(fDY * fDY + fDX * fDX + fDZ * fDZ);
    afDist = fDistance;

    fDistance *= fScale;
    float fFade = 1.0f;
    const float fNear = DAT_1438c4e64 * fNearDistSqr;
    if (fDistance > fNear && DAT_1438c4e44)
        fFade = 1.0f - (fDistance - fNear) / (DAT_1438c4e64 * fFarDistSqr - fNear);

    fPreviousShaderLODLevel = fCurrentShaderLODLevel;
    fCurrentShaderLODLevel = fDistance * (1.0f / 7200.0f);
    if (DAT_146721974 != -1.0f)
        fCurrentShaderLODLevel = DAT_146721974;
    return fFade;
}
}   // namespace f4m_1427d2710
