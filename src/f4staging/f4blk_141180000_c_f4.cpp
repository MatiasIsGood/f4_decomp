// src/f4staging/f4blk_141180000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "OBJ_REFR.h"
#include "ActorState.h"
#include <float.h>
#include "Setting.h"
#include "NiPoint3.h"

// @f4 0x14118c030
namespace f4m_14118c030 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}
    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            DeleteSelf();
    }

    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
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
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    const NiPoint3& GetPosition() const { return data.Location; }

    uint8_t unk30[0x90];  // the event sink and holder bases, not modelled here
    OBJ_REFR data;        // +0xc0
    uint8_t unkF0[0x20];
};
// src: PC_PDB_2019 ActorStance
class ActorStance
{
public:
    unsigned char ucStance;
    unsigned char ucStanceModifier;
    bool bMirrored;

    ActorStance() {}
    ActorStance(unsigned char aucStance, const ActorStance& arStance) : ucStance(aucStance), ucStanceModifier(arStance.ucStanceModifier), bMirrored(arStance.bMirrored) {}
};

// src: PC_PDB_2019 MagicTarget (its members are not used here)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pPostCheckDispelList;
    bool bUnk10;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool CanSneak() const;
    ActorStance GetFullStance() const;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    operator T*() const { return pPointer; }
    T* operator->() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N]; // inline element storage
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key                                       key_type;
    typedef Value                                     value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy                                hash_policy_type;
    typedef Allocator                                 allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type   key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;      // 04
    unsigned int uiFree;      // 08
    unsigned int uiLastFree;  // 0C
    entry_type*  pTerminator; // 10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    typename Traits::entry_type* pTable;  // 20

};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key   key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned uiRegisteredEvents;
    unsigned uiModifiedCount;
};

enum COMBAT_STANCE : int;
// The AI clock the timers are stamped from (a static member of AITimer; not in the shared symbol map).
extern float DAT_145ac7a08;

// src: PC_PDB_2019 AITimer
class AITimer
{
public:
    AITimer() {}
    AITimer(float afTargetTime) : fStartTime(DAT_145ac7a08), fTargetTime(afTargetTime) {}

    bool IsDone() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }
    void Start(float afTargetTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};



class BGSSaveGameBuffer;

// src: reasoned names (the flags this behavior reads); the rest of the layout is unknown
class CombatState
{
public:
    uint8_t unk00[0x21];
    uint8_t unk21[6];
    bool bUnk27;               // +0x27, meaning unknown
};

// src: PC_PDB_2019 CombatAimController (virtual slots after SaveGame are unnamed in the symbols)
class CombatAimController : public NiRefObject
{
public:
    virtual void Unk02();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual bool CheckStance(const ActorStance& arStance, const NiPoint3& arLocation);  // +0x38 (reasoned name)
    virtual void Unk08();
    virtual void Unk09();

    bool QFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }

    uint8_t unk10[0x24];
    unsigned int uiFlags;  // +0x34
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    class CombatGroup* pCombatGroup;
    CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
};

class CombatBehaviorThread;
class CombatBehaviorController
{
public:
    BSTHashMap<BSFixedString, class CombatBehaviorResource*> ResourceMap;
    BSTArray<CombatBehaviorThread*> ThreadArray;
    BSTArray<CombatBehaviorThread*> CurrentThreadStack;
    CombatBehaviorThread* pDefaultThread;
    CombatController* pCombatController;
};

class CombatBehaviorStack
{
public:
    char* pBuffer;  // name inferred
    unsigned uiCapacity;  // name inferred from buffer growth
    unsigned uiUsed;  // name inferred from stack allocation
};

template <class T, class U>
struct BSTTuple
{
    T first;
    U second;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;  // src: PC_PDB_2019 (CombatFlagsT<__int64>)
};

class CombatBehaviorThread
{
public:
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;  // name inferred
        unsigned int uiStackPosition;   // name inferred
    };
    enum STATUS : int;
    enum STATE : int;

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;
    BSTSmallArray<BSTTuple<const class CombatBehaviorTreeNode*, unsigned>, 16> StackFrameArray;
    unsigned uiStackPosition;
    ObjectPtr ContextPtr;
    const CombatBehaviorTreeNode* pCurrentNode;
    const CombatBehaviorTreeNode* pPreviousNode;
    STATUS eStatus;
    STATE eState;
    CombatFlagsT<int> Flags;
    unsigned uiThreadID;
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


