// src/f4staging/f4blk_1410c0000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1410cc7f0
namespace f4m_1410cc7f0 {
// src: PC_PDB_2019 0x1410cc7f0
// CombatBehaviorContextAcquireObject::Enter
// Unit: Game/AI/Combat/CombatBehaviorAcquire.cpp (CombatBehaviorAcquire.obj)
//
// Entering the acquire-object behaviour.  The attacker comes from the thread-local behaviour
// state: the combat controller's cached pointer when it has one, otherwise the actor resolved
// from its handle into a smart pointer held for the length of the step.  While the retry timer
// has run out and nothing more important holds the resource, an actor that can use weapons, may
// pick objects up, has some confidence and can move looks for an object to acquire: it is worth
// walking to one only once the last acquisition is old enough, while the actor is not already
// pathing or fleeing, and then only when it fights unarmed or its target is far away.  Any other
// answer re-arms the retry timer and fails the behaviour.

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }

    // Release, then pick the other holder's object up again: dropping the last reference can run
    // arbitrary code, so the pointer has to be read back either way.
    template <class T, class S>
    void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
            arpOut = arSource.spActor.m_pObject;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* m_pObject;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

// src: PC_PDB_2019 RACE_DATA  (shared/tesforms/character/tesrace.h)
struct RACE_DATA
{
    float fHeightMale;                              // +0x00
    float fHeightFemale;                            // +0x04
    float fWeightMaleX;                             // +0x08
    float fWeightMaleY;
    float fWeightMaleZ;
    float fWeightFemaleX;                           // +0x14
    float fWeightFemaleY;
    float fWeightFemaleZ;
    int iFlags;                                     // +0x20
};

// src: PC_PDB_2019 TESRace  (shared/tesforms/character/tesrace.h)
class TESRace : public TESForm
{
public:
    bool QCanUseWeapons() const;                    // 0x140603fb0

    // The object-acquiring race flag (RACE_DATA::iFlags bit 28).
    bool QCanAcquireObjects() const
    {
        return (((unsigned int)Data.iFlags) >> 28) & 1;
    }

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    RACE_DATA Data;                                 // +0x180
};

enum ACTOR_CONFIDENCE
{
    ACTOR_CONFIDENCE_COWARD = 0,
    ACTOR_CONFIDENCE_CAUTIOUS = 1,
    ACTOR_CONFIDENCE_AVERAGE = 2,
    ACTOR_CONFIDENCE_BRAVE = 3,
    ACTOR_CONFIDENCE_FOOLHARDY = 4
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    ACTOR_CONFIDENCE GetActorConfidence();          // 0x140da3820
    bool CanMove() const;                           // 0x140d89c60
    bool HasActivePath() const;                     // 0x140daf880
    bool IsFleeing();                               // 0x140d97220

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
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    TESRace* pRace;                                 // +0x418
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
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    // 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The same resolve as above (0x140023870), declared again for the target's call site alone: the
// holder it fills is not touched through anything but the argument, so nothing else in the block
// has to be assumed to read it.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern const float DAT_145ac7a08;

class AITimer
{
public:
    AITimer() { }

