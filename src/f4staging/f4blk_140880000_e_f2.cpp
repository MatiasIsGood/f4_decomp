// src/f4staging/f4blk_140880000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <type_traits>

// @f4 0x14088e990
namespace f4m_14088e990 {
// CombatBehaviorContextGun::Update (0x14088e990, 1351 bytes).
// src: PC_PDB_2019 0x14088e990
//
// One update of the gun behaviour's shared context.  On the gun-state timer (or as soon as the
// combat group has changed its target) the attacker's gun state is pushed to the state the context
// wants, unless the attacker is in a stance transition or is already firing or reloading.  On the
// target timer the aim controller's alternate target is checked: one that has gone, has been
// blocked for too long or no longer passes the alternate-target test is dropped, and when the
// controller has no alternate target of its own a new one is looked for and taken when the
// attacker can aim at it.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedExchangeAdd(reinterpret_cast<long*>(&m_uiRefCount), -1) - 1);
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// src: PC_PDB_2019 NiPoint3A  (the aligned point the reference's data uses)
class NiPoint3A : public NiPoint3
{
public:
    float w;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
    BSPointerHandle& operator=(const H& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

class Actor;
class TESObjectREFR;
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve under the placeholder name the pack resolves by address, for the holders whose
// zero store the schedule may cross: it only reads the handle and writes the smart pointer.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h)
class OBJ_REFR
{
public:
    NiPoint3A Angle;                                            // +0x000
    NiPoint3A Location;                                         // +0x010
    std::aligned_storage<0x10, 8>::type ObjectReference;        // +0x020
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    ObjectRefHandle GetHandle();                                // 0x140411410

    std::aligned_storage<0x90, 8>::type REFRData;               // +0x030
    OBJ_REFR data;                                              // +0x0c0
    std::aligned_storage<0x20, 8>::type REFRLoadedData;         // +0x0f0
};

// src: PC_PDB_2019 IMovementState  (bspathfinding/imovementstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
};

// The gun states an actor moves through.  // src: reasoned from Actor::ChangeGunState
enum GUN_STATE
{
    GUN_STATE_NONE = 0,
    GUN_STATE_WANT_TO_FIRE = 1,
    GUN_STATE_FIRING = 2,
    GUN_STATE_WANT_TO_RELOAD = 3,
    GUN_STATE_RELOADING = 4
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    GUN_STATE GetGunState() const { return static_cast<GUN_STATE>(nGunState); }

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    union
    {
        struct
        {
            volatile unsigned int bReanimating : 1;
            volatile unsigned int nWeaponState : 3;
            volatile unsigned int bWantBlocking : 1;
            volatile unsigned int bFlightBlocked : 1;
            volatile unsigned int nRecoil : 2;
            volatile unsigned int bAllowFlying : 1;
            volatile unsigned int bStaggered : 1;
            volatile unsigned int bInWrongProcessLevel : 1;
            volatile unsigned int nStance : 3;
            volatile unsigned int nGunState : 4;
            volatile unsigned int nInteractingState : 2;
            volatile unsigned int bHeadTrackRotation : 1;
            volatile unsigned int bInSyncAnim : 1;
        };
        volatile unsigned int uStateFlags;
    };
};

// src: PC_PDB_2019 ActorStance  (shared/ai/actordefshared.h)
class ActorStance
{
public:
    ActorStance() { }

    unsigned char ucStance;                                     // +0x000
    unsigned char ucStanceModifier;                             // +0x001
    bool bMirrored;                                             // +0x002
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    ActorStance GetFullStance() const;                          // 0x140db8e40
    bool ChangeGunState(GUN_STATE aeGunState);                  // 0x140e05100

    std::aligned_storage<0x18, 8>::type MagicTargetData;        // +0x110
    ActorState State;                                           // +0x128
};

// The game time, in seconds.
extern float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    AITimer() : fStartTime(-FLT_MAX), fTargetTime(-FLT_MAX) { }

