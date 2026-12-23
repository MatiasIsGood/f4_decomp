// src/f4staging/f4blk_140a30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"

// @f4 0x140a3c050
namespace f4m_140a3c050 {
class HandleManager;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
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

    BSUntypedPointerHandle(const BSUntypedPointerHandle&);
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
    // Inline in the engine header; the game keeps one out-of-line copy of it (0x14000ab60).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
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
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};
// Reasoned name: saves and restores the thread's memory context (the same TLS value Setting.h sets to 99).
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }

    uint32_t uiPrevious;
};

enum MarkerIconTypes : int;

// Member names inferred from the marker constructor and its consumers.
class HUDMarkerData
{
public:
    HUDMarkerData(TESObjectREFR&, MarkerIconTypes, bool, bool);

    BSPointerHandle<TESObjectREFR> hReference;
    float x, y, z;
    float screenX, screenY;
    float angle, distanceSquared, distance;
    MarkerIconTypes markerFrame;
    unsigned int elevationFrame, discoveryFrame, markerType;
    bool showFloatingQuestMarker, hostile;
};

struct BSTObjectArenaHeapAlloc;
template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    unsigned int Add(T&&);
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

class CalculateCompassMarkersFunctor
{
public:
    BSTObjectArena<HUDMarkerData, BSTObjectArenaHeapAlloc, 48> HUDMarkerDataA;
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR>, MarkerIconTypes, bool, bool);
};

extern TESObjectREFR* DAT_145aa4388;

// src: PC_PDB_2019 0x140a3c050
void CalculateCompassMarkersFunctor::CalculateCompassAngle(BSPointerHandle<TESObjectREFR> ahCompassRef,
    MarkerIconTypes auiMarkerFrame, bool abShowFloatingQuestMarker, bool abHostile)
{
    MemoryContextScope kContext(66);
    if (HUDMarkerDataA.Size < 48)
    {
        NiPointer<TESObjectREFR> sptargetRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahCompassRef, sptargetRef);
        if (sptargetRef && sptargetRef != DAT_145aa4388)
            HUDMarkerDataA.Add(HUDMarkerData(*sptargetRef, auiMarkerFrame, abShowFloatingQuestMarker, abHostile));
    }
}
}   // namespace f4m_140a3c050

// @f4 0x140a3c750
namespace f4m_140a3c750 {
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void Delete() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      Delete();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
};

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandle<Actor> ActorHandle;

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return current != other.current;
  }
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
};

class PlayerCharacter : public Actor {
public:
  template <class F> __forceinline void ForEachActorToDisplayOnTheHUD(F aFunctor) {
    BSAutoLock<BSSpinLock> lock(actorToDisplayOnHUDLock);
    for (ActorHandle hActor : actorsToDisplayOnTheHUD)
      aFunctor(hActor);
  }
  char playerData[0x628 - 0x30];
  BSSpinLock actorToDisplayOnHUDLock;
  char playerData2[0xc68 - 0x630];
  ObjectRefHandle homingTarget;
  float homingTargetTimer;
  void *targeted3D;
  void *combatGroup;
  BSTArray<ActorHandle> actorsToDisplayOnTheHUD;
};

extern PlayerCharacter *DAT_145aa4388;
extern ObjectRefHandle DAT_1438cce04;
extern void FUN_140efbed0(PlayerCharacter *self);
extern bool FUN_140ca5660(const Actor &arActor);

enum MarkerIconTypes {
  MARKER_ICON_ENEMY = 4,
  MARKER_ICON_HOMING = 6,
  MARKER_ICON_RECON = 10
};
class CalculateCompassMarkersFunctor {
public:
  char HUDMarkerDataA[0x38];
  BSTArray<unsigned int> CompassLocationIndices;
  unsigned int uiLocationUpdateIndex;
  void CalculateCompassAngle(ObjectRefHandle ahCompassRef,
                             MarkerIconTypes auiMarkerFrame,
                             bool abShowFloatingQuestMarker, bool abHostile);
  void UpdateEnemyMarkers();
};