    bool QDone() const
    {
        return DAT_145ac7a08 - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() { }

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
template <class T>
class CombatBlackboardKey;

class CombatBlackboard
{
public:
    // 0x1409baf30 (AITimer), 0x14088a390 (AITimeStamp)
    template <class T> T GetValue(const CombatBlackboardKey<T>& arKey) const;
    // 0x1409bb070 (AITimer)
    template <class T> void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// The acquire-object retry timer, the acquire-object resource name, and the time stamp of the
// last object the actor went for.
extern const CombatBlackboardKey<AITimer> DAT_145ad8b18;
extern const BSFixedString DAT_145ad9ca8;
extern const CombatBlackboardKey<AITimeStamp> DAT_145ad8560;

// The shortest gap between two acquisitions, the greatest distance to a target that still leaves
// time to acquire something, and the retry delay after a refused acquisition.
extern const float DAT_1437249e0;
extern const float DAT_143724ab8;
extern const float DAT_143724b00;

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    unsigned int GetResourcePriority(const BSFixedString& arName) const;    // 0x1410c0210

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
    CombatController* pCombatController;            // +0x068
};

class CombatGroup;
class CombatState;
class CombatInventory;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    CombatGroup* pCombatGroup;                      // +0x040
    CombatState* pCombatState;                      // +0x048
    CombatInventory* pCombatInventory;              // +0x050
    CombatBlackboard* pCombatBlackboard;            // +0x058
    CombatBehaviorController* pBehaviorController;  // +0x060
    ActorHandle hAttacker;                          // +0x068
    ActorHandle hTarget;                            // +0x06c
    ActorHandle hLastTarget;                        // +0x070
    unsigned int eCurrentStance;                    // +0x074
    unsigned int eDesiredStance;                    // +0x078
    unsigned int unk07c;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    NiPointer<Actor> spCachedAttacker;              // +0x178
    NiPointer<Actor> spCachedTarget;                // +0x180
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    CombatBehaviorController* pController;          // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatUtilities
{
public:
    static bool IsActorUsingUnarmed(Actor* apActor);                        // 0x1410b1da0
    static float CalculateDistanceSquared(const TESObjectREFR* apFirst,     // 0x1410b6a90
                                          const TESObjectREFR* apSecond);

    // Is the target too far away to be worth leaving it for an object?
    static __forceinline bool IsTargetOutOfAcquireRange(Actor* apAttacker, Actor* apTarget)
    {
        const float fMaxTargetDistance = DAT_143724ab8;
        return ((reinterpret_cast<uintptr_t>(apTarget) & 1) != 0
                    ? CalculateDistanceSquared(apAttacker, apTarget)
                    : CalculateDistanceSquared(apAttacker, apTarget)) >
               fMaxTargetDistance * fMaxTargetDistance;
    }
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    // Written for the behaviour's own bookkeeping and never read back here.
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return DAT_146a8c8f0->pController->pCombatController->hAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return DAT_146a8c8f0->pController->pCombatController->hTarget;
    }
    static Actor* GetCachedAttacker()
    {
        return DAT_146a8c8f0->pController->pCombatController->spCachedAttacker.m_pObject;
    }
    static Actor* GetCachedTarget()
    {
        return DAT_146a8c8f0->pController->pCombatController->spCachedTarget.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker, Actor*& arpResolved)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
        Actor* pAttacker;
        arpResolved = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        else
            pAttacker = kRef.pActor;
        return pAttacker;
    }

    // The actor to use comes back through a reference as well: the behaviour has the pointer
    // before the holder is filled in.
    static void GetTarget(CombatActorPtr& arTarget, Actor*& arpResolved, Actor*& arpTarget)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedTarget();
        kRef.hActor = kRef.pActor ? DAT_1438cce04 : hContext;
        arpResolved = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            arpTarget = arpResolved;
            arTarget.pActor = arpResolved;
            return;
        }
        arpTarget = kRef.pActor;
        arTarget.pActor = kRef.pActor;
    }
};

// game/ai/combat/combatbehaviorcontext.h
template <class TContext>
class CombatBehaviorContext
{
public:
    void Fail();                                    // 0x1410d7f70
};

class BGSObjectInstance;
class CombatPath;

// src: PC_PDB_2019 CombatAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatAcquireObject
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;    // +0x00
    uint64_t Object;                                                        // +0x08
    uint64_t unk010;
    float fRadius;                                                          // +0x18
    float fLocationX;                                                       // +0x1c
    float fLocationY;                                                       // +0x20
    float fLocationZ;                                                       // +0x24
    float fAngle;                                                           // +0x28
    unsigned int unk02c;
};

// src: PC_PDB_2019 CombatBehaviorContextAcquireObject  (game/ai/combat/combatbehavioracquire.h)
class CombatBehaviorContextAcquireObject
    : public CombatBehaviorContext<CombatBehaviorContextAcquireObject>
{
public:
    void Enter();

    CombatAcquireObject Object;                     // +0x00
    CombatAcquireObject SecondaryObject;            // +0x30
    NiPointer<CombatPath> spPath;                   // +0x60
};

