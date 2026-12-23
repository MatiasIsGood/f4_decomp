// src/f4staging/f4blk_140d90000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140d94180
namespace f4m_140d94180 {
class AIProcess;
class Actor;
class BGSScene;
class ExtraDataList;
class PackageLocation;
class PackageTarget;
class TESFaction;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle();
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;
template <int I, int J>
BSUntypedPointerHandle<I, J>::BSUntypedPointerHandle()
    : iBits(DAT_1438cce04.iBits) {}

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  template <class U>
  BSPointerHandle &operator=(const BSPointerHandle<U, Handle> &rhs) {
    this->iBits = rhs.iBits;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *p) {
    if (p && (p->uiRefCount & 0x3ff) == 0)
      return HandleType();
    return CreateHandle(p);
  }
};

extern bool FUN_14000ac90(const void *handle, void *out);
template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    typename Interface::ObjectType *resolved = 0;
    FUN_14000ac90(&aHandle, &resolved);
    this->m_pObject = resolved;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

class ActorKnowledge;
class ActorMover;
class DetectionState;
class MemoryManager;
extern bool FUN_1404099d0(TESObjectREFR *self, int aeLimb) throw();
extern void FUN_140e72c50(AIProcess *self, class Actor &arActor) throw();
extern void FUN_141b0f450(char *apInstanceBuffer,
                          unsigned int *apuiInitFence) throw();
extern void *FUN_141b0efd0(MemoryManager *self, unsigned __int64 aSize,
                           unsigned int auiAlignment,
                           bool abAlignmentRequired) throw();
extern void FUN_1407179d0(TESPackage *self, class TESPackage *apCopy) throw();
extern void FUN_140718190(TESPackage *self, int aeType) throw();
extern void FUN_140726960(PackageLocation *self,
                          class PackageLocation const *apCopy,
                          bool abNoneOK) throw();
extern void FUN_140726850(PackageLocation *self,
                          class TESObjectREFR *apRef) throw();
extern unsigned int FUN_14071a940(TESPackage *self,
                                  class Actor *apActor) throw();
extern void FUN_1407266d0(PackageLocation *self, unsigned int aiRad) throw();
extern void FUN_1407186e0(TESPackage *self,
                          class PackageLocation const *apPackLoc) throw();
extern void FUN_140718790(TESPackage *self,
                          class PackageLocation *apPackLoc) throw();
extern void FUN_140718a60(TESPackage *self,
                          class PackageTarget *apPackTarg) throw();
extern void FUN_140729620(PackageTarget *self, int aeType) throw();
extern void FUN_1407296a0(PackageTarget *self,
                          class TESObjectREFR *apRef) throw();
extern class ActorMover *FUN_140dadfb0(Actor const *self) throw();
extern bool FUN_140f20d70(ActorMover const *self) throw();
extern class ActorKnowledge *FUN_140e46390(AIProcess *self,
                                           class Actor *apOwner,
                                           class Actor *apTarget) throw();
extern class DetectionState *FUN_140f5d620(ActorKnowledge *self,
                                           int aePriority) throw();
extern bool FUN_140024370(Actor const *self) throw();
extern bool FUN_140d79b00(Actor *self, bool abIncludeMount) throw();
extern void FUN_140729780(PackageTarget *self, int aiValue) throw();
extern void FUN_140e29120(AIProcess *self) throw();
extern void FUN_140e3d1a0(AIProcess *self, bool abStart) throw();
extern void FUN_140e2bb90(AIProcess *self, class Actor *apMob) throw();
extern bool FUN_14047c180(TESObjectREFR *self, unsigned int aiMarkerIndex,
                          class Actor *apActor, bool abVal,
                          bool abAllowOverwriting) throw();
extern void FUN_140e380b0(AIProcess *self) throw();
extern void FUN_140e380d0(AIProcess *self) throw();
extern void FUN_140f1f820(ActorMover *self) throw();
extern PackageLocation *FUN_1407264f0(PackageLocation *self) throw();
extern PackageTarget *FUN_140729200(PackageTarget *self) throw();
extern void FUN_1407293e0(PackageTarget *self) throw();
extern void FUN_1407265f0(PackageLocation *self) throw();

class PackageLocation {
public:
  void *vtable;
  char data[0x18];
  PackageLocation() { FUN_1407264f0(this); }
  ~PackageLocation() { FUN_1407265f0(this); }
};

