// src/f4staging/f4blk_1410a0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "Setting.h"

// @f4 0x1410ae1c0
namespace f4m_1410ae1c0 {
// src: PC_PDB_2019 (NiPointer<Actor>, the one member); the special members are the engine's usual intrusive
// reference counting, written out here.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
};

// One entry of the handle manager's table. src: reasoned from GetSmartPointer.
struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[]; // the handle manager's entry table

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740 (name and parameters). Body reasoned from that function: it resolves a handle
    // to a counted pointer and clears a handle that has gone stale. It is defined here, not only declared,
    // because the caller below is compiled differently when the compiler can see what it does with the two
    // references it is handed; at this size it stays out of line, as in the game.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arHandle.iBits = 0;
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (name); a counted pointer kept next to the plain one, looked up from a handle.
template <class T>
class CombatHandlePtr
{
public:
    // Q14: the lookup needs a handle of its own, since it clears a stale one. The copy is made here member by
    // member, as the engine's handle copy constructor does; the shared handle type has no copy constructor, and
    // its whole-object copy gives the handle copies wider stack slots than the game's.
    CombatHandlePtr(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahObject)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;
        hObject.iBits = ahObject.iBits;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(hObject, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }

    NiPointer<T> spObject;
    T* pObject;
};

class BGSAttackData;

// The body point a line-of-sight test aims at. This function passes 2 and 3; the names and the other values are
// descriptive and not checked against the symbols.
enum ACTOR_LOS_LOCATION
{
    ACTOR_LOS_LOCATION_NONE = 0,
    ACTOR_LOS_LOCATION_EYE = 1,
    ACTOR_LOS_LOCATION_HEAD = 2,
    ACTOR_LOS_LOCATION_TORSO = 3,
    ACTOR_LOS_LOCATION_FEET = 4,
    ACTOR_LOS_LOCATION_COUNT = 5
};

// Virtual slot 192 of Actor: whether the actor is dead. src: reasoned from 0x1410ae1c0.
inline bool IsDead(const Actor* apActor, bool abNotEssential)
{
    typedef bool (*IsDeadFunction)(const Actor*, bool);
    return (*reinterpret_cast<IsDeadFunction* const*>(apActor))[192](apActor, abNotEssential);
}

// Virtual slot 140 of Actor: its loaded 3D. src: reasoned from 0x1410ae1c0.
inline void* Get3D(const Actor* apActor)
{
    typedef void* (*Get3DFunction)(const Actor*);
    return (*reinterpret_cast<Get3DFunction* const*>(apActor))[140](apActor);
}

// Virtual slot 275 of Actor: the point that line-of-sight tests aim at. The point comes back through the second
// parameter, as a member function's returned object does. src: reasoned from 0x1410ae1c0.
inline const NiPoint3& CalculateLOSLocation(const Actor* apActor, NiPoint3& arResult, ACTOR_LOS_LOCATION aeLocation)
{
    typedef NiPoint3* (*CalculateLOSLocationFunction)(const Actor*, NiPoint3*, ACTOR_LOS_LOCATION);
    return *(*reinterpret_cast<CalculateLOSLocationFunction* const*>(apActor))[275](apActor, &arResult, aeLocation);
}

// src: PC_PDB_2019 (names and parameters)
bool FUN_140024370(const Actor* apActor);                             // Actor::IsOnMount
float FUN_140d86660(const Actor* apActor);                            // Actor::GetForwardLength
bool FUN_140e0f2c0(const Actor* apActor, NiPointer<Actor>& arMount);  // Actor::GetMount
bool FUN_140d91080(Actor* apActor, Actor* apTarget);                  // Actor::GetHostileToActor
NiPoint3& FUN_140d70650(const Actor* apActor, NiPoint3& arRotation);  // Actor::GetActorRotation

// src: PC_PDB_2019 0x1410b8e40
bool CalculateLOSInternal(Actor* apActor, const NiPoint3& arStart, const NiPoint3& arEnd, unsigned __int64 auiLayers,
                          NiPoint3* apHitPoint, TESObjectREFR** appHitRef, float* apHitFraction);

