// src/f4staging/f4blk_140f10000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <intrin.h>
#include <utility>
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>

// @f4 0x140f10200
namespace f4m_140f10200 {
// src: PC_PDB_2019 0x140f10200

class BGSLoadGameBuffer;

class BSTempEffect
{
public:
    virtual ~BSTempEffect();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual bool GetLoaded();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void FinishLoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class T>
class NiPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};

template <class T>
class TempEffectArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { T* p = 0; if (size) p = static_cast<T*>(data); return iterator(p); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

typedef TempEffectArray<NiPointer<BSTempEffect> > TempEffectArrayT;

struct FinishLoadFunctor
{
    __forceinline FinishLoadFunctor(TempEffectArrayT::iterator& arIter) : rIter(arIter) {}
    __forceinline void operator()(BGSLoadGameBuffer* apLoadGameBuffer) const
    {
        if ((*rIter)->GetLoaded())
            (*rIter)->FinishLoadGame(apLoadGameBuffer);
    }
    TempEffectArrayT::iterator& rIter;
};

template <class L>
struct LockSwapper
{
    __forceinline LockSwapper(L& arA, L& arB) : rA(arA), rB(arB) {}
    __forceinline void operator()() const
    {
        if (rB.pLock != rA.pLock) {
            BSSpinLock* pOld = rA.pLock;
            rA.pLock = rB.pLock;
            rB.pLock = pOld;
        }
    }
    L& rA;
    L& rB;
};

class ProcessLists
{
public:
    void FinishLoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer);

