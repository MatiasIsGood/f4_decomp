// src/f4staging/f4blk_140880000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x140887fb0
namespace f4m_140887fb0 {
// src: PC_PDB_2019 0x140887fb0
// CombatBehaviorGrenadeFlushTarget::Enter
// Unit: Game/AI/Combat/CombatBehaviorRangedGrenade.cpp (CombatBehaviorRangedGrenade.obj)
//
// Entering the behaviour that throws a grenade to flush a target out of cover.  It is worth a
// grenade only while the target is obstructed, the last throw is old enough, the target was seen
// recently, that sighting is newer than the last throw, and the group's blackboard says the last
// group grenade is old enough.  Then the attacker throws, if it can throw at all and its aim
// controller agrees about the range and the explosion radius.  A behaviour that does not get its
// throw started fails and the thread ascends.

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

    T* m_pObject;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
};

// src: PC_PDB_2019 BGSEquipIndex  (game/extra/bgsobjectinstance.h)
class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    bool CanThrow(BGSEquipIndex aEquipIndex) const;
};

// The current AI time, published once per AI update.
extern const float DAT_145ac7a08;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
// A moment in game time, compared against the current time the AI update publishes.
class AITimeStamp
{
public:
    AITimeStamp() { }
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) { }

    // src: PC_PDB_2019 0x14002a890
    float ElapsedTime() const { return DAT_145ac7a08 - fTimeStamp; }

    float fTimeStamp;
};

inline bool operator>(AITimeStamp aLeft, AITimeStamp aRight)
{
    return aLeft.fTimeStamp > aRight.fTimeStamp;
}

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

class HandleManager;

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

class CombatUnreachableTarget;
class CombatController;

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    AITimeStamp GetTargetLastSeenTime() const { return fTargetLastSeenTimeStamp; }

    uint64_t UnreachableTargetArray[3];             // +0x000
    CombatController* pCombatController;            // +0x018
    bool bTargetDetected;                           // +0x020
    bool bTargetLost;                               // +0x021
    bool bTargetKnown;                              // +0x022
    bool bTargetSuspected;                          // +0x023
    bool bTargetInvestigated;                       // +0x024
    bool bTargetConfirmed;                          // +0x025
    bool bTargetLOS;                                // +0x026
    bool bTarget360LOS;                             // +0x027
    bool bTargetObstructed;                         // +0x028
    uint32_t eTargetLOSLocation;                    // +0x02c
    float TargetLastSeenLocation[3];                // +0x030
    float TargetLastVisibleLocation[3];             // +0x03c
    AITimeStamp fTargetLastSeenTimeStamp;           // +0x048
    AITimeStamp fTargetLastDetectedTimeStamp;       // +0x04c
};

template <class T>
class CombatBlackboardKey
{
public:
    uint64_t unk000;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    uint64_t Map[6];                                // +0x000
    uint64_t Stack[2];                              // +0x030
    uint64_t Lock;                                  // +0x040
    unsigned int uiFlags;                           // +0x048
};

// The key the grenade behaviours share for the time the group last threw one.
extern const CombatBlackboardKey<AITimeStamp> DAT_145a5c920;

// src: PC_PDB_2019 CombatGroup  (game/ai/combat/combatgroup.h)
class CombatGroup
{
public:
    uint64_t unk000[15];                            // +0x000
    CombatBlackboard* pCombatBlackboard;            // +0x078
};

class CombatInventory;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                        // +0x000
    CombatGroup* pCombatGroup;                      // +0x040
    CombatState* pCombatState;                      // +0x048
    CombatInventory* pCombatInventory;              // +0x050
    CombatBlackboard* pCombatBlackboard;            // +0x058
    CombatBehaviorController* pBehaviorController;  // +0x060
    ActorHandle hAttacker;                          // +0x068
    ActorHandle hTarget;                            // +0x06c
    ActorHandle hLastTarget;                        // +0x070
    uint32_t eCurrentStance;                        // +0x074
    uint64_t unk078[31];                            // +0x078
    unsigned int uiCacheCount;                      // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;              // +0x178
    NiPointer<Actor> spCachedTarget;                // +0x180
    bool bFirstUpdate;                              // +0x188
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

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    T iFlags;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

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
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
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

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
    static CombatBlackboard* GetCombatBlackboard()
    {
        return GetCombatController()->pCombatGroup->pCombatBlackboard;
    }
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

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public NiRefObject
{
public:
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual bool CheckExplosionRadius(float afRadius);

    bool CheckRange();
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    uint64_t spInstanceData;
};