// src: PC_PDB_2019 0x140a3c750
void CalculateCompassMarkersFunctor::UpdateEnemyMarkers() {
  FUN_140efbed0(DAT_145aa4388);
  DAT_145aa4388->ForEachActorToDisplayOnTheHUD([this](ActorHandle hActor) {
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
        hActor, spActor);
    if (spActor.m_pObject) {
      bool bRecon = FUN_140ca5660(*spActor.m_pObject);
      CalculateCompassAngle(hActor,
                            bRecon ? MARKER_ICON_RECON : MARKER_ICON_ENEMY,
                            bRecon, true);
    }
  });
  ObjectRefHandle hHoming = DAT_145aa4388->homingTarget;
  if (hHoming.iBits != DAT_1438cce04.iBits)
    CalculateCompassAngle(hHoming, MARKER_ICON_HOMING, true, true);
}
}   // namespace f4m_140a3c750

// @f4 0x140a3ca50
namespace f4m_140a3ca50 {
class HandleManager;
class TESObjectCELL;

class BGSKeyword;
class TBO_InstanceData;

// src: RTTI (IKeywordFormBase)
// src: modding-community layout (HasKeyword in virtual slot 1)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // A handle is copied member by member; with this constructor it is passed and returned through memory.
    BSPointerHandle(const BSPointerHandle& arHandle) { m_handle.m_handle = arHandle.m_handle.m_handle; }

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members; 4a virtual functions, none of them used here, each carries its
// slot number)
class TESForm
{
public:
    virtual ~TESForm();                     // 00
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49();

    void* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    class Event;
}

// src: RTTI (BSTEventSink<T>: one virtual table pointer)
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: RTTI (IAnimationGraphManagerHolder: one virtual table pointer)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    // src: PC_PDB_2019 0x14040f520 (slot c0)
    virtual bool IsDead(bool abNotEssential) const;
    virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t unke0;                         // e0
    uint64_t unke8;                         // e8
    uint64_t unkf0;                         // f0
    uint64_t unkf8;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    void* spExtraList;                      // 100
    uint64_t unk108;                        // 108
};

// src: PC_PDB_2019 (ACTOR_LIFE_STATE)
// src: modding-community layout (the values; only the ones named here are used)
enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3
};

// src: RTTI (MagicTarget: Actor base sub-object at 110, 0x18 bytes)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
};

// src: RTTI (ActorState: Actor base sub-object at 128, 0x10 bytes)
// src: modding-community layout (move mode in bits 0 to 13, fly state in 14 to 16, life state in 17 to 20)
class ActorState
{
public:
    virtual ~ActorState();

    // src: reasoned name (the life state bits read as the enumeration)
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)uiLifeState; }

    uint32_t uiMoveMode : 14;               // 08
    uint32_t uiFlyState : 3;
    uint32_t uiLifeState : 4;
    uint32_t uiKnockState : 4;
    uint32_t uiMeleeAttackState : 3;
    uint32_t uiMoreStateBits : 4;
    uint32_t uiStateFlags2;                 // 0c
};

// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    bool IsInCombatWithActor(Actor* apOther) const;   // src: PC_PDB_2019 0x140dff960
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BGSDefaultObjectManager)
// src: reasoned name (the table of default objects, indexed by their number; the keyword that marks a quest target
// as an enemy is number 17e, at bf0)
class BGSDefaultObjectManager
{
public:
    enum
    {
        kQuestTargetEnemyKeyword = 0x17e
    };

    TESForm* objectArray[0x180];            // 00
};

// src: PC_PDB_2019 (BSTSingletonImplicit<BGSDefaultObjectManager>)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();                  // src: PC_PDB_2019 0x14006b2a0
};

// src: PC_PDB_2019 (TESQuestTarget)
class TESQuestTarget
{
public:
    // src: PC_PDB_2019 (TESQuestTarget::REF_DATA)
    // src: reasoned name (the members: two counts of target entries and a flag that hides the compass marker)
    class REF_DATA
    {
    public:
        BSPointerHandle<TESObjectREFR> GetReference(bool abActive) const;   // src: PC_PDB_2019 0x1405faf50
        BSPointerHandle<TESObjectREFR> GetTrackingRef() const;              // src: PC_PDB_2019 0x1405fb040

