// src/f4staging/f4blk_140e00000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"

// @f4 0x140e040c0
namespace f4m_140e040c0 {
// src: PC_PDB_2019 0x140e040c0
// bool Actor::CanUseCover() const (Game/AI/Actor_Combat.cpp): an actor can use cover when its combat style allows
// it (a positive cover value) and it either has a height for stance 5 in its current process or can sneak.

// src: PC_PDB_2019 (TESCombatStyle, reduced)
class TESCombatStyle
{
public:
    char unk000[0xbc];
    float fCoverSearchDistanceMult;   // bc (reasoned name: the cover value of the combat style data)
};

// src: PC_PDB_2019 (ActorStance, reduced: three byte fields, the stance first)
class ActorStance
{
public:
    explicit ActorStance(unsigned char aeStance) : eStance(aeStance), eSubStance(0), bFlag(0) {}

    unsigned char eStance;      // 00
    unsigned char eSubStance;   // 01
    unsigned char bFlag;        // 02
};

// src: PC_PDB_2019 (AIProcess, reduced)
class AIProcess
{
public:
    float GetStanceHeight(const ActorStance& arStance) const;
};

// src: PC_PDB_2019 (Actor, reduced)
class Actor
{
public:
    TESCombatStyle* GetCombatStyle() const;
    bool CanSneak() const;
    bool CanUseCover() const;

    char unk000[0x300];
    AIProcess* pCurrentProcess;   // 300
};

bool Actor::CanUseCover() const
{
    return GetCombatStyle()->fCoverSearchDistanceMult > 0.0f &&
           ((pCurrentProcess && pCurrentProcess->GetStanceHeight(ActorStance(5)) > 0.0f) || CanSneak());
}
}   // namespace f4m_140e040c0

// @f4 0x140e04ce0
namespace f4m_140e04ce0 {
// src: PDB 1.10.155
struct ActorStance {
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PDB 1.10.155
struct AnimationStanceNodeLocationData {
    NiPoint3 NodeLocationArray[1];
};


extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO
extern const float DAT_142c4b1f0;     // -1.0f
extern const float DAT_142c48d60;     // 1.0f

uint32_t FUN_14069af10(unsigned char stance, unsigned char stanceModifier);
AnimationStanceNodeLocationData* FUN_140e728f0(AIProcess* process, uint32_t stanceKey);

// Actor::GetStanceLocationOffset: the stance bone offset for one stance location,
// mirrored on the character's local x when the stance is mirrored.
bool FUN_140e04ce0(Actor* actor, unsigned int aeStanceLocation, const ActorStance* arStance,
                   NiPoint3* arStanceLocationOffset) {
    bool result = false;
    if (actor->pCurrentProcess != nullptr) {
        uint32_t stanceKey = FUN_14069af10(arStance->ucStance, arStance->ucStanceModifier);
        AnimationStanceNodeLocationData* nodeLocationData = FUN_140e728f0(actor->pCurrentProcess, stanceKey);
        if (nodeLocationData != nullptr) {
            float x = nodeLocationData->NodeLocationArray[aeStanceLocation].x;
            if (!(x == DAT_145c08da0.x
                  && DAT_145c08da0.y == nodeLocationData->NodeLocationArray[aeStanceLocation].y
                  && DAT_145c08da0.z == nodeLocationData->NodeLocationArray[aeStanceLocation].z)) {
                arStanceLocationOffset->x = x;
                arStanceLocationOffset->y = nodeLocationData->NodeLocationArray[aeStanceLocation].y;
                arStanceLocationOffset->z = nodeLocationData->NodeLocationArray[aeStanceLocation].z;
                if (arStance->bMirrored) {
                    arStanceLocationOffset->x = DAT_142c4b1f0 * x;
                } else {
                    arStanceLocationOffset->x = DAT_142c48d60 * x;
                }
                return true;
            }
        }
    }
    return result;
}
}   // namespace f4m_140e04ce0
