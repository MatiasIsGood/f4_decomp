// src/f4staging/f4blk_1411b0000_9_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x1411b9eb0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1411b9eb0 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
// CombatBehaviorContextCover::Update (0x1411b9eb0, 1566 bytes)
// src: PC_PDB_2019 0x1411b9eb0
//
// One update step of the cover the attacker is using. A cover location that no longer checks out
// fails the behaviour; otherwise the actor shuffles along its cover edge towards the place it can
// attack the target from. The attack offset is recalculated while the target's location is known and
// the actor is crouched behind the cover; the actor shuffles when the offset or the attack location
// moved far enough, the shuffle distance is clamped and signed by the direction of the move, and the
// location it ends at has to be reachable in a straight line and worth the animation. The cover's
// attack location is then kept up to date with what the animation moved to.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS


// The game time in seconds (AITimer::fTimer).
extern float DAT_145ac7a08;

// The settings this step reads, by the address of their float value.
extern float DAT_1437214e8;   // fCombatCoverShuffleDistanceMin
extern float DAT_143721500;   // fCombatCoverShuffleDistanceMax
extern SettingT<GameSettingCollection> fCombatCoverUpdateTime;

// The origin the target location starts from.
extern const float DAT_145c08da0;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;

// The null actor handle, BSUntypedPointerHandle<21, 5>::hNull.
class CombatBehaviorThread;

// The behaviour thread the engine keeps in thread-local storage; its slot sits 0x8f0 bytes into the
// module's thread-local block.
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* GetCurrentThread()
{
    return DAT_146a8c8f0;
}

// src: PC_PDB_2019 AITimer  (gamebryo/game/ai/aitimer.h)
class AITimer
{
public:
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    // Move the deadline afTime seconds out without restarting the timer.
    void Postpone(float afTime) { fTargetTime = afTime + DAT_145ac7a08 - fStartTime; }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp
class AITimeStamp
{
public:
    float fTimeStamp;
};

// src: PC_PDB_2019 ActorStance  (shared/ai/actordefshared.h)
class ActorStance
{
public:
    ActorStance() {}
    ActorStance(const ActorStance& arOther, unsigned char aucModifier)
        : ucStance(arOther.ucStance), ucStanceModifier(aucModifier), bMirrored(arOther.bMirrored)
    {
    }
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;
};

// src: PC_PDB_2019 BGSEquipIndex  (shared/tesforms/character/bgsequipindex.h)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// The stances an actor can be in. The cover code only names the two it tests for a range.
enum ACTOR_STANCE
{
    ACTOR_STANCE_STAND = 0,
    ACTOR_STANCE_COVER_FIRST = 2,
    ACTOR_STANCE_CROUCH = 4,
    ACTOR_STANCE_COVER_LAST = 5
};

// src: PC_PDB_2019 IMovementState / ActorState  (gamebryo/game/ai/actorstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
};

class ActorState : public IMovementState
{
public:
    bool IsHidingBehindCover() const throw();   // 0x1408986d0

    // The four stances the actor holds cover in, and the two of them it crouches in and attacks from
    // the edge of its cover in.
    bool IsCoverStance() const
    {
        return nStance >= ACTOR_STANCE_COVER_FIRST && nStance <= ACTOR_STANCE_COVER_LAST;
    }
    bool IsCrouchedCoverStance() const
    {
        return nStance >= ACTOR_STANCE_CROUCH && nStance <= ACTOR_STANCE_COVER_LAST;
    }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// The reference counted object a pointer handle resolves to: the low ten bits of the count are the
// handle references, the rest belong to the manager.
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

class Actor;
class TESBoundObject;

// src: PC_PDB_2019 NI_OBJECT  (the 16 byte aligned point reference data uses)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// src: PC_PDB_2019 OBJ_REFR  (gamebryo/game/form/tesobjectrefr.h)
class __declspec(align(16)) OBJ_REFR
{
public:
    NiPoint3A Angle;                   // +0x00
    NiPoint3A Location;                // +0x10
    TESBoundObject* pObjectReference;  // +0x20
};

// src: PC_PDB_2019 TESObjectREFR  (the bases between TESForm and its own data are not described)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    unsigned __int64 unk030[0x12];   // +0x030
    OBJ_REFR data;                   // +0x0c0
    unsigned __int64 unk0f0[0x4];    // +0x0f0
};

extern bool FUN_140daf800(const Actor* apActor) throw();   // Actor::IsPathing

// src: PC_PDB_2019 Actor  (gamebryo/game/actor.h)
class Actor : public TESObjectREFR
{
public:
    bool IsMovementAnimationDriven() const throw();                              // 0x140d89f00
    bool IsBlindFiring() const throw();                                          // 0x140e00d30
    ActorStance GetFullStance() const throw();                                   // 0x140db8e40
    BGSEquipIndex GetRangedWeaponEquipIndex() const throw();   // 0x140dfff60
    float GetFireLocationHorizontalOffset(BGSEquipIndex aEquipIndex,
                                          const ActorStance& arStance) const throw();   // 0x140e04a80

