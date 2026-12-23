#include "f4_common.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "havok_base.h"

class bhkWorld;
class bhkCharacterController;

// Casts a spell for an actor; this static member needs no caster
class MagicCaster
{
public:
    static bool RunExplosionLOSPick(NiPoint3 const& arLocation, Actor* apTarget);
};

// The collision filter info of a Havok body: the collision layer in the low 16 bits, the collision group in the high
// 16 bits. It has a constructor and a destructor, so it is returned through the hidden pointer and passed by value.
class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    ~CFilter() {}

    unsigned int uiFilter;
};

// Actor members the shared header does not declare yet
// Q14: noalias stands in for what the game's whole-program build knew about GetHeight (it does not touch the caller's locals)
__declspec(noalias) float FUN_140d866a0(Actor* apActor);                  // Actor::GetHeight
bhkCharacterController* FUN_140d73a00(Actor* apActor);                    // Actor::GetCharController

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class bhkCharacterController : public bhkNPCollisionObject
{
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class hknpBSWorld : public hkReferencedObject
{
};

// A ray pick against the Havok world: the query, its result, and the world it ran in, which the pick holds a reference on.
class bhkPickData
{
public:
    bhkPickData(CFilter aiFilter, NiPoint3 const& arFrom, NiPoint3 const& arTo);

    unsigned char npCastQuery[0x60];        // 00
    unsigned char npResult[0x60];           // 60
    hknpBSWorld* spCastWorld;               // c0
    unsigned __int64 CustomCollideLayers;   // c8
    void* pnpCollector;                     // d0
    int eCollectorType;                     // d8
    bool IncrementPickTime;                 // dc
    bool AllowFailedPicks;                  // dd
    bool bPickFailed;                       // de
};

class bhkWorld
{
public:
    bool PickObject(bhkPickData& apickData);
};

// Casts a ray from the location to the middle of the target and reports whether the line of sight is free.
// src: PC_PDB_2019 0x140c66c50
bool MagicCaster::RunExplosionLOSPick(NiPoint3 const& arLocation, Actor* apTarget)
{
    if (!apTarget)
        return false;

    bhkWorld* pHavokWorld = 0;
    if (apTarget->pParentCell)
        pHavokWorld = apTarget->pParentCell->GetHavokWorld();
    if (!pHavokWorld)
        return false;

    NiPoint3 targetLocation = apTarget->data.Location;
    targetLocation.z += FUN_140d866a0(apTarget) * 0.5f;

    // Picks on layer 0x2D. The collision group is 6, or the group of the target's character controller.
    CFilter filter;
    filter.uiFilter = 0x6002D;
    if (FUN_140d73a00(apTarget)) {
        // Q14: the cast to 16 bits reads the collision group as one word of the returned filter
        const unsigned short uiGroup = (unsigned short)(FUN_140d73a00(apTarget)->GetCollisionFilterInfo().uiFilter >> 16);
        filter.uiFilter = ((unsigned int)uiGroup << 16) | 0x2D;
    }

    bhkPickData pd(filter, arLocation, targetLocation);
    bool bResult = !pHavokWorld->PickObject(pd);
    if (pd.spCastWorld)
        pd.spCastWorld->removeReference();
    return bResult;
}
