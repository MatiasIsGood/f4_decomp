// src/f4staging/f4blk_141160000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"

// @f4 0x14116f0f0
namespace f4m_14116f0f0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  long refCount;
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  bool FightsInWater() const throw();
  unsigned char GetTraversalFlags() const throw();
};
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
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
  T *operator->() const throw() { return m_pObject; }
  T *m_pObject;
};

template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &aRhs) { this->iBits = aRhs.iBits; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h) : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(source.handle, held);
      actor = held.m_pObject;
    } else {
      actor = source.direct;
    }
  }
  Actor *operator->() const { return actor; }
};

class CombatController {
public:
  char state[0x68];
  ActorHandle hAttacker;
  char updateState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char state[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;

class NiPoint3 {
public:
  NiPoint3(const NiPoint3 &aRhs) : x(aRhs.x), y(aRhs.y), z(aRhs.z) {}
  float x, y, z;
};
extern const NiPoint3 DAT_145c08da0;

template <class T> class CombatFlagsT {
public:
  CombatFlagsT(T aFlags) : Flags(aFlags) {}
  T Flags;
};

struct CombatPathParameters {
  char state[0xdc];
  unsigned char ucFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void vf2();
  virtual void vf3();
  virtual void vf4();
  virtual void vf5();
  virtual void vf6();
  virtual void Start() throw();
  virtual void vf7();
  virtual void vf8();
  virtual void vf9();
  virtual void vf10();
  virtual void vf11();
  virtual void vf12();
  virtual void vf13();
  virtual void vf14();
  virtual void vf15();
  virtual CombatPathParameters *GetParameters() throw();
};

class CombatPathingRequest {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  long refs;
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  static void Release(T *const &value) {
    unsigned int uiCount = _InterlockedDecrement(&value->refs);
    if (!uiCount)
      value->DeleteThis(1);
  }
  ~BSTSmartPointer() {
    if (ptr)
      Release(ptr);
  }
  T *ptr;
};
class CombatPathingGoalPolicyFindValidLocation {
public:
  CombatPathingGoalPolicyFindValidLocation(unsigned char aucTraversalFlags)
      : pSearch(0), Location(DAT_145c08da0), ucTraversalFlags(aucTraversalFlags) {}
  void *pSearch;
  NiPoint3 Location;
  unsigned char ucTraversalFlags;
};
class CombatPathingSearchPolicyStandard {
public:
  CombatPathingSearchPolicyStandard()
      : pState(0), pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
  void *pState;
  void *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};
template <class Goal, class Search> class CombatPathRequestGeneric {
public:
  template <class Arg>
  CombatPathRequestGeneric(Arg aArg, const Search &aSearch) : GoalData(aArg), SearchData(aSearch) {}
  BSTSmartPointer<CombatPathingRequest> spRequest;
  Goal GoalData;
  Search SearchData;
};
class CombatPathDestinationNone {};

class CombatPathUtilities {
  friend class CombatBehaviorFindValidLocation;

protected:
  template <class Request, class Destination>
  static CombatPath *CreateCombatPath(Actor *apActor, const Request &arRequest,
                                      const Destination &arDestination,
                                      CombatFlagsT<__int64> aParameters) throw();
};

class CombatBehaviorAction {};
class CombatBehaviorFindValidLocation : public CombatBehaviorAction {
public:
  NiPointer<CombatPath> spPath;
  void Enter();
};

// src: PC_PDB_2019 0x14116f0f0
void CombatBehaviorFindValidLocation::Enter() {
  CombatController *pController = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(pController->spCachedAttacker, ActorHandle(pController->hAttacker)));
  Actor *pAttacker = spattacker.actor;
  unsigned char ucMask = ~(pAttacker->FightsInWater() ? 0 : 2);
  unsigned char ucTraversalFlags = pAttacker->GetTraversalFlags() & ucMask;
  typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindValidLocation, CombatPathingSearchPolicyStandard> Request;
  CombatPathDestinationNone destination;
  CombatPath *pPath = CombatPathUtilities::CreateCombatPath(pAttacker, Request(ucTraversalFlags, CombatPathingSearchPolicyStandard()),
                                                            destination, CombatFlagsT<__int64>(0x405));
  spPath = pPath;
  spPath->GetParameters()->ucFlags |= 2;
  spPath->GetParameters()->ucFlags &= ~0x10;
  spPath->Start();
}
}   // namespace f4m_14116f0f0