// CombatController's stance change, under the placeholder name the pack resolves by address.
void FUN_14089ed40(CombatController* apController, int aiStance);

class CombatUtilities
{
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR* apRefA, const TESObjectREFR* apRefB);
};


struct CheckDistanceProxy
{
    CheckDistanceProxy(float afDistSq, float afExtents) : fDistSq(afDistSq), fExtents(afExtents) {}
    bool operator>(float afDist) const { float f = fExtents + afDist; return fDistSq > f * f; }
    float fDistSq;
    float fExtents;
};
inline CheckDistanceProxy CheckDist(const TESObjectREFR* a, const TESObjectREFR* b)
{
    return CheckDistanceProxy(
        CombatUtilities::CalculateDistanceSquared(a, b),
        CombatUtilities::GetAttackerTargetExtents(a, b));
}
extern const float DAT_142c4b1f4;

class CombatAIFormulas
{
public:
    static float CalcCrouchTime(Actor* apActor);
};

class CombatBehaviorContextBase;
template <class TContext, class TBase>
class CombatBehaviorStaticBlackboardBase;

// A value kept in a behavior context's blackboard at a fixed offset.  src: PC_PDB_2019 (class name)
template <class TBase, class T>
class CombatStaticBlackboardMember
{
public:
    template <class TContext>
    T& Get(TContext* apContext) const { return *reinterpret_cast<T*>(uiOffset + reinterpret_cast<char*>(apContext)); }

    unsigned int uiOffset;
};

class CombatBehaviorContextRangedMovement;
// When the actor may crouch again.
extern unsigned int DAT_145ad9e48;
class CombatBehaviorCrouch;
extern char* FUN_141194d00(CombatBehaviorCrouch* apBehavior);

class CombatBehaviorAction;
template <class TContext, class TParent>
class CombatBehaviorContextChild
{
public:
    TContext* GetContext() const;
};

template <class TContext>
class CombatBehaviorContextAction : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// The minimum distance to the target, beyond the pair's extents, for crouching.
extern SettingT<GameSettingCollection> fCombatCrouchMinTargetDistance;

// src: PC_PDB_2019 CombatBehaviorCrouch
class CombatBehaviorCrouch : public CombatBehaviorContextAction<CombatBehaviorContextRangedMovement>
{
public:
    void Enter();

    AITimer CrouchTimer;  // +0x00
};

// src: PC_PDB_2019 0x14118c030
void CombatBehaviorCrouch::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    if (spattacker->CanSneak()) {
        CombatController* pController = DAT_146a8c8f0->pController->pCombatController;
        if (pController->pCombatState->bUnk27) {
            if (spattacker->nStance == 1 || reinterpret_cast<AITimer*>(FUN_141194d00(this) + DAT_145ad9e48)->IsDone()) {
                CombatHandlePtr<Actor> sptarget(pController->GetTarget());
                const float fMinDistance = fCombatCrouchMinTargetDistance.uValue.f;
                if (CheckDist(spattacker, sptarget) > fMinDistance) {
                    CombatAimController* pAimController = pController->pActiveAimController;
                    if (pAimController && pAimController->QFlag(7) && !pAimController->QFlag(5)) {
                        ActorStance crouchStance(1, spattacker->GetFullStance());
                        if (pAimController->CheckStance(crouchStance, spattacker->GetPosition())) {
                            FUN_14089ed40(pController, 2);
                            CrouchTimer.Start(CombatAIFormulas::CalcCrouchTime(spattacker));
                        }
                    }
                }
            }
        }
    }
    if (CrouchTimer.fTargetTime <= DAT_142c4b1f4) {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_14118c030

// @f4 0x14118c740
namespace f4m_14118c740 {
// src: PC_PDB_2019 0x14118c740
// CombatBehaviorMaintainOptimalRange::Update
// Unit: Game/AI/Combat/CombatBehaviorRangedMovement.cpp (CombatBehaviorRangedMovement.obj)
//
// One step of the maintain-optimal-range behaviour: the running path is updated first.  A changed
// target or a failed path ends the step.  A path that is no longer searching or moving is kept only
// while the attacker is inside the optimal range, otherwise the behaviour fails; when it is kept the
// check timer is re-armed.  While the path is searching or moving, and the check timer is up, the
// attacker is checked against the path destination: out of the stop range or off the path angle
// stops the path, a target that has moved far enough has the path rebuilt.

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

    // src: PC_PDB_2019 0x1400118f0
    __forceinline void DecRefCount()
    {
        if (static_cast<unsigned int>(
                _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) == 0)
            DeleteThis();
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    __forceinline void DecRefCount()
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
            DeleteThis();
    }

    // Release this object and take the actor another holder still has: the holder is read again
    // because the object may have been deleted while it was held.
    template <class T, class S>
    __forceinline void DecRefCountThen(T*& arpOut, S& arSource)
    {
        if ((static_cast<unsigned int>(
                 _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount))) &
             0x3ff) == 0)
        {
            DeleteThis();
            arpOut = arSource.spActor.m_pObject;
        }
        else
        {
            arpOut = arSource.spActor.m_pObject;
        }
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
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            T* const pOldObject = m_pObject;
            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(const NiPointer&);
};


// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.  The bound an unarmed
// timer's target time sits at is the same -FLT_MAX the timer's constructor writes.
extern float DAT_145ac7a08;
extern const float DAT_142c4b1f4;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    AITimeStamp() { }
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) { }

    float ElapsedTime() const { return DAT_145ac7a08 - fTimeStamp; }

    float fTimeStamp;
};

class AITimer
{
public:
    bool IsRunning() const { return fTargetTime > DAT_142c4b1f4; }
    float ElapsedTime() const { return DAT_145ac7a08 - fStartTime; }
    bool Elapsed() const { return DAT_145ac7a08 - fStartTime >= fTargetTime; }

    void Reset(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;
    float fTargetTime;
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
    NiPoint3 Position;                   // +0x0d0
    unsigned int unk0dc;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    enum GUN_STATE
    {
        GUN_STATE_FIRING = 4
    };

    bool IsHidingBehindCover() const;        // 0x1408986d0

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

// src: PC_PDB_2019 BGSEquipIndex  (game/bgsequipindex.h)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// The equip index an attack from cover is started with.  Its address is not in the shared symbol
// map, so it keeps its placeholder name.
extern const BGSEquipIndex DAT_1436e000c;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afConeAngle) const;    // 0x140dab700
    bool IsStartingAttack(BGSEquipIndex aEquipIndex) const;                     // 0x140e00b50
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
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;
class CombatBehaviorController;
class CombatState;
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};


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
    uint64_t unk040;
    CombatState* pCombatState;                       // +0x048
    uint64_t unk050;
    uint64_t unk058;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int unk074;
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
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};


class CombatBehaviorController;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    unsigned char unk000[0x158];
    CombatBehaviorController* pController;                                          // +0x158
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
    CombatActorRef(Actor* apActor, const ActorHandle& arhContext)
        : pActor(apActor), hActor(apActor ? DAT_1438cce04 : arhContext)
    {
    }

    Actor* pActor;
    ActorHandle hActor;
};

// The holder of an actor a behaviour step only hands on: the smart pointer that keeps a resolved
// actor alive, and the pointer that is written for the length of the step and never read back.
struct CombatActorPtrHeld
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

    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }

    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    static ActorHandle GetTargetHandle() { return GetCombatController()->hTarget; }

    static Actor* GetCachedTarget() { return GetCombatController()->spCachedTarget.m_pObject; }

    __forceinline static void GetAttacker(CombatActorPtrHeld& arAttacker, Actor*& arpResolved, Actor*& arpAttacker)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        arAttacker.spActor.m_pObject = 0;
        arpResolved = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            Actor* const pResolved = arAttacker.spActor.m_pObject;
            arpResolved = pResolved;
            arpAttacker = pResolved;
            arAttacker.pActor = pResolved;
            return;
        }
        arpAttacker = kRef.pActor;
        arAttacker.pActor = kRef.pActor;
    }

    __forceinline static Actor* GetTarget(CombatActorPtrHeld& arTarget, Actor*& arpResolved)
    {
        const ActorHandle hController = GetTargetHandle();
        const CombatActorRef kRef(GetCachedTarget(), hController);
        Actor* pTarget = kRef.pActor;
        arTarget.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arTarget.spActor);
            arpResolved = arTarget.spActor.m_pObject;
            pTarget = arpResolved;
            arTarget.pActor = arpResolved;
        }
        else
        {
            arTarget.pActor = pTarget;
        }
        return pTarget;
    }

    // The resolve of the attacker the attack timer is armed for: the holder is released by the
    // step's own tail, so this one does not publish it.
    __forceinline static Actor* GetAttackerForAttackTime(CombatActorPtrHeld& arAttacker,
                                                         Actor*& arpResolved)
    {
        const ActorHandle hController = GetAttackerHandle();
        const CombatActorRef kRef(GetCachedAttacker(), hController);
        Actor* pAttacker = kRef.pActor;
        arAttacker.spActor.m_pObject = 0;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, arAttacker.spActor);
            arpResolved = arAttacker.spActor.m_pObject;
            pAttacker = arpResolved;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail();

    static void Ascend() { CombatBehaviorThread::GetCurrentThread()->Ascend(); }
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;    // 0x14108d640
};