class PackageTarget {
public:
  char data[0x18];
  PackageTarget() { FUN_140729200(this); }
  ~PackageTarget() { FUN_1407293e0(this); }
};

class TESPackage {
public:
  virtual ~TESPackage();
  char form[0x18];
  unsigned uiPackFlags;
  char cPackType;
  char packData[0x40 - 0x25];
  PackageTarget *pPackTarg;
  char more[0xc0 - 0x48];
  int eProcedureType;
  void SetFlag(unsigned mask, bool on) {
    if (on)
      uiPackFlags |= mask;
    else
      uiPackFlags &= ~mask;
  }
};

class AIProcess {
public:
  char data[0x20];
  TESPackage *pCurrentPackage;
  char more[0xdf - 0x28];
  unsigned char cProcessLevel;
  ObjectRefHandle FUN_140e2a230();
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
  char form[0x18];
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
  virtual BGSScene *GetCurrentScene() const;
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
  virtual void RefMethod109();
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
  char referenceData[0x100 - 0x30];
  ExtraDataList *pExtraList;
  char tail[8];
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  char data[0x10];
};

class ActorState {
public:
  virtual void StateMethod0();
  virtual void StateMethod1();
  virtual void StateMethod2();
  virtual void StateMethod3();
  virtual void StateMethod4();
  virtual void StateMethod5();
  virtual void StateMethod6();
  virtual void StateMethod7();
  virtual void StateMethod8();
  virtual void StateMethod9();
  virtual void StateMethod10();
  virtual void StateMethod11();
  virtual void StateMethod12();
  virtual void StateMethod13();
  virtual void StateMethod14();
  virtual void StateMethod15();
  virtual void StateMethod16();
  virtual void StateMethod17();
  virtual void StateMethod18();
  virtual void StateMethod19();
  virtual void StateMethod20();
  virtual void StateMethod21();
  virtual void StateMethod22();
  virtual void StateMethod23();
  virtual void StateMethod24();
  virtual void StateMethod25();
  virtual void StateMethod26();
  virtual void StateMethod27();
  virtual void StateMethod28();
  virtual void StateMethod29();
  virtual void StateMethod30();
  virtual void StateMethod31();
  virtual void StateMethod32();
  virtual void StateMethod33();
  virtual void StateMethod34();
  virtual void StateMethod35();
  virtual int DoGetSitSleepState() const;
  unsigned moveMode : 17;
  unsigned lifeState : 4;
  unsigned otherState : 11;
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  unsigned movementFlags : 14;
  unsigned nInteractingState : 2;
  unsigned GetInteractingState() const { return nInteractingState; }
  bool InInteraction() const {
    unsigned state = GetInteractingState();
    return state == 1 || state == 3;
  }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void ActorMethod202();
  virtual void ActorMethod203();
  virtual void ActorMethod204();
  virtual void ActorMethod205();
  virtual void ActorMethod206();
  virtual void ActorMethod207();
  virtual void ActorMethod208();
  virtual void ActorMethod209();
  virtual void ActorMethod210();
  virtual void ActorMethod211();
  virtual void ActorMethod212();
  virtual void ActorMethod213();
  virtual void ActorMethod214();
  virtual unsigned ModCrimeGoldValue(TESFaction *apFaction, bool abViolent,
                                     int aiValue);
  virtual void RemoveCrimeGoldValue(TESFaction *apFaction, bool abViolent,
                                    int aiValue);
  virtual void ActorMethod217();
  virtual void ActorMethod218();
  virtual void ActorMethod219();
  virtual void ActorMethod220();
  virtual void ActorMethod221();
  virtual void ActorMethod222();
  virtual void ActorMethod223();
  virtual void ActorMethod224();
  virtual void ActorMethod225();
  virtual void ActorMethod226();
  virtual void ActorMethod227();
  virtual void ActorMethod228();
  virtual void ActorMethod229();
  virtual void ActorMethod230();
  virtual void ActorMethod231();
  virtual void ActorMethod232();
  virtual void ActorMethod233();
  virtual void ActorMethod234();
  virtual void ActorMethod235();
  virtual void ActorMethod236();
  virtual void ActorMethod237();
  virtual void ActorMethod238();
  virtual void ActorMethod239();
  virtual void ActorMethod240();
  virtual void ActorMethod241();
  virtual void ActorMethod242();
  virtual void ActorMethod243();
  virtual void ActorMethod244();
  virtual bool InitiateDialogue(Actor *, PackageLocation *, PackageLocation *);
  virtual void ActorMethod246();
  virtual void ActorMethod247();
  virtual void InitiateFlee(TESObjectREFR *apFleeRef, bool abRunOnce,
                            bool abKnows, bool abCombatMode,
                            TESObjectCELL *apCell, TESObjectREFR *apRef,
                            float afFleeFromDist, float afFleeToDist);
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage(TESPackage *apPack, bool abTempPack,
                                 bool abIsACreatedPackage,
                                 bool abAllowFromFurniture);
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char combatHandles[0x37c - 0x308];
  ObjectRefHandle hDialogueItemTarget;
};
class DetectionState {
public:
  char detectionData[0x50];
  unsigned nDetectionType : 2;
  unsigned bLOS : 1;
  unsigned b360LOS : 1;
  bool Has360LOS() const { return b360LOS != 0; }
};
class DialoguePackage : public TESPackage {
  char dialogueData[0xe8 - 0xc8];

public:
  DialoguePackage(ActorHandle, ActorHandle, bool) throw();
  static void *operator new(size_t bytes) throw();
};
extern unsigned DAT_1438cce00;
extern char DAT_1438cc980[];
inline void *DialoguePackage::operator new(size_t bytes) throw() {
  if (DAT_1438cce00 != 2)
    FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
  return FUN_141b0efd0(reinterpret_cast<MemoryManager *>(DAT_1438cc980), bytes,
                       0, false);
}
extern float DAT_14371bc78;
extern int DAT_14371a988, DAT_14371a9a0;
// src: PC_PDB_2019 0x140d94180
bool Actor::InitiateDialogue(Actor *apTarget, PackageLocation *apPackLoc,
                             PackageLocation *apPackSecondLoc) {
  MemoryContext context(0x6d);
  TESPackage *current = pCurrentProcess->pCurrentPackage;
  bool valid = true;
  if (!apTarget || !apTarget->pCurrentProcess || apTarget->InInteraction())
    valid = false;
  if (IsDead(false) && FUN_1404099d0(this, 1))
    valid = false;
  else if (valid) {
    FUN_140e72c50(pCurrentProcess, *this);
    DialoguePackage *package = new DialoguePackage(
        ActorManager::GetHandle(this), ActorManager::GetHandle(apTarget), true);
    if (current)
      FUN_1407179d0(package, current);
    FUN_140718190(package, 28);
    package->uiPackFlags |= 6;
    PackageLocation temploc;
    if (apPackLoc)
      FUN_140726960(&temploc, apPackLoc, true);
    FUN_140726850(&temploc, apTarget);
    const float extraRadius0 = DAT_14371bc78;
    FUN_1407266d0(&temploc, static_cast<unsigned>(
                                extraRadius0 + FUN_14071a940(package, this)));
    FUN_1407186e0(package, &temploc);
    PackageLocation temploc2;
    if (apPackSecondLoc)
      FUN_140726960(&temploc2, apPackSecondLoc, true);
    const float extraRadius1 = DAT_14371bc78;
    FUN_1407266d0(&temploc2, static_cast<unsigned>(
                                 extraRadius1 + FUN_14071a940(package, this)));
    FUN_140718790(package, &temploc2);
    PackageTarget target;
    FUN_140718a60(package, &target);
    package->SetFlag(0x800000, nWeaponState != 0);
    package->eProcedureType = 10;
    FUN_140729620(package->pPackTarg, 0);
    FUN_1407296a0(package->pPackTarg, apTarget);
    int distance = DAT_14371a988;
    if (!FUN_140f20d70(FUN_140dadfb0(this))) {
      DetectionState *state = 0;
      if (apTarget && pCurrentProcess && pCurrentProcess->cProcessLevel == 0) {
        ActorKnowledge *knowledge =
            FUN_140e46390(pCurrentProcess, this, apTarget);
        if (knowledge)
          state = FUN_140f5d620(knowledge, 3);
      }
      if ((state ? state->Has360LOS() : false) ||
          (!FUN_140024370(this) && !InInteraction() &&
           DoGetSitSleepState() != 0 && FUN_140d79b00(apTarget, false)))
        distance = DAT_14371a9a0;
    }
    if (DoGetSitSleepState() == 3)
      FUN_140729780(package->pPackTarg, distance + 20);
    else
      FUN_140729780(package->pPackTarg, distance);
    FUN_140e29120(pCurrentProcess);
    FUN_140e3d1a0(pCurrentProcess, false);
    FUN_140e2bb90(pCurrentProcess, this);
    RefSmartPointer sptarget(apTarget->pCurrentProcess->FUN_140e2a230());
    if (sptarget)
      FUN_14047c180(sptarget, 0, apTarget, true, false);
    PutCreatedPackage(package, false, true, false);
    hDialogueItemTarget = ActorManager::GetHandle(apTarget);
    FUN_140e380b0(pCurrentProcess);
    FUN_140e380d0(pCurrentProcess);
    {
      MemoryContext movementContext(0x4a);
      FUN_140f1f820(FUN_140dadfb0(this));
    }
  }
  return valid;
}
}   // namespace f4m_140d94180

