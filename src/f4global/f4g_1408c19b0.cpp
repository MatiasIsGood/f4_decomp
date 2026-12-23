#include "f4_common.h"
#include "Actor.h"

class CombatState
{
public:
    bool GetTargetLastVisibleLocation(NiPoint3& arLOFLocation) const;
};

class CombatController
{
public:
    uint8_t unk00[0x48];
    CombatState* pCombatState;
};

class PlayerCharacter : public Actor
{
public:
    uint8_t unk490[0x720 - 0x490];
    NiPoint3 BulletAutoAim;   // +0x720
};

class CombatPositionMap
{
protected:
    bool CalculateLOFLocation(Actor* apActor, NiPoint3& arLOFLocation) const;
};

extern Actor* DAT_1459d6fd0;
extern PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x1408c19b0
bool CombatPositionMap::CalculateLOFLocation(Actor* apActor, NiPoint3& arLOFLocation) const
{
    bool found = true;
    if (apActor == DAT_1459d6fd0 && static_cast<int>(apActor->nWeaponState) >= 3)
    {
        arLOFLocation = DAT_145aa4388->BulletAutoAim;
    }
    else if (!apActor->pCombatController ||
             !apActor->pCombatController->pCombatState->GetTargetLastVisibleLocation(arLOFLocation))
    {
        found = false;
    }
    return found;
}