    bool IsRunning() const { return fTargetTime > -FLT_MAX; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    bool IsSet() const { return fTimeStamp > -FLT_MAX; }
    float GetElapsed() const { return IsSet() ? DAT_145ac7a08 - fTimeStamp : 0.0f; }

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    float fMinRange;                                            // +0x000
    float fMaxRange;                                            // +0x004
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    ActorHandle hAttacker;                                      // +0x068
    ActorHandle hTarget;                                        // +0x06c
    ActorHandle hLastTarget;                                    // +0x070
    std::aligned_storage<0x104, 4>::type TargetData;            // +0x074
    NiPointer<Actor> spCachedAttacker;                          // +0x178
    NiPointer<Actor> spCachedTarget;                            // +0x180
};

// src: PC_PDB_2019 CombatHandlePtrProxy<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;                                                 // +0x000
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +0x008
};

// src: PC_PDB_2019 CombatTargetPtrProxy  (game/ai/combat/combatdefs.h)
class CombatTargetPtrProxy : public CombatHandlePtrProxy<Actor>,
                             public CombatHandlePtrProxy<TESObjectREFR>
{
};

// src: PC_PDB_2019 CombatHandlePtr<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatHandlePtr
{
public:
    NiPointer<T> spObject;                                      // +0x000
    T* pObject;                                                 // +0x008
};

// src: PC_PDB_2019 CombatTargetPtr  (game/ai/combat/combatdefs.h)
class CombatTargetPtr : public CombatHandlePtr<TESObjectREFR>
{
public:
    CombatTargetPtr(const CombatTargetPtrProxy& arProxy);       // 0x1408aab30

