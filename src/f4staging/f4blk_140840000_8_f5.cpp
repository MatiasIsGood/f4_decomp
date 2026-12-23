// src/f4staging/f4blk_140840000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x140848d90
namespace f4m_140848d90 {
// CombatBehaviorSideswipe::Update (0x140848d90, 966 bytes).
// src: PC_PDB_2019 0x140848d90
//
// One behaviour step of the sideswipe action: the aim controller is pointed at the attacker's
// current attack (a power attack aims differently from an ordinary one), the location search
// result is handed to the charging movement context while the path is still searching, and the
// action fails and ascends when the context no longer allows a sideswipe, when the path failed
// (the unreachable distance of its destination is then recorded on the combat state) or when the
// path is no longer moving the actor close enough to its target.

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

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};

// A smart pointer that releases its object when the step that holds it ends.
template <class T>
class NiPointerHolder : public NiPointer<T>
{
public:
    ~NiPointerHolder()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }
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
class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The handle manager resolves a handle into a smart pointer: it touches the handle and the smart
// pointer it is given and nothing else, so the holder an action keeps for the length of one
// behaviour step stays private to that action.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// src: PC_PDB_2019 BGSWorldLocation  (shared/tesforms/world/bgsworldlocation.h)
class BSPathingLocation;
class TESForm;

class BGSWorldLocation
{
public:
    BGSWorldLocation(const BSPathingLocation& arLocation);

    NiPoint3 Point;
    TESForm* pSpace;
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

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class BGSAttackData : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type AttackData;          // +0x010
    __forceinline bool QSideswipeAttack() const
    {
        return ((uiAttackDataFlags >> 2) & 1) != 0;
    }

    unsigned int uiAttackDataFlags;                          // +0x028 (bit 2: a sideswipe)
};

class Actor : public TESObjectREFR
{
public:
    const NiPointer<BGSAttackData>& GetCurrentAttackData() const;

    std::aligned_storage<0x100, 8>::type ActorData;          // +0x030
    unsigned int uiActorFlagsLow : 25;                       // +0x130
    unsigned int eAttackState : 3;
    unsigned int uiActorFlagsHigh : 4;
};

class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arLocation,
                                         float afDistance, bool abAdd);
};

class CombatTargetLocation : public NiRefObject
{
};

class CombatTargetLocationSearch : public NiRefObject
{
public:
    std::aligned_storage<0x50, 8>::type SearchData;          // +0x010
    float fMaxDistance;                                      // +0x060
};

class CombatTargetLocationSearchResult : public NiRefObject
{
public:
    bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatChargingSearchData : public NiRefObject
{
};

class CombatDisableAimController : public NiRefObject
{
public:
    std::aligned_storage<0x18, 8>::type ControllerData;      // +0x010
    unsigned int uiAimMode;                                  // +0x028
    unsigned int uiAimModeGoal;                              // +0x02c
};

// src: PC_PDB_2019 0x1411d8f80
class BSPathingRequest;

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

    unsigned int uiRequestID;                                // +0x010
    unsigned int eState;                                     // +0x014
    unsigned int eSearchState;                               // +0x018
};

class BSPathingLocation
{
public:
    NiPoint3 Point;
    unsigned int uiFlags;
    unsigned long long uiTarget;
};

class BSPathingRequest
{
public:
    std::aligned_storage<0x58, 8>::type RequestData;         // +0x000
    BSPathingLocation kDestination;                          // +0x058
};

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
    void SetFailed(bool abFailed);
    void Ascend();

    std::aligned_storage<0x128, 8>::type ThreadData;         // +0x000
    CombatBehaviorContextStack* pContextStack;               // +0x128
    unsigned long long uiContextIndex;                       // +0x130
    std::aligned_storage<0x20, 8>::type ThreadData138;       // +0x138
    CombatBehaviorContextData* pContextData;                 // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// The null actor handle, the sideswipe switch, the path failure allowance, the current AI time
// and the time in close proximity a sideswipe needs.
extern const ActorHandle DAT_1438cce04;
extern bool DAT_14371fc40;
extern const unsigned int DAT_14371fc28;
extern const float DAT_145ac7a08;
extern const float DAT_14371fdc0;

class CombatTrackTargetAimController;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;
class CombatBehaviorAction;

template <class TContext>
class CombatBehaviorContext
{
};

template <class TSink, class TEvent>
class CombatBehaviorEventSink
{
};