    char pad00[0xf8];
    TempEffectArrayT GlobalTempEffectA;     // +0xf8
    BSSpinLock GlobalEffectsLock;           // +0x110
    TempEffectArrayT MagicEffectA;          // +0x118
    BSSpinLock MagicEffectsLock;            // +0x130
    TempEffectArrayT InterfaceEffectA;      // +0x138
    BSSpinLock InterfaceEffectsLock;        // +0x150
};

void ProcessLists::FinishLoadTempEffects(BGSLoadGameBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer* const pBuffer = apLoadGameBuffer;
    BSAutoLock<BSSpinLock> lock(GlobalEffectsLock);
    for (TempEffectArrayT::iterator it = GlobalTempEffectA.begin(), itEnd = GlobalTempEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
    {
        BSAutoLock<BSSpinLock> kNext(MagicEffectsLock);
        LockSwapper<BSAutoLock<BSSpinLock> > kSwap(lock, kNext);
        kSwap();
    }
    for (TempEffectArrayT::iterator it = MagicEffectA.begin(), itEnd = MagicEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
    {
        BSAutoLock<BSSpinLock> kNext(InterfaceEffectsLock);
        LockSwapper<BSAutoLock<BSSpinLock> > kSwap(lock, kNext);
        kSwap();
    }
    for (TempEffectArrayT::iterator it = InterfaceEffectA.begin(), itEnd = InterfaceEffectA.end(); it != itEnd; ++it) {
        const FinishLoadFunctor kFinish(it);
        kFinish(pBuffer);
    }
}
}   // namespace f4m_140f10200

// @f4 0x140f10470
namespace f4m_140f10470 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);
struct SpinWait {
  unsigned attempts;
  SpinWait() : attempts(0) {}
  void Pause() {
    if (attempts < 10000) {
      ++attempts;
      Sleep(0);
    } else
      Sleep(1);
  }
};
struct LockGuard {
  BSSpinLock *lock;
  explicit LockGuard(BSSpinLock &target) : lock(&target) { lock->Lock(); }
  explicit LockGuard(BSSpinLock *target) : lock(target) {
    unsigned thread = GetCurrentThreadId();
    long *count = (long *)&target->lockCount;
    if (target->owningThread == thread) {
      _InterlockedIncrement(count);
    } else {
      SpinWait wait;
      while (_InterlockedCompareExchange(count, 1, 0)) {
        wait.Pause();
      }
      target->owningThread = thread;
      _mm_mfence();
    }
  }
  LockGuard &operator=(LockGuard &&rhs) {
    // Release the previous lock when the incoming guard goes out of scope.
    if (rhs.lock != lock) {
      std::swap(lock, rhs.lock);
    }
    return *this;
  }
  ~LockGuard() {
    if (lock)
      lock->Unlock();
  }
};

class BSTempEffect : public NiRefObject {
public:
  void Detach() {
    // The effect adds Initialize, Attach and Detach after the object slots.
    struct Methods {
      void (*objectMethods[40])();
      void (*initialize)(BSTempEffect *);
      void (*attach)(BSTempEffect *);
      void (*detach)(BSTempEffect *);
    };
    (*reinterpret_cast<Methods **>(this))->detach(this);
  }
};
typedef NiPointer<BSTempEffect> EffectPointer;
struct TempEffectArray : BSTArray<EffectPointer, BSTArrayHeapAllocator> {
  struct Iterator {
    EffectPointer *cursor;
    Iterator() : cursor(0) {}
    Iterator(EffectPointer *p) : cursor(p) {}
    Iterator &operator=(EffectPointer *p) {
      cursor = p;
      return *this;
    }
    EffectPointer &operator*() const { return *cursor; }
    bool operator!=(const Iterator &that) const {
      return cursor != that.cursor;
    }
    Iterator &operator++() {
      ++cursor;
      return *this;
    }
  };
  EffectPointer *data() const {
    return static_cast<EffectPointer *>(BSTArrayHeapAllocator::data);
  }
  bool empty() const { return !size; }
  void end(Iterator &out) const { out = empty() ? 0 : data() + size; }
  void clearStorage() {
    EffectPointer *first = data();
    if (first) {
      unsigned count = size;
      if (count) {
        size_t left = count;
        do {
          first->~EffectPointer();
          ++first;
        } while (--left);
      }
      Deallocate();
      size = 0;
    }
  }
  Iterator begin() const { return empty() ? 0 : data(); }
  __forceinline void DetachAll() {
    auto &&it = begin();
    Iterator last;
    end(last);
    for (; it != last; ++it) {
      BSTempEffect *effect = *it;
      if (effect)
        effect->Detach();
    }
    clearStorage();
  }
};
class BGSLoadGameBuffer;
class ProcessLists {
public:
  void RevertTempEffects(BGSLoadGameBuffer *);
  char state[0xf8];
  TempEffectArray GlobalTempEffectA;
  BSSpinLock GlobalEffectsLock;
  TempEffectArray MagicEffectA;
  BSSpinLock MagicEffectsLock;
  TempEffectArray InterfaceEffectA;
  BSSpinLock InterfaceEffectsLock;
};
class BGSDecalManager {
public:
  void RemoveAllDecals(bool);
};
extern BGSDecalManager *DAT_1458d4660;

class BSTempEffectWeaponBlood {
public:
  static void ClearAllEffects();
};
// src: PC_PDB_2019 0x140f10470
void ProcessLists::RevertTempEffects(BGSLoadGameBuffer *) {
  {
    LockGuard lock(GlobalEffectsLock);
    GlobalTempEffectA.DetachAll();
    lock = LockGuard(&MagicEffectsLock);
    MagicEffectA.DetachAll();
    lock = LockGuard(&InterfaceEffectsLock);
    InterfaceEffectA.DetachAll();
  }
  DAT_1458d4660->RemoveAllDecals(true);
  BSTempEffectWeaponBlood::ClearAllEffects();
}
}   // namespace f4m_140f10470

// @f4 0x140f10d10
namespace f4m_140f10d10 {
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const { return uiHandle == arOther.uiHandle; }

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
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

    T* m_pObject;
};

class TESObjectREFR;
class TESPackage;
class ActorPackageData;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;

class ActorPackage
{
public:
    BSSpinLock PackageLock;                     // +0x00
    TESPackage* pPackage;                       // +0x08
    ActorPackageData* pData;                    // +0x10
    BSPointerHandle<TESObjectREFR> hTarget;     // +0x18
    int iCurrentProcedureIndex;                 // +0x1C
    float fPackageStartTime;                    // +0x20
    unsigned int iModifiedPackageFlag;          // +0x24
    unsigned short iModifiedInterruptFlag;      // +0x28
    unsigned char ucActorPackageFlags;          // +0x2A
    unsigned char ucPreferredSpeed;             // +0x2B
};

class AITimer
{
public:
    float fUnknown00;   // meaning unknown
    float fUnknown04;   // meaning unknown
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();

