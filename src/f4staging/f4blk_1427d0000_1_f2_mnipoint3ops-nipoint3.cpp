// src/f4staging/f4blk_1427d0000_1_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x1427d1c20
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1427d1c20 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

// src: PC_PDB_2019 (NiCamera: m_fLODAdjust at 0x194; the world translation at 0xa0 from its use)
class NiCamera
{
public:
    char cData00[0xa0];
    NiPoint3 kWorldTranslate;     // 0xa0
    char cDataAC[0x194 - 0xac];
    float m_fLODAdjust;           // 0x194
};

extern float DAT_1438c4e18[];   // the fade distance divisor of each fade type
extern float DAT_1438c4e64;     // the far distance multiplier

// src: PC_PDB_2019 (BSFadeNode: fFarDistSqr at 0x19c; the NiAVObject members before it from their use)
class BSFadeNode
{
public:
    bool ShouldUpdate(NiCamera* apCamera, float afDistMult);
    bool GetFlag(unsigned int auiBit) const { return (uiFlags >> auiBit) & 1; }

    char cData00[0xa0];
    NiPoint3 kWorldTranslate;     // 0xa0
    char cDataAC[0x108 - 0xac];
    unsigned __int64 uiFlags;     // 0x108
    char cData110[0x11c - 0x110];
    unsigned char ucFadeType;     // 0x11c
    char cData11D[0x19c - 0x11d];
    float fFarDistSqr;            // 0x19c
};

// The square root of a squared length.
inline float SquareRoot(float afValue)
{
    return sqrtf(afValue);
}

// src: PC_PDB_2019 0x1427d1c20
bool BSFadeNode::ShouldUpdate(NiCamera* apCamera, float afDistMult)
{
    if (!GetFlag(15))
    {
        float fLODAdjust = apCamera->m_fLODAdjust;
        switch (ucFadeType)
        {
        case 3:
        case 6:
        case 9:
            fLODAdjust /= DAT_1438c4e18[ucFadeType];
            break;
        }
        const NiPoint3 kDiff = kWorldTranslate - apCamera->kWorldTranslate;
        const float fRawDistance = SquareRoot(kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z) * afDistMult;
        const float fDistance = fRawDistance > 0.0f ? fRawDistance : 0.0f;
        if (DAT_1438c4e64 * fFarDistSqr >= fDistance * fLODAdjust)
            return true;
        return false;
    }
    return true;
}
}   // namespace f4m_1427d1c20
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
