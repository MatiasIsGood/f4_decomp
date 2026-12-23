// src/f4staging/f4blk_1410a0000_3_o2_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "NiPoint3.h"

// @f4 0x1410a3c20
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410a3c20 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14108d640
class CombatState {
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& location) const;
};

// src: Reasoned name from the range comparison. The preceding fields are unresolved.
class CombatDetectionData {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint32_t unk1D8;

public:
    float detectionRadius;
};

// src: PC_PDB_2019 0x14089c630
class CombatController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;

public:
    CombatState* state;
    CombatDetectionData* detectionData;
};

// src: PC_PDB_2019 0x1408c0660
class CombatPositionMap {
public:
    enum POSITION {
        kDestination // src: Reasoned name for the reserved movement destination.
    };

    bool GetReservedPosition(Actor* actor, NiPoint3& position, POSITION type) const;
};

// src: PC_PDB_2019 0x1410b6b10
class CombatUtilities {
public:
    static float CalculateDistanceSquared(const TESObjectREFR* reference, const NiPoint3& point);
};

extern CombatPositionMap* DAT_145a5cd58;

// src: PC_PDB_2019 0x1410a2a80
class CombatTargetSelector {
public:
    virtual ~CombatTargetSelector();

private:
    uint64_t unk08;

protected:
    CombatController* controller;

private:
    uint64_t unk18;
    uint64_t unk20;
};

class CombatTargetSelectorStandard : public CombatTargetSelector {
protected:
    bool CheckAcquiringTargetDetection(Actor& arAttacker) const;

private:
    AITimer UpdateTimer;
};

// src: PC_PDB_2019 0x1410a3c20
bool CombatTargetSelectorStandard::CheckAcquiringTargetDetection(Actor& arAttacker) const
{
    bool detected = false;
    NiPoint3 targetLocation = NiPoint3::ZERO;
    const CombatState& state = *controller->state;
    if (state.GetTargetLastSuspectedLocation(targetLocation)) {
        const float radius = controller->detectionData->detectionRadius;
        struct DetectionDistances {
            float attackerSquared;
            float radiusSquared;
        };
        const DetectionDistances distances = {
            CombatUtilities::CalculateDistanceSquared(&arAttacker, targetLocation),
            radius * radius
        };
        if (distances.attackerSquared > distances.radiusSquared) {
            NiPoint3 destination = NiPoint3::ZERO;
            if (DAT_145a5cd58->GetReservedPosition(&arAttacker, destination, CombatPositionMap::kDestination)) {
                const NiPoint3 offset = destination - targetLocation;
                if (offset.Dot(offset) < distances.radiusSquared) {
                    detected = true;
                }
            }
        }
    }
    return detected;
}
}   // namespace f4m_1410a3c20
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