    MiddleLowProcessData* pMiddleLow;                       // +0x00
    MiddleHighProcessData* pMiddleHigh;                     // +0x08
    HighProcessData* pHigh;                                 // +0x10
    ActorPackage CurrentPackage;                            // +0x18
    float fHourLastProcessed;                               // +0x48
    float fTimeAdjustmentsMade;                             // +0x4C
    unsigned int iDateLastProcessed;                        // +0x50
    CachedValues* pCachedValues;                            // +0x58
    int iNumberItemsActivate;                               // +0x60
    BSSimpleList<ObjectstoAcquire*> ObjectList;             // +0x68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;      // +0x78
    ObjectstoAcquire* pAcquireObject;                       // +0x88
    ObjectstoAcquire* pSavedAcquireObject;                  // +0x90
    float fEssentialDownTimer;                              // +0x98
    float fDeathTime;                                       // +0x9C
    float fTrackedDamage;                                   // +0xA0
    TESBoundObject* pItemBeingUsed;                         // +0xA8
    AITimer fCombatDelayTimer;                              // +0xB0
    BSPointerHandle<TESObjectREFR> hFollowTarget;           // +0xB8
    BSPointerHandle<TESObjectREFR> hTarget;                 // +0xBC
    BSPointerHandle<TESObjectREFR> hGenericLocation;        // +0xC0
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;  // +0xC4
    BGSListForm* pTargetFormList;                           // +0xC8
    unsigned int CurrentSpeakingTopicID;                    // +0xD0
    BSPointerHandle<TESObjectREFR> hPatrolLocation;         // +0xD4
    BSPointerHandle<TESObjectREFR> hIdleTarget;             // +0xD8
    short sFormListNumb;                                    // +0xDC
    unsigned char ucLowProcessFlags;                        // +0xDE
    unsigned char ucProcessLevel;                           // +0xDF
    bool bSkippedTimeStampForPathing;                       // +0xE0
    bool bIgnoringCombat;                                   // +0xE1
    bool bEndAlarmOnActor;                                  // +0xE2
    bool bEscortingPlayer;                                  // +0xE3
    bool bUpdateEditorDeadModel;                            // +0xE4
    bool bEditorDeadActive;                                 // +0xE5
    bool InitializingPosition;                              // +0xE6
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& arItem) const
    {
        uint32_t uiFound = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiFound == 0xFFFFFFFF; ++i)
        {
            if (static_cast<T*>(data)[i] == arItem)
                uiFound = i;
        }
        return uiFound;
    }

    uint32_t Add(const T& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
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
    BSSpinLock mLock;                                       // +0x00
    BSTArray<BSTEventSink<Event>*> pSinksA;                 // +0x08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;      // +0x20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;    // +0x38
    signed char cNotifying;                                 // +0x50
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
class TESFileContainer
{
public:
    TESFile** pFiles;   // name is a guess
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;     // +0x08
    unsigned int iFormFlags;          // +0x10
    unsigned int iFormID;             // +0x14
    unsigned short sInGameFormFlags;  // +0x18
    unsigned char cFormType;          // +0x1A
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

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +0x00 guess
    NiPoint3A Location;                 // +0x10 guess
    TESBoundObject* pBaseObject;        // +0x20 guess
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
    TESObjectCELL* pParentCell;                  // +0xB8
    OBJ_REFR data;                               // +0xC0
    LOADED_REF_DATA* pLoadedData;                // +0xF0
    BGSInventoryList* pInventoryList;            // +0xF8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +0x100
    unsigned short usRefScale;                   // +0x108
    unsigned char eModelState;                   // +0x10A
    bool bPredestroyed;                          // +0x10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    void* pUnknown08;              // +0x08 meaning unknown
    unsigned char ucUnknown10;     // +0x10 meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiUnknown08;  // +0x08 meaning unknown
    unsigned int uiUnknown0C;  // +0x0C meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    NiTFlags<unsigned int, Actor> m_uFlags;  // +0x2D0
    float fUpdateTargetTimer;                // +0x2D4
    NiPoint3 EditorLocCoord;                 // +0x2D8
    NiPoint3 EditorLocRot;                   // +0x2E4
    TESForm* pEditorLocForm;                 // +0x2F0
    BGSLocation* pEditorLocation;            // +0x2F8
    AIProcess* pCurrentProcess;              // +0x300
};

class HandleManager;

// One slot of the global reference handle table (names are guesses).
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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
                ahHandle.uiHandle = 0;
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

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};

class BSSemaphore
{
public:
    void* hSemaphore;  // name is a guess
};

class PositionPlayerEvent;
class Crime;
class BSTempEffect;
class MuzzleFlash;