// @f4 0x140d949c0
namespace f4m_140d949c0 {
class AIProcess;
class Actor;
class AlarmPackage;
class BGSScene;
class Crime;
class ExtraDataList;
class FleePackage;
class PackageLocation;
class PackageTarget;
class TESFaction;
class TESObjectCELL;
class TESObjectREFR;
class TESPackage;

extern __declspec(thread) unsigned DAT_146a8c9c0;
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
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
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static HandleType GetHandle(T *apPtr);
  static bool GetSmartPointer(const HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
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

template <class Interface>
class BSPointerHandleSmartPointer
    : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<ActorManager> ActorSmartPointer;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

extern bool FUN_140dff300(Actor const *self);
extern bool FUN_140e2cc60(AIProcess const *self);
extern void FUN_140e2add0(AIProcess *self, bool abFlag);
extern TESFaction *FUN_140d7ed10(Actor const *self);
extern bool FUN_140f50a50(Crime *self);
extern bool FUN_1403f4da0(TESObjectREFR const *self);
extern bool FUN_140d97220(Actor *self);
extern TESPackage *FUN_140e2a710(AIProcess *self);
extern void FUN_140f54d30(FleePackage *self, ObjectRefHandle ahRef);
extern int FUN_140e43f30(AIProcess const *self);
extern bool FUN_1405a60f0(TESFaction *self);
extern bool FUN_140e3b430(AIProcess *self, Actor *apActor, Actor *apTarget,
                          Actor *apAlly);
extern void FUN_140e43f50(AIProcess *self, int ivalue);
extern TESPackage *FUN_140d7f840(Actor *self);
extern bool FUN_14071c7d0(TESPackage *self);
extern TESPackage *FUN_14008b6a0(ExtraDataList const *self);
extern void FUN_140e3b8d0(AIProcess *self, Actor *apActor, Crime *apCrime);
extern void FUN_140e72c50(AIProcess *self, Actor &arActor);
extern bool FUN_140f51430(AlarmPackage *self, Crime *apCrime);
extern void FUN_140f51320(AlarmPackage *self, Crime *apcrime);
extern void FUN_140d892e0(Actor *self, bool bNotRunOnceDialogue);
extern void FUN_140daeda0(Actor *self, float afDecelerationMult);
extern void *FUN_1400030d0(unsigned __int64 aSize);
extern void FUN_140718190(TESPackage *self, int aeType);
extern void FUN_140726850(PackageLocation *self, TESObjectREFR *apRef);
extern void FUN_1407186e0(TESPackage *self, PackageLocation const *apPackLoc);
extern void FUN_140718a60(TESPackage *self, PackageTarget *apPackTarg);
extern void FUN_140729620(PackageTarget *self, int aeType);
extern void FUN_1407296f0(PackageTarget *self, ObjectRefHandle ahRef);
extern void FUN_1407296a0(PackageTarget *self, TESObjectREFR *apRef);
extern void FUN_140e29120(AIProcess *self);
extern void FUN_140e2bb90(AIProcess *self, Actor *apMob);
extern void FUN_140e2a2a0(AIProcess *self, Actor *apActor,
                          ObjectRefHandle ahRef);
extern void FUN_140f50410(Crime *self, ActorHandle ahActor);
extern void FUN_140e2a770(AIProcess *self, int ainumb);
extern AlarmPackage *FUN_140f51070(AlarmPackage *self, Crime *apCrime);
extern PackageLocation *FUN_1407264f0(PackageLocation *self);
extern PackageTarget *FUN_140729200(PackageTarget *self);
extern void FUN_1407293e0(PackageTarget *self);
extern void FUN_1407265f0(PackageLocation *self);

extern Actor *DAT_145aa4388;
extern int DAT_14371aef8;

class Crime {
public:
  char header[8];
  ObjectRefHandle hVictim;
  ActorHandle hCriminal;
  bool bAlarmSent;
  char witnesses[0x4c - 0x11];
  bool bFactionChanged;
  char pad[0x58 - 0x4d];
  int iCrimeGold;
  TESFaction *pFaction;
  ObjectRefHandle GetVictim() const { return hVictim; }
  ActorHandle GetCriminal() const { return hCriminal; }
  int GetCrimeGold() const { return iCrimeGold; }
};

class BGSScene {
public:
  char form[0x28];
  unsigned uiSceneFlags;
  char data[0xb8 - 0x2c];
  unsigned uiDataFlags;
  bool GetDataFlag(unsigned bit) const { return (uiDataFlags >> bit) & 1; }
};

class PackageLocation {
public:
  void *vtable;
  char data[0x18];
  PackageLocation() { FUN_1407264f0(this); }
  ~PackageLocation() { FUN_1407265f0(this); }
};

class PackageTarget {
public:
  char data[0x18];
  PackageTarget() { FUN_140729200(this); }
  ~PackageTarget() { FUN_1407293e0(this); }
};

class TESPackage {
public:
  virtual ~TESPackage();
  char form[0x18];
  unsigned uiPackFlags;
  char cPackType;
  char packData[0x40 - 0x25];
  PackageTarget *pPackTarg;
  char more[0xc0 - 0x48];
  int eProcedureType;
  bool GetFlag(unsigned bit) const { return (uiPackFlags >> bit) & 1; }
  void SetFlag(unsigned mask, bool on) {
    if (on)
      uiPackFlags |= mask;
    else
      uiPackFlags &= ~mask;
  }
};

class FleePackage : public TESPackage {};

class AlarmPackage : public TESPackage {
public:
  char alarmData[0xe0 - 0xc8];
};

class AIProcess {
public:
  char data[0x20];
  TESPackage *pCurrentPackage;
  char more[0xdf - 0x28];
  unsigned char cProcessLevel;
  ObjectRefHandle FUN_140e2a230();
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
  char form[0x18];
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
  virtual BGSScene *GetCurrentScene() const;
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
  virtual void RefMethod109();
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
  char referenceData[0x100 - 0x30];
  ExtraDataList *pExtraList;
  char tail[8];
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  char data[0x10];
};

class ActorState {
public:
  virtual void StateMethod0();
  virtual void StateMethod1();
  virtual void StateMethod2();
  virtual void StateMethod3();
  virtual void StateMethod4();
  virtual void StateMethod5();
  virtual void StateMethod6();
  virtual void StateMethod7();
  virtual void StateMethod8();
  virtual void StateMethod9();
  virtual void StateMethod10();
  virtual void StateMethod11();
  virtual void StateMethod12();
  virtual void StateMethod13();
  virtual void StateMethod14();
  virtual void StateMethod15();
  virtual void StateMethod16();
  virtual void StateMethod17();
  virtual void StateMethod18();
  virtual void StateMethod19();
  virtual void StateMethod20();
  virtual void StateMethod21();
  virtual void StateMethod22();
  virtual void StateMethod23();
  virtual void StateMethod24();
  virtual void StateMethod25();
  virtual void StateMethod26();
  virtual void StateMethod27();
  virtual void StateMethod28();
  virtual void StateMethod29();
  virtual void StateMethod30();
  virtual void StateMethod31();
  virtual void StateMethod32();
  virtual void StateMethod33();
  virtual void StateMethod34();
  virtual void StateMethod35();
  virtual int DoGetSitSleepState() const;
  unsigned moveMode : 17;
  unsigned lifeState : 4;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void ActorMethod201();
  virtual void ActorMethod202();
  virtual void ActorMethod203();
  virtual void ActorMethod204();
  virtual void ActorMethod205();
  virtual void ActorMethod206();
  virtual void ActorMethod207();
  virtual void ActorMethod208();
  virtual void ActorMethod209();
  virtual void ActorMethod210();
  virtual void ActorMethod211();
  virtual void ActorMethod212();
  virtual void ActorMethod213();
  virtual void ActorMethod214();
  virtual unsigned ModCrimeGoldValue(TESFaction *apFaction, bool abViolent, int aiValue);
  virtual void RemoveCrimeGoldValue(TESFaction *apFaction, bool abViolent, int aiValue);
  virtual void ActorMethod217();
  virtual void ActorMethod218();
  virtual void ActorMethod219();
  virtual void ActorMethod220();
  virtual void ActorMethod221();
  virtual void ActorMethod222();
  virtual void ActorMethod223();
  virtual void ActorMethod224();
  virtual void ActorMethod225();
  virtual void ActorMethod226();
  virtual void ActorMethod227();
  virtual void ActorMethod228();
  virtual void ActorMethod229();
  virtual void ActorMethod230();
  virtual void ActorMethod231();
  virtual void ActorMethod232();
  virtual void ActorMethod233();
  virtual void ActorMethod234();
  virtual void ActorMethod235();
  virtual void ActorMethod236();
  virtual void ActorMethod237();
  virtual void ActorMethod238();
  virtual void ActorMethod239();
  virtual void ActorMethod240();
  virtual void ActorMethod241();
  virtual void ActorMethod242();
  virtual void ActorMethod243();
  virtual void ActorMethod244();
  virtual void ActorMethod245();
  virtual void ActorMethod246();
  virtual void ActorMethod247();
  virtual void InitiateFlee(TESObjectREFR *apFleeRef, bool abRunOnce, bool abKnows, bool abCombatMode, TESObjectCELL *apCell, TESObjectREFR *apRef, float afFleeFromDist, float afFleeToDist);
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsACreatedPackage, bool abAllowFromFurniture);
  virtual void ActorMethod251();
  virtual void ActorMethod252();
  virtual void ActorMethod253();
  virtual bool IsInCombat() const;
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char more[0x43c - 0x308];
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool GetFlag2(unsigned bit) const { return (uiFlags >> bit) & 1; }
  ActorHandle FUN_140d89690();
  AIProcess *GetCurrentProcess() const { return pCurrentProcess; }
  int GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
  }
  __forceinline bool IsPlayerResistingArrest() const {
    TESFaction *faction = FUN_140d7ed10(this);
    return faction && FUN_1405a60f0(faction);
  }
  TESPackage *GetCurrentPackage() const {
    TESPackage *pPackage = 0;
    if (pCurrentProcess)
      pPackage = FUN_140e2a710(pCurrentProcess);
    return pPackage;
  }
  void InitiateAlarm(Crime *apCrime, int aiProcedureIndex, bool abSendAlarm,
                     Actor *apActor);
};