class AITimeStamp
{
public:
    float fTime;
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
    bool QCanSideswipe() const;
    bool CheckMoveTarget() const;

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x018
    ActorHandle hMoveTarget;                                        // +0x020
    NiPointer<Actor> spPriorityTarget;                              // +0x028
    AITimeStamp AllowFlipDynamicObject;                             // +0x030
    AITimeStamp AllowRecheckNearDynamicObject;                      // +0x034
    AITimeStamp AllowAOEAttack;                                     // +0x038
    AITimeStamp AllowSideswipe;                                     // +0x03c
    AITimeStamp AllowChargeRoar;                                    // +0x040
    AITimeStamp AllowDisengage;                                     // +0x044
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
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
    static CombatState* GetCombatState()
    {
        return DAT_146a8c8f0->pContextData->pActorContext->pCombatState;
    }

    __forceinline static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hContext);
        Actor* pAcquired = 0;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arAttacker.spActor);
            pAcquired = arAttacker.spActor.m_pObject;
            arAttacker.pActor = pAcquired;
        }
        else
        {
            arAttacker.pActor = kRef.pActor;
        }
        return pAcquired;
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

template <class TContext, class TAction>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction :
    public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorSideswipe  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorSideswipe :
    public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
    public CombatBehaviorEventSink<CombatBehaviorSideswipe, const CombatNonSupportContactEvent>
{
public:
    void Update();
    void Enter();

    NiPointer<CombatPath> spPath;                                               // +0x008
    NiPointer<CombatDisableAimController> spAimController;                      // +0x010
    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;               // +0x018
    NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;   // +0x020
    NiPointer<CombatChargingSearchData> spSearchData;                           // +0x028
    unsigned int uiConsecutiveSideswipePathFailures;                            // +0x030
};

// src: PC_PDB_2019 0x140848d90
void CombatBehaviorSideswipe::Update()
{
    spPath->Update();

    if (DAT_14371fc40 && spAimController.m_pObject)
    {
        bool bPowerAttack = false;
        CombatActorPtr spattacker;
        Actor* const pAcquiredAttacker = CombatBehaviorAccessors::GetAttacker(spattacker);

        if (spattacker.pActor)
        {
            const unsigned int eAttackState = spattacker.pActor->eAttackState;
            if (eAttackState != 0 && eAttackState != 4)
            {
                const NiPointer<BGSAttackData>& spAttackData =
                    spattacker.pActor->GetCurrentAttackData();
                bPowerAttack = spAttackData.m_pObject != 0 &&
                               spAttackData.m_pObject->QSideswipeAttack();
            }
        }

        CombatDisableAimController* const pAimController = spAimController.m_pObject;
        const unsigned int uiAimMode = bPowerAttack ? 2 : 6;
        pAimController->uiAimMode = uiAimMode;
        pAimController->uiAimModeGoal = uiAimMode;

        if (pAcquiredAttacker)
            pAcquiredAttacker->DecRefCount();
    }

    NiPointerHolder<CombatTargetLocation> sptargetLocation;
    sptargetLocation.m_pObject = 0;

    const CombatPath* const pPath = spPath.m_pObject;
    if (pPath->eSearchState == 1 || pPath->eSearchState == 7)
    {
        const unsigned int uiState = pPath->eState;
        if (uiState != 1 && uiState != 3 && uiState != 7 && uiState != 9)
        {
            if (spTargetLocationSearchResult->GetResult(sptargetLocation))
            {
                CombatTargetLocation* const pTargetLocation = sptargetLocation.m_pObject;
                CombatBehaviorAccessors::GetCurrentContext()->spChargeTargetLocation =
                    pTargetLocation;
            }
        }
    }

    if (!CombatBehaviorAccessors::GetCurrentContext()->QCanSideswipe())
    {
        CombatBehaviorThread* const pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (spPath->eState == 6)
    {
        if (++uiConsecutiveSideswipePathFailures <= DAT_14371fc28)
        {
            CombatBehaviorContextChargingMovement* const pContext = GetContext();
            if (pContext->AllowSideswipe.fTime - DAT_145ac7a08 <= 0.0f && pContext->QCanSideswipe())
            {
                Enter();
                return;
            }
        }

        spSearchData = 0;
        const BGSWorldLocation kDestination(spPath->QPathingRequest()->kDestination);
        CombatBehaviorAccessors::GetCombatState()->ModifyUnreachableTargetDistance(
            0, kDestination, spTargetLocationSearch->fMaxDistance, true);
        CombatBehaviorThread* const pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
        const CombatPath* __restrict pFailedPath = spPath.m_pObject;
        if (pFailedPath->eState - 1 <= 3 && GetContext()->CheckMoveTarget() &&
            DAT_14371fdc0 > GetContext()->fTimeInCloseProximityToTarget)
        {
            if (spPath->eState == 2)
                uiConsecutiveSideswipePathFailures = 0;
            return;
        }

        spSearchData = 0;
        DAT_146a8c8f0->Ascend();
    }
}
}   // namespace f4m_140848d90