// src: PC_PDB_2019 0x1410cc7f0
void CombatBehaviorContextAcquireObject::Enter()
{
    CombatActorPtr spattacker;
    Actor* pResolvedAttacker;
    Actor* const pAttacker = CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker);

    CombatBehaviorController* const pController = DAT_146a8c8f0->pController;
    spattacker.pActor = pAttacker;
    CombatController* const pCombatController = pController->pCombatController;

    if (pCombatController->pCombatBlackboard->GetValue<AITimer>(DAT_145ad8b18).QDone() &&
        pCombatController->pBehaviorController->GetResourcePriority(DAT_145ad9ca8) < 3)
    {
        bool bAcquire = false;
        if (pAttacker->pRace->QCanUseWeapons() && pAttacker->pRace->QCanAcquireObjects() &&
            pAttacker->GetActorConfidence() != ACTOR_CONFIDENCE_COWARD && pAttacker->CanMove())
        {
            if (DAT_145ac7a08 - pCombatController->pCombatBlackboard
                    ->GetValue<AITimeStamp>(DAT_145ad8560).fTimeStamp < DAT_1437249e0)
            {
                bAcquire = true;
            }
            else if (!pAttacker->HasActivePath() && !pAttacker->IsFleeing())
            {
                CombatActorPtr sptarget;
                Actor* pResolvedTarget;
                Actor* pTarget;
                CombatBehaviorAccessors::GetTarget(sptarget, pResolvedTarget, pTarget);

                if (CombatUtilities::IsActorUsingUnarmed(pAttacker) ||
                    CombatUtilities::IsTargetOutOfAcquireRange(pAttacker, pTarget))
                    bAcquire = true;

                if (pResolvedTarget)
                    pResolvedTarget->DecRefCountThen(pResolvedAttacker, spattacker);
            }
        }

        if (!bAcquire)
        {
            AITimer kTimer;
            kTimer.fStartTime = DAT_145ac7a08;
            kTimer.fTargetTime = DAT_143724b00;
            pCombatController->pCombatBlackboard->Set<AITimer>(DAT_145ad8b18, kTimer);
            Fail();
        }
    }
    else
        Fail();

    if (pResolvedAttacker)
        pResolvedAttacker->DecRefCount();
}
}   // namespace f4m_1410cc7f0

// @f4 0x1410ccb20
namespace f4m_1410ccb20 {
class Actor;
class TESObjectREFR;

extern unsigned DAT_1438cce04;
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void Delete() throw() { DeleteThis(); }
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[5];
  int GetFormType() const { return formType; }
};
class AIProcess {
public:
  ObjectRefHandle FUN_140e75370() const throw();
  ObjectRefHandle FUN_140e753a0() const throw();
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  void ClearFurniture() throw();
  char actorData[0x2d0];
  AIProcess *pCurrentProcess;
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04) : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

extern float DAT_145ac7a08;
extern float DAT_1437249e0, DAT_143724b48, DAT_143724b30, DAT_143724b18;

class AITimeStamp {
public:
  AITimeStamp() throw() {}
  float GetElapsed() const { return DAT_145ac7a08 - fTime; }
  float fTime;
};
class AITimer {
public:
  AITimer() throw() {}
  bool Expired() const { return DAT_145ac7a08 - fStartTime >= fTimer; }
  void Start(float afTimer) {
    fStartTime = DAT_145ac7a08;
    fTimer = afTimer;
  }
  float fStartTime, fTimer;
};
template <class T> class CombatBlackboardKey {
public:
  unsigned uiKey;
};
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
  template <class T> void Set(const CombatBlackboardKey<T> &arKey, const T &arData) throw();
};
extern CombatBlackboardKey<AITimer> DAT_145ad8b18;
extern CombatBlackboardKey<AITimeStamp> DAT_145ad8560;

class CombatController {
public:
  char behaviorState[0x58];
  CombatBlackboard *pBlackboard;
  char blackboardState[8];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackState[0x148];
  int iState;
  char executionState[0xc];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char pad04[4];
  TESForm *pObject;
  char objectData[0x20];
};
class CombatPath;
template <class Context> class CombatBehaviorContext {};
class CombatBehaviorContextAcquireObject : public CombatBehaviorContext<CombatBehaviorContextAcquireObject> {
public:
  CombatAcquireObject Object;
  CombatAcquireObject SecondaryObject;
  NiPointer<CombatPath> spPath;
  void Exit();
};

// src: PC_PDB_2019 0x1410ccb20
void CombatBehaviorContextAcquireObject::Exit() {
  CombatController *pController = GetCombatController();
  if (pController->pBlackboard->GetValue(DAT_145ad8b18).Expired()) {
    float ftimer;
    if (DAT_146a8c8f0->iState == 1)
      ftimer = pController->pBlackboard->GetValue(DAT_145ad8560).GetElapsed() < DAT_1437249e0 ? DAT_143724b48 : DAT_143724b30;
    else
      ftimer = DAT_143724b18;
    AITimer timer;
    timer.Start(ftimer);
    pController->pBlackboard->Set(DAT_145ad8b18, timer);
  }
  if (Object.pObject) {
    switch (Object.pObject->GetFormType()) {
    case 0x2a:
    case 0x37: {
    CombatController *pCombatController = GetCombatController();
    ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, ActorHandle(pCombatController->hAttacker)));
    if (spattacker && spattacker->pCurrentProcess && spattacker->pCurrentProcess->FUN_140e75370().iBits &&
        !spattacker->pCurrentProcess->FUN_140e753a0().iBits)
      spattacker->ClearFurniture();
    } break;
    }
  }
}
}   // namespace f4m_1410ccb20
