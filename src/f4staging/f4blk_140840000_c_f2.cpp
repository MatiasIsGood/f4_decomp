// src/f4staging/f4blk_140840000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <type_traits>
#include "NiPoint3.h"

// @f4 0x14084c070
namespace f4m_14084c070 {
// CombatBehaviorAOEAttack::Update (0x14084c070, 1131 bytes).
// src: PC_PDB_2019 0x14084c070
//
// One behaviour step of the area attack: while the attack timer runs the explosion is spawned at
// the attacker's location when the timer elapses, otherwise the charging path is stepped and the
// action attacks, stops the path, restarts or fails depending on how far the target still is.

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

    // src: PC_PDB_2019 0x1400118f0 (NiRefObject::DecRefCount returns the new count)
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if (uiCount == 0)
            DeleteThis();
        return uiCount;
    }

    unsigned int m_uiRefCount;
};

// The handled objects keep the free-list bits of their handle in the low bits of the count.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount =
            static_cast<unsigned int>(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));
        if ((uiCount & 0x3ff) == 0)
            DeleteThis();
        return uiCount;
    }
};

class HandleManager;

template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle;

template <class T, class H>
class BSPointerHandle;

template <class T, class M>
class BSPointerHandleManagerInterface;

// src: PC_PDB_2019 NiPointer<Actor>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    __forceinline NiPointer& operator=(T* apObject)
    {
        T* const pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    // Resolve a handle into this pointer: the handle is read after the object it names is made.
    __forceinline void Resolve(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        m_pObject = 0;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};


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

class Actor;
class TESObjectREFR;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut) throw();
};

// src: modding community form layout
class TESForm
{
public:
    virtual ~TESForm();

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
    unsigned short usInGameFormFlags;
    unsigned char ucFormType;
};

class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace() throw();
    // src: PC_PDB_2019 0x14040f6f0
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abUseCenter,
                                     bool abIgnoreZ, bool abUse3D) const throw();

    std::aligned_storage<0x88, 8>::type RefData;             // +0x030
    TESObjectCELL* pParentCell;                              // +0x0b8
};

class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140d704e0
    const NiPoint3& GetLocationOnActor() const throw();

    std::aligned_storage<0x70, 8>::type ActorData;           // +0x0c0
};

// The width the combat AI reaches an actor at (Actor::GetActorWidthOrRefDiameter).
float FUN_140d86590(Actor* apActor) throw();

// TESObjectREFR::Activate-style trigger of the spawned explosion.
void FUN_140153f80(TESObjectREFR* apRef, bool abFlag) throw();

// src: PC_PDB_2019 TESDataHandler  (shared/tesfile/tesdatahandler.h)
class TESDataHandler
{
public:
    // src: PC_PDB_2019 0x140114fe0
    ObjectRefHandle CreateExplosionAtLocation(TESBoundObject* apObject, const NiPoint3& arLocation,
                                              const NiPoint3& arDirection, TESObjectCELL* apCell,
                                              TESWorldSpace* apWorldSpace) throw();
};

// The data handler singleton, the explosion the area attack spawns and the direction it uses.
extern TESDataHandler* DAT_1458cf080;
extern TESBoundObject* DAT_1459dbfb8;
extern const NiPoint3 DAT_1438487c0;

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// AITimer::fTimer, the AI clock the timers are stamped from, and the target time that means
// "not running" (-FLT_MAX), are static members of AITimer.
extern float DAT_145ac7a08;
extern float DAT_142c4b1f4;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline bool Running() const { return DAT_142c4b1f4 < fTargetTime; }
    __forceinline bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    __forceinline void Reset(float afTime)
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
    float fTime;
};

class BSFixedString;

// src: PC_PDB_2019 ActionInput  (shared/misc/bgsactiondata.h)
class ActionInput
{
public:
    struct Data
    {
        Data(float afData) { fData = afData; }

        union
        {
            volatile float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 CombatAnimation  (game/ai/combat/combatanimation.h)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_AreaAttack = 0x20
    };

    // src: PC_PDB_2019 0x140ff9600
    CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
    // src: PC_PDB_2019 0x140863280
    ~CombatAnimation() throw();

    // src: PC_PDB_2019 0x140ff98b0
    bool Check() throw();
    // src: PC_PDB_2019 0x140ff9b40
    bool GetEventData(const BSFixedString& arEventName, float& arfTime) throw();
    // src: PC_PDB_2019 0x140ff98d0
    bool Execute() throw();