// src: PC_PDB_2019 (the high-process handle array at its offset)
class ProcessLists
{
public:
    char unknown00[0x40];
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 (name). The one member is reasoned from 0x1410ae1c0, which tests it against 1; its name is
// descriptive.
class VATS
{
public:
    char unknown00[0x40];
    int eMode;
};

// src: PC_PDB_2019 (name). The mask table is reasoned from 0x1410ae1c0, which reads entry 30; its name is
// descriptive.
class bhkCollisionFilter
{
public:
    char unknown00[0x1a0];
    unsigned __int64 iLayerFlagA[64];
};

extern Actor* DAT_1459d6fd0;              // the player reference
extern Actor* DAT_145aa4388;              // the player character
extern ActorHandle DAT_1438cce04;         // the null handle
extern ProcessLists* DAT_1458cee98;       // src: PC_PDB_2019 (ProcessLists instance pointer)
extern VATS* DAT_1458e2a30;               // src: PC_PDB_2019 (VATS instance pointer)
extern bhkCollisionFilter* DAT_1458e0ad8; // src: PC_PDB_2019 (bhkCollisionFilter instance pointer)

extern SettingT<INISettingCollection> fMountedAttackRangeMultiplier;               // src: PC_PDB_2019
extern SettingT<GameSettingCollection> fCombatMeleeStrikeAngleDeadPenalty;         // src: PC_PDB_2019
extern SettingT<GameSettingCollection> fCombatMeleeStrikeAngleNonHostilePenalty;   // src: PC_PDB_2019

// src: PC_PDB_2019 (class and member names; the nested proxy's two members at their offsets)
class CombatUtilities
{
public:
    // A squared distance and the length to add to whatever it is compared with. The constructor and the
    // comparison are reasoned from 0x1410ae1c0 and 0x140e0d5d0.
    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float afDistanceSquared, float afOffsetDistance) :
            fDistanceSquared(afDistanceSquared), fOffsetDistance(afOffsetDistance) {}

        bool operator<=(float afDistance) const
        {
            float fDistance = afDistance + fOffsetDistance;
            return fDistanceSquared <= fDistance * fDistance;
        }

        float fDistanceSquared;
        float fOffsetDistance;
    };

    // src: PC_PDB_2019 0x1410ae1c0, 0x1410b04d0, 0x1410b0570, 0x1410b6b90 and 0x140e0d5d0
    static Actor* GetFacingTarget(Actor* apAttacker, float afRadius, BGSAttackData* apAttackData);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData,
                                          float afAngleMult, float* apDelta, bool abStriking);
    static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation,
                                          const NiPoint3& arAttackerRotation, const NiPoint3& arTargetLocation,
                                          BGSAttackData* apAttackData, float afAngleMult, float* apDelta, bool abStriking);
    static float CalculateMeleeDistanceSquared(const Actor* apAttacker, const NiPoint3& arAttackerLocation,
                                               const Actor* apTarget, const NiPoint3& arTargetLocation);
    static CheckDistanceProxy CheckMeleeRange(const Actor* apAttacker, const Actor* apTarget);

    // The three helpers below are the bodies of GetAttackerTargetExtents (0x1410aea20), the two-actor
    // CalculateMeleeDistanceSquared (0x1410b6b70) and CheckMeleeRange (0x140e0d5d0), reasoned from those
    // functions. The game compiles them into GetFacingTarget where the target is the combat target or the
    // player, so they are written out here under names of their own.
    static float AttackerTargetExtents(const Actor* apAttacker, const Actor* apTarget)
    {
        float fTargetLength = apTarget ? FUN_140d86660(apTarget) : 0.0f;
        return FUN_140d86660(apAttacker) + fTargetLength;
    }

    static float MeleeDistanceSquared(const Actor* apAttacker, const Actor* apTarget)
    {
        return CalculateMeleeDistanceSquared(apAttacker, apAttacker->data.Location, apTarget, apTarget->data.Location);
    }

    static CheckDistanceProxy MeleeRange(const Actor* apAttacker, const Actor* apTarget)
    {
        return CheckDistanceProxy(MeleeDistanceSquared(apAttacker, apTarget), AttackerTargetExtents(apAttacker, apTarget));
    }
};

// The actor's combat target; the player reference has none. src: reasoned from 0x1410ae1c0.
inline ActorHandle GetCurrentCombatTarget(const Actor* apActor)
{
    return apActor == DAT_1459d6fd0 ? ActorHandle(DAT_1438cce04) : ActorHandle(apActor->hCurrentCombatTarget);
}

