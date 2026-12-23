// src/f4staging/f4blk_1410c0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1410cff60
namespace f4m_1410cff60 {
class Actor;
class BGSKeyword;
class CombatController;
class ExtraDataList;
class TBO_InstanceData;
class TESBoundObject;
class TESContainer;
class TESObjectREFR;
struct RemoveItemData;

extern unsigned DAT_1438cce04;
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
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U> BSPointerHandle(const BSPointerHandle<U, Handle> &aRhs) {
    this->iBits = aRhs.iBits;
  }
  template <class U>
  bool operator==(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits == aRhs.iBits;
  }
  template <class U>
  bool operator!=(const BSPointerHandle<U, Handle> &aRhs) const {
    return this->iBits != aRhs.iBits;
  }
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
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
      aHandle.iBits = DAT_1438cce04;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) throw() {
    const typename Interface::HandleType &rHandle = aHandle;
    Interface::GetSmartPointer(rHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class BGSKeywordForm {
public:
  virtual void KeywordMethod0();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;
  bool HasKeywordNoThrow(const BGSKeyword *apKeyword,
                         const TBO_InstanceData *apData) const throw() {
    bool bHasKeyword = HasKeyword(apKeyword, apData);
    return bHasKeyword;
  }
};

class BSReadWriteLock {
public:
  void LockForRead();
  void UnlockRead();
  unsigned uiWriterThread;
  volatile unsigned uiLock;
};
template <class T> struct BSAutoLockReadLockPolicy {
  static void Lock(T &lock) { lock.LockForRead(); }
  static void Unlock(T &lock) { lock.UnlockRead(); }
};
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;

struct BGSInventoryItem {
  TESBoundObject *pObject;
  void *pStackData;
};
struct BGSInventoryItemIterator {
  BGSInventoryItemIterator(BGSInventoryItem *apItem) : pItem(apItem) {}
  BGSInventoryItem &operator*() const { return *pItem; }
  BGSInventoryItemIterator &operator++() {
    ++pItem;
    return *this;
  }
  bool operator!=(const BGSInventoryItemIterator &aRhs) const {
    return pItem != aRhs.pItem;
  }
  BGSInventoryItem *pItem;
};
class BGSInventoryList {
public:
  char header[0x58];
  BGSInventoryItem *pData;
  unsigned __int64 uiCapacity;
  unsigned uiSize;
  char pad[0x78 - 0x6c];
  BSReadWriteLock rwLock;
  __forceinline BGSInventoryItem *begin() { return uiSize == 0 ? 0 : pData; }
  __forceinline BGSInventoryItem *end() {
    return uiSize == 0 ? 0 : pData + uiSize;
  }
};

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual void FormMethod51();
  virtual void FormMethod52();
  virtual void FormMethod53();
  virtual void FormMethod54();
  virtual void FormMethod55();
  virtual void FormMethod56();
  virtual void FormMethod57();
  virtual void FormMethod58();
  virtual void FormMethod59();
  virtual void FormMethod60();
  virtual void FormMethod61();
  virtual void FormMethod62();
  virtual void FormMethod63();
  virtual void FormMethod64();
  virtual void FormMethod65();
  virtual void FormMethod66();
  virtual void FormMethod67();
  virtual void FormMethod68();
  virtual void FormMethod69();
  virtual void FormMethod70();
  virtual void FormMethod71();
  virtual void FormMethod72();
  virtual void FormMethod73();
  char formData[8];
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void RefMethod74();
  virtual void RefMethod75();
  virtual void RefMethod76();
  virtual void RefMethod77();
  virtual void RefMethod78();
  virtual void RefMethod79();
  virtual void RefMethod80();
  virtual void RefMethod81();
  virtual void RefMethod82();
  virtual void RefMethod83();
  virtual void RefMethod84();
  virtual void RefMethod85();
  virtual void RefMethod86();
  virtual void RefMethod87();
  virtual void RefMethod88();
  virtual void RefMethod89();
  virtual void RefMethod90();
  virtual void RefMethod91();
  virtual void RefMethod92();
  virtual void RefMethod93();
  virtual void RefMethod94();
  virtual void RefMethod95();
  virtual void RefMethod96();
  virtual void RefMethod97();
  virtual void RefMethod98();
  virtual void RefMethod99();
  virtual void RefMethod100();
  virtual void RefMethod101();
  virtual void RefMethod102();
  virtual void RefMethod103();
  virtual void RefMethod104();
  virtual void RefMethod105();
  virtual void RefMethod106();
  virtual void RefMethod107();
  virtual void RefMethod108();
  virtual ObjectRefHandle RemoveItemImpl(RemoveItemData &arData);
  virtual void RefMethod110();
  virtual void RefMethod111();
  virtual void RefMethod112();
  virtual void RefMethod113();
  virtual void RefMethod114();
  virtual void RefMethod115();
  virtual void RefMethod116();
  virtual void RefMethod117();
  virtual void RefMethod118();
  virtual void RefMethod119();
  virtual void RefMethod120();
  virtual void RefMethod121();
  virtual void RefMethod122();
  virtual void RefMethod123();
  virtual void RefMethod124();
  virtual void RefMethod125();
  virtual void RefMethod126();
  virtual void RefMethod127();
  virtual void RefMethod128();
  virtual void RefMethod129();
  virtual void RefMethod130();
  virtual void RefMethod131();
  virtual void RefMethod132();
  virtual void RefMethod133();
  virtual void RefMethod134();
  virtual void RefMethod135();
  virtual void RefMethod136();
  virtual void RefMethod137();
  virtual void RefMethod138();
  virtual void RefMethod139();
  virtual void RefMethod140();
  virtual void RefMethod141();
  virtual void RefMethod142();
  virtual void RefMethod143();
  virtual void RefMethod144();
  virtual void RefMethod145();
  virtual void RefMethod146();
  virtual void RefMethod147();
  virtual void RefMethod148();
  virtual void RefMethod149();
  virtual void RefMethod150();
  virtual void RefMethod151();
  virtual void RefMethod152();
  virtual void RefMethod153();
  virtual void RefMethod154();
  virtual void RefMethod155();
  virtual void RefMethod156();
  virtual void RefMethod157();
  virtual void RefMethod158();
  virtual void RefMethod159();
  virtual void RefMethod160();
  virtual void RefMethod161();
  virtual void RefMethod162();
  virtual void RefMethod163();
  virtual void RefMethod164();
  virtual void RefMethod165();
  virtual void RefMethod166();
  virtual void RefMethod167();
  virtual void RefMethod168();
  virtual void RefMethod169();
  virtual void RefMethod170();
  virtual void RefMethod171();
  virtual void RefMethod172();
  virtual void RefMethod173();
  virtual void RefMethod174();
  virtual void RefMethod175();
  virtual void RefMethod176();
  virtual void RefMethod177();
  virtual void RefMethod178();
  virtual void RefMethod179();
  virtual void RefMethod180();
  virtual void RefMethod181();
  virtual void RefMethod182();
  virtual void RefMethod183();
  virtual void RefMethod184();
  virtual void RefMethod185();
  virtual void RefMethod186();
  virtual void RefMethod187();
  virtual void RefMethod188();
  virtual void RefMethod189();
  virtual void RefMethod190();
  virtual void RefMethod191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void RefMethod193();
  virtual void RefMethod194();
  virtual void RefMethod195();
  virtual void RefMethod196();
  virtual void RefMethod197();
  char sinks[0x50 - 0x30];
  BGSKeywordForm keywordForm;
  char referenceData[0xe0 - 0x58];
  TESBoundObject *pBaseObject;
  char loadedData[0xf8 - 0xe8];
  BGSInventoryList *pInventoryList;
  ExtraDataList *pExtraList;
  char tail[8];
  void RemoveItem(RemoveItemData &arData) throw() { RemoveItemImpl(arData); }
};

class Actor : public TESObjectREFR {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void SetPosition(const NiPoint3 &arPosition,
                           bool abUpdateCharController);
  void SetPositionNoThrow(const NiPoint3 &arPosition,
                          bool abUpdateCharController) throw() {
    SetPosition(arPosition, abUpdateCharController);
  }
};

struct ActorSource {
  Actor *pDirect;
  ActorHandle hActor;
  ActorSource(Actor *apActor, const ActorHandle &ahActor) throw()
      : pDirect(apActor),
        hActor(apActor ? *reinterpret_cast<const ActorHandle *>(&DAT_1438cce04)
                       : ahActor) {}
};
struct ActorRef {
  NiPointer<Actor> spHeld;
  Actor *pActor;
  ActorRef(const ActorSource &arSource) throw() {
    if (arSource.hActor.iBits) {
      ActorManager::GetSmartPointer(arSource.hActor, spHeld);
      pActor = spHeld;
    } else
      pActor = arSource.pDirect;
  }
  operator Actor *() const { return pActor; }
  Actor *operator->() const { return pActor; }
};

class CombatController {
public:
  char behaviorState[0x68];
  ActorHandle hAttacker, hTarget;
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
extern void FUN_1410c7fd0(CombatBehaviorThread *self, bool abFailed) throw();
extern void FUN_1410c7be0(CombatBehaviorThread *self) throw();
extern void FUN_140870280() throw();
extern void *FUN_1400030d0(unsigned __int64 aSize) throw();
extern bool FUN_140d79d30(Actor *self) throw();
extern void FUN_140d720c0(Actor *self, float afAngle) throw();
extern BGSKeyword *FUN_1401e29d0() throw();
extern bool FUN_1409cb2b0(TESObjectREFR &arRef) throw();
extern bool FUN_1409cb2f0(const TESBoundObject *apItemData) throw();
extern TESContainer *FUN_1404011f0(const TESObjectREFR *self) throw();
extern BGSInventoryItem &FUN_1401a5f80() throw();
extern unsigned FUN_1403fb480(const TESObjectREFR *self,
                              const TESBoundObject *apObject) throw();
extern bool FUN_140d89f00(const Actor *self) throw();
extern void FUN_141b10d00(BSTArrayBase *self) throw();
extern void FUN_141b10fc0(BSTArrayBase *self) throw();

extern float DAT_145ad8af8;
struct CombatPathParameters {
  char data[0x48];
  float fGoalHeading;
  char more[0x54 - 0x4c];
  float fGoalHeadingTolerance;
  char rest[0x83 - 0x58];
  unsigned char bFlag0 : 1;
  unsigned char bFlag1 : 1;
  unsigned char bUseGoalHeading : 1;
  unsigned char bIgnoreGoalHeading : 1;
};
class CombatPath {
public:
  virtual ~CombatPath();
  virtual void DeleteThis();
  virtual void PathMethod2();
  virtual void PathMethod3();
  virtual void PathMethod4();
  virtual void UpdateImpl();
  virtual void PathMethod6();
  virtual void StartImpl();
  virtual void PathMethod8();
  virtual void PathMethod9();
  virtual void PathMethod10();
  virtual void PathMethod11();
  virtual void PathMethod12();
  virtual void PathMethod13();
  virtual void PathMethod14();
  virtual void PathMethod15();
  virtual void PathMethod16();
  virtual CombatPathParameters *GetParametersImpl();
  long references;
  unsigned flags, hActor, eState;
  void Update() throw() { UpdateImpl(); }
  void Start() throw() { StartImpl(); }
  void Delete() throw() { DeleteThis(); }
  CombatPathParameters *GetParameters() throw() {
    CombatPathParameters *pParameters = GetParametersImpl();
    return pParameters;
  }
  bool Running() const { return eState >= 1 && eState <= 4; }
  __forceinline void SetGoalHeading(float afHeading) throw() {
    const float afTolerance = DAT_145ad8af8;
    CombatPathParameters *pParameters = GetParameters();
    pParameters->bIgnoreGoalHeading = false;
    pParameters->bUseGoalHeading = true;
    pParameters->fGoalHeading = afHeading;
    if (afTolerance != 1.17549435e-38f)
      pParameters->fGoalHeadingTolerance = afTolerance;
  }
};
struct CombatPathFlag {
  CombatPathFlag(__int64 aiFlags) : iFlags(aiFlags) {}
  __int64 iFlags;
};
struct CombatFlags {
  template <class Flags>
  CombatFlags(const Flags &arFlags) : iFlags(arFlags.iFlags) {}
  __int64 iFlags;
};
extern CombatPath *FUN_1411f7920(Actor *apActor, const NiPoint3 &arDestination,
                                 float afRadius,
                                 CombatFlags aParameters) throw();
extern void FUN_140863fb0(void *self, CombatPath *apObject) throw();

struct CommandFlag {
  CommandFlag(unsigned auiFlags) : uiFlags(auiFlags) {}
  unsigned uiFlags;
};
template <class Storage> class CombatFlagsT {
public:
  template <class Flags>
  CombatFlagsT(const Flags &arFlags) : uiFlags(arFlags.uiFlags) {}
  Storage uiFlags;
};
class CombatAimController {
public:
  enum PRIORITY { DisableAim = 6 };
  char data[0x40];
};
class CombatDisableAimController : public CombatAimController {
public:
  void *operator new(size_t aSize) throw() { return FUN_1400030d0(aSize); }
  CombatDisableAimController(CombatController *apCombatController,
                             PRIORITY aePriority,
                             CombatFlagsT<int> aFlags) throw();
};
struct CombatAimControllerPointer {
  CombatAimController *ptr;
};
extern void FUN_140863df0(CombatAimControllerPointer *self,
                          CombatAimController *apObject) throw();
struct CombatPathPointer {
  CombatPath *ptr;
  void Reset() throw() {
    if (ptr) {
      CombatPath *old = ptr;
      ptr = 0;
      if (old && !_InterlockedDecrement(&old->references))
        old->Delete();
    }
  }
};

struct BSTSmallArrayHeapAllocatorCore {
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    unsigned aLocal[4];
  };
  void *GetData() { return bLocal ? static_cast<void *>(aLocal) : pHeap; }
};
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self) throw();
struct StackIndexArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
  StackIndexArray() throw() {
    uiCapacity = 0;
    bLocal = true;
    FUN_141b10d00(this);
  }
  ~StackIndexArray() throw() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct RemoveItemData {
  RemoveItemData(TESBoundObject *apObject, unsigned auiCount,
                 TESObjectREFR *apOtherContainer) throw()
      : pObject(apObject), uiCount(auiCount), eReason(0),
        pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0) {}
  StackIndexArray stackData;
  TESBoundObject *pObject;
  unsigned uiCount;
  unsigned eReason;
  TESObjectREFR *pOtherContainer;
  const NiPoint3 *pDropLoc;
  const NiPoint3 *pRotate;
};
struct ExtraDataListPointer {
  ExtraDataListPointer() : ptr(0) {}
  ExtraDataListPointer(const ExtraDataListPointer &aRhs);
  ~ExtraDataListPointer();
  const ExtraDataList *ptr;
};
extern void FUN_1409cc290(TESObjectREFR &arArmorFurniture,
                          TESBoundObject &arItem, bool abFromContainer,
                          ExtraDataListPointer aspItemExtra) throw();

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  long references;
  char data[0x68 - 0x10];
  TESBoundObject *pAmmo;
};
class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESForm {
public:
  char data[0x200 - 0x20];
  TESBoundObject *pAmmo;
};
class TESFurnitureData : public TESBoundObject {
public:
  char data[0x180 - 0x20];
  TESForm *pAssociatedForm;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject,
                    TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pInstanceData = spInstanceData;
    if (pInstanceData && !_InterlockedDecrement(&pInstanceData->references))
      delete pInstanceData;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};

