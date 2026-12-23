// src/f4staging/f4blk_1410d0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x1410d2130
namespace f4m_1410d2130 {
// addr: 0x1410d2130
// src: public symbol PC_PDB_2019 0x1410d2130
// CombatBehaviorFindObject::SearchData::CheckLocation(arWorldLocation, afDistanceSquared)


class NiPoint3_1410d2130 {
public:
    float x, y, z;
};

class BGSWorldLocation_1410d2130 {
public:
    NiPoint3_1410d2130 Point;
    void* pSpace;
};

class CombatController_1410d2130;

class BSPointerHandle_1410d2130 {
public:
    BSPointerHandle_1410d2130(const BSPointerHandle_1410d2130& arOther) : iBits(arOther.iBits) {}
    uint32_t iBits;
};

class Actor_1410d2130 {
public:
    // Actor::GetActorHandle
    BSPointerHandle_1410d2130 FUN_140d89690();
};

class CombatPositionMap_1410d2130 {
public:
    // CombatPositionMap::CheckPosition
    bool FUN_1408bfa20(Actor_1410d2130* apActor, const NiPoint3_1410d2130& arPoint) const;
};

class CombatThreatMap_1410d2130 {
public:
    // CombatThreatMap::CheckLocationForThreats
    bool FUN_1410a90d0(BSPointerHandle_1410d2130 ahActor, const NiPoint3_1410d2130& arPoint, float afRadius, float afTime) const;
};

// CombatUtilities::CalculateDistanceSquared
extern float FUN_1410b6b00(const BGSWorldLocation_1410d2130& arLocationA, const BGSWorldLocation_1410d2130& arLocationB);
// CombatUtilities::CheckLocationBetween
extern bool FUN_1410b87a0(const NiPoint3_1410d2130& arPointA, const NiPoint3_1410d2130& arPointB, const NiPoint3_1410d2130& arPoint);
extern bool FUN_1408a1120(CombatController_1410d2130* apController, const BGSWorldLocation_1410d2130& arLocation, float afRadius);

extern float DAT_143724ad0;
extern CombatPositionMap_1410d2130* DAT_145a5cd58;
extern CombatThreatMap_1410d2130* DAT_1458d3478;

class SearchData_1410d2130 {
public:
    CombatController_1410d2130* pCombatController;
    Actor_1410d2130* pAttacker;
    float fAttackerRadius;
    float fAttackerSpeed;
    BGSWorldLocation_1410d2130 AttackerWorldLocation;
    BGSWorldLocation_1410d2130 TargetWorldLocation;
    float fCurrentOffensiveScore;
    float fCurrentDefensiveScore;

    int FUN_1410d2130(const BGSWorldLocation_1410d2130& arWorldLocation, float afDistanceSquared);
};

int SearchData_1410d2130::FUN_1410d2130(const BGSWorldLocation_1410d2130& arWorldLocation, float afDistanceSquared)
{
    int eResult = 13;
    float fRange = DAT_143724ad0;
    float fMinRange = DAT_143724ad0;
    if ((afDistanceSquared > fMinRange * fMinRange
            && FUN_1410b6b00(TargetWorldLocation, arWorldLocation) < fRange * fRange)
        || FUN_1410b87a0(TargetWorldLocation.Point, AttackerWorldLocation.Point, arWorldLocation.Point)) {
        return 6;
    }
    if (!FUN_1408a1120(pCombatController, arWorldLocation, 0.0f)) {
        return 7;
    }
    if (!DAT_145a5cd58->FUN_1408bfa20(pAttacker, arWorldLocation.Point)) {
        return 8;
    }
    float fTime = sqrtf(afDistanceSquared) / fAttackerSpeed;
    CombatThreatMap_1410d2130* pThreatMap = DAT_1458d3478;
    if (pThreatMap->FUN_1410a90d0(pAttacker->FUN_140d89690(), arWorldLocation.Point, fAttackerRadius, fTime)) {
        eResult = 9;
    }
    return eResult;
}
}   // namespace f4m_1410d2130