struct NiPoint2
{
    float x;
    float y;
};

// src: PC_PDB_2019 CombatRange  (game/ai/combat/combatdefs.h)
class CombatRange
{
public:
    CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) { }

    float fMinRange;
    float fMaxRange;
};

float AngleBetween2D(const NiPoint2& arActor, const NiPoint2& arDestination, const NiPoint2& arTarget);   // 0x1410b8640

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);  // 0x1410b6b10
    static bool CheckMovementAngle(float afMovementAngle, float afMaxAngle);                        // 0x1410b8770
};

class CombatAIFormulas
{
public:
    static void CalcOptimalRanges(Actor* apActor, const NiPoint3& arLocation, CombatRange& arRange);  // 0x141241570
};

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();        // 0x142488da0
    ~BSPathingLocation();       // 0x1424891c0

    NiPoint3 Location;
    unsigned char unk00c[0x24];
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();
    virtual void Unk_008();
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    virtual bool GetPathDistance(float& arfDistance) const;

    void Stop();                                        // 0x1411d9300

    ActorHandle hActor;                                 // +0x10
    unsigned int eState;                                // +0x14
};

enum COMBAT_PATH_STATE
{
    COMBAT_PATH_STATE_FAILED = 6
};

extern const float DAT_145ad9de8;
extern const float DAT_145ad9e68;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeDelayTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultForward;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeStopMultBackward;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxForwardAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeMaxBackwardAngle;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathForwardDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathTime;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeRepathMinDistance;
extern SettingT<GameSettingCollection> fCombatMaintainOptimalRangeCheckPathTime;

class CombatBehavior
{
protected:
    bool CheckTargetChanged();      // 0x1410bf000
};

class CombatBehaviorContextRangedMovement;

// src: PC_PDB_2019 CombatBehaviorMaintainOptimalRange  (game/ai/combat/combatbehaviorrangedmovement.h)
class CombatBehaviorMaintainOptimalRange : public CombatBehavior
{
public:
    void Update();

    NiPointer<CombatPath> spPath;       // +0x00
    AITimer CheckPathTimer;             // +0x08
    NiPoint3 TargetLocation;            // +0x10

protected:
    bool CreatePath();                  // 0x14118cd50
};

// The context's base address, and the offset its timer sits at from there.
extern char* FUN_141194d00(CombatBehaviorMaintainOptimalRange* apBehavior);
extern unsigned int DAT_145ad9e60;