class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor> ahActor);

    BSSemaphore MovementSyncSema;                                   // +0x10
    float fCrimeUpdateTimer;                                        // +0x18
    float fRemoveExcessDeadTimer;                                   // +0x1C
    int iNumberHighActors;                                          // +0x20
    int iNumberFullyEnabledHighActors;                              // +0x24
    int iCrimeNumber;                                               // +0x28
    BSPointerHandle<Actor> hStatdetect;                             // +0x2C
    bool bRunDetection;                                             // +0x30
    bool bShowDetectionStats;                                       // +0x31
    bool bProcessHigh;                                              // +0x32
    bool bProcessLow;                                               // +0x33
    bool bProcessMHigh;                                             // +0x34
    bool bProcessMLow;                                              // +0x35
    bool bProcessSche;                                              // +0x36
    bool bShowSubtitle;                                             // +0x37
    bool bUpdatingLowList;                                          // +0x38
    float fSecondsPassedNoProcess;                                  // +0x3C
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;         // +0x40
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;          // +0x58
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;   // +0x70
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;    // +0x88
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];         // +0xA0 one entry per process level
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                  // +0xC0 seven list pointers in the original layout
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;           // +0xF8
    BSSpinLock GlobalEffectsLock;                                   // +0x110
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;                // +0x118
    BSSpinLock MagicEffectsLock;                                    // +0x130
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;            // +0x138
    BSSpinLock InterfaceEffectsLock;                                // +0x150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;            // +0x158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;  // +0x168
    BSSimpleList<BSPointerHandle<Actor> > AliveActorList;           // +0x180
    BSSimpleList<BSPointerHandle<Actor> > IdleChatterActorList;     // +0x190
    BSSimpleList<BSPointerHandle<Actor> > RandomDialogueActorList;  // +0x1A0
    BSTArray<BSPointerHandle<Actor> > InitPackageLocationsQueue;    // +0x1B0
    BSSpinLock PackageLocationsQueueLock;                           // +0x1C8
};

// src: PC_PDB_2019 0x140f10d10
void ProcessLists::AddActorToInitPackageLocationsQueue(BSPointerHandle<Actor> ahActor)
{
    BSSpinLock* pPackageLock = 0;
    AIProcess* pProcess = 0;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, spactor);
    if (spactor)
    {
        pProcess = spactor->pCurrentProcess;
        if (pProcess)
        {
            ActorPackage* pPackage = pProcess->GetActorPackageThatIsRunning();
            pPackageLock = pPackage ? &pPackage->PackageLock : 0;
        }
    }

    BSAutoLock<BSSpinLock> kPackageLock(pPackageLock);
    BSAutoLock<BSSpinLock> kQueueLock(PackageLocationsQueueLock);

    if (pProcess)
        pProcess->InitializingPosition = true;

    if (InitPackageLocationsQueue.Find(ahActor) == 0xFFFFFFFF)
    {
        AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x70), false, 0, 0);
        InitPackageLocationsQueue.Add(ahActor);
    }
}
}   // namespace f4m_140f10d10

// @f4 0x140f10ef0
namespace f4m_140f10ef0 {
class Actor;

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    bool operator==(const BSUntypedPointerHandle& other) const { return value == other.value; }
private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

enum MEM_CONTEXT { kAnimationQueueMemory = 0x70 };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class MemoryContextScope {
public:
    explicit MemoryContextScope(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
private:
    MEM_CONTEXT previous;
};

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Find(const T& value) const
    {
        unsigned int found = -1;
        for (unsigned int i = 0; i < this->size && found == UINT32_MAX; ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                found = i;
        }
        return found;
    }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
    }
};

class ProcessLists {
public:
    void AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> actor);
private:
    char beforeQueue[0x1c8];
    BSSpinLock initAnimPositionLock;
    BSTArray<BSPointerHandle<Actor> > initAnimPositionQueue;
};

// src: PC_PDB_2019 0x140f10ef0
void ProcessLists::AddActorToInitAnimPositionQueue(BSPointerHandle<Actor> actor)
{
    BSAutoLock<BSSpinLock> lock(initAnimPositionLock);
    if (initAnimPositionQueue.Find(actor) == UINT32_MAX) {
        MemoryContextScope context(kAnimationQueueMemory);
        initAnimPositionQueue.PushBack(actor);
    }
}
}   // namespace f4m_140f10ef0
