// src/f4staging/f4blk_140d90000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140d9a9f0
namespace f4m_140d9a9f0 {
class AIProcess;
class Actor;
class ActiveEffectList;
class ActorValueInfo;
class BGSEncounterZone;
class BGSLoadFormBuffer;
class BGSLocationRefType;
class BSFixedString;
class NiPoint3;
class PlayerCharacter;
class TESObjectREFR;
class bhkWorld;
struct BSTDefaultScatterTable;
template <class K, class V, class Table> class BSTHashMap;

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
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0) DeleteThis();
  }
  unsigned QRefCount() const { return uiRefCount & 0x3ff; }
  long uiRefCount;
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

template <class T, class U>
inline bool operator!=(const NiPointer<T> &arPointer, U *apObject) {
  return arPointer.m_pObject != apObject;
}

extern unsigned DAT_1438cce04;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  operator bool() const { return iBits != 0; }
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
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
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr) { if (apPtr->QRefCount() == 0) return HandleType(); return CreateHandle(apPtr); } return HandleType();
  }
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
  BSPointerHandleSmartPointer(const typename Interface::HandleType &aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

enum SIT_SLEEP_STATE {};
enum PROCESS_TYPE {};

class ProcessLists {
public:
  void StopCombatandAlarmonActor(Actor *apActor, bool bNotAlarm);
  void RemoveAliveActor(ActorHandle ahActor);
  void RemoveIdleChatterActorList(ActorHandle ahActor);
  void RemoveRandomDialogueActorList(ActorHandle ahActor);
  void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
  void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
  void AddReferenceUnique(ActorHandle ahActor, PROCESS_TYPE aWhichList);
  void AddActorToTempChangeList(Actor *apActor);
};
extern ProcessLists *DAT_1458cee98;
inline ProcessLists *GetProcessLists() { return DAT_1458cee98; }

struct GameState {
  char data[0x360];
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern GameState *DAT_145a73360;
struct GameUpdateState {
  char data[0x100d];
  bool bSuspended;
};
extern GameUpdateState *DAT_1458cf080;
extern PlayerCharacter *DAT_145aa4388;
inline PlayerCharacter *GetPlayer() { return DAT_145aa4388; }

class Calendar {
public:
  unsigned GetHoursPassed() const;
  float FUN_140d1dae0() const;
};
extern Calendar *DAT_1458d0ac0;

class ActorValue {
public:
  char data[0x250];
  ActorValueInfo *pInfo250;
};
template <class T> struct BSTSingletonImplicit {
  static T &QInstance();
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

class BaseExtraList {
public:
  bool HasExtra(unsigned char acType) const;
  void *pHead;
  void **ppTail;
  void *pFlags;
};
class ExtraDataList {
public:
  void *vtable;
  BaseExtraList ExtraData;
  mutable BSReadWriteLock ExtraRWLock;
  bool HasType(unsigned char acType) const {
    BSAutoReadLock locker(ExtraRWLock);
    return ExtraData.HasExtra(acType);
  }
  void FUN_140094c80();
  void SetBoneScaleMap(
      BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *apMap);
};

class BGSLocation {
public:
  static void SetRefMetaDataSeenTime(unsigned auiRefID, unsigned auiVal);
};
class BGSEncounterZone {
public:
  char data[0x32];
  unsigned char cFlags;
  bool NeverResets() const { return (cFlags & 1) != 0; }
};

class TESPackage {
public:
  char form[0x24];
  char cPackType;
  bool IsInterruptPackage();
};

struct ActorPackage {
  char lock[8];
  TESPackage *pPackage;
};

class bhkCharacterController {
public:
  char data[0x300];
  unsigned uiFlags;
};
class bhkNPCollisionObject {
public:
  virtual void CollisionMethod0();
  virtual void CollisionMethod1();
  virtual void CollisionMethod2();
  virtual void CollisionMethod3();
  virtual void CollisionMethod4();
  virtual void CollisionMethod5();
  virtual void CollisionMethod6();
  virtual void CollisionMethod7();
  virtual void CollisionMethod8();
  virtual void CollisionMethod9();
  virtual void CollisionMethod10();
  virtual void CollisionMethod11();
  virtual void CollisionMethod12();
  virtual void CollisionMethod13();
  virtual void CollisionMethod14();
  virtual void CollisionMethod15();
  virtual void CollisionMethod16();
  virtual void CollisionMethod17();
  virtual void CollisionMethod18();
  virtual void CollisionMethod19();
  virtual void CollisionMethod20();
  virtual void CollisionMethod21();
  virtual void CollisionMethod22();
  virtual void CollisionMethod23();
  virtual void CollisionMethod24();
  virtual void CollisionMethod25();
  virtual void CollisionMethod26();
  virtual void CollisionMethod27();
  virtual void CollisionMethod28();
  virtual void CollisionMethod29();
  virtual void CollisionMethod30();
  virtual void CollisionMethod31();
  virtual void CollisionMethod32();
  virtual void CollisionMethod33();
  virtual void CollisionMethod34();
  virtual void CollisionMethod35();
  virtual void CollisionMethod36();
  virtual void CollisionMethod37();
  virtual void CollisionMethod38();
  virtual void CollisionMethod39();
  virtual void CollisionMethod40();
  virtual void CollisionMethod41();
  virtual void CollisionMethod42();
  virtual void CollisionMethod43();
  virtual void CollisionMethod44();
  virtual void CollisionMethod45();
  virtual void SetWorld(bhkWorld *apWorld);
};
class ActiveEffectList {
public:
  void Revert(BGSLoadFormBuffer *apLoadGameBuffer);
};

class AIProcess {
public:
  char data[0x18];
  ActorPackage CurrentPackage;
  char more[0xdf - 0x28];
  unsigned char cProcessLevel;
  bool FUN_140e447f0() const;
  bool ActivateLastDoor(Actor *apActor);
  TESPackage *FUN_140e2a710();
  bool FUN_140e3b270() const;
  bhkCharacterController *GetCharController();
  bhkNPCollisionObject *GetPoseBound() const;
  ObjectRefHandle FUN_140e2a230();
  void SetSitSleepState(Actor *apActor, SIT_SLEEP_STATE aeState);
  void FinishDying(Actor *apActor);
  bool FUN_140e3d0a0() const;
  ObjectRefHandle FUN_140e75370() const;
  void ClearFurniture(Actor &arActor, SIT_SLEEP_STATE aNewState);
  void ClearMountDismountTimer();
  ActiveEffectList *FUN_140e73950();
  void MoveToLow();
  bool CheckforNewPackage(Actor *apActor, bool abFlag);
  void SetLastTimeProcessed(float afTime, bool aAffectMovement);
  void CheckCachedValueFlags(Actor *apActor);
};

struct IMovementPlayerControls {
  virtual void ControlsMethod0();
  virtual void ControlsMethod1();
  virtual void OnProcessLevelChanged();
};
struct MovementControllerBase {
  virtual ~MovementControllerBase();
  char data[0x120];
};
class MovementControllerNPC : public MovementControllerBase,
                              public IMovementPlayerControls {
public:
  void FUN_140f287d0();
};

class TESObjectCELL {
public:
  char form[0x10];
  unsigned uiFormFlags;
  char more[0x40 - 0x14];
  unsigned short usCellFlags;
  bool GetFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
  bool IsInterior() const { return (usCellFlags & 1) != 0; }
  bhkWorld *FUN_1403b49a0() const;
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
  virtual void RemoveChange(unsigned auiChangeFlags);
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
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  void SetHavokDeath(bool abDeath);
};

struct BSTEventSinkActiveGraph {
  virtual ~BSTEventSinkActiveGraph();
};
struct BSTEventSinkAnimationGraph {
  virtual ~BSTEventSinkAnimationGraph();
};
struct BSTEventSinkInventoryList {
  virtual ~BSTEventSinkInventoryList();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
struct IKeywordFormBase {
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual void OwnerMethod0();
  virtual void OwnerMethod1();
  virtual void OwnerMethod2();
  virtual void OwnerMethod3();
  virtual void OwnerMethod4();
  virtual void OwnerMethod5();
  virtual void OwnerMethod6();
  virtual void OwnerMethod7();
  virtual void OwnerMethod8();
  virtual void SetActorValue(const ActorValueInfo &arInfo, float afValue);
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSinkActiveGraph,
                      public BSTEventSinkAnimationGraph,
                      public BSTEventSinkInventoryList,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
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
  virtual void RefMethod97(void *apArg);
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
  char referenceData[0xb8 - 0x60];
  TESObjectCELL *pParentCell;
  char rotation[0x100 - 0xc0];
  ExtraDataList *pExtraList;
  char tail[8];
  bool GetEditorDead() const;
  bool HasLocationRefType(BGSLocationRefType *apType) const;
  BGSEncounterZone *GetEncounterZone() const;
  bool GetRefRespawns() const;
  bool GetQuestObject() const;
};
class RefrInteraction {
public:
  static void Desync(const TESObjectREFR &arRef, bool aDeleting);
};

class MagicTarget {
public:
  virtual ~MagicTarget();
  char data[0x10];
  void Dispel(bool abDeleting);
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
  virtual void SetSitSleepState(int aeState);
  unsigned moveMode : 14;
  unsigned flyState : 3;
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
  virtual void ActorMethod215();
  virtual void ActorMethod216();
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
  virtual void ActorMethod248();
  virtual void ActorMethod249();
  virtual void ActorMethod250();
  virtual void ActorMethod251();
  virtual void ActorMethod252();
  virtual void ActorMethod253();
  virtual bool IsInCombat() const;
  virtual void ActorMethod255();
  virtual void ActorMethod256();
  virtual void ActorMethod257();
  virtual void ActorMethod258();
  virtual void ActorMethod259();
  virtual void ActorMethod260();
  virtual void ActorMethod261(void *apArg);
  virtual void ActorMethod262();
  virtual void ActorMethod263();
  virtual void ActorMethod264();
  virtual void ActorMethod265();
  virtual void ActorMethod266();
  virtual void ActorMethod267();
  virtual void ActorMethod268();
  virtual void ActorMethod269();
  virtual void ActorMethod270();
  virtual void ActorMethod271();
  virtual void ActorMethod272();
  virtual void ActorMethod273();
  virtual void ActorMethod274();
  virtual void ActorMethod275();
  virtual void ActorMethod276();
  virtual void ActorMethod277();
  virtual void ActorMethod278();
  virtual void ActorMethod279();
  virtual void ActorMethod280();
  virtual void ActorMethod281();
  virtual void ActorMethod282();
  virtual void ActorMethod283();
  virtual void ActorMethod284();
  virtual void ActorMethod285();
  virtual void ActorMethod286();
  virtual void ActorMethod287();
  virtual void ActorMethod288(void *apArg);
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char mover[0x318 - 0x308];
  MovementControllerNPC *spMovementController;
  char more[0x38c - 0x320];
  float fVoiceTimer;
  char perks[0x43c - 0x390];
  unsigned uiFlags;
  char modifiers[0x478 - 0x440];
  unsigned iLastSeenTime;
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  bool GetFlag2(unsigned bit) const { return (uiFlags >> bit) & 1; }
  int GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
  }
  TESPackage *GetCurrentPackage() const {
    return pCurrentProcess ? pCurrentProcess->CurrentPackage.pPackage : 0;
  }
  __forceinline void SetLastSeenTime(unsigned auiTime) {
    iLastSeenTime = auiTime;
    if (HasLocationRefType(0)) {
      unsigned uiTime = iLastSeenTime;
      BGSEncounterZone *pZone = GetEncounterZone();
      if ((pZone && pZone->NeverResets()) || !GetRefRespawns())
        uiTime = 0xffffffff;
      BGSLocation::SetRefMetaDataSeenTime(uiFormID, uiTime);
    }
  }
  void EndInterruptPackage(bool bNotRunOnceDialogue);
  void RemoveFarSkinObject();
  void UpdateVoiceTimer(bool abForce);
  void ClearCachedFactionFightReaction(bool abClearOtherActors);
  void RestoreFullHealthAndConditions();
  void InterruptCast(bool abRefund);
  void DispelPermanentMagic(bool abActorBase, bool abRace, bool abEvery,
                            bool abWorn, bool abNow);
  void UnloadPermanentMagic();
  void DoDeathStuff();
  void PreDeleteCachedActorValues();
  void HandleCombatProcessLevelChange(PROCESS_TYPE aeOldLevel,
                                      PROCESS_TYPE aeNewLevel);
  ActorHandle GetActorHandle();
  void ClearAnimationStates();
  void ClearMagicCasters();
  bool MovetoLow(bool bTempChangeListadd);

protected:
  void Repath(bool aSkipIfComplete);
};
class PlayerCharacter : public Actor {
public:
  bool IsActorFollowingEscortingPlayer(Actor *apActor);
};
namespace PowerArmor {
void HandleLeaveHigh(Actor &arWearer, PROCESS_TYPE aNewProcessType);
}

// src: PC_PDB_2019 0x140d9a9f0
bool Actor::MovetoLow(bool bTempChangeListadd) {
  MemoryContext context(0x6f);
  if (GetProcessLevel() == 3)
    return true;
  if (GetProcessLevel() == 0) {
    RefMethod97(0);
    EndInterruptPackage(false);
    RemoveFarSkinObject();
    if (pCurrentProcess->FUN_140e447f0())
      GetProcessLists()->StopCombatandAlarmonActor(this, false);
    pExtraList->FUN_140094c80();
    uiFlags &= ~0x10;
    if (pExtraList->HasType(0xbb))
      PowerArmor::HandleLeaveHigh(*this, (PROCESS_TYPE)3);
  }
  if (pCurrentProcess && pCurrentProcess->cProcessLevel <= 1)
    SetLastSeenTime(DAT_1458d0ac0->GetHoursPassed());
  if (!(0.0f >= fVoiceTimer))
    UpdateVoiceTimer(true);
  ActorMethod288(0);
  if (GetFlag2(11))
    DAT_145aa4388->ClearCachedFactionFightReaction(true);
  uiFlags &= ~0x800;
  const ActorValueInfo *pInfo =
      BSTSingletonImplicit<ActorValue>::QInstance().pInfo250;
  SetActorValue(*pInfo, 0.0f);
  if (pCurrentProcess) {
    pCurrentProcess->ActivateLastDoor(this);
    TESPackage *pRunning = pCurrentProcess->FUN_140e2a710();
    if (pRunning &&
        ((pRunning->cPackType == 0x1c && pCurrentProcess->FUN_140e3b270()) ||
         pRunning->cPackType == 0x17))
      EndInterruptPackage(false);
  }
  GetProcessLists()->RemoveAliveActor(ActorManager::GetHandle(this));
  if (lifeState == 7) {
    ActorMethod261(0);
    RestoreFullHealthAndConditions();
    uiFlags &= ~0x40;
    if (pCurrentProcess) {
      bhkCharacterController *pController = pCurrentProcess->GetCharController();
      if (pController)
        pController->uiFlags &= ~0x8000000;
    }
    if (pParentCell) {
      bhkWorld *pWorld = pParentCell->FUN_1403b49a0();
      if (pWorld && pCurrentProcess) {
        bhkNPCollisionObject *pBound = pCurrentProcess->GetPoseBound();
        if (pBound)
          pBound->SetWorld(pWorld);
      }
    }
  }
  TESPackage *pPackage = GetCurrentPackage();
  if (pPackage && pPackage->cPackType == 0x1c &&
      RefSmartPointer(pCurrentProcess->FUN_140e2a230()) != GetPlayer())
    EndInterruptPackage(false);
  pPackage = GetCurrentPackage();
  if (pPackage && pPackage->cPackType == 0x15 && !GetFlag(30)) {
    TESObjectCELL *pPlayerCell = DAT_145aa4388->pParentCell;
    if (!pPlayerCell || !pPlayerCell->IsInterior())
      EndInterruptPackage(false);
  }
  InterruptCast(false);
  int eOldLevel = GetProcessLevel();
  DispelPermanentMagic(true, true, true, true, true);
  if ((unsigned)eOldLevel > 1) {
    static_cast<ActorState *>(this)->SetSitSleepState(0);
    uiFlags |= 0x100;
  } else {
    UnloadPermanentMagic();
    pCurrentProcess->SetSitSleepState(this, (SIT_SLEEP_STATE)0);
  }
  MagicTarget::Dispel(false);
  if (lifeState == 1) {
    DoDeathStuff();
    pCurrentProcess->FinishDying(this);
  } else if (IsDead(false) && GetProcessLevel() == 0) {
    SetHavokDeath(true);
  }
  GetProcessLists()->RemoveIdleChatterActorList(ActorManager::GetHandle(this));
  GetProcessLists()->RemoveRandomDialogueActorList(ActorManager::GetHandle(this));
  bool bContinuing = pCurrentProcess ? pCurrentProcess->FUN_140e3d0a0() : false;
  bool bInCombat = IsInCombat();
  TESPackage *pCurrent = pCurrentProcess->CurrentPackage.pPackage;
  if (pCurrent && pCurrent->IsInterruptPackage() && !bInCombat) {
    TESPackage *pDialogue = GetCurrentPackage();
    if (!pDialogue || pDialogue->cPackType != 0x15)
      EndInterruptPackage(false);
  }
  if (pCurrentProcess->FUN_140e75370())
    pCurrentProcess->ClearFurniture(*this, (SIT_SLEEP_STATE)9);
  uiFlags &= ~8;
  if (GetProcessLevel() <= 1 && GetProcessLevel() >= 0)
    pCurrentProcess->ClearMountDismountTimer();
  RefrInteraction::Desync(*this, false);
  ActiveEffectList *pEffects = pCurrentProcess->FUN_140e73950();
  if (pEffects)
    pEffects->Revert(0);
  PreDeleteCachedActorValues();
  pCurrentProcess->MoveToLow();
  if (!bTempChangeListadd) {
    GetProcessLists()->RemoveReference(ActorManager::GetHandle(this),
                                       (PROCESS_TYPE)eOldLevel);
    if (!GetEditorDead() || pCurrentProcess->cProcessLevel != 3)
      GetProcessLists()->AddReference(ActorManager::GetHandle(this),
                                      (PROCESS_TYPE)3);
  } else {
    GetProcessLists()->AddActorToTempChangeList(this);
  }
  if (!bInCombat && bContinuing)
    pCurrentProcess->CheckforNewPackage(this, false);
  if (DAT_1458cf080 && !DAT_1458cf080->bSuspended &&
      !DAT_145a73360->GetFlag(1)) {
    if (bContinuing)
      pCurrentProcess->CheckforNewPackage(this, false);
    HandleCombatProcessLevelChange((PROCESS_TYPE)eOldLevel, (PROCESS_TYPE)3);
    if (!bInCombat &&
        ((GetQuestObject() && GetFlag(13)) ||
         DAT_145aa4388->IsActorFollowingEscortingPlayer(this))) {
      pCurrentProcess->SetLastTimeProcessed(
          DAT_1458d0ac0->FUN_140d1dae0() - 1.0f, false);
      GetProcessLists()->AddReferenceUnique(GetActorHandle(), (PROCESS_TYPE)3);
    }
    m_uFlags |= 0x2000;
  }
  pCurrentProcess->CheckCachedValueFlags(this);
  RemoveChange(0x100000);
  if (spMovementController) {
    spMovementController->FUN_140f287d0();
    spMovementController->OnProcessLevelChanged();
  }
  TESObjectCELL *pCell = pParentCell;
  if (eOldLevel <= 1 && pCell && pCell->GetFlag(13))
    Repath(true);
  ClearAnimationStates();
  ClearMagicCasters();
  pExtraList->SetBoneScaleMap(0);
  return true;
}
}   // namespace f4m_140d9a9f0
