// src/f4staging/f4blk_140d90000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"

// @f4 0x140d96340
namespace f4m_140d96340 {
class Actor;
class TESObjectREFR;

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long m_uiRefCount;
};

// A counted pointer.
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    // Takes over a count that was already taken on the object.
    struct Adopt {
        Adopt(T* object) : m_pObject(object) {}
        T* m_pObject;
    };
    NiPointer(const Adopt& adopted) : m_pObject(adopted.m_pObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& other) const { return m_uiHandle == other.m_uiHandle; }
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& smartPointer);
};

// The object a handle stands for, with one count held on it; null when it is gone.  The manager fills a smart
// pointer, which is one plain pointer in memory; the count it took is handed over to the returned smart pointer.
template <class T>
inline NiPointer<T> GetSmartPointer(const BSPointerHandle<T>& handle)
{
    T* object = 0;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, reinterpret_cast<NiPointer<T>&>(object));
    return typename NiPointer<T>::Adopt(object);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
};

class AIProcess {
public:
    void RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target);
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint64_t unk30[0x5a];
};

class Actor : public TESObjectREFR {
public:
    void CleanUpOtherMobileObjects();

    AIProcess* pCurrentProcess;
};

class PlayerCharacter : public Actor {
public:
    BSPointerHandle<Actor> GetAutoAimActorSimple() const;
    void ClearAutoAim();
};

// The lists of actors by processing level.
class ProcessLists {
public:
    uint64_t unk00[8];
    BSTArray<BSPointerHandle<Actor> > highActorHandles;
};

extern ProcessLists* DAT_1458cee98;
extern PlayerCharacter* DAT_145aa4388;

// Whether the player's auto-aim target is this reference.
inline bool IsAutoAimActor(const PlayerCharacter* player, TESObjectREFR* reference)
{
    return player->GetAutoAimActorSimple() == reference->GetHandle();
}

// src: PC_PDB_2019 0x140d96340
void Actor::CleanUpOtherMobileObjects()
{
    for (uint32_t i = 0; i < DAT_1458cee98->highActorHandles.GetSize(); i++) {
        NiPointer<Actor> spactor(GetSmartPointer(DAT_1458cee98->highActorHandles[i]));
        if (spactor && spactor != this) {
            spactor->pCurrentProcess->RemoveHeadTrackTarget(spactor, this);
        }
    }

    if (DAT_145aa4388 && DAT_145aa4388->pCurrentProcess) {
        DAT_145aa4388->pCurrentProcess->RemoveHeadTrackTarget(DAT_145aa4388, this);
    }
    if (DAT_145aa4388 && IsAutoAimActor(DAT_145aa4388, this)) {
        DAT_145aa4388->ClearAutoAim();
    }
}
}   // namespace f4m_140d96340

// @f4 0x140d96a70
namespace f4m_140d96a70 {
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

class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;
extern bool FUN_140e99520(PlayerCharacter *self) throw();
extern bool FUN_140024370(Actor const *self) throw();
extern bool FUN_140db5740(Actor *self) throw();
extern TESPackage *FUN_140717660(int aPackageType) throw();
extern void FUN_140726850(PackageLocation *self, TESObjectREFR *apRef) throw();
extern void FUN_1407186e0(TESPackage *self, const PackageLocation *apPackLoc) throw();
extern void FUN_140729620(PackageTarget *self, int aeType) throw();
extern void FUN_1407296f0(PackageTarget *self, ObjectRefHandle ahRef) throw();
extern void FUN_140718a60(TESPackage *self, PackageTarget *apPackTarg) throw();
extern void FUN_140e29120(AIProcess *self) throw();
extern void FUN_140e0eaa0(Actor *self, bool abInstant, bool abMoveActor, bool abUpdate3d) throw();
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
  TESPackage *FUN_140e2a710() throw();
  bool FUN_140e38a80() const throw();
  ObjectRefHandle FUN_140e753a0() const throw();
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
  char moreData[0x43c - 0x380];
  unsigned uiFlags;
  int GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
  }
};

// src: PC_PDB_2019 0x140d96a70
void Actor::InitiateGetUpPackage() {
  MemoryContext context(0x6d);
  if (!FUN_140e99520(DAT_145aa4388) && GetProcessLevel() == 0) {
    uiFlags |= 0x100;
    if (FUN_140024370(this)) {
      FUN_140db5740(this);
      return;
    }
    TESPackage *running = pCurrentProcess->FUN_140e2a710();
    unsigned life = GetLifeState();
    if (life == 6 || life == 3)
      return;
    if (running && running->cPackType == 0x1a)
      return;
    if (pCurrentProcess->FUN_140e38a80())
      return;
    if (flyState == 4)
      return;
    TESPackage *package = FUN_140717660(0x1a);
    package->SetFlag(2, false);
    package->SetFlag(4, true);
    PackageLocation loc;
    FUN_140726850(&loc, this);
    FUN_1407186e0(package, &loc);
    PackageTarget target;
    FUN_140729620(&target, 0);
    FUN_1407296f0(&target, pCurrentProcess->FUN_140e753a0());
    FUN_140718a60(package, &target);
    package->eProcedureType = 0x13;
    FUN_140e29120(pCurrentProcess);
    PutCreatedPackage(package, true, true, false);
  } else {
    FUN_140e0eaa0(this, true, true, true);
  }
}
}   // namespace f4m_140d96a70

// @f4 0x140d96eb0
namespace f4m_140d96eb0 {
// The smart pointer filled by ResolveHandle_14000ac90 (a NiPointer<TESObjectREFR>).
struct SmartPtr_14000ac90
{
	SmartPtr_14000ac90() : pObject(0) {}
	~SmartPtr_14000ac90()
	{
		if (pObject)
			pObject->DecRefCount();
	}

	TESObjectREFR* pObject;
};

bool ResolveHandle_14000ac90(const unsigned int* apHandle, SmartPtr_14000ac90& arSmartPointer);

template <int A, int B> class BSUntypedPointerHandle
{
public:
	unsigned int m_uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

inline TESObjectREFR* LookupReference(const BSPointerHandle<TESObjectREFR>& arHandle)
{
	SmartPtr_14000ac90 spRef;
	ResolveHandle_14000ac90(&arHandle.m_uiHandle, spRef);
	return spRef.pObject;
}

class AIProcess
{
public:
	BSPointerHandle<TESObjectREFR> GetCurrentHeadTrackTarget() const;
};

class Actor
{
public:
	int GetDispositionForEmotions();

	char pad000[0x300];
	AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d96eb0 (Game/AI/Actor.cpp)
int Actor::GetDispositionForEmotions()
{
	if (pCurrentProcess)
	{
		LookupReference(pCurrentProcess->GetCurrentHeadTrackTarget());
		return 0;
	}
	return 50;
}
}   // namespace f4m_140d96eb0
