// src/f4staging/f4blk_1410e0000_3_f4_mnipoint3copy-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1410e3900
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1410e3900 {
// src: PC_PDB_2019 0x1410e3900
// CombatBehaviorAvoidThreatCover::Enter
// Unit: Game/AI/Combat/CombatBehaviorAvoidThreat.cpp (CombatBehaviorAvoidThreat.obj)
//
// Entering the "wait behind cover" step of avoiding a threat: the attacker's cover edge decides
// where the threat will land, and whether that impact point is one the edge already blocks.  When
// the edge blocks a projectile there is nothing left to do; when the cover and the threat agree the
// actor drops behind the edge (or is already hiding there) and the step waits out its timer.
// Anything else fails the behaviour and ascends.
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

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
};


// NiPoint3::ZERO.
extern const NiPoint3 DAT_145c08da0;

// src: PC_PDB_2019 0x141b8f780 (NiPoint3::GetZAngleFromVector, not declared by the shared header)
float FUN_141b8f780(const NiPoint3* apVector);

class Actor;
class HandleManager;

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

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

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

// src: PC_PDB_2019 IMovementState  (bspathfinding/imovementstate.h)
class IMovementInterface
{
public:
    virtual ~IMovementInterface();
};

class IMovementState : public IMovementInterface
{
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    bool IsHidingBehindCover() const;

    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;
    unsigned int uiStateFlags;
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
public:
    std::aligned_storage<0xf8, 8>::type ActorData;              // +0x030
    ActorState State;                                           // +0x128
};

// src: PC_PDB_2019 CombatObjectBase  (game/ai/combat/combatobject.h)
class CombatObjectBase
{
public:
    virtual ~CombatObjectBase();
    virtual void DeleteThis();
    virtual unsigned int GetClassType() const;

    unsigned int m_uiRefCount;                                  // +0x008
    unsigned int uiObjectID;                                    // +0x00c
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
typedef float AITimeStamp;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline void Reset(float afTargetTime);

    float fStartTime;
    float fTargetTime;
};

// The current AI time (AITimer::fTimer).
extern float DAT_145ac7a08;

inline void AITimer::Reset(float afTargetTime)
{
    const float fNow = DAT_145ac7a08;
    fTargetTime = afTargetTime;
    fStartTime = fNow;
}

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatThreat  (game/ai/combat/combatthreatmap.h)
class CombatThreat : public CombatObjectBase
{
public:
    unsigned int iThreatID;                                     // +0x010
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hThreatRef;  // +0x014
    NiPoint3 ThreatLocation;                                    // +0x018
    NiPoint3 ThreatAngle;                                       // +0x024
    float fRadius;                                              // +0x030
    float fDamage;                                              // +0x034
    float fLength;                                              // +0x038
    float fHeight;                                              // +0x03c
    float fAngle;                                               // +0x040
    float fGravity;                                             // +0x044
    AITimeStamp fStartTimeStamp;                                // +0x048
    AITimeStamp fEndTimeStamp;                                  // +0x04c
    CombatFlagsT<int> Flags;                                    // +0x050
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // +0x054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // +0x058
    NiPoint3 CachedLinearVelocity;                              // +0x05c
    AITimer CachedLinearVelocityTimer;                          // +0x068
};

// CombatThreatProjectile::GetClassType and CombatThreatLOF::GetClassType: the shared symbol map has
// no name for these two addresses.
unsigned int FUN_1410ad5c0();
unsigned int FUN_1410ad500();

// src: PC_PDB_2019 BSNavmeshEdgeHandle  (bspathfinding/bsnavmesh.h)
class BSNavmeshEdgeHandle
{
public:
    uint64_t uiNavmeshID;                                       // +0x000
    uint32_t uiTriangleIndex;                                   // +0x008
    uint32_t uiEdgeIndex;                                       // +0x00c
    uint64_t uiNavmeshInfo;                                     // +0x010
};

// src: PC_PDB_2019 CombatCoverEdge  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdge
{
public:
    bool CheckLocationBlocked(const NiPoint3& arLocation) const;

    BSNavmeshEdgeHandle hEdge;                                  // +0x000
    NiPoint3 VertexArray[2];                                    // +0x018
    NiPoint3 Normal;                                            // +0x030
    NiPoint3 EdgeVector;                                        // +0x03c
    float fLength;                                              // +0x048
    unsigned int uiCoverKey;                                    // +0x04c
    unsigned short usCoverEdgeIndexArray[4];                    // +0x050
};

// src: PC_PDB_2019 CombatCoverEdgeSegment  (game/ai/combat/combatcoverutilities.h)
class CombatCoverEdgeSegment
{
public:
    NiPoint3 StartLocation;                                     // +0x000
    NiPoint3 EndLocation;                                       // +0x00c
};

// src: PC_PDB_2019 ACTOR_STANCE  (game/ai/actorstate.h)
typedef unsigned int ACTOR_STANCE;

// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObjectBase
{
public:
    CombatCoverEdge CoverEdge;                                  // +0x010
    CombatCoverEdgeSegment CoverEdgeSegment;                    // +0x068
    NiPoint3 CoverLocation;                                     // +0x080
    NiPoint3 AttackLocation;                                    // +0x08c
    NiPoint3 ThreatLocation;                                    // +0x098
    ActorHandle hActor;                                         // +0x0a4
    ACTOR_STANCE eActorStance;                                  // +0x0a8
    CombatFlagsT<int> Flags;                                    // +0x0ac
    float fCoverOffset;                                         // +0x0b0
    float fAttackOffset;                                        // +0x0b4
    unsigned char ucMinHeight;                                  // +0x0b8
    unsigned char ucMaxHeight;                                  // +0x0b9
};

namespace CombatCoverActorUtilities
{
    CombatCoverLocation* GetCoverLocation(const Actor& arActor);
    bool DodgeBehindCover(Actor& arActor);
}

class CombatUtilities
{
public:
    static bool CalculateProjectileTrajectory(const NiPoint3& arStartLocation,
                                              const NiPoint3& arVelocity, float afGravity,
                                              const NiPoint3& arTargetLocation, float afZAngle,
                                              NiPoint3& arImpactLocation);
};

class CombatState;
class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    uint64_t pCombatBlackboard;                      // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        uint64_t uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    const uint64_t uiContext = uiStackIndex;
    return pThread->Stack.pBuffer +
           pThread->StackFrameArray[static_cast<unsigned int>(uiContext)].Second;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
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
    Actor* pActor;
};


class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& GetContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatBehaviorContextAvoidThreat  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorContextAvoidThreat
{
public:
    NiPointer<CombatThreat> spThreat;                                               // +0x000
};

class CombatPath;
class BSPathingRequest;

// src: PC_PDB_2019 BSTSmartPointer<T,M>  (bscore/bstsmartpointer.h)
template <class T, class M>
class BSTSmartPointer
{
public:
    T* pObject;
};

class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 CombatBehaviorAvoidThreatBase  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorAvoidThreatBase
    : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    NiPointer<CombatPath> spPath;                                                   // +0x000
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>
        spInterruptedPath;                                                          // +0x008
};

// src: PC_PDB_2019 CombatBehaviorAvoidThreatCover  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorAvoidThreatCover : public CombatBehaviorAvoidThreatBase
{
public:
    void Enter();

    AITimer WaitTimer;                                                              // +0x010
};

// The time the step waits behind cover: the longer one when the actor still has to get there.
extern const float DAT_143723030;
extern const float DAT_143723048;

// src: PC_PDB_2019 0x1410e3900

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
        : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hHandle;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        spPointer.m_pObject = 0;
        if (arProxy.hHandle.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer.m_pObject;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }
    ~CombatHandlePtr()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    NiPointer<T> spPointer;
    T* pPointer;
};

static __forceinline CombatHandlePtrProxy<Actor> GetAttackerProxy()
{
    CombatController* pController = CombatBehaviorAccessors::GetCombatController();
    return CombatHandlePtrProxy<Actor>(pController->spCachedAttacker.m_pObject, pController->hAttacker);
}

void CombatBehaviorAvoidThreatCover::Enter()
{
    CombatHandlePtr<Actor> spattacker(GetAttackerProxy());
    Actor* pattacker = spattacker.pPointer;

    CombatCoverLocation* pCoverLocation = CombatCoverActorUtilities::GetCoverLocation(*pattacker);
    CombatBehaviorContextAvoidThreat& rContext = GetContext();
    if (rContext.spThreat.m_pObject && pCoverLocation)
    {
        NiPoint3 impactLocation = DAT_145c08da0;
        const NiPoint3 kThreatDirection = -pCoverLocation->CoverEdge.Normal;
        const float fThreatZAngle = FUN_141b8f780(&kThreatDirection);
        if (CombatUtilities::CalculateProjectileTrajectory(
                rContext.spThreat->ThreatLocation, rContext.spThreat->CachedLinearVelocity,
                rContext.spThreat->fGravity, pCoverLocation->CoverEdge.VertexArray[0],
                fThreatZAngle, impactLocation))
        {
            const bool bBlocked = pCoverLocation->CoverEdge.CheckLocationBlocked(impactLocation);
            if (bBlocked && rContext.spThreat->GetClassType() == FUN_1410ad5c0())
            {
                CombatBehaviorThread::GetCurrentThread()->Ascend();
                return;
            }
            if (bBlocked == (rContext.spThreat->GetClassType() == FUN_1410ad500()))
            {
                const bool bHiding = pattacker->State.IsHidingBehindCover();
                if (bHiding || CombatCoverActorUtilities::DodgeBehindCover(*pattacker))
                {
                    WaitTimer.Reset(bHiding ? DAT_143723048 : DAT_143723030);
                    return;
                }
            }
        }
    }
    CombatBehaviorAccessors::Fail();
}
}   // namespace f4m_1410e3900
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