struct ContainerVisitor {
  BGSInventoryItem *pScratchItem;
  void *pFunctor;
};
extern void FUN_1410d48c0(TESContainer *self,
                          ContainerVisitor &arVisitor) throw();

template <class Functor>
static __forceinline void ForEachInventoryItem(Actor *apActor,
                                               Functor &arFunctor) throw() {
  BGSInventoryList *pList = apActor->pInventoryList;
  if (pList) {
    BSAutoReadLock locker(pList->rwLock);
    for (BGSInventoryItemIterator it = pList->begin(), itEnd = pList->end();
         it != itEnd; ++it) {
      if (!arFunctor(*it))
        break;
    }
  } else {
    TESContainer *pContainer = FUN_1404011f0(apActor);
    if (pContainer) {
      ContainerVisitor visitor;
      visitor.pScratchItem = &FUN_1401a5f80();
      visitor.pFunctor = &arFunctor;
      FUN_1410d48c0(pContainer, visitor);
    }
  }
}

struct FindBatteryFunctor {
  __forceinline FindBatteryFunctor(TESBoundObject *&arpBattery)
      : rpBattery(arpBattery) {}
  __forceinline bool operator()(const BGSInventoryItem &arItem) const {
    rpBattery = FUN_1409cb2f0(arItem.pObject) ? arItem.pObject : 0;
    return rpBattery == 0;
  }
  TESBoundObject *&rpBattery;
};
struct CombatAcquireObject {
  ObjectRefHandle hObject;
  char data[0x18];
  NiPoint3 Position;
  float fHeading;
};
class CombatBehaviorAcquireFurniture {
public:
  CombatPathPointer spPath;
  CombatAimControllerPointer spAimController;
  CombatAcquireObject Furniture;
  void Update();
};

