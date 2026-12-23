// src/f4staging/f4blk_140880000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"

// @f4 0x140887340
namespace f4m_140887340 {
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

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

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
    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp
class AITimeStamp
{
public:
    AITimeStamp() {}
    explicit AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) {}

    float fTimeStamp;
};

// src: PC_PDB_2019 CombatBlackboardKey<T>
template <class T>
class CombatBlackboardKey
{
public:
    uint64_t unk00;
};

// src: PC_PDB_2019 CombatBlackboard
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

class CombatGroup
{
public:
    uint8_t unk00[0x78];
    CombatBlackboard* pBlackboard;  // +0x78
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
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
    class CombatAimController* pActiveAimController;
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


// src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

class TESObjectWEAP;
template <class T>
class BGSObjectInstanceT
{
public:
    T* pObject;
    void* spInstanceData;  // BSTSmartPointer<TBO_InstanceData>, not used here
};

namespace ActionInput
{
    // src: PC_PDB_2019 ActionInput::Data (layout reasoned: built from the equip index it is given)
    struct Data
    {
        Data(const BGSEquipIndex& aEquipIndex) : EquipIndex(aEquipIndex) {}
        BGSEquipIndex EquipIndex;
    };
}

class CombatAnimation
{
public:
    // src: reasoned name (the grenade throw animation)
    enum ANIM : int
    {
        kThrowGrenade = 0x14
    };
    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
};

class CombatProjectileAimController : public NiRefObject
{
public:
    void StartFiring();
};

class CombatDialogueManager
{
public:
    bool StartDialogue(CombatController* apController, int aiType, int aiTopic, bool abInterrupt, float afTimer) const;
};

extern CombatDialogueManager* DAT_145a5c978;  // the combat dialogue manager
// When a grenade was last thrown by the group.
extern const CombatBlackboardKey<AITimeStamp> DAT_145a5c920;

template <class T>
class CombatBehaviorContext
{
};

class CombatSuppressiveFireRequest;
template <class T, class TEvent>
class CombatBehaviorEventSink
{
public:
    virtual ~CombatBehaviorEventSink();
};

// src: PC_PDB_2019 CombatBehaviorContextGrenade
class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>
{
public:
    bool StartThrow();

    NiPointer<CombatProjectileAimController> spAimController;  // +0x08
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                 // +0x10
    BGSEquipIndex EquipIndex;                                 // +0x20
    float fExplosionRadius;                                   // +0x24
    AITimeStamp fLastThrowTimeStamp;                          // +0x28
};

// src: PC_PDB_2019 0x140887340
bool CombatBehaviorContextGrenade::StartThrow()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    const bool bThrown = CombatAnimation::Execute(spattacker, CombatAnimation::kThrowGrenade, EquipIndex);
    if (bThrown && spAimController) {
        spAimController->StartFiring();
        fLastThrowTimeStamp = AITimeStamp(DAT_145ac7a08);
        DAT_145a5c978->StartDialogue(DAT_146a8c8f0->pController->pCombatController, 3, 35, false, -1.0f);
        DAT_146a8c8f0->pController->pCombatController->pCombatGroup->pBlackboard->Set<AITimeStamp>(DAT_145a5c920,
            AITimeStamp(DAT_145ac7a08));
    }
    return bThrown;
}
}   // namespace f4m_140887340

