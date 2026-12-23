// src/f4staging/f4blk_140d90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140d956f0
namespace f4m_140d956f0 {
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

struct BSHandleRefObject : public NiRefObject {
  void ReleaseHandle() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  NiPointer &operator=(T *obj) {
    T *old = m_pObject;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      m_pObject = obj;
      if (old)
        old->ReleaseHandle();
    }
    return *this;
  }
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->ReleaseHandle();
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

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> HandleType;
  static bool GetSmartPointer(const HandleType &, NiPointer<T> &) throw();
  static HandleType GetHandle(T *p) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) !=
            iIndex)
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
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

extern void FUN_140726850(PackageLocation *self, TESObjectREFR *apRef) throw();
extern void FUN_1407186e0(TESPackage *self,
                          const PackageLocation *apPackLoc) throw();
extern void FUN_140718a60(TESPackage *self, PackageTarget *apPackTarg) throw();
extern void FUN_140e29120(AIProcess *self) throw();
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
  unsigned uiRefCount;
};

class AIProcess {
public:
  TESPackage *FUN_140e2a710() throw();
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
  virtual bool IsDead(bool abNotEssential) const throw();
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
  virtual int DoGetSitSleepState() const throw();
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned otherState : 7;
  unsigned moreState;
  unsigned GetLifeState() const { return lifeState; }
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
                            float afFleeFromDist, float afFleeToDist) throw();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage(TESPackage *apPack, bool abTempPack,
                                 bool abIsACreatedPackage,
                                 bool abAllowFromFurniture) throw();
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char combatHandles[0x37c - 0x308];
  ObjectRefHandle hDialogueItemTarget;
  char moreData[0x43c - 0x380];
  unsigned uiFlags;
  bool TestActorFlag(unsigned index) const {
    return ((m_uFlags >> index) & 1) != 0;
  }
};

class FleePackage : public TESPackage {
public:
  char AvoidRefsA[0x18];
  NiPoint3 pFleePoint;
  float fFleeTimer;
  unsigned hTeleportDoor;
  ObjectRefHandle hRefFleeTo;
  bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
  void AddAvoidedRef(ObjectRefHandle) throw();
};
extern FleePackage *FUN_140f53c40(void *, TESObjectREFR *, TESObjectCELL *,
                                  TESObjectREFR *) throw();
extern void *AllocateDefaultAlignedBytes(size_t) throw();
extern void FUN_1407296a0(PackageTarget *, TESObjectREFR *) throw();
extern void FUN_140729780(PackageTarget *, int) throw();
extern void FUN_1407266d0(PackageLocation *, unsigned) throw();
extern void FUN_140f54ec0(FleePackage *, TESObjectREFR *) throw();
extern void FUN_1407268b0(PackageLocation *, TESObjectCELL *) throw();
extern float FUN_140e2a1d0(AIProcess *) throw();
extern void FUN_140e2a1e0(AIProcess *, float) throw();
extern bool FUN_140f545f0(FleePackage *, Actor *, TESObjectREFR *) throw();
extern void FUN_140e2bb90(AIProcess *, Actor *) throw();
extern float DAT_142c5b754;

// src: PC_PDB_2019 0x140d956f0
void Actor::InitiateFlee(TESObjectREFR *apFleeRef, bool abrunonce, bool abknows,
                         bool abCombatMode, TESObjectCELL *apcell,
                         TESObjectREFR *apRef, float affleeFromDist,
                         float affleeToDist) throw() {
  MemoryContext context(0x6d);
  if (!pCurrentProcess || GetLifeState() == 6 || GetLifeState() == 3 ||
      IsDead(false) || TestActorFlag(11))
    return;
  if (DoGetSitSleepState())
    abrunonce = false;
  FleePackage *package = 0;
  if (pCurrentProcess) {
    package = static_cast<FleePackage *>(pCurrentProcess->FUN_140e2a710());
    if (!package || package->cPackType != 0x16)
      package = 0;
  }
  if (!package) {
    void *memory = AllocateDefaultAlignedBytes(sizeof(FleePackage));
    package = memory ? FUN_140f53c40(memory, apFleeRef, 0, 0) : 0;
  }
  package->AddAvoidedRef(RefManager::GetHandle(apFleeRef));
  PackageTarget *currentTarget = package->pPackTarg;
  if (!currentTarget) {
    PackageTarget target;
    FUN_140718a60(package, &target);
    currentTarget = package->pPackTarg;
  }
  FUN_1407296a0(currentTarget, apFleeRef);
  if (affleeFromDist >= 0)
    FUN_140729780(currentTarget, int(affleeFromDist));
  FUN_140e29120(pCurrentProcess);
  PackageLocation loc;
  if (affleeToDist >= 0)
    FUN_1407266d0(&loc, (unsigned)affleeToDist);
  if (apRef) {
    FUN_140726850(&loc, apRef);
    package->bEvaluatePoint = false;
    FUN_1407186e0(package, &loc);
    FUN_140f54ec0(package, apRef);
  } else if (apcell) {
    FUN_1407268b0(&loc, apcell);
    package->bEvaluatePoint = false;
    FUN_1407186e0(package, &loc);
  } else {
    RefSmartPointer spfleeDest(package->hRefFleeTo);
    if (!spfleeDest) {
      if (!(FUN_140e2a1d0(pCurrentProcess) > 0))
        FUN_140e2a1e0(pCurrentProcess, DAT_142c5b754);
      FUN_140f545f0(package, this, 0);
    }
  }
  if (!abrunonce)
    FUN_140e2bb90(pCurrentProcess, this);
  package->bknowstarget = abknows;
  package->eProcedureType = 0x11;
  package->bFleeSucceeded = false;
  package->bCombatMode = abCombatMode;
  package->fFleeTimer *= 0.0f;
  if (abCombatMode)
    package->uiPackFlags &= ~0x06000000;
  PutCreatedPackage(package, abrunonce, true, false);
}
}   // namespace f4m_140d956f0