static inline CombatController *GetCombatController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

// src: PC_PDB_2019 0x1410cff60
void CombatBehaviorAcquireFurniture::Update() {
  if (spPath.ptr) {
    spPath.ptr->Update();
    if (spPath.ptr->eState == 6) {
      CombatBehaviorThread *pThread = DAT_146a8c8f0;
      FUN_1410c7fd0(pThread, true);
      FUN_1410c7be0(pThread);
    } else if (!spPath.ptr->Running()) {
      if (!spAimController.ptr) {
        FUN_140863df0(&spAimController, new CombatDisableAimController(
                                            GetCombatController(),
                                            CombatAimController::DisableAim,
                                            CommandFlag(0x80000000)));
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        FUN_140863fb0(&spPath, FUN_1411f7920(spattacker, Furniture.Position,
                                             -1.0f, CombatPathFlag(5)));
        spPath.ptr->SetGoalHeading(Furniture.fHeading);
        spPath.ptr->Start();
      } else {
        spPath.Reset();
        CombatController *pController = GetCombatController();
        ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                        ActorHandle(pController->hAttacker)));
        RefSmartPointer spfurniture(Furniture.hObject);
        if (spfurniture && FUN_140d79d30(spattacker)) {
          spattacker->SetPositionNoThrow(Furniture.Position, true);
          FUN_140d720c0(spattacker, Furniture.fHeading);
          if (spfurniture->keywordForm.HasKeywordNoThrow(FUN_1401e29d0(), 0) &&
              !FUN_1409cb2b0(*spfurniture)) {
            TESBoundObject *pbattery = 0;
            FindBatteryFunctor findBattery(pbattery);
            ForEachInventoryItem(spattacker, findBattery);
            if (pbattery) {
              RemoveItemData removeItemData(pbattery, 1, spfurniture);
              spattacker->RemoveItem(removeItemData);
              FUN_1409cc290(*spfurniture, *pbattery, false,
                            ExtraDataListPointer());
            }
          } else {
            TESForm *pForm =
                static_cast<TESFurnitureData *>(spfurniture->pBaseObject)
                    ->pAssociatedForm;
            BGSObjectInstance weapon(
                pForm && pForm->cFormType == 0x2b ? pForm : 0, 0);
            if (weapon.pObject) {
              TESBoundObject *pAmmo =
                  weapon.spInstanceData
                      ? weapon.spInstanceData->pAmmo
                      : static_cast<TESObjectWEAP *>(weapon.pObject)->pAmmo;
              if (pAmmo && FUN_1403fb480(spfurniture, pAmmo) == 0) {
                RemoveItemData removeItemData(
                    pAmmo, FUN_1403fb480(spattacker, pAmmo), spfurniture);
                spattacker->RemoveItem(removeItemData);
              }
            }
          }
        } else {
          FUN_140870280();
        }
      }
    }
  } else {
    CombatController *pController = GetCombatController();
    ActorRef spattacker(ActorSource(pController->spCachedAttacker,
                                    ActorHandle(pController->hAttacker)));
    if (!FUN_140d89f00(spattacker))
      FUN_1410c7be0(DAT_146a8c8f0);
  }
}
}   // namespace f4m_1410cff60