// @f4 0x14116f3b0
namespace f4m_14116f3b0 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&uiRefCount);
        if (lCount == 0)
            DeleteSelf();
        return lCount;
    }

    long uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;  // the all-zero point

class Actor;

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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (static_cast<unsigned int>(arspObject->uiRefCount) >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// Actor bases from the 2019 symbols; only the members this function needs are named.
class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;     // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

template <class T> class BSTEventSink { public: virtual ~BSTEventSink(); };

template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class ActorValueOwner { public: virtual ~ActorValueOwner(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;         // +0xB8
    OBJ_REFR data;                      // +0xC0
    LOADED_REF_DATA* pLoadedData;       // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;              // meaning unknown
    unsigned short usRefScale;          // +0x108
    unsigned char eModelState;          // +0x10A
    bool bPredestroyed;                 // +0x10B
    uint32_t uiUnknown10C;              // meaning unknown
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};
class ActorState
{
public:
    virtual ~ActorState();
    uint64_t uiUnknown08;   // meaning unknown
};
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation; class AIProcess; class ActorMover; class BGSKeyword; class TESPackage; class CombatController;
class TESFaction; class BGSDialogueBranch; class ActorMagicCaster; class MagicItem; class CastPowerItem; class TESRace;
class Perks;
template <class T, class Owner> struct NiTFlags
{
    T flags;   // name is a guess
};
struct AITimeStamp { float fTimeStamp; };

class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
    public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool UsesLargeActorPathing() const;
    bool IsAnimationDriven() const;
    bool FightsInWater() const;
    unsigned char GetTraversalFlags() const;
    void DisableCollision() const;

    NiTFlags<unsigned int, Actor> m_uFlags;   // +0x2D0
    float fUpdateTargetTimer;                 // +0x2D4
    NiPoint3 EditorLocCoord;                  // +0x2D8
    NiPoint3 EditorLocRot;                    // +0x2E4
    TESForm* pEditorLocForm;                  // +0x2F0
    BGSLocation* pEditorLocation;             // +0x2F8
    AIProcess* pCurrentProcess;               // +0x300
    ActorMover* pActorMover;                  // +0x308
    BGSKeyword* pSpeakingAnimArchType;        // +0x310
    uint64_t uiUnknown318;                    // meaning unknown
    TESPackage* pInitialPackage;              // +0x320
    CombatController* pCombatController;      // +0x328
    TESFaction* pVendorFaction;               // +0x330
    uint64_t uiUnknown338, uiUnknown340, uiUnknown348, uiUnknown350, uiUnknown358, uiUnknown360,
        uiUnknown368;                         // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;      // +0x370
    uint32_t uiUnknown378;                    // meaning unknown
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;   // +0x37C
    BSPointerHandle<Actor> hCurrentCombatTarget;          // +0x380
    BSPointerHandle<Actor> hMyKiller;                     // +0x384
    float fCheckMyDeadBodyTimer;              // +0x388
    float fVoiceTimer;                        // +0x38C
    float fVoiceLengthTotal;                  // +0x390
    float fUnderWaterTimer;                   // +0x394
    int iThiefCrimeStamp;                     // +0x398
    int iActionValue;                         // +0x39C
    float fTimeronAction;                     // +0x3A0
    AITimeStamp fCalculateVendorFactionTimer; // +0x3A4
    unsigned int iIntimidateBribeDayStamp;    // +0x3A8
    float fEquippedWeight;                    // +0x3AC
    uint64_t uiUnknown3B0, uiUnknown3B8, uiUnknown3C0;   // meaning unknown
    ActorMagicCaster* pMagicCastersA[4];      // +0x3C8
    MagicItem* pSelectedSpell[4];             // +0x3E8
    CastPowerItem* pCastPowerItems;           // +0x408
    TESForm* pSelectedPower;                  // +0x410
    TESRace* pRace;                           // +0x418
    Perks* pPerks;                            // +0x420
    uint64_t uiUnknown428, uiUnknown430;      // meaning unknown
    uint32_t uiUnknown438;                    // meaning unknown
    unsigned int uiFlags;                     // +0x43C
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
        if (arProxy.hHandle.iHandle)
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
        char cLocalBuffer[N];
    } kData;
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table field names are guesses from their use here; offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
class CombatBehaviorTree;
class CombatEventSource
{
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
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}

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

    void SetFailed(bool abFailed);
    void Ascend();
};


extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the thread's current behavior tree data

class CombatObject : public NiRefObject {};

class BSPathingCell;
struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

// BSPathingRequest members from the 2019 symbols; the member types are cut down to their sizes.
class BSPathingLocation
{
public:
    NiPoint3 Location;
    const void* pNavMesh;      // meaning unknown
    const void* pNavMeshes;    // meaning unknown
    BSPathingCell* pCell;      // meaning unknown
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingStart : public BSPathingLocation
{
public:
    unsigned int uiUnknown30;  // meaning unknown
};

class BSPathingGoal
{
public:
    NiPoint3 ptUnknown00;         // meaning unknown
    float fUnknown0C;             // meaning unknown
    BSPathingLocation Unknown10;  // meaning unknown
    unsigned int uiUnknown40, uiUnknown44, uiUnknown48;  // meaning unknown
};

class BSPathingRestrictions
{
public:
    void* pUnknown00;  // meaning unknown
    unsigned int uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14;  // meaning unknown
};

class BSPathingSearchParameters
{
public:
    unsigned int uiUnknown00, uiUnknown04;    // meaning unknown
    unsigned short uiUnknown08, uiUnknown0A;  // meaning unknown
};

class BSPathingActorAttributes
{
public:
    float fUnknown00;                       // meaning unknown
    unsigned int uiUnknown04, uiUnknown08;  // meaning unknown
    void* pUnknown10;                       // meaning unknown
    unsigned int uiUnknown18;               // meaning unknown
    unsigned char uiUnknown1C;              // flag bits, meaning unknown
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                          // +0x10
    BSPathingGoal Goal;                            // +0x48
    BSPathingRestrictions Restrictions;            // +0x98
    BSPathingSearchParameters SearchParameters;    // +0xB0
    BSPathingActorAttributes ActorAttributes;      // +0xC0
};

class CombatPathingRequest : public BSPathingRequest {};

class CombatPathController;

class CombatPath : public CombatObject
{
public:
    enum STATE {};
    enum SPEED {};

    // Placeholders for the virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual10(), UnknownVirtual18(), UnknownVirtual20(), UnknownVirtual28(), UnknownVirtual30();
    virtual void Start();
    virtual void UnknownVirtual40(), UnknownVirtual48(), UnknownVirtual50(), UnknownVirtual58(), UnknownVirtual60();
    virtual void UnknownVirtual68(), UnknownVirtual70(), UnknownVirtual78(), UnknownVirtual80();
    virtual CombatPathingRequest* UnknownVirtual88();  // returns the path's pathing request

    BSPointerHandle<Actor> hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatNavmeshSearch;

class CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicy() : pSearch(0) {}

    CombatNavmeshSearch* pSearch;  // name is a guess
};

class CombatPathingGoalPolicyFindValidLocation : public CombatPathingGoalPolicy
{
public:
    CombatPathingGoalPolicyFindValidLocation(const NiPoint3& arLocation, unsigned char aucTraversalFlags)
        : ucTraversalFlags(aucTraversalFlags)
    {
        GoalLocation = arLocation;
    }

