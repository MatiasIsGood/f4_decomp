// src/f4staging/f4blk_141010000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141010ac0
namespace f4m_141010ac0 {
// addr: 0x141010ac0
// src: PC_PDB_2019 0x141010ac0
// src: reasoned from the cover search layout and callee signatures
// CombatCoverUtilities::AdjustCoverLocations

class TESObjectREFR_141010ac0;
class CombatAimController_141010ac0;

struct NiPoint3_141010ac0
{
    NiPoint3_141010ac0() {}
    NiPoint3_141010ac0(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    bool operator==(NiPoint3_141010ac0 const& arOther) const
    {
        return x == arOther.x && y == arOther.y && z == arOther.z;
    }

    float x;
    float y;
    float z;
};

// CombatUtilities::CalculateObstacleLOS
bool FUN_1410b17b0(NiPoint3_141010ac0 const& arStart, NiPoint3_141010ac0 const& arEnd,
                   NiPoint3_141010ac0* apGroundLocation, TESObjectREFR_141010ac0** appObstacle,
                   float* apfFraction);

struct CombatCoverEdgeSegment_141010ac0
{
    int iCoverType;            // 0x00
    int iCoverFlags;           // 0x04
    float fOffsetArray[2];     // 0x08
    float fLOSOffsetArray[2];  // 0x10
};

struct CombatCoverSearchData_141010ac0
{
    uint32_t hActor;                                  // 0x00
    int Flags;                                        // 0x04
    char pad08[0x68];                                 // 0x08
    CombatAimController_141010ac0* spAimController;   // 0x70
};

extern float DAT_143720300;

class CombatCoverUtilities_141010ac0
{
public:
    static void FUN_141010ac0(CombatCoverEdgeSegment_141010ac0 const& arCoverEdgeSegment,
                              CombatCoverSearchData_141010ac0 const& arSearchData,
                              NiPoint3_141010ac0& arCoverLocation,
                              NiPoint3_141010ac0& arAttackLocation);
};

void CombatCoverUtilities_141010ac0::FUN_141010ac0(CombatCoverEdgeSegment_141010ac0 const& arCoverEdgeSegment,
                                                   CombatCoverSearchData_141010ac0 const& arSearchData,
                                                   NiPoint3_141010ac0& arCoverLocation,
                                                   NiPoint3_141010ac0& arAttackLocation)
{
    NiPoint3_141010ac0 groundLocation;

    if (!arSearchData.spAimController && !(arSearchData.Flags & 1))
        return;
    if (arCoverEdgeSegment.iCoverType >= 5)
        return;

    if (FUN_1410b17b0(
            NiPoint3_141010ac0(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z + DAT_143720300),
            NiPoint3_141010ac0(arAttackLocation.x, arAttackLocation.y, arAttackLocation.z - DAT_143720300),
            &groundLocation, nullptr, nullptr))
        return;

    arCoverLocation = (arCoverLocation == arAttackLocation) ? groundLocation : arCoverLocation;
    arAttackLocation.x = groundLocation.x;
    arAttackLocation.y = groundLocation.y;
    arAttackLocation.z = groundLocation.z;
}
}   // namespace f4m_141010ac0
