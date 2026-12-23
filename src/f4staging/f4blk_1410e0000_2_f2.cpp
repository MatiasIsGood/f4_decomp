// src/f4staging/f4blk_1410e0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1410e25d0
namespace f4m_1410e25d0 {
// src: PC_PDB_2019 0x1410e25d0
// CombatBehaviorDodgeThreat::Update
// Unit: Game/AI/Combat/CombatBehaviorAvoidThreat.cpp (CombatBehaviorAvoidThreat.obj)
//
// One step of the dodge: the step fails as soon as the attacker is incapacitated.  While a dodge
// path is running the step waits for it, fails when the path failed and drops the path once it is
// no longer moving the actor.  With no path left the step waits for the dodge animation to play
// out, and gives up as soon as the wait is over, the threat is gone, or the threat has stopped
// moving towards the actor.


// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    __forceinline void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    __forceinline unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if (uiCount == 0)
            DeleteThis();

        return uiCount;
    }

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

// src: PC_PDB_2019 BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>  (bscore/bstsmartpointer.h)
template <class T>
class BSTSmartPointer
{
public:
    T* pObject;
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 NiPoint3A  (gamebryo/corelibs/nimain/nipoint3.h)
// A point widened to a whole vector register: the vector unit loads and subtracts all four lanes.
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() { }
    NiPoint3A(const NiPoint3& arPoint) : NiPoint3(arPoint) { }

    __forceinline __m128 QValue() const { return _mm_load_ps(&x); }

    __forceinline NiPoint3A operator-(const NiPoint3A& arPoint) const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(QValue(), arPoint.QValue()));
        return kResult;
    }

    __forceinline float Dot(const NiPoint3& arPoint) const
    {
        const __m128 vValue = QValue();
        return _mm_cvtss_f32(vValue) * arPoint.x +
               _mm_cvtss_f32(_mm_shuffle_ps(vValue, vValue, 0x55)) * arPoint.y +
               _mm_cvtss_f32(_mm_shuffle_ps(vValue, vValue, 0xaa)) * arPoint.z;
    }

private:
    NiPoint3A& operator=(const NiPoint3A&);
};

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
    static __declspec(noalias) bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arspOut);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 OBJ_REFR  (shared/tesforms/world/tesobjectrefr.h)
struct OBJ_REFR
{
    NiPoint3A Angle;                                            // +0x000
    NiPoint3A Location;                                         // +0x010
    void* pObjectReference;                                     // +0x020
};

// src: PC_PDB_2019 TESObjectREFR  (shared/tesforms/world/tesobjectrefr.h)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    std::aligned_storage<0x90, 8>::type REFRData;               // +0x030
    OBJ_REFR data;                                              // +0x0c0
};

// src: PC_PDB_2019 Actor  (game/ai/actor.h)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 CombatObjectBase  (game/ai/combat/combatobject.h)
class CombatObjectBase : public NiRefObject
{
};

class CombatObject : public CombatObjectBase
{
};

// The time the combat AI is running on (AITimer::fTimer).
extern float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
class AITimer
{
public:
    __forceinline bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    __forceinline void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 CombatThreat  (game/ai/combat/combatthreatmap.h)
class CombatThreat : public CombatObject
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
    float fStartTimeStamp;                                      // +0x048
    float fEndTimeStamp;                                        // +0x04c
    int Flags;                                                  // +0x050
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hOwner;      // +0x054
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;     // +0x058
    NiPoint3 CachedLinearVelocity;                              // +0x05c
    AITimer CachedLinearVelocityTimer;                          // +0x068
};

class BSPathingLocation;
class BSPathingRequest;
class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        kStateFailed = 6
    };

    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;
    virtual bool CalculatePathLocation(float afDistance, NiPoint3& arLocation) const;
    virtual void Update();

    ActorHandle hActor;                                         // +0x010
    unsigned int eState;                                        // +0x014
    unsigned int eLastState;                                    // +0x018
    unsigned int eSpeed;                                        // +0x01c
    AITimer RetryTimer;                                         // +0x020
    AITimer WaitTimer;                                          // +0x028
    NiPointer<CombatPathController> spPathController;           // +0x030
    int Flags;                                                  // +0x038
};