        uint64_t unk00;                     // 00
        uint64_t unk08;                     // 08
        uint32_t uiTrackingCount;           // 10
        uint32_t unk14;                     // 14
        uint64_t unk18;                     // 18
        uint64_t unk20;                     // 20
        uint32_t uiReferenceCount;          // 28
        uint32_t unk2c;                     // 2c
        uint64_t unk30;                     // 30
        uint64_t unk38;                     // 38
        uint64_t unk40;                     // 40
        bool bHidden;                       // 48
    };
};

// src: PC_PDB_2019 (MarkerIconTypes)
// src: reasoned name (the values used here)
enum MarkerIconTypes
{
    MARKER_ICON_QUEST = 1,
    MARKER_ICON_QUEST_DOOR = 2,
    MARKER_ICON_QUEST_ENEMY = 5
};

// src: PC_PDB_2019 (CalculateCompassMarkersFunctor)
class CalculateCompassMarkersFunctor
{
public:
    // src: PC_PDB_2019 0x140a3c050
    void CalculateCompassAngle(BSPointerHandle<TESObjectREFR> ahRef, MarkerIconTypes aeType, bool abQuest,
        bool abHostile);
};

// src: PC_PDB_2019 0x140154ea0 (TESObjectREFR::GetAsActor)
Actor* FUN_140154ea0(TESObjectREFR* apRef);
// The player.
extern Actor* DAT_145aa4388;

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the closure of a lambda in Game/Interface/HUD/HUDMarkerUtils.cpp; it captures the hostile
// flag by reference and the functor)
struct lambda_a1f1457ea9b2191ce6ebf992608a68a1
{
    BSContainer::ForEachResult operator()(const TESQuestTarget::REF_DATA* apData) const;

    bool& rbHostile;
    CalculateCompassMarkersFunctor* pThis;
};

// src: PC_PDB_2019 0x140a3ca50
// Picks the compass icon of one quest target and adds its marker.
BSContainer::ForEachResult lambda_a1f1457ea9b2191ce6ebf992608a68a1::operator()(
    const TESQuestTarget::REF_DATA* apData) const
{
    MarkerIconTypes eType = MARKER_ICON_QUEST;
    if (apData->uiReferenceCount != 0) {
        // A target with references of its own is shown as a door marker.
        eType = MARKER_ICON_QUEST_DOOR;
    } else {
        // Look the target reference up.
        // Q14: the lookup goes through an inline helper whose pointer is copied into the owning holder; a single
        // holder handed straight to the lookup zeroes the pointer before the handle call and compiles differently.
        BSScopedHandleRef<TESObjectREFR> sptargetRef(LookupRefByHandle(apData->GetReference(true)));
        if (sptargetRef) {
            // A target that carries the enemy keyword gets the enemy icon.
            // Q14: the keyword list is reached through a base class pointer taken before the default objects are
            // fetched; calling HasKeyword on the reference directly swaps two saved registers in the whole function.
            IKeywordFormBase* pKeywordForm = sptargetRef;
            BGSDefaultObjectManager& rManager = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            BGSKeyword* pEnemyKeyword =
                (BGSKeyword*)rManager.objectArray[BGSDefaultObjectManager::kQuestTargetEnemyKeyword];
            if (pKeywordForm->HasKeyword(pEnemyKeyword, 0))
                eType = MARKER_ICON_QUEST_ENEMY;
            // Until a hostile target is found, a living, conscious actor in combat with the player is one.
            if (!rbHostile) {
                Actor* pActor = FUN_140154ea0(sptargetRef);
                if (pActor)
                    rbHostile = !pActor->IsDead(false) && pActor->GetLifeState() != ACTOR_LIFE_STATE_UNCONSCIOUS
                        && pActor->IsInCombatWithActor(DAT_145aa4388);
            }
        }
    }
    // A visible target with something to point at gets its compass marker.
    if (!apData->bHidden && (apData->uiReferenceCount != 0 || apData->uiTrackingCount != 0))
        pThis->CalculateCompassAngle(apData->GetTrackingRef(), eType, true, rbHostile);
    // Go on with the next target.
    return BSContainer::kContinue;
}
}   // namespace f4m_140a3ca50