// src: PC_PDB_2019 0x140d949c0
void Actor::InitiateAlarm(Crime *apCrime, int aiProcedureIndex,
                          bool abSendAlarm, Actor *apActor) {
  MemoryContext context(0x6d);
  if (lifeState == 6 || lifeState == 3)
    return;
  if (IsInCombat())
    return;
  if (FUN_140dff300(this))
    return;
  if (apActor && FUN_140e2cc60(apActor->pCurrentProcess))
    return;
  if (GetFlag(3)) {
    BGSScene *scene = GetCurrentScene();
    if (!scene || !scene->GetDataFlag(4))
      return;
    scene->uiSceneFlags |= 0x100000;
  }
  if (GetFlag(30)) {
    if (apCrime && !apActor) {
      ActorSmartPointer spcriminal(apCrime->GetCriminal());
      apActor = spcriminal;
      if (!apActor)
        return;
    }
    if (pCurrentProcess)
      FUN_140e2add0(pCurrentProcess, true);
    if (apCrime) {
      TESFaction *crimeFaction = apCrime->pFaction;
      TESFaction *faction = FUN_140d7ed10(this);
      ActorSmartPointer spcriminal(apCrime->GetCriminal());
      if (faction && crimeFaction != faction) {
        if (!apCrime->bFactionChanged) {
          apCrime->pFaction = faction;
          if (spcriminal) {
            spcriminal->RemoveCrimeGoldValue(crimeFaction,
                                             FUN_140f50a50(apCrime),
                                             -apCrime->GetCrimeGold());
            spcriminal->ModCrimeGoldValue(faction, FUN_140f50a50(apCrime),
                                          apCrime->GetCrimeGold());
          }
        } else {
          return;
        }
      }
      apCrime->bFactionChanged = true;
      if (spcriminal) {
        if (spcriminal != DAT_145aa4388 && !spcriminal->IsInCombat() &&
            FUN_1403f4da0(spcriminal)) {
          if (!FUN_140d97220(spcriminal))
            spcriminal->InitiateFlee(this, false, true, true, 0, 0, -1.0f,
                                     -1.0f);
          FleePackage *flee =
              dynamic_cast<FleePackage *>(spcriminal->GetCurrentPackage());
          if (flee)
            FUN_140f54d30(flee, RefManager::GetHandle(this));
        }
      }
    }
    int iMaxGuards = DAT_14371aef8;
    if (FUN_140e43f30(apActor->pCurrentProcess) >= iMaxGuards)
      return;
    if (GetProcessLevel() == 0 &&
        ((apActor == DAT_145aa4388 && IsPlayerResistingArrest()) ||
         apActor->GetFlag2(15))) {
      FUN_140e3b430(pCurrentProcess, this, apActor, 0);
      return;
    }
    FUN_140e43f50(apActor->pCurrentProcess, 1);
  }
  if (DoGetSitSleepState() == 7)
    InitiateGetUpPackage();
  TESPackage *package = FUN_140d7f840(this);
  if (package && FUN_14071c7d0(package))
    package = FUN_14008b6a0(pExtraList);
  if (apCrime) {
    ActorSmartPointer spcriminal(apCrime->GetCriminal());
    if ((IsInCombat() || IsDead(false) || FUN_140d97220(this) ||
         (package && package->GetFlag(22) &&
          apCrime->GetVictim() != pCurrentProcess->FUN_140e2a230())) &&
        abSendAlarm && !IsDead(false) && !apCrime->bAlarmSent)
      FUN_140e3b8d0(pCurrentProcess, this, apCrime);
  }
  FUN_140e72c50(pCurrentProcess, *this);
  if (GetCurrentPackage()) {
    if (GetCurrentPackage()->cPackType == 0x15) {
      AlarmPackage *alarm = static_cast<AlarmPackage *>(GetCurrentPackage());
      if (alarm) {
        if (!apCrime)
          return;
        ActorSmartPointer spcriminal(apCrime->GetCriminal());
        if (RefSmartPointer(pCurrentProcess->FUN_140e2a230()) ==
                spcriminal &&
            !FUN_140f51430(alarm, apCrime))
          FUN_140f51320(alarm, apCrime);
        return;
      }
    } else if (FUN_14071c7d0(GetCurrentPackage())) {
      FUN_140d892e0(this, false);
    }
  }
  FUN_140daeda0(this, 1.0f);
  TESPackage *current = pCurrentProcess->pCurrentPackage;
  void *memory = FUN_1400030d0(sizeof(AlarmPackage));
  AlarmPackage *alarm =
      memory ? FUN_140f51070(static_cast<AlarmPackage *>(memory), apCrime) : 0;
  FUN_140718190(alarm, 0x15);
  if (current) {
    alarm->SetFlag(0x800000, current->GetFlag(23));
    alarm->SetFlag(0x200000, current->GetFlag(21));
  }
  alarm->uiPackFlags |= 6;
  PackageLocation loc;
  if (apCrime) {
    ActorSmartPointer spcriminal(apCrime->GetCriminal());
    FUN_140726850(&loc, spcriminal);
  } else {
    FUN_140726850(&loc, apActor);
  }
  FUN_1407186e0(alarm, &loc);
  PackageTarget target;
  FUN_140718a60(alarm, &target);
  alarm->eProcedureType = 0xb;
  FUN_140729620(alarm->pPackTarg, 0);
  if (apCrime)
    FUN_1407296f0(alarm->pPackTarg, apCrime->GetCriminal());
  else
    FUN_1407296a0(alarm->pPackTarg, apActor);
  FUN_140e29120(pCurrentProcess);
  FUN_140e2bb90(pCurrentProcess, this);
  PutCreatedPackage(alarm, false, true, false);
  if (apCrime) {
    FUN_140e2a2a0(pCurrentProcess, apActor, apCrime->GetCriminal());
    FUN_140f50410(apCrime, FUN_140d89690());
  } else {
    FUN_140e2a2a0(GetCurrentProcess(), apActor, RefManager::GetHandle(apActor));
  }
  FUN_140e2a770(pCurrentProcess, aiProcedureIndex);
}
}   // namespace f4m_140d949c0