class CombatUtilities
{
public:
    static bool IsTargetIncapacitated(Actor* apTarget);          // 0x1410b74a0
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

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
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

// The behaviour thread the step is running on.
class CombatBehaviorThreadPtr
{
public:
    __forceinline CombatBehaviorThreadPtr()
    {
        pThread = CombatBehaviorThread::GetCurrentThread();
    }

    CombatBehaviorThread* pThread;
};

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
    Actor* volatile pActor;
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

// src: PC_PDB_2019 CombatBehaviorContext<T>  (game/ai/combat/combatbehaviorcontext.h)
template <class TContext>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextAvoidThreat  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorContextAvoidThreat :
    public CombatBehaviorContext<CombatBehaviorContextAvoidThreat>
{
public:
    NiPointer<CombatThreat> spThreat;                                               // +0x000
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

class CombatAimController;

// src: PC_PDB_2019 CombatBehaviorAvoidThreatBase  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorAvoidThreatBase
    : public CombatBehaviorContextAction<CombatBehaviorContextAvoidThreat>
{
public:
    NiPointer<CombatPath> spPath;                                   // +0x000
    BSTSmartPointer<BSPathingRequest> spInterruptedPath;            // +0x008
};

// The time a dodge waits before it checks the threat again.
extern SettingT<GameSettingCollection> fCombatDodgeCheckThreatTime;

// src: PC_PDB_2019 CombatBehaviorDodgeThreat  (game/ai/combat/combatbehavioravoidthreat.h)
class CombatBehaviorDodgeThreat : public CombatBehaviorAvoidThreatBase
{
public:
    void Update();

    NiPointer<CombatAimController> spAimController;                 // +0x010
    AITimer WaitTimer;                                              // +0x018
    AITimer CheckThreatTimer;                                       // +0x020
};

// src: PC_PDB_2019 0x1410e25d0
void CombatBehaviorDodgeThreat::Update()
{
    CombatActorPtr spattacker;
    Actor* pAcquiredAttacker;
    Actor* pattacker;
    {
        const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
        CombatActorRef kAttacker;
        kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
        kAttacker.hActor = kAttacker.pActor ? DAT_1438cce04 : hController;
        pAcquiredAttacker = 0;
        spattacker.spActor.m_pObject = 0;
        pattacker = kAttacker.pActor;
        if (kAttacker.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kAttacker.hActor, spattacker.spActor);
            pAcquiredAttacker = spattacker.spActor.m_pObject;
            pattacker = pAcquiredAttacker;
            spattacker.pActor = pAcquiredAttacker;
        }
        else
        {
            spattacker.pActor = kAttacker.pActor;
        }
    }

    if (CombatUtilities::IsTargetIncapacitated(pattacker))
    {
        CombatBehaviorAccessors::Fail();
    }
    else if (spPath.m_pObject)
    {
        spPath->Update();
        if (spPath->eState == CombatPath::kStateFailed)
        {
            CombatBehaviorAccessors::Fail();
        }
        else
        {
            const CombatPath* __restrict pPath = spPath.m_pObject;
            if (pPath->eState - 1 > 3)
            {
                CheckThreatTimer.Reset(fCombatDodgeCheckThreatTime.uValue.f);
                spPath = 0;
            }
        }
    }
    else
    {
        const CombatBehaviorThreadPtr kThread;
        const CombatBehaviorContextAvoidThreat& rContext = *reinterpret_cast<
            CombatBehaviorContextAvoidThreat*>(kThread.pThread->ContextPtr.GetObject());

        if (WaitTimer.Elapsed() || rContext.spThreat.m_pObject == 0)
        {
            kThread.pThread->Ascend();
        }
        else if (CheckThreatTimer.Elapsed())
        {
            const CombatThreat* const pThreat = rContext.spThreat.m_pObject;
            if (pThreat->iThreatID == 0 ||
                (pattacker->data.Location - pThreat->ThreatLocation)
                        .Dot(pThreat->CachedLinearVelocity) < 0.0f)
            {
                kThread.pThread->Ascend();
            }

            CheckThreatTimer.Reset(fCombatDodgeCheckThreatTime.uValue.f);
        }
    }

    if (spattacker.spActor.m_pObject)
        spattacker.spActor.m_pObject->DecRefCount();
}
}   // namespace f4m_1410e25d0