    unsigned __int64 unk110[0x3];   // +0x110
    ActorState State;               // +0x128
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21, 5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    unsigned int iBits;
};

class HandleManager;

// src: PC_PDB_2019 BSPointerHandle<T>
template <class T, class H>
class BSPointerHandle : public H
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The null actor handle, BSUntypedPointerHandle<21, 5>::hNull.
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 BSPointerHandleManagerInterface<T, M>
struct HandleEntry
{
    unsigned int iBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspObject) throw()
    {
        unsigned int iHandle = arHandle.iBits;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & 0x1fffffu;
            unsigned int uiAge = iHandle & 0x3e00000u;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            if (!(rEntry.iBits & 0x4000000u) || (rEntry.iBits & 0x3e00000u) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

// src: PC_PDB_2019 CombatObject  (gamebryo/game/ai/combat/combatobject.h)
class CombatObject
{
public:
    virtual ~CombatObject();

    unsigned __int64 unk008;
};

class BSNavmeshEdgeHandle
{
public:
    unsigned __int64 unk000;
    unsigned __int64 unk008;
    unsigned __int64 unk010;
};

// src: PC_PDB_2019 CombatCoverEdge  (gamebryo/game/ai/combat/combatcoverutilities.h)
class CombatCoverEdge
{
public:
    float GetOffset(const NiPoint3& arLocation) const throw();   // 0x1410086f0

    BSNavmeshEdgeHandle hEdge;               // +0x00
    NiPoint3 VertexArray[2];                 // +0x18
    NiPoint3 Normal;                         // +0x30
    NiPoint3 EdgeVector;                     // +0x3c
    float fLength;                           // +0x48
    unsigned int uiCoverKey;                 // +0x4c
    unsigned short usCoverEdgeIndexArray[2]; // +0x50
};

// src: PC_PDB_2019 CombatCoverData / CombatCoverEdgeSegment
class CombatCoverData
{
public:
    int eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    short usFlags;
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// src: PC_PDB_2019 CombatCoverLocation  (gamebryo/game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    CombatCoverEdge CoverEdge;               // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment; // +0x068
    NiPoint3 CoverLocation;                  // +0x080
    NiPoint3 AttackLocation;                 // +0x08c
    NiPoint3 ThreatLocation;                 // +0x098
    ActorHandle hActor;                      // +0x0a4
    int eActorStance;                        // +0x0a8
    int iFlags;                              // +0x0ac
    float fCoverOffset;                      // +0x0b0
    float fAttackOffset;                     // +0x0b4
    unsigned char ucMinHeight;               // +0x0b8
    unsigned char ucMaxHeight;               // +0x0b9
};

__forceinline float CalcAttackOffHelper(
    const CombatCoverLocation* apCL, bool abMirrored, float afAbsFireOffset,
    Actor* apAttacker, const NiPoint3& arTargetLoc);
class CombatCoverUtilities
{
public:
    static float CalculateCoverAttackOffset(const CombatCoverEdge& arEdge,
                                            const CombatCoverEdgeSegment& arSegment,
                                            const NiPoint3& arCoverLocation, float afCoverOffset,
                                            unsigned int auiFlags, float afAttackOffset,
                                            float afCoverRadius, const NiPoint3& arTargetLocation) throw();  // 0x14100d3d0
};

namespace CombatCoverActorUtilities
{
    float CalculateActorCoverRadius(Actor& arActor) throw();                                    // 0x1410110b0
    void SetCoverAimAngles(Actor* apActor, const CombatCoverLocation* apCoverLocation) throw(); // 0x141011a90
}

class CombatUtilities
{
public:
    static bool CheckStraightPathFast(TESObjectREFR* apReference, const NiPoint3& arStart,
                                      NiPoint3& arEnd, float afMaxSlope,
                                      float afRadius) throw();                             // 0x1410b49f0
    static float CalculateDistanceSquared(const TESObjectREFR* apReference,
                                          const NiPoint3& arLocation) throw();             // 0x1410b6b10
};

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data() {}
        __forceinline static Data Make(unsigned int auiData)
        {
            Data d;
            Data* ap[1] = { &d };
            ap[0]->uiData = auiData;
            return d;
        }

        union
        {
            float fData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (gamebryo/game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        MELEE_ATTACK = 0x0,
        COVER_SHUFFLE = 0x1d
    };

    // The game's own copies are non-throwing, so a scope that holds one needs no exception state.
    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();   // 0x140ff9600
    ~CombatAnimation() throw();                                                           // 0x140863280

    bool Check() throw();                                     // 0x140ff98b0
    bool ExecuteTween(const NiPoint3& arLocation) throw();    // 0x140ff98e0

    unsigned __int64 unk000[0x11];   // +0x000 (the action data and the clip data)
    int eState;                      // +0x088
};

// src: PC_PDB_2019 CombatState  (gamebryo/game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const throw();   // 0x14108d640
};

// src: PC_PDB_2019 CombatEvent / CombatEventT<T> / CombatMovementEvent
class CombatEvent
{
};

template <class T>
class CombatEventT : public CombatEvent
{
};

class CombatMovementEvent : public CombatEventT<CombatMovementEvent>
{
public:
    CombatMovementEvent(Actor* apActor, const NiPoint3& arLocation)
        : pActor(apActor), Location(arLocation)
    {
    }

    Actor* pActor;      // +0x00
    NiPoint3 Location;  // +0x08
};

// src: PC_PDB_2019 CombatEventSource / CombatController
class CombatEventSource
{
protected:
    template <class T>
    bool NotifyInternal(T& arEvent) throw();   // 0x1411c8a20

    unsigned __int64 unk000[0x9];   // +0x000
};

template <class T>
struct CombatHandlePtrProxy
{
    CombatHandlePtrProxy(T* apPointer, ActorHandle arhHandle)
        : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : arhHandle)
    {
    }
    T* pPointer;
    ActorHandle hHandle;
};