    NiPoint3 GoalLocation;
    unsigned char ucTraversalFlags;
};

class CombatPathUtilities
{
public:
    template <class GoalPolicy>
    static CombatPath* CreateGenericPath(Actor* apActor, const GoalPolicy& arGoalPolicy, CombatFlagsT<__int64> aParameters);
};

extern float DAT_1437efd28;  // 10.0

class CombatBehaviorFindValidLocation
{
public:
    NiPointer<CombatPath> spPath;  // name is a guess
};

class CombatBehaviorFindValidLocationLargeActor : public CombatBehaviorFindValidLocation
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x14116f3b0
void CombatBehaviorFindValidLocationLargeActor::Enter()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer->UsesLargeActorPathing() && !spattacker.pPointer->IsAnimationDriven())
    {
        CombatPathingGoalPolicyFindValidLocation policy(
            DAT_145c08da0,
            spattacker.pPointer->GetTraversalFlags() & ~(spattacker.pPointer->FightsInWater() ? 0 : 2));
        spPath = CombatPathUtilities::CreateGenericPath(spattacker.pPointer, policy, CombatFlagsT<__int64>(0x405));
        float fValue = DAT_1437efd28;
        spPath->UnknownVirtual88()->ActorAttributes.fUnknown00 = fValue;
        spPath->UnknownVirtual88()->ActorAttributes.uiUnknown1C |= 2;
        spPath->UnknownVirtual88()->ActorAttributes.uiUnknown1C &= ~0x10;
        spPath->Start();
        spattacker.pPointer->DisableCollision();
        spattacker.pPointer->uiFlags |= 0x100000;
    }
    else
    {
        CombatBehaviorThread* pThread = DAT_146a8c8f0;
        pThread->SetFailed(true);
        pThread->Ascend();
    }
}
}   // namespace f4m_14116f3b0

// @f4 0x14116f5d0
namespace f4m_14116f5d0 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    void EnableCollision() const;
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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
    CombatHandlePtrProxy() : pPointer(0) {}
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
        if (arProxy.hHandle.iHandle)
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


class CombatBehaviorController;
class CombatState;
class CombatGroup;

class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    CombatController* pCombatController;  // +0x68
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    CombatBehaviorController* pController;  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the thread's current behavior tree data

class CombatBehaviorFindValidLocation
{
};

class CombatBehaviorFindValidLocationLargeActor : public CombatBehaviorFindValidLocation
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x14116f5d0
void CombatBehaviorFindValidLocationLargeActor::Exit()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        spattacker.pPointer->EnableCollision();
        spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace f4m_14116f5d0

// @f4 0x14116f6a0
namespace f4m_14116f6a0 {
class HandleManager;
class TESObjectWEAP;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool IsAnimationDriven() const;
	uint8_t GetTraversalFlags() const;
	float GetRadius() const;
	void DisableCollision() const;

	uint8_t pad30[0x43c - 0x30];
	uint32_t uiFlags43c;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }

	T* m_pObject;
};

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? DAT_1438cce04 : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? DAT_1438cce04 : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};


extern const float DAT_142c48d68;
extern const float DAT_142d79a04;

struct FindTriangleForLocationFilter
{
	virtual bool Check();   // first virtual; the filter's destructor is not virtual
	uint64_t unk08;
};

class FindTriangleForLocationTraversableFilter : public FindTriangleForLocationFilter
{
public:
	FindTriangleForLocationTraversableFilter(uint8_t aucTraversalFlags, float afA, float afB);
	uint32_t uiFlags;
	float fA;
};

class BSPathingLocation
{
public:
	~BSPathingLocation();
	bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& arFilter);

	NiPoint3 kPosition;
	uint8_t pad0c[0x38 - 0xc];
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
};

extern Pathing* DAT_1458cd038;