template <class T>
class CombatBehaviorContext
{
};

template <class T, class TEvent>
class CombatBehaviorEventSink
{
};

class CombatSuppressiveFireRequest;

// src: PC_PDB_2019 CombatBehaviorContextGrenade  (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorContextGrenade :
    public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>
{
public:
    bool StartThrow();

    AITimeStamp GetLastThrowTime() const { return fLastThrowTimeStamp; }

    NiPointer<CombatProjectileAimController> spAimController;           // +0x08
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                           // +0x10
    BGSEquipIndex EquipIndex;                                           // +0x20
    float fExplosionRadius;                                             // +0x24
    AITimeStamp fLastThrowTimeStamp;                                    // +0x28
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

// src: PC_PDB_2019 CombatBehaviorGrenadeThrow  (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorGrenadeThrow : public CombatBehaviorContextAction<CombatBehaviorContextGrenade>
{
};

// src: PC_PDB_2019 CombatBehaviorGrenadeFlushTarget
// (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorGrenadeFlushTarget : public CombatBehaviorGrenadeThrow
{
public:
    void Enter();
};

// How long the behaviour waits between flushing throws, how fresh the sighting must be, how old
// the group's last grenade must be, and the radius the aim controller checks.
extern const float DAT_14371e608;
extern const float DAT_14371e5f0;
extern const float DAT_14371e620;
extern const float DAT_14371e4b8;

// src: PC_PDB_2019 0x140887fb0
void CombatBehaviorGrenadeFlushTarget::Enter()
{
    bool bThrowing = false;
    CombatBehaviorContextGrenade& rContext = GetContext();
    const CombatState* const pCombatState = CombatBehaviorAccessors::GetCombatState();

    if (pCombatState->bTargetObstructed
        && rContext.GetLastThrowTime().ElapsedTime() > DAT_14371e608
        && pCombatState->GetTargetLastSeenTime().ElapsedTime() < DAT_14371e5f0
        && pCombatState->GetTargetLastSeenTime() > rContext.GetLastThrowTime())
    {
        const float fGroupThrowDelay = DAT_14371e620;
        if (CombatBehaviorAccessors::GetCombatBlackboard()
                ->GetValue<AITimeStamp>(DAT_145a5c920).ElapsedTime() >= fGroupThrowDelay)
        {
            CombatActorPtr spattacker;
            Actor* pHeldAttacker;
            Actor* pattacker;
            {
                const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
                CombatActorRef kAttacker;
                kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
                kAttacker.hActor = kAttacker.pActor ? DAT_1438cce04 : hController;
                pHeldAttacker = 0;
                spattacker.spActor.m_pObject = 0;
                pattacker = kAttacker.pActor;
                if (kAttacker.hActor.iBits)
                {
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                        kAttacker.hActor, spattacker.spActor);
                    pHeldAttacker = spattacker.spActor.m_pObject;
                    pattacker = pHeldAttacker;
                    spattacker.pActor = pattacker;
                }
                else
                {
                    spattacker.pActor = pattacker;
                }
            }

            if (pattacker->CanThrow(rContext.EquipIndex)
                && (!rContext.spAimController.m_pObject
                    || rContext.spAimController.m_pObject->CheckRange())
                && (!rContext.spAimController.m_pObject
                    || rContext.spAimController.m_pObject->CheckExplosionRadius(DAT_14371e4b8)))
                bThrowing = rContext.StartThrow();

            if (pHeldAttacker)
                pHeldAttacker->DecRefCount();
        }
    }

    if (!bThrowing)
        CombatBehaviorAccessors::Fail();
}
}   // namespace f4m_140887fb0