class CombatController : public CombatEventSource
{
public:
    bool Notify(const CombatMovementEvent& arEvent) throw() { return NotifyInternal(arEvent); }

    CombatState* pCombatState;                 // +0x048
    unsigned __int64 unk050[0x3];              // +0x050
    ActorHandle hAttacker;                     // +0x068
    unsigned __int64 unk070[0x21];             // +0x070
    NiPointer<Actor> spCachedAttacker;         // +0x178
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, hAttacker); }
};

// src: PC_PDB_2019 CombatBehaviorController
class CombatBehaviorController
{
public:
    unsigned __int64 unk000[0xd];              // +0x000
    CombatController* pCombatController;       // +0x068
};

// src: PC_PDB_2019 CombatBehaviorThread
class CombatBehaviorThread
{
public:
    unsigned __int64 unk000[0x2b];             // +0x000
    CombatBehaviorController* pController;     // +0x158
};

inline CombatController* GetCombatController()
{
    return GetCurrentThread()->pController->pCombatController;
}

inline CombatState* GetCombatState()
{
    return GetCombatController()->pCombatState;
}

// The two fields of the attacker pointer the step keeps: the smart pointer that holds a resolved
// actor alive, and the actor to use.


template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iBits != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pPointer;
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    NiPointer<T> spObject;
    T* pObject;
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContext<TContext>
template <class TContext>
class CombatBehaviorContext
{
public:
    void Fail() throw();   // 0x1411d1270
};

// src: PC_PDB_2019 CombatBehaviorContextCover  (gamebryo/game/ai/combat/combatbehaviorusecover.h)
__forceinline float CalcAttackOffHelper(
    const CombatCoverLocation* apCL, bool abMirrored, float afAbsFireOffset,
    Actor* apAttacker, const NiPoint3& arTargetLoc)
{
    float fCoverOffset = apCL->fCoverOffset;
    float fCoverRadius = CombatCoverActorUtilities::CalculateActorCoverRadius(*apAttacker);
    return CombatCoverUtilities::CalculateCoverAttackOffset(
        apCL->CoverEdge, apCL->CoverEdgeSegment, apCL->CoverLocation, fCoverOffset,
        static_cast<unsigned int>(!abMirrored), afAbsFireOffset, fCoverRadius, arTargetLoc);
}
class CombatBehaviorContextCover : public CombatBehaviorContext<CombatBehaviorContextCover>
{
public:
    void Update();
    bool CheckCoverLocation(const CombatCoverLocation* apCoverLocation) const throw();   // 0x1411ba740