// @f4 0x140a3cbd0
namespace f4m_140a3cbd0 {
class HandleManager;
class TESWorldSpace;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

class TESObjectCELL;

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESWorldSpace* GetWorldSpace() const;   // src: PC_PDB_2019 0x14040f290

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30
    void* animationGraphEventSink;          // 38
    void* inventoryListEventSink;           // 40
    void* animationGraphManagerHolder;      // 48
    void* keywordFormBase;                  // 50
    void* actorValueOwner;                  // 58
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the list of HUD marker references the callback walks: the handles at 08, their count at 18)
class HUDMarkerRefList
{
public:
    void* unk00;                                    // 00
    BSPointerHandle<TESObjectREFR>* pHandles;       // 08
    uint32_t uiCapacity;                            // 10
    uint32_t uiPad14;                               // 14
    uint32_t uiSize;                                // 18
};

// src: reasoned name (four floats in one SSE register, readable one by one)
union HUDMarkerVector
{
    __m128 v;
    float f[4];
};

// src: PC_PDB_2019 (the closure of a lambda in Game/Interface/HUD/HUDMarkerUtils.cpp: four captures by reference)
// src: reasoned name (the captures: the marker list, the centre point, the current worldspace, the largest squared
// distance kept)
struct lambda_e16ddf2766488de3515c3a6b5dab2970
{
    HUDMarkerRefList& kMarkers;
    const NiPoint3& kCenter;
    TESWorldSpace*& pWorldSpace;
    const float& fMaxDistanceSquared;

    BSContainer::ForEachResult operator()(const uint32_t& iter, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140a3cbd0
BSContainer::ForEachResult lambda_e16ddf2766488de3515c3a6b5dab2970::operator()(const uint32_t& iter,
    bool& abRemove) const
{
    HUDMarkerRefList& markers = kMarkers;
    uint32_t uiIndex = iter;
    // A marker past the end of the list is removed.
    // Q14: every removal leaves through the one shared exit below; writing each as its own early return gives every
    // path its own copy of the store and the epilogue.
    if (uiIndex >= markers.uiSize)
        goto remove;
    {
        float fDistanceSquared;
        bool bSameWorld;
        {
            // Look the marker reference up; a marker whose reference is gone is removed. The reference is
            // dropped at the end of this block.
            // Q14: the lookup goes through an inline helper that returns the pointer; filling a plain pointer here
            // keeps the pointer in its stack slot and reads it back after every call.
            BSScopedHandleRef<TESObjectREFR> spmarker(LookupRefByHandle(markers.pHandles[uiIndex]));
            if (!spmarker)
                goto remove;
            // Squared distance from the centre point to the marker reference.
            const NiPoint3& center = kCenter;
            HUDMarkerVector centerPoint;
            centerPoint.f[0] = center.x;
            centerPoint.f[1] = center.y;
            centerPoint.f[2] = center.z;
            HUDMarkerVector offset;
            __m128 delta = _mm_sub_ps(_mm_load_ps(&spmarker->location.x), centerPoint.v);
            _mm_store_ps(offset.f, delta);
            __m128 sum = _mm_mul_ps(delta, delta);
            __m128 part = _mm_shuffle_ps(sum, sum, 0x99);
            sum = _mm_add_ss(sum, part);
            part = _mm_shuffle_ps(part, part, 0x55);
            sum = _mm_add_ss(sum, part);
            fDistanceSquared = _mm_cvtss_f32(sum);
            // Whether the marker reference is in the current worldspace.
            bSameWorld = pWorldSpace == spmarker->GetWorldSpace();
        }
        // A marker in another worldspace or too far away is removed.
        if (!bSameWorld || fDistanceSquared > fMaxDistanceSquared)
            goto remove;
    }
    // The marker is kept.
    abRemove = false;
    return BSContainer::kContinue;
remove:
    abRemove = true;
    return BSContainer::kContinue;
}
}   // namespace f4m_140a3cbd0
