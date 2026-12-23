// src/f4staging/f4blk_140840000_6_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140846430
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140846430 {
#define BSTARRAY_SPECIAL_MEMBERS

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
class bhkCharacterController {
public:
  struct Methods {
    void *slots[74];
    void (*SetPositionPointer)(bhkCharacterController *, void *, bool);
  } *methods;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x158 - 0x30];
  char pCurrentProcess[8];
  bhkCharacterController *GetCharController() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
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
  explicit BSPointerHandle(unsigned bits = 0) { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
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
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
struct CombatController {
  char behaviorState[0x68];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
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

class CombatTargetLocation : public BSHandleRefObject {};
class CombatTargetSelectorPreferred : public BSHandleRefObject {};
struct AITimeStamp {
  float fStamp;
  AITimeStamp() : fStamp(-FLT_MAX) {}
};
template <class T, class Event> class CombatBehaviorEventSink {
public:
  CombatBehaviorEventSink();
};
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
class CombatBehaviorContextCloseMovement {
public:
  CombatBehaviorContextCloseMovement();
  char closeMovementState[0x10];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};
struct CombatProblematicTargets {
  BSTArray<unsigned> targets;
};

class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent> {
public:
  NiPointer<CombatTargetLocation> spChargeTargetLocation;
  ObjectHandle hMoveTarget;
  NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
  AITimeStamp AllowFlipDynamicObject;
  AITimeStamp AllowRecheckNearDynamicObject;
  AITimeStamp AllowAOEAttack;
  AITimeStamp AllowSideswipe;
  AITimeStamp AllowChargeRoar;
  AITimeStamp AllowDisengage;
  ObjectHandle hDynamicObjectThatTargetIsNear;
  float fTimeInCloseProximityToTarget;
  float fTimeNearTargetWithoutHitting;
  bool bKeepTryingToFlipThrow;
  CombatProblematicTargets ProblematicFlipThrowTargets;
  CombatBehaviorContextChargingMovement();
};

// src: PC_PDB_2019 0x140846430
CombatBehaviorContextChargingMovement::CombatBehaviorContextChargingMovement()
    : hMoveTarget(), hDynamicObjectThatTargetIsNear(), fTimeInCloseProximityToTarget(0.0f),
      fTimeNearTargetWithoutHitting(0.0f), bKeepTryingToFlipThrow(false) {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  if (spattacker.actor) {
    bhkCharacterController *pController = spattacker.actor->GetCharController();
    if (pController)
      pController->methods->SetPositionPointer(pController, spattacker.actor->pCurrentProcess, true);
  }
}
}   // namespace f4m_140846430
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140846590
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140846590 {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;
class CombatController;
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
    long DecRefCount()
    {
        long count = _InterlockedDecrement(&uiRefCount);
        if (!count)
            DeleteSelf();
        return count;
    }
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

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                    // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;              // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;   // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA; // +38
    signed char cNotifying;                              // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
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


class TESBoundObject;
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A uiUnknown00;                    // meaning unknown
    NiPoint3A uiUnknown10;                 // meaning unknown
    TESBoundObject* pUnknown20;         // meaning unknown
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pQueuedDispels;  // name inferred from DispelQueuedSpells
    unsigned char uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
};


class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;

class bhkNonSupportContactEvent;
class bhkCharacterController;
class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>
{
public:
    bhkCharacterController* GetCharController() const;
};
class NiObject;
class NiCloningProcess;
class NiRTTI;
class NiAVObject;
class NiUpdateData;
class bhkWorld;
class CFilter;
class bhkCharacterControllerCinfo;
class hkVector4f;
class hknpBody;
class hknpShape;
class hkTransformf;
template<class T> class BSScrapArray;

class bhkCharacterController
{
protected:
    virtual ~bhkCharacterController();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual NiObject* CreateClone(NiCloningProcess&);
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual bool IsEqual(NiObject*);
    virtual void ProcessClone(NiCloningProcess&);
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual const NiRTTI* GetStreamableRTTI() const;
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void SetSceneGraphObject(NiAVObject*);
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void CreateInstance(bhkWorld&);
    virtual void UnknownVirtual170();
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter);
    virtual void UnknownVirtual188();
    virtual void InitPhysicsSystemImpl(const bhkCharacterControllerCinfo&);
    virtual void GetPositionImpl(hkVector4f&, bool) const;
    virtual void SetPositionImpl(const hkVector4f&, bool, bool);
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual bool CheckPenetrationImpl();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void SetWorldImpl(bhkWorld*);
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual const hknpBody* GetBodyImpl() const;
    virtual bool SetShapeImpl(hknpShape*, const hkVector4f&);
    virtual void UnknownVirtual220();
    virtual bool GetCurrentCollisionsImpl(BSScrapArray<const hknpBody*>&);
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void RotateImpl(const hkTransformf&, bool);
public:
    virtual void SendEventOnNonSupportContactsImpl(BSTEventSink<bhkNonSupportContactEvent>& arSink, bool abEnable) = 0;

};
template <unsigned int IndexBits, unsigned int AgeBits>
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
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    unsigned int uiHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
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

// Holds the object of a CombatHandlePtrProxy alive while it is used (member names are guesses).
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

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};


