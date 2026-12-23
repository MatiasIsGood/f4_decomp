// src/f4staging/f4blk_140ff0000_3_o2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint2.h"
#include "NiPoint3.h"

// @f4 0x140ff3070
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140ff3070 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class Actor;
class ActorStance;

struct BGSEquipIndex
{
    unsigned int uiIndex;
};

bool FUN_140e045e0(const Actor *apActor, BGSEquipIndex aEquipIndex, const ActorStance &arStance,
                   const NiPoint2 &arAimAngles, NiPoint3 &arFireLocationOffset); // Actor::GetFireLocationOffset
float FUN_140d86660(const Actor *apActor);                                       // Actor::GetForwardLength

class CombatUtilities
{
  public:
    static NiPoint3 &CalculateHeadingVector(float afHeading, float afPitch, NiPoint3 &arHeadingVector);
};

class CombatProjectileAimController
{
  public:
    static bool CalculateFireLocationOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                            const ActorStance &arStance, const NiPoint2 &arAimAngles,
                                            NiPoint3 &arFireLocationOffset);
};

// src: PC_PDB_2019 0x140ff3070
bool CombatProjectileAimController::CalculateFireLocationOffset(const Actor *apActor, BGSEquipIndex aEquipIndex,
                                                                const ActorStance &arStance,
                                                                const NiPoint2 &arAimAngles,
                                                                NiPoint3 &arFireLocationOffset)
{
    // Q14: Both paths share the final return.
    bool bResult = false;
    if (FUN_140e045e0(apActor, aEquipIndex, arStance, arAimAngles, arFireLocationOffset))
    {
        float fForwardLength = FUN_140d86660(apActor);
        if (!(fForwardLength >= arFireLocationOffset.y))
        {
            NiPoint3 fireLocationVector;
            CombatUtilities::CalculateHeadingVector(arAimAngles.x, arAimAngles.y, fireLocationVector);

            // Q14: Keep the conditional scale in the vector expression.
            arFireLocationOffset -=
                (fireLocationVector.y > 0.0f ? (arFireLocationOffset.y - fForwardLength) / fireLocationVector.y
                                             : 0.0f) *
                fireLocationVector;
        }
        bResult = true;
    }
    else
        arFireLocationOffset = NiPoint3::ZERO;
    return bResult;
}
}   // namespace f4m_140ff3070
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