template <class T>
struct FlagHolder
{
	FlagHolder& operator=(T a) { Value = a; return *this; }
	T Value;
};
template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags = aFlags; }
	FlagHolder<T> Flags;
};

class CombatPath
{
public:
	virtual ~CombatPath();
	virtual void DeleteThis();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void Start();

	void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
	void DecRef() { unsigned int uiCount = _InterlockedDecrement((long*)&uiRefCount); if (!uiCount) DeleteThis(); }
	uint32_t uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(T* apPtr)
	{
		T* pOld = pPtr;
		if (pOld != apPtr)
		{
			if (apPtr)
				apPtr->IncRef();
			pPtr = apPtr;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}
	operator T*() const { return pPtr; }
	T* operator->() const { return pPtr; }
	T* pPtr;
};

class CombatUtilities
{
public:
	static bool FindValidNavmeshLocation(BSPathingLocation& arLocation, float afRadius, uint8_t aucTraversalFlags, BSPathingLocation& arResult);
};

class CombatPathUtilities
{
public:
	static CombatPath* CreateStraightPath(Actor* apActor, const NiPoint3& arPoint, float afDistance, CombatFlagsT<__int64> aFlags);
};

class CombatBehaviorFindValidLocationOnNavmesh
{
public:
	void Enter();