    std::aligned_storage<0x88, 8>::type AnimationData;        // +0x000

private:
    CombatAnimation(const CombatAnimation&);
};

// The event the area attack reads its animation time from, the attack interval and the two
// distance factors the reach is built from.
extern const BSFixedString DAT_1458d5368;
extern float DAT_142c48d60;
extern float DAT_14371fc58;
extern float DAT_14371fc88;
extern float DAT_14371fca0;

class BSPathingRequest;
class BSPathingLocation;

// src: PC_PDB_2019 0x1411d8f80
class CombatPath : public NiRefObject
{
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();
    virtual void Unk_006();
    virtual void Unk_007();
    virtual void Unk_008();
    virtual void Unk_009();
    virtual void Unk_010();
    virtual void Unk_011();
    virtual void Unk_012();
    virtual void Unk_013();
    virtual void Unk_014();
    virtual void Unk_015();
    virtual void Unk_016();
    virtual const BSPathingRequest* QPathingRequest() const;

    // src: PC_PDB_2019 0x1411d9300
    void Stop() throw();

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};

class CombatState;

class CombatActorContext
{
public:
    std::aligned_storage<0x48, 8>::type ContextData;         // +0x000
    CombatState* pCombatState;                               // +0x048
    std::aligned_storage<0x18, 8>::type ContextData050;      // +0x050
    ActorHandle hAttacker;                                   // +0x068
    ActorHandle hTarget;                                     // +0x06c
    std::aligned_storage<0x108, 8>::type ContextData070;     // +0x070
    Actor* pCachedAttacker;                                  // +0x178
    Actor* pCachedTarget;                                    // +0x180
};

class CombatBehaviorContextData
{
public:
    std::aligned_storage<0x68, 8>::type BehaviorData;        // +0x000
    CombatActorContext* pActorContext;                       // +0x068
};

// One context on the behaviour thread's context stack: where the context's data sits in the
// thread's context buffer.
class CombatBehaviorContextEntry
{
public:
    unsigned long long uiContextType;                        // +0x000
    unsigned int uiContextOffset;                            // +0x008
    unsigned int uiContextSize;                              // +0x00c
};

class CombatBehaviorContextStack
{
public:
    char* pBuffer;                                           // +0x000
    unsigned long long uiBufferSize;                         // +0x008
    unsigned int uiCapacityAndLocal;                         // +0x010 (bit 31: entries are local)
    unsigned int uiEntryCount;                               // +0x014
    CombatBehaviorContextEntry* pEntries;                    // +0x018 (the local entries, when
                                                             //         bit 31 of the capacity is set)
};

// src: PC_PDB_2019 0x1410c7be0
class CombatBehaviorThread
{
public:
    // src: PC_PDB_2019 0x1410c7fd0
    void SetFailed(bool abFailed) throw();
    // src: PC_PDB_2019 0x1410c7be0
    void Ascend() throw();
    // src: PC_PDB_2019 0x1410c7cb0
    void Restart() throw();

    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorContextData* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatTargetLocation;
class CombatTrackTargetAimController;
class CombatDisableAimController;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement : public CombatBehaviorContext<CombatBehaviorContextCloseMovement>
{
public:
    NiPointer<CombatTrackTargetAimController> spAimController;      // +0x000
    NiPointer<CombatTargetLocation> spTargetLocation;               // +0x008
};

class CombatProblematicTargets
{
public:
    unsigned long long Targets000;
    unsigned long long Targets008;
    unsigned long long Targets010;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement :
    public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
public:
    // src: PC_PDB_2019 0x140848320
    bool CheckMoveTarget() const throw();
    // src: PC_PDB_2019 0x140847270
    float CalcAOEAttackChance() const throw();

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    ObjectRefHandle hDynamicObjectThatTargetIsNear;                 // +0x048
    float fTimeInCloseProximityToTarget;                            // +0x04c
    float fTimeNearTargetWithoutHitting;                            // +0x050
    bool bKeepTryingToFlipThrow;                                    // +0x054
    CombatProblematicTargets ProblematicFlipThrowTargets;           // +0x058
};

// An actor named by the context: its cached pointer, and the handle to resolve when there is none.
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
// alive, and the pointer to use (the resolved one, or the context's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static ActorHandle GetAttackerHandle()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->pCachedAttacker;
    }
    static ActorHandle GetTargetHandle()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->hTarget;
    }
    static Actor* GetCachedTarget()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->pCachedTarget;
    }

    // The attacker of the step: the context's cached pointer, or the one its handle resolves to.
    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pActor = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pActor = arAttacker.spActor.m_pObject;
            arAttacker.pActor = arAttacker.spActor.m_pObject;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
        return arAttacker.pActor;
    }

    // The target of the step; arpAcquired is the pointer the step has to release.
    __forceinline static Actor* GetTarget(CombatActorPtr& arTarget, Actor*& arpAcquired)
    {
        arTarget.spActor.m_pObject = 0;
        const ActorHandle hContext = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hContext);
        arpAcquired = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpAcquired = arTarget.spActor.m_pObject;
            arTarget.pActor = arpAcquired;
        }
        else
        {
            arTarget.pActor = kRef.pActor;
        }
        return arTarget.pActor;
    }

    // The context of the behaviour node the thread is running, in the thread's context buffer.
    __forceinline static CombatBehaviorContextChargingMovement* GetCurrentContext()
    {
        CombatBehaviorThread* const pThread = DAT_146a8c8f0;
        CombatBehaviorContextStack* const pStack = pThread->pContextStack;
        const unsigned long long uiContext = pThread->uiContextIndex;
        const CombatBehaviorContextEntry* const pEntries =
            (pStack->uiCapacityAndLocal & 0x80000000) != 0
                ? reinterpret_cast<const CombatBehaviorContextEntry*>(&pStack->pEntries)
                : pStack->pEntries;
        return reinterpret_cast<CombatBehaviorContextChargingMovement*>(
            pStack->pBuffer +
            pEntries[static_cast<unsigned int>(uiContext)].uiContextOffset);
    }
};