// src: PC_PDB_2019 0x1410ae1c0
Actor* CombatUtilities::GetFacingTarget(Actor* apAttacker, float afRadius, BGSAttackData* apAttackData)
{
    CombatHandlePtr<Actor> sptarget(GetCurrentCombatTarget(apAttacker));
    if (FUN_140024370(apAttacker))
    {
        afRadius *= fMountedAttackRangeMultiplier.Float();
    }

    // Q14: one exit, with the answer kept in a variable that starts null; returning from inside the branches
    // gives the same instructions with two registers exchanged.
    Actor* pResult = 0;
    if (sptarget)
    {
        // An attacker with a combat target faces that target or nobody.
        if (IsTargetWithinStrikeAngle(apAttacker, sptarget, apAttackData, 1.0f, 0, true)
            && MeleeRange(apAttacker, sptarget) <= afRadius)
        {
            pResult = sptarget;
        }
    }
    else
    {
        Actor* pBestTarget = 0;
        float fBestDelta = FLT_MAX;
        NiPointer<Actor> spmount;
        FUN_140e0f2c0(apAttacker, spmount);

        // Of the high-process actors in reach, take the one closest to the strike direction. Dead actors count
        // only for the player (and never during VATS playback); dead and non-hostile actors are ranked lower.
        for (uint32_t uiIndex = 0; uiIndex < DAT_1458cee98->HighActorHandleArray.size; ++uiIndex)
        {
            CombatHandlePtr<Actor> spactor(static_cast<const ActorHandle*>(DAT_1458cee98->HighActorHandleArray.data)[uiIndex]);
            if (spactor
                && !(DAT_1458e2a30->eMode == 1 && IsDead(spactor, false))
                && spactor != apAttacker
                && !(IsDead(spactor, false) && apAttacker != DAT_145aa4388)
                && Get3D(spactor)
                && spmount != spactor
                && CheckMeleeRange(apAttacker, spactor) <= afRadius)
            {
                float fdelta = FLT_MAX;
                bool bFacing = IsTargetWithinStrikeAngle(apAttacker, spactor, apAttackData, 1.0f, &fdelta, true);
                fdelta += bFacing
                    ? (IsDead(spactor, false)
                        ? fCombatMeleeStrikeAngleDeadPenalty.Float()
                        : (FUN_140d91080(spactor, apAttacker) ? 0.0f : fCombatMeleeStrikeAngleNonHostilePenalty.Float()))
                    : 0.0f;
                if (bFacing && fdelta <= fBestDelta)
                {
                    pBestTarget = spactor;
                    fBestDelta = fdelta;
                }
            }
        }

        // The player is not in the high-process array and is tried last.
        if (apAttacker != DAT_145aa4388)
        {
            Actor* pPlayer = DAT_145aa4388;
            float fPlayerDelta = FLT_MAX;
            NiPoint3 kRotation;
            bool bFacing = IsTargetWithinStrikeAngle(apAttacker, pPlayer, apAttacker->data.Location,
                                                     FUN_140d70650(apAttacker, kRotation), pPlayer->data.Location,
                                                     apAttackData, 1.0f, &fPlayerDelta, true);
            if (MeleeRange(apAttacker, DAT_145aa4388) <= afRadius && bFacing)
            {
                if (fBestDelta >= fPlayerDelta)
                {
                    pBestTarget = DAT_145aa4388;
                }
            }
        }

        // The player's own choice also needs a clear line from the player's head to the target's torso, unless
        // what blocks the line is the target itself.
        if (pBestTarget && apAttacker == DAT_1459d6fd0)
        {
            Actor* pPlayer = DAT_145aa4388;
            NiPoint3 kTargetLocation;
            NiPoint3 kPlayerLocation;
            const NiPoint3& rTargetLocation = CalculateLOSLocation(pBestTarget, kTargetLocation, ACTOR_LOS_LOCATION_TORSO);
            const NiPoint3& rPlayerLocation = CalculateLOSLocation(pPlayer, kPlayerLocation, ACTOR_LOS_LOCATION_HEAD);
            TESObjectREFR* pHitRef = 0;
            if (!CalculateLOSInternal(pPlayer, rPlayerLocation, rTargetLocation,
                                      DAT_1458e0ad8->iLayerFlagA[30] & 0xFFFFFFFFFE2FAECFui64, 0, &pHitRef, 0)
                && pHitRef != pBestTarget)
            {
                pBestTarget = 0;
            }
        }
        pResult = pBestTarget;
    }
    return pResult;
}
}   // namespace f4m_1410ae1c0