	BSTSmartPointer<CombatPath> spPath;
};

// src: PC_PDB_2019 0x14116f6a0
void CombatBehaviorFindValidLocationOnNavmesh::Enter()
{
	ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	if (!spattacker.pPointer->IsAnimationDriven())
	{
		FindTriangleForLocationTraversableFilter kFilter(spattacker.pPointer->GetTraversalFlags(), DAT_142c48d68, DAT_142c48d68);
		BSPathingLocation kLocation = DAT_1458cd038->MakePathingLocation(spattacker.pPointer);
		if (kLocation.ResolveToClosestNavmeshAndTriangle(kFilter))
		{
			CombatUtilities::FindValidNavmeshLocation(kLocation, spattacker.pPointer->GetRadius(), spattacker.pPointer->GetTraversalFlags(), kLocation);
			spPath = CombatPathUtilities::CreateStraightPath(spattacker.pPointer, kLocation.kPosition, DAT_142d79a04, CombatFlagsT<__int64>(5));
			spPath->Start();
			spattacker.pPointer->DisableCollision();
			spattacker.pPointer->uiFlags43c |= 0x100000;
		}
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_14116f6a0

// @f4 0x14116f8c0
namespace f4m_14116f8c0 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR
{
public:
    void EnableCollision() const;
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    uint64_t uiUnknown178;  // not used here
    uint64_t uiUnknown180;  // not used here
    uint64_t uiUnknown188;  // not used here
    uint64_t uiUnknown190;  // not used here
    uint64_t uiUnknown198;  // not used here
    uint64_t uiUnknown1A0;  // not used here
    uint64_t uiUnknown1A8;  // not used here
    uint64_t uiUnknown1B0;  // not used here
    uint64_t uiUnknown1B8;  // not used here
    uint64_t uiUnknown1C0;  // not used here
    uint64_t uiUnknown1C8;  // not used here
    uint64_t uiUnknown1D0;  // not used here
    uint64_t uiUnknown1D8;  // not used here
    uint64_t uiUnknown1E0;  // not used here
    uint64_t uiUnknown1E8;  // not used here
    uint64_t uiUnknown1F0;  // not used here
    uint64_t uiUnknown1F8;  // not used here
    uint64_t uiUnknown200;  // not used here
    uint64_t uiUnknown208;  // not used here
    uint64_t uiUnknown210;  // not used here
    uint64_t uiUnknown218;  // not used here
    uint64_t uiUnknown220;  // not used here
    uint64_t uiUnknown228;  // not used here
    uint64_t uiUnknown230;  // not used here
    uint64_t uiUnknown238;  // not used here
    uint64_t uiUnknown240;  // not used here
    uint64_t uiUnknown248;  // not used here
    uint64_t uiUnknown250;  // not used here
    uint64_t uiUnknown258;  // not used here
    uint64_t uiUnknown260;  // not used here
    uint64_t uiUnknown268;  // not used here
    uint64_t uiUnknown270;  // not used here
    uint64_t uiUnknown278;  // not used here
    uint64_t uiUnknown280;  // not used here
    uint64_t uiUnknown288;  // not used here
    uint64_t uiUnknown290;  // not used here
    uint64_t uiUnknown298;  // not used here
    uint64_t uiUnknown2A0;  // not used here
    uint64_t uiUnknown2A8;  // not used here
    uint64_t uiUnknown2B0;  // not used here
    uint64_t uiUnknown2B8;  // not used here
    uint64_t uiUnknown2C0;  // not used here
    uint64_t uiUnknown2C8;  // not used here
    uint64_t uiUnknown2D0;  // not used here
    uint64_t uiUnknown2D8;  // not used here
    uint64_t uiUnknown2E0;  // not used here
    uint64_t uiUnknown2E8;  // not used here
    uint64_t uiUnknown2F0;  // not used here
    uint64_t uiUnknown2F8;  // not used here
    uint64_t uiUnknown300;  // not used here
    uint64_t uiUnknown308;  // not used here
    uint64_t uiUnknown310;  // not used here
    uint64_t uiUnknown318;  // not used here
    uint64_t uiUnknown320;  // not used here
    uint64_t uiUnknown328;  // not used here
    uint64_t uiUnknown330;  // not used here
    uint64_t uiUnknown338;  // not used here
    uint64_t uiUnknown340;  // not used here
    uint64_t uiUnknown348;  // not used here
    uint64_t uiUnknown350;  // not used here
    uint64_t uiUnknown358;  // not used here
    uint64_t uiUnknown360;  // not used here
    uint64_t uiUnknown368;  // not used here
    uint64_t uiUnknown370;  // not used here
    uint64_t uiUnknown378;  // not used here
    uint64_t uiUnknown380;  // not used here
    uint64_t uiUnknown388;  // not used here
    uint64_t uiUnknown390;  // not used here
    uint64_t uiUnknown398;  // not used here
    uint64_t uiUnknown3A0;  // not used here
    uint64_t uiUnknown3A8;  // not used here
    uint64_t uiUnknown3B0;  // not used here
    uint64_t uiUnknown3B8;  // not used here
    uint64_t uiUnknown3C0;  // not used here
    uint64_t uiUnknown3C8;  // not used here
    uint64_t uiUnknown3D0;  // not used here
    uint64_t uiUnknown3D8;  // not used here
    uint64_t uiUnknown3E0;  // not used here
    uint64_t uiUnknown3E8;  // not used here
    uint64_t uiUnknown3F0;  // not used here
    uint64_t uiUnknown3F8;  // not used here
    uint64_t uiUnknown400;  // not used here
    uint64_t uiUnknown408;  // not used here
    uint64_t uiUnknown410;  // not used here
    uint64_t uiUnknown418;  // not used here
    uint64_t uiUnknown420;  // not used here
    uint64_t uiUnknown428;  // not used here
    uint64_t uiUnknown430;  // not used here
    uint32_t uiUnknown438;  // not used here
    unsigned int uiFlags;  // +0x43C in the full Actor layout
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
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

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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
    CombatHandlePtrProxy() : pPointer(0) {}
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
        if (arProxy.hHandle.iHandle)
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


class CombatBehaviorController;
class CombatState;
class CombatGroup;

class CombatInventory;
class CombatBlackboard;
class TESCombatStyle;

class CombatController
{
public:
    enum COMBAT_STANCE : int {};

    uint64_t uiUnknown00;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown08;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown10;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown18;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown20;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown28;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown30;  // CombatEventSource base, meaning unknown
    uint64_t uiUnknown38;  // CombatEventSource base, meaning unknown
    CombatGroup* pCombatGroup;                     // +0x40
    CombatState* pCombatState;                     // +0x48
    CombatInventory* pCombatInventory;             // +0x50
    CombatBlackboard* pCombatBlackboard;           // +0x58
    CombatBehaviorController* pBehaviorController; // +0x60
    BSPointerHandle<Actor> hAttacker;              // +0x68
    BSPointerHandle<Actor> hTarget;                // +0x6C
    BSPointerHandle<Actor> hLastTarget;            // +0x70
    COMBAT_STANCE eCurrentStance;                  // +0x74
    COMBAT_STANCE eDesiredStance;                  // +0x78
    TESCombatStyle* pCurrentCombatStyle;           // +0x80
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    uint64_t uiUnknown158;  // not used here
    uint64_t uiUnknown160;  // not used here
    uint64_t uiUnknown168;  // not used here
    uint64_t uiUnknown170;  // not used here
    NiPointer<Actor> spCachedAttacker;  // +0x178

    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
};

class CombatBehaviorController
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    CombatController* pCombatController;  // +0x68
};

class CombatBehaviorThread
{
public:
    uint64_t uiUnknown00;  // not used here
    uint64_t uiUnknown08;  // not used here
    uint64_t uiUnknown10;  // not used here
    uint64_t uiUnknown18;  // not used here
    uint64_t uiUnknown20;  // not used here
    uint64_t uiUnknown28;  // not used here
    uint64_t uiUnknown30;  // not used here
    uint64_t uiUnknown38;  // not used here
    uint64_t uiUnknown40;  // not used here
    uint64_t uiUnknown48;  // not used here
    uint64_t uiUnknown50;  // not used here
    uint64_t uiUnknown58;  // not used here
    uint64_t uiUnknown60;  // not used here
    uint64_t uiUnknown68;  // not used here
    uint64_t uiUnknown70;  // not used here
    uint64_t uiUnknown78;  // not used here
    uint64_t uiUnknown80;  // not used here
    uint64_t uiUnknown88;  // not used here
    uint64_t uiUnknown90;  // not used here
    uint64_t uiUnknown98;  // not used here
    uint64_t uiUnknownA0;  // not used here
    uint64_t uiUnknownA8;  // not used here
    uint64_t uiUnknownB0;  // not used here
    uint64_t uiUnknownB8;  // not used here
    uint64_t uiUnknownC0;  // not used here
    uint64_t uiUnknownC8;  // not used here
    uint64_t uiUnknownD0;  // not used here
    uint64_t uiUnknownD8;  // not used here
    uint64_t uiUnknownE0;  // not used here
    uint64_t uiUnknownE8;  // not used here
    uint64_t uiUnknownF0;  // not used here
    uint64_t uiUnknownF8;  // not used here
    uint64_t uiUnknown100;  // not used here
    uint64_t uiUnknown108;  // not used here
    uint64_t uiUnknown110;  // not used here
    uint64_t uiUnknown118;  // not used here
    uint64_t uiUnknown120;  // not used here
    uint64_t uiUnknown128;  // not used here
    uint64_t uiUnknown130;  // not used here
    uint64_t uiUnknown138;  // not used here
    uint64_t uiUnknown140;  // not used here
    uint64_t uiUnknown148;  // not used here
    uint64_t uiUnknown150;  // not used here
    CombatBehaviorController* pController;  // +0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;  // the thread's current behavior tree data

class CombatBehaviorFindValidLocation
{
};

class CombatBehaviorFindValidLocationOnNavmesh : public CombatBehaviorFindValidLocation
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x14116f8c0
void CombatBehaviorFindValidLocationOnNavmesh::Exit()
{
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    if (spattacker.pPointer)
    {
        spattacker.pPointer->EnableCollision();
        spattacker.pPointer->uiFlags &= ~0x100000;
    }
}
}   // namespace f4m_14116f8c0