class CombatBehaviorAction;

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    // src: PC_PDB_2019 0x140872590
    TContext* GetContext() const throw();
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorAOEAttack  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorAOEAttack :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>
{
public:
    void Update();

    NiPointer<CombatDisableAimController> spAimController;          // +0x000
    NiPointer<CombatPath> spPath;                                   // +0x008
    AITimer fAOEAttackTimer;                                        // +0x010
};

// src: PC_PDB_2019 0x14084c070
void CombatBehaviorAOEAttack::Update()
{
    CombatActorPtr spattacker;
    Actor* const pAttacker = CombatBehaviorAccessors::GetAttacker(spattacker);

    if (fAOEAttackTimer.Running())
    {
        if (fAOEAttackTimer.Elapsed())
        {
            TESBoundObject* const pExplosionObject = DAT_1459dbfb8;
            TESObjectCELL* const pCell = pAttacker->pParentCell;
            TESDataHandler* const pDataHandler = DAT_1458cf080;

            NiPointer<TESObjectREFR> spexplosion;
            spexplosion.Resolve(pDataHandler->CreateExplosionAtLocation(
                pExplosionObject, pAttacker->GetLocationOnActor(), DAT_1438487c0, pCell,
                pAttacker->GetWorldspace()));

            TESObjectREFR* const pExplosion = spexplosion.m_pObject;
            if (pExplosion)
                FUN_140153f80(pExplosion, true);

            DAT_146a8c8f0->Ascend();

            if (pExplosion)
                pExplosion->DecRefCount();
            goto Done;
        }
    }
    else
    {
        spPath->Update();

        if (spPath->eState != 6 && CombatBehaviorAccessors::GetCurrentContext()->CheckMoveTarget())
        {
            CombatActorPtr sptarget;
            Actor* pAcquiredTarget;
            Actor* const pTarget = CombatBehaviorAccessors::GetTarget(sptarget, pAcquiredTarget);

            if (pAttacker && pTarget)
            {
                const float fReachBonus = DAT_14371fc58;
                const float fReach =
                    FUN_140d86590(pTarget) + FUN_140d86590(pAttacker) + fReachBonus;
                const float fDistanceSq =
                    pTarget->GetDistanceSqFromReference(pAttacker, false, false, true);

                if (spPath->eState - 1 <= 3)
                {
                    float fStopDistance = DAT_14371fc88 * fReach;
                    fStopDistance *= fStopDistance;
                    if (fDistanceSq <= fStopDistance)
                        spPath->Stop();
                }
                else if (fDistanceSq > fReach * fReach)
                {
                    if (GetContext()->CalcAOEAttackChance() > 0.0f)
                    {
                        DAT_146a8c8f0->Restart();
                    }
                    else
                    {
                        CombatBehaviorThread* const pThread = DAT_146a8c8f0;
                        pThread->SetFailed(true);
                        pThread->Ascend();
                    }
                }
                else
                {
                    CombatAnimation attackAnim(pAttacker, CombatAnimation::ANIM_AreaAttack,
                                               ActionInput::Data(0.0f));
                    if (attackAnim.Check())
                    {
                        float ftime = DAT_142c48d60;
                        attackAnim.GetEventData(DAT_1458d5368, ftime);
                        attackAnim.Execute();
                        fAOEAttackTimer.Reset(ftime);
                        GetContext()->AllowAOEAttack.fTime = DAT_145ac7a08 + DAT_14371fca0;
                    }
                    else
                    {
                        DAT_146a8c8f0->Ascend();
                    }
                }
            }
            else
            {
                CombatBehaviorThread* const pThread = DAT_146a8c8f0;
                pThread->SetFailed(true);
                pThread->Ascend();
            }

            if (pAcquiredTarget)
                pAcquiredTarget->DecRefCount();
        }
        else
        {
            CombatBehaviorThread* const pThread = DAT_146a8c8f0;
            pThread->SetFailed(true);
            pThread->Ascend();
        }
    }

Done:
    Actor* const pAcquiredAttacker = spattacker.spActor.m_pObject;
    if (pAcquiredAttacker)
        pAcquiredAttacker->DecRefCount();
}
}   // namespace f4m_14084c070