    Actor* pActor;                                              // +0x010
};

class CombatObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatAimControllerBase  (game/ai/combat/combataimcontroller.h)
class CombatAimControllerBase : public CombatObject
{
public:
    virtual void Unk_002();
    virtual void Unk_003();
    virtual void Unk_004();
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatAimControllerBase
{
public:
    virtual bool CheckAim(const ActorStance& arStance, const NiPoint3& arLocation,
                          TESObjectREFR& arTarget);

    CombatTargetPtrProxy GetTarget() const;                     // 0x140898120

    CombatController* pCombatController;                        // +0x010
    NiPoint3 AimLocation;                                       // +0x018
    ObjectRefHandle hTarget;                                    // +0x024
    unsigned int ePriority;                                      // +0x028
    unsigned int eCurrentPriority;                               // +0x02c
    unsigned int uiOwnerID;                                      // +0x030
    CombatFlagsT<int> Flags;                                     // +0x034
    AITimer UpdateTimer;                                         // +0x038
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public CombatAimController
{
public:
    std::aligned_storage<0x64, 4>::type ProjectileData;         // +0x040
    float fImpactTime;                                          // +0x0a4
    float fFireTime;                                            // +0x0a8
    CombatRange Range;                                          // +0x0ac
    float fAimVariance;                                         // +0x0b4
    NiPointer<void> spFireNode;                                 // +0x0b8
    AITimeStamp fBlockedTimeStamp;                               // +0x0c0
    std::aligned_storage<0x08, 8>::type FireNodeName;           // +0x0c8
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    std::aligned_storage<0x158, 8>::type ThreadData;            // +0x000
    CombatBehaviorController* pController;                      // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    std::aligned_storage<0x68, 8>::type ControllerData;         // +0x000
    CombatController* pCombatController;                        // +0x068
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? DAT_1438cce04 : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

// The same holder for the step that only hands the pointer on: its pActor is written and never
// read back here.
struct CombatActorPtrHeld
{
    NiPointer<Actor> spActor;
    Actor* volatile pActor;
};

// The same holder, cleared where it is declared.
struct CombatActorPtrHeld2
{
    NiPointer<Actor> spActor;
    union
    {
        Actor* volatile pActorW;   // every store goes through the volatile view
        Actor* pActorR;            // every read through the plain one
    };
};

struct CombatActorPtrCleared
{
    CombatActorPtrCleared() { spActor.m_pObject = 0; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }
    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }
    static Actor* GetCachedTarget()
    {
        return GetCombatController()->spCachedTarget.m_pObject;
    }

    static bool TargetChanged()
    {
        const CombatController* const pCombatController = GetCombatController();
        return pCombatController->hTarget.iBits != pCombatController->hLastTarget.iBits;
    }

    // The attacker, with the resolve it needed reported separately so the caller can release it.
    __forceinline static Actor* GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved,
                                            unsigned int& aruStateFlags)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        Actor* pAttacker;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arAttacker.spActor);
            if ((DAT_1438cce04.iBits & 2) != 0)
            {
                if ((DAT_1438cce04.iBits & 1) != 0)
                    pAttacker = arAttacker.spActor.m_pObject;
                else
                    pAttacker = arAttacker.spActor.m_pObject;
            }
            else
            {
                if ((DAT_1438cce04.iBits & 1) != 0)
                    pAttacker = arAttacker.spActor.m_pObject;
                else
                    pAttacker = arAttacker.spActor.m_pObject;
            }
            arpResolved = pAttacker;
        }
        else
            pAttacker = kRef.pActor;
        aruStateFlags = pAttacker->State.uStateFlags;
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    __forceinline static void GetAttacker(CombatActorPtrHeld2& arAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arAttacker.spActor);
            arAttacker.pActorW = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActorW = kRef.pActor;
        }
    }

    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            pTarget = arTarget.spActor.m_pObject;
        }
        if ((reinterpret_cast<unsigned __int64>(pTarget) & 2) != 0)
        {
            if ((reinterpret_cast<unsigned __int64>(pTarget) & 1) != 0)
                arTarget.pActor = pTarget;
            else
                arTarget.pActor = pTarget;
        }
        else
        {
            if ((reinterpret_cast<unsigned __int64>(pTarget) & 1) != 0)
                arTarget.pActor = pTarget;
            else
                arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The attacker and the target for the length of one call: the resolve is released again as
    // soon as the pointer has been taken out of it.
    __forceinline static void GetAttackerOnce(CombatActorPtr& arAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arAttacker.spActor);
            Actor* const pResolved = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pResolved;
            if (pResolved)
                pResolved->DecRefCount();
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
    }

    __forceinline static void GetTargetOnce(CombatActorPtr& arTarget)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arTarget.spActor);
            Actor* const pResolved = arTarget.spActor.m_pObject;
            arTarget.pActor = pResolved;
            if (pResolved)
                pResolved->DecRefCount();
        }
        else
        {
            arTarget.pActor = kRef.pActor;
        }
    }
};

class CombatTacticalUtilities
{
public:
    // 0x1409b5e20
    static bool CheckAlternateTarget(Actor& arAttacker, Actor& arTarget,
                                     TESObjectREFR& arAlternateTarget, const CombatRange& arRange);
    // 0x1409b5d90
    static TESObjectREFR* FindAlternateTarget(Actor& arAttacker, Actor& arTarget,
                                              const CombatRange& arRange);
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    void* pInstanceData;
};

typedef unsigned int BGSEquipIndex;

template <class TContext>
class CombatBehaviorContext
{
};

// How long the gun state is kept before it is looked at again.
extern const float DAT_14371e098;
// How long an alternate target is kept before it is looked at again.
extern const float DAT_1437255b0;
// The shortest range an alternate target is looked for in.
extern const float DAT_1437255c8;
// How long the aim controller may have been blocked and still keep its alternate target.
extern const float DAT_1437255e0;