// @f4 0x140887850
namespace f4m_140887850 {
class Actor;
class TESObjectREFR;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  void reset() {
    if (m_pObject) {
      NiPointer<T> previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  NiPointer &operator=(T *apObject) {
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
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
class Actor : public TESObjectREFR {
public:
  bool CanThrow(BGSEquipIndex) const;
};
extern const ActorHandle DAT_1438cce04;
// @f4-second-body 0x140023870
template <>
inline bool
BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor)
      : pDirect(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatState {
public:
  char targetState[0x22];
  bool bCanAttack;
  const NiPoint3 &GetTargetLocation() const;
};
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char behaviorOwnership[0x18];
  ActorHandle hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() const {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatSuppressiveFireBehavior {
public:
  void StartedSuppression();
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class A, class B> unsigned Add(A, B);
};
class CombatSuppressiveFireRequest {
public:
  BSTArray<BSTTuple<float, CombatController *>, BSTArrayHeapAllocator>
      SuppressorArray;
  Actor *pActor;
  NiPoint3 ActorLocation, ThreatLocation;
  float fActorThreatAngle;
  void *spBehavior;
  unsigned eType, Flags;
  void AddSuppressor(float afScore,
                     CombatController *apSuppressorCombatController) {
    if (afScore > 0.0f)
      SuppressorArray.Add(afScore, apSuppressorCombatController);
  }
  bool GetFlag(unsigned bit) const {
    return (static_cast<unsigned char>(Flags >> bit) & 1) != 0;
  }
  float CalculateSuppressorScore(Actor *, const NiPoint3 &) const;
  const NiPointer<CombatSuppressiveFireBehavior> &
  CreateSuppressiveFireBehavior(Actor *);
};
class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual bool CheckAim(float);
  bool CheckRange();
  char projectileAimState[0x80 - sizeof(void *)];
  NiPoint3 TargetLocation;
};
struct BGSObjectInstance {
  TESBoundObject *pObject;
  TBO_InstanceData *pInstanceData;
};
class CombatBehaviorContextGrenade {
public:
  char contextBase[8];
  CombatProjectileAimController *spAimController;
  BGSObjectInstance Weapon;
  BGSEquipIndex EquipIndex;
  float fExplosionRadius, fLastThrowTimeStamp;
  bool CheckShouldThrow() const;
  bool StartThrow();
  void ProcessEvent(CombatSuppressiveFireRequest &);
};
extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChanceSelf;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressChance;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeSuppressScoreMult;
namespace BSRandom {
float Float0To1();
}
// src: PC_PDB_2019 0x140887850
void CombatBehaviorContextGrenade::ProcessEvent(
    CombatSuppressiveFireRequest &arRequest) {
  if (arRequest.GetFlag(29)) {
    ActorRef spattacker(GetCombatController()->Attacker());
    if (spattacker->CanThrow(EquipIndex) &&
        (!spAimController || spAimController->CheckRange()) &&
        (!spAimController ||
         spAimController->CheckAim(
             fCombatRangedGrenadeProjectileFiringArc.uValue.f)) &&
        StartThrow()) {
      Actor *suppressor;
      {
        ActorRef current(GetCombatController()->Attacker());
        suppressor = current.pActor;
      }
      arRequest.CreateSuppressiveFireBehavior(suppressor)->StartedSuppression();
    }
  } else {
    ActorRef spattacker(GetCombatController()->Attacker());
    float chance = arRequest.pActor == spattacker.pActor
                       ? fCombatRangedGrenadeSuppressChanceSelf.uValue.f
                       : fCombatRangedGrenadeSuppressChance.uValue.f;
    if (!(BSRandom::Float0To1() > chance) && !(arRequest.Flags & 0x80000000u) &&
        spattacker->CanThrow(EquipIndex) && CheckShouldThrow()) {
      CombatState *state = GetCombatController()->pCombatState;
      if (state->bCanAttack) {
        const NiPoint3 &target = spAimController
                                     ? spAimController->TargetLocation
                                     : state->GetTargetLocation();
        float score =
            arRequest.CalculateSuppressorScore(spattacker.pActor, target);
        score *= fCombatRangedGrenadeSuppressScoreMult.uValue.f;
        arRequest.AddSuppressor(score, GetCombatController());
      }
    }
  }
}
}   // namespace f4m_140887850

// @f4 0x140887ca0
namespace f4m_140887ca0 {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  T *operator->() const throw() { return ptr; }
  operator T *() const throw() { return ptr; }

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool IsStartingAttack(BGSEquipIndex aEquipIndex) const throw();
  bool CanThrow(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatState {
public:
  char state[0x22];
  bool bCanAttack;
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorStack {
  unsigned char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiSize;
};
struct BehaviorFrame {
  const void *node;
  unsigned stackOffset;
  unsigned state;
};
struct BehaviorFrames {
  CombatBehaviorStack stack;
  unsigned capacity;
  union {
    BehaviorFrame *heap;
    BehaviorFrame local[1];
  };
};
struct BehaviorCursor {
  BehaviorFrames *frames;
  unsigned index;
  unsigned depth;
};
class CombatBehaviorThread {
public:
  char stack[0x128];
  BehaviorCursor current;
  char pad[0x158 - 0x128 - sizeof(BehaviorCursor)];
  CombatBehaviorController *pController;
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
static inline CombatController *CurrentController() throw() {
  return DAT_146a8c8f0->pController->pCombatController;
}
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw() {
    BehaviorCursor current = DAT_146a8c8f0->current;
    BehaviorFrames *frames = current.frames;
    BehaviorFrame *entries =
        (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    return reinterpret_cast<T *>(frames->stack.pBuffer +
                                 entries[current.index].stackOffset);
  }
};

class CombatProjectileAimController {
public:
  virtual ~CombatProjectileAimController() throw();
  virtual void Slot01() throw();
  virtual void Slot02() throw();
  virtual void Slot03() throw();
  virtual void Slot04() throw();
  virtual void Slot05() throw();
  virtual void Slot06() throw();
  virtual void Slot07() throw();
  virtual void Slot08() throw();
  virtual void Slot09() throw();
  virtual bool CheckAim(float afArc) throw();
  bool CheckRange() throw();
};

class CombatBehaviorContextGrenade : public CombatBehaviorContext<CombatBehaviorContextGrenade> {
public:
  void *pad00;
  CombatProjectileAimController *pAimController;
  char pad10[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckShouldThrow() const throw();
  bool StartThrow() throw();
};
template <class Context> class CombatBehaviorContextAction {};

extern BGSEquipIndex DAT_1436e000c;
extern SettingT<GameSettingCollection> fCombatRangedGrenadeProjectileFiringArc;

class CombatBehaviorGrenadeThrow
    : public CombatBehaviorContextAction<CombatBehaviorContextGrenade> {
public:
  void Enter();
};

// src: PC_PDB_2019 0x140887ca0
void CombatBehaviorGrenadeThrow::Enter() {
  ActorRef spattacker(CurrentController()->Attacker());
  CombatBehaviorContextGrenade *context = CombatBehaviorContextGrenade::GetContext();
  if (spattacker.actor->IsStartingAttack(DAT_1436e000c) ||
      !spattacker.actor->CanThrow(context->EquipIndex) || !context->CheckShouldThrow() ||
      !CurrentController()->pCombatState->bCanAttack ||
      (context->pAimController && !context->pAimController->CheckRange()) ||
      (context->pAimController &&
       !context->pAimController->CheckAim(fCombatRangedGrenadeProjectileFiringArc.uValue.f)) ||
      !context->StartThrow()) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace f4m_140887ca0
