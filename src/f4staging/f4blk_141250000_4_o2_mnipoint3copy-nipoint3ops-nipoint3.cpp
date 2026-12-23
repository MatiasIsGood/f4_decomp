// src/f4staging/f4blk_141250000_4_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"

// @f4 0x141254790
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_141254790 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class bhkWorld;

namespace CameraCaster {
    bool Pick(bhkWorld* apWorld, const NiPoint3& arOrigin, NiPoint3& arEnd, Actor*& arpHitActor, float afRadius);
}

extern volatile float DAT_142c56178;   // power armor side cast blend
extern volatile float DAT_142c4b1a0;   // side cast blend
extern float DAT_142c4b1bc;   // side cast radius

class ThirdPersonState {
public:
    void GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement);
};

// src: PC_PDB_2019 0x141254790
void ThirdPersonState::GetSideCastPosition(NiPoint3& arSideOffset, NiPoint3& arCasterOrigin, const NiPoint3& arCasterEnd, bhkWorld* apWorld, bool aInPowerArmor, bool aUseScreenSpaceMovement)
{
    const NiPoint3 kDiff = arCasterOrigin - arCasterEnd;
    const float fBlend = aInPowerArmor ? DAT_142c56178 : DAT_142c4b1a0;
    Actor* unusedActor = 0;
    NiPoint3 sideCastEndPoint;
    sideCastEndPoint.z = kDiff.z * fBlend + arCasterEnd.z;
    sideCastEndPoint.y = kDiff.y * fBlend + arCasterEnd.y;
    sideCastEndPoint.x = kDiff.x * fBlend + arCasterEnd.x;
    const NiPoint3 kCastEnd = sideCastEndPoint;
    if (CameraCaster::Pick(apWorld, arCasterOrigin, sideCastEndPoint, unusedActor, DAT_142c4b1bc) && !aUseScreenSpaceMovement)
        arSideOffset = sideCastEndPoint - kCastEnd;
    arCasterOrigin = sideCastEndPoint;
}
}   // namespace f4m_141254790
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