// src: PC_PDB_2019 0x14118c740
void CombatBehaviorMaintainOptimalRange::Update()
{
    spPath->Update();

    if (CheckTargetChanged())
    {
        CombatBehaviorAccessors::Ascend();
    }
    else if (spPath->eState == COMBAT_PATH_STATE_FAILED)
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
    const CombatPath* __restrict pPath = spPath.m_pObject;
    if (pPath->eState - 1 > 3)
    {
        CombatActorPtrHeld spattacker;
        Actor* pResolvedAttacker;
        Actor* pattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, pattacker);

        NiPoint3 targetLocation;
        CombatRange optimalRange;
        if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(targetLocation))
            CombatAIFormulas::CalcOptimalRanges(pattacker, targetLocation, optimalRange);

        bool bFailed = false;
        if (optimalRange.fMaxRange > 0.0f)
        {
            const float fDistance = CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation);
            if (!(fDistance >= optimalRange.fMinRange * optimalRange.fMinRange) ||
                fDistance > optimalRange.fMaxRange * optimalRange.fMaxRange)
                bFailed = true;
        }

        if (bFailed)
        {
            CombatBehaviorAccessors::Fail();
        }
        else
        {
            AITimer timer;
            timer.fStartTime = DAT_145ac7a08;
            timer.fTargetTime = fCombatMaintainOptimalRangeDelayTime.uValue.f;
            *reinterpret_cast<AITimer*>(FUN_141194d00(this) + DAT_145ad9e60) = timer;
            CombatBehaviorAccessors::Ascend();
        }

        if (pResolvedAttacker)
            pResolvedAttacker->DecRefCount();
    }
    else if (CheckPathTimer.Elapsed())
    {
        CombatController* const pCombatController = CombatBehaviorAccessors::GetCombatController();
        BSPathingLocation destination;
        NiPoint3 targetLocation;

        if (spPath->GetPathDestination(destination) &&
            pCombatController->pCombatState->GetTargetLastSuspectedLocation(targetLocation))
        {
            CombatActorPtrHeld spattacker;
            Actor* pResolvedAttacker;
            Actor* pattacker;
        CombatBehaviorAccessors::GetAttacker(spattacker, pResolvedAttacker, pattacker);

            const float fAngle = AngleBetween2D(
                *reinterpret_cast<const NiPoint2*>(&pattacker->Position),
                *reinterpret_cast<const NiPoint2*>(&destination.Location),
                *reinterpret_cast<const NiPoint2*>(&targetLocation));
            const bool bForward = DAT_145ad9e68 >= fAngle;

            CombatRange optimalRange;
            CombatAIFormulas::CalcOptimalRanges(pattacker, targetLocation, optimalRange);

            float fMaxAngle;
            if (bForward)
            {
                const float fStop = (optimalRange.fMaxRange - optimalRange.fMinRange) *
                                        fCombatMaintainOptimalRangeStopMultForward.uValue.f +
                                    optimalRange.fMinRange;
                if (!(CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation) >= fStop * fStop))
                {
                    spPath->Stop();
                    goto release;
                }
                fMaxAngle = fCombatMaintainOptimalRangeMaxForwardAngle.uValue.f;
            }
            else
            {
                const float fStop = (optimalRange.fMaxRange - optimalRange.fMinRange) *
                                        fCombatMaintainOptimalRangeStopMultBackward.uValue.f +
                                    optimalRange.fMinRange;
                if (CombatUtilities::CalculateDistanceSquared(pattacker, targetLocation) > fStop * fStop)
                {
                    spPath->Stop();
                    goto release;
                }
                fMaxAngle = fCombatMaintainOptimalRangeMaxBackwardAngle.uValue.f;
            }

            fMaxAngle *= DAT_145ad9de8;
            if (!CombatUtilities::CheckMovementAngle(fAngle, fMaxAngle))
            {
                if (!bForward || !CreatePath())
                    spPath->Stop();
            }
            else if (bForward)
            {
                const float fDeltaX = TargetLocation.x - targetLocation.x;
                const float fDeltaY = TargetLocation.y - targetLocation.y;
                const float fDeltaZ = TargetLocation.z - targetLocation.z;
                if (fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ >
                    fCombatMaintainOptimalRangeRepathForwardDistance.uValue.f *
                        fCombatMaintainOptimalRangeRepathForwardDistance.uValue.f)
                {
                    if (DAT_145ac7a08 - CheckPathTimer.fStartTime >=
                        fCombatMaintainOptimalRangeRepathTime.uValue.f)
                    {
                        CreatePath();
                    }
                    else
                    {
                        const float fMinDistance = fCombatMaintainOptimalRangeRepathMinDistance.uValue.f;
                        if (!(CombatUtilities::CalculateDistanceSquared(pattacker, destination.Location) >=
                              fMinDistance * fMinDistance))
                            CreatePath();
                    }
                }
            }

release:
            if (pResolvedAttacker)
                pResolvedAttacker->DecRefCount();
        }

        CheckPathTimer.fTargetTime = fCombatMaintainOptimalRangeCheckPathTime.uValue.f + DAT_145ac7a08 -
                                     CheckPathTimer.fStartTime;
    }
    }
}
}   // namespace f4m_14118c740