// The heap block of a BSTArray that keeps up to N bytes of elements inside the array object.
// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t uiCapacity;
    union Data {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // inline element storage used before the array grows
    } kData;
};


template<class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T)*N> > {};

template<class Key, class Value>
struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator,
          unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::entry_type entry_type;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatBehaviorThread;
class CombatEventSource
{
    template<class, class> friend class CombatBehaviorEventSink;
protected:
    void Unregister(unsigned int, const class CombatPtr&);
private:
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;  // +00
    BSSpinLock Lock;                                                   // +30
    unsigned int uiRegisteredEvents;                                   // +38
    unsigned int uiModifiedCount;                                      // +3C
};

enum COMBAT_STANCE : int;
// A countdown measured on the AI clock (member names are guesses).
class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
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
struct CombatFlagsT
{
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


class CombatPtr
{
public:
    const void* pPointer;
    unsigned int uiOffset;
};


extern unsigned int DAT_145a594ec;
extern unsigned int DAT_145a594e4;
class CombatActorHitEvent;
class CombatMeleeAttackEvent;
template<class Event> unsigned int EventID();
template<> inline unsigned int EventID<const CombatActorHitEvent>() { return DAT_145a594e4; }
template<> inline unsigned int EventID<const CombatMeleeAttackEvent>() { return DAT_145a594ec; }

CombatPtr* FUN_1409b3c00(CombatPtr*, CombatBehaviorThread*, const void*);

template<class Owner, class Event>
class CombatBehaviorEventSink
{
public:
    ~CombatBehaviorEventSink()
    {
        CombatBehaviorThread* thread = DAT_146a8c8f0;
        Owner* context = static_cast<Owner*>(this);
        CombatEventSource* source = thread->pController->pCombatController;
        CombatPtr ptr;
        const CombatPtr& owner = *FUN_1409b3c00(&ptr, thread, context);
        source->Unregister(EventID<Event>(), owner);
    }
};

class CombatTargetLocation : public NiRefObject {};
class CombatTargetSelectorPreferred : public NiRefObject {};
class CombatTrackTargetAimController;
class CombatBehaviorContextCloseMovement
{
    NiPointer<CombatTrackTargetAimController> spAimController;
    NiPointer<CombatTargetLocation> spTargetLocation;
public:
    ~CombatBehaviorContextCloseMovement();
};

class AITimeStamp
{
    float fTimeStamp;
};

class CombatProblematicTargets
{
    class Target;
    BSTArray<Target> targets;
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatActorHitEvent>,
    public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement, const CombatMeleeAttackEvent>
{
    NiPointer<CombatTargetLocation> spChargeTargetLocation;
    BSPointerHandle<Actor> hMoveTarget;
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
    AITimeStamp AllowFlipDynamicObject;
    AITimeStamp AllowRecheckNearDynamicObject;
    AITimeStamp AllowAOEAttack;
    AITimeStamp AllowSideswipe;
    AITimeStamp AllowChargeRoar;
    AITimeStamp AllowDisengage;
    BSPointerHandle<TESObjectREFR> hDynamicObjectThatTargetIsNear;
    float fTimeInCloseProximityToTarget;
    float fTimeNearTargetWithoutHitting;
    bool bKeepTryingToFlipThrow;
    CombatProblematicTargets ProblematicFlipThrowTargets;
public:
    ~CombatBehaviorContextChargingMovement();
};

// src: PC_PDB_2019 0x140846590
CombatBehaviorContextChargingMovement::~CombatBehaviorContextChargingMovement()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        bhkCharacterController* controller = spattacker.pPointer->GetCharController();
        if (controller)
            controller->SendEventOnNonSupportContactsImpl(*spattacker.pPointer, false);
    }
}
}   // namespace f4m_140846590
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