// src: PC_PDB_2019 CombatBehaviorContextGun  (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    void Update();
    GUN_STATE GetDesiredGunState() const;                       // 0x14088f050

    AITimer TargetUpdateTimer;                                      // +0x00
    AITimer GunStateUpdateTimer;                                    // +0x08
    NiPointer<CombatProjectileAimController> spAimController;        // +0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController;    // +0x18
    CombatProjectileAimController* pCurrentAimController;           // +0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                       // +0x28
    BGSEquipIndex EquipIndex;                                       // +0x38
};

// src: PC_PDB_2019 0x14088e990
void CombatBehaviorContextGun::Update()
{
    if (GunStateUpdateTimer.IsRunning() &&
        (GunStateUpdateTimer.Elapsed() || CombatBehaviorAccessors::TargetChanged()))
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        unsigned int uStateFlags;
        Actor* const pattacker =
            CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, uStateFlags);

        if (((uStateFlags >> 11) & 7U) - 2U > 3U)
        {
            if (((pattacker->State.nGunState - 2U) & ~2U) != 0)
            {
                if ((DAT_1438cce04.iBits & 1) != 0)
                    pattacker->ChangeGunState(GetDesiredGunState());
                else
                    pattacker->ChangeGunState(GetDesiredGunState());
            }
        }

        GunStateUpdateTimer.Reset(DAT_14371e098);

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();
    }

    if (TargetUpdateTimer.IsRunning() && TargetUpdateTimer.Elapsed())
    {
        CombatActorPtr sptarget;
        CombatActorPtrHeld2 spattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker);
        Actor* const ptarget = CombatBehaviorAccessors::GetTarget(sptarget);

        const float fMinimumRange = DAT_1437255c8;
        CombatRange range;
        range.fMinRange = spAimController->Range.fMinRange > fMinimumRange
            ? spAimController->Range.fMinRange
            : fMinimumRange;
        range.fMaxRange = spAimController->Range.fMaxRange > fMinimumRange
            ? spAimController->Range.fMaxRange
            : fMinimumRange;

        if (spAimController->hTarget.iBits != 0 &&
            (spAimController->pCombatController == 0 ||
             spAimController->pCombatController->hTarget.iBits != spAimController->hTarget.iBits))
        {
            CombatTargetPtr spalternateTarget(spAimController->GetTarget());
            TESObjectREFR* const palternateTarget = spalternateTarget.pObject;
            if (palternateTarget == 0 ||
                spAimController->fBlockedTimeStamp.GetElapsed() > DAT_1437255e0 ||
                !CombatTacticalUtilities::CheckAlternateTarget(*spattacker.pActorR, *ptarget,
                                                               *palternateTarget, range))
            {
                spAimController->hTarget = DAT_1438cce04;
            }

            if (spalternateTarget.spObject.m_pObject)
                spalternateTarget.spObject.m_pObject->DecRefCount();
        }

        if (spAimController->hTarget.iBits == 0 ||
            (spAimController->pCombatController != 0 &&
             spAimController->pCombatController->hTarget.iBits == spAimController->hTarget.iBits))
        {
            CombatActorPtr sptargetonce;
            CombatBehaviorAccessors::GetTargetOnce(sptargetonce);
            CombatActorPtr spattackeronce;
            CombatBehaviorAccessors::GetAttackerOnce(spattackeronce);
            TESObjectREFR* const palternateTarget = CombatTacticalUtilities::FindAlternateTarget(
                *spattackeronce.pActor, *sptargetonce.pActor, range);
            if (palternateTarget)
            {
                Actor* const pattacker = spattacker.pActorR;
                if (spAimController->CheckAim(pattacker->GetFullStance(),
                                              pattacker->data.Location, *palternateTarget))
                {
                    spAimController->hTarget = palternateTarget->GetHandle();
                }
            }
        }

        TargetUpdateTimer.Reset(DAT_1437255b0);

        if (sptarget.spActor.m_pObject)
            sptarget.spActor.m_pObject->DecRefCount();
        if (spattacker.spActor.m_pObject)
            spattacker.spActor.m_pObject->DecRefCount();
    }
}
}   // namespace f4m_14088e990