    CombatCoverLocation* pCoverLocation_raw;                      // +0x00
    CombatSuppressiveFireBehavior* pSuppressiveFireBehavior_raw;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411b9eb0
void CombatBehaviorContextCover::Update()
{
    if (UpdateTimer.Elapsed())
    {
        if (pCoverLocation_raw != nullptr && !CheckCoverLocation(pCoverLocation_raw))
        {
            Fail();
        }
        else
        {
            CombatHandlePtr<Actor> spattacker(GetCombatController()->GetAttacker());
            Actor* pAttacker = spattacker.pObject;

            if (pCoverLocation_raw != nullptr && pAttacker->State.IsCoverStance()
                && !FUN_140daf800(pAttacker) && !pAttacker->IsMovementAnimationDriven()
                && (pAttacker->State.IsCrouchedCoverStance()
                    || (pAttacker->State.IsHidingBehindCover() && !pAttacker->IsBlindFiring())))
            {
                NiPoint3 targetLocation;
                targetLocation.x = DAT_145c08da0;
                targetLocation.y = DAT_145c08da4;
                targetLocation.z = DAT_145c08da8;

                bool bTargetKnown = GetCombatState()->GetTargetLastSuspectedLocation(targetLocation);

                ActorStance stance(pAttacker->GetFullStance(), 1);

                BGSEquipIndex equipIndex = pAttacker->GetRangedWeaponEquipIndex();

                float fAttackOffset;
                if (bTargetKnown && pAttacker->State.IsCrouchedCoverStance())
                {
                    float fFireOffset =
                        pAttacker->GetFireLocationHorizontalOffset(equipIndex, stance);
                    fAttackOffset = CalcAttackOffHelper(
                        pCoverLocation_raw, stance.bMirrored, fabsf(fFireOffset),
                        pAttacker, targetLocation);
                }
                else
                {
                    fAttackOffset = pCoverLocation_raw->fAttackOffset;
                }

                const NiPoint3& rLoc = pAttacker->data.Location;
                float fCurrentOffset =
                    pCoverLocation_raw->CoverEdge.GetOffset(rLoc);
                NiPoint3 attackLocation = pCoverLocation_raw->CoverLocation
                                 + pCoverLocation_raw->CoverEdge.EdgeVector
                                       * (fAttackOffset - pCoverLocation_raw->fCoverOffset);
                float fOffsetDelta = fabsf(fAttackOffset - fCurrentOffset);
                const NiPoint3* apLoc[1] = { &rLoc };
                float fLocationDeltaX = apLoc[0]->x - attackLocation.x;
                float fLocationDeltaY = apLoc[0]->y - attackLocation.y;

                if (fOffsetDelta > DAT_1437214e8
                    || fLocationDeltaX * fLocationDeltaX + fLocationDeltaY * fLocationDeltaY
                           > DAT_1437214e8 * DAT_1437214e8)
                {
                    bool bForward = fAttackOffset >= fCurrentOffset;
                    CombatAnimation anim(pAttacker, CombatAnimation::COVER_SHUFFLE,
                                         ActionInput::Data::Make(static_cast<unsigned int>(bForward != stance.bMirrored)));
                    bool bAnimOk;
                    if (fCurrentOffset == fAttackOffset) { if (fCurrentOffset == fOffsetDelta) bAnimOk = anim.Check(); else bAnimOk = anim.Check(); } else bAnimOk = anim.Check();
                    if (bAnimOk)
                    {
                        if (fOffsetDelta >= DAT_143721500)
                            fOffsetDelta = DAT_143721500;
                        if (!bForward)
                            fOffsetDelta = -fOffsetDelta;

                        attackLocation = pCoverLocation_raw->CoverLocation
                                         + pCoverLocation_raw->CoverEdge.EdgeVector
                                               * (fOffsetDelta + fCurrentOffset
                                                  - pCoverLocation_raw->fCoverOffset);

                        if (CombatUtilities::CheckStraightPathFast(
                                pAttacker, pAttacker->data.Location, attackLocation, FLT_MAX,
                                DAT_1437214e8))
                        {
                            float fShuffleOffset =
                                pCoverLocation_raw->CoverEdge.GetOffset(attackLocation);
                            attackLocation = pCoverLocation_raw->CoverLocation
                                             + pCoverLocation_raw->CoverEdge.EdgeVector
                                                   * (fShuffleOffset
                                                      - pCoverLocation_raw->fCoverOffset);

                            float fMinShuffleDist = DAT_1437214e8;
                            if (CombatUtilities::CalculateDistanceSquared(pAttacker, attackLocation)
                                > fMinShuffleDist * fMinShuffleDist)
                            {
                                if (anim.ExecuteTween(attackLocation))
                                {
                                    GetCombatController()->Notify(
                                        CombatMovementEvent(pAttacker, attackLocation));

                                    if (pAttacker->State.IsCrouchedCoverStance())
                                    {
                                        CombatCoverLocation* pCoverLocation =
                                            pCoverLocation_raw;
                                        pCoverLocation->AttackLocation = attackLocation;
                                        pCoverLocation->fAttackOffset = fShuffleOffset;
                                        CombatCoverActorUtilities::SetCoverAimAngles(
                                            pAttacker, pCoverLocation);
                                    }
                                }
                            }
                        }
                    }
                }
            }


        }

        UpdateTimer.Postpone(fCombatCoverUpdateTime.uValue.f);
    }
}
}   // namespace f4m_1411b9eb0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
