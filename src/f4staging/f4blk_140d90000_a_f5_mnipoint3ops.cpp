// src/f4staging/f4blk_140d90000_a_f5_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include <intrin.h>

// @f4 0x140d9a170
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140d9a170 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
class AIProcess;
class Actor;
class ActorMover;
class ActorValueInfo;
class BGSLocationRefType;
class NiAVObject;
class RagDollData;
class TESObjectREFR;

extern __declspec(thread) unsigned DAT_146a8c9c0;
extern __declspec(thread) unsigned DAT_146a8c8bc;
inline bool GetThreadFlag(unsigned bit) { return (DAT_146a8c8bc >> bit) & 1; }
class MemoryContext {
  unsigned previous;

public:
  MemoryContext(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContext() { DAT_146a8c9c0 = previous; }
};



struct NullHandleVal { unsigned iBits; };
extern NullHandleVal DAT_1438cce04;
template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04.iBits) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  bool operator==(const BSPointerHandle &aRhs) const {
    return this->iBits == aRhs.iBits;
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
  static HandleType CreateHandle(T *apPtr);
  static HandleType GetHandle(T *apPtr) {
    if (apPtr) { if ((apPtr->m_uiRefCount & 0x3ff) == 0) return HandleType(); return CreateHandle(apPtr); } return HandleType();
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
        ((unsigned)spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return static_cast<T *>(spSmartPointerOut) != 0;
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
typedef BSPointerHandleSmartPointer<RefManager> RefSmartPointer;

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned auiIndex) const {
    return static_cast<const T *>(data)[auiIndex];
  }
  unsigned FindHandleBits(int aBits) const {
    unsigned iIndex = 0xffffffff;
    for (unsigned i = 0; i < size; ++i) {
      if (iIndex != 0xffffffff) break;
      if (static_cast<int>(static_cast<const T *>(data)[i].iBits) == aBits)
        iIndex = i;
    }
    return iIndex;
  }
  int Find(const T &aItem) const {
    int iIndex = -1;
    unsigned uiSize = size;
    for (unsigned i = 0; i < uiSize && iIndex == -1; ++i) {
      if ((*this)[i] == aItem)
        iIndex = i;
    }
    return iIndex;
  }
};

enum SIT_SLEEP_STATE {};
enum PROCESS_TYPE {};

class ProcessLists {
public:
  char data[0x40];
  BSTArray<ActorHandle> HighActorHandleArray;
  void InsertAliveActor(ActorHandle ahActor);
  void RemoveReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
  void AddReference(ActorHandle ahActor, PROCESS_TYPE aWhichList);
};
extern ProcessLists *DAT_1458cee98;
inline ProcessLists *GetProcessLists() { return DAT_1458cee98; }


struct GameState {
  char data[0x360];
  unsigned uiFlags;
  bool GetFlag(unsigned bit) const { return (uiFlags >> bit) & 1; }
};
extern GameState *DAT_145a73360;
extern Actor *DAT_145aa4388;
extern float DAT_14371a0a0;
extern float DAT_1437926d0;

class ActorValue {
public:
  void *pad0;
  ActorValueInfo *actionPoints;
  char pad1[0xd8 - 0x10];
  ActorValueInfo *health;
  char pad2[0x240 - 0xe0];
  ActorValueInfo *stamina;
};
template <class T> struct BSTSingletonImplicit {
  static T &QInstance();
};

class BGSLoadGameSubBuffer {
public:
  char *pBuffer;
};

class ExtraDataList {
public:
  bool FUN_14008fc90();
  void FUN_14008fc80();
  RagDollData *GetRagDollData();
  const BGSLoadGameSubBuffer &GetSavedHavokData() const;
};

class BGSLocation {
public:
  static void SetRefMetaDataSeenTime(unsigned auiRefID, unsigned auiVal);
};

class ActorMover {
public:
  bool IsPathing() const;
};

class TESPackage {
public:
  char form[0x24];
  char cPackType;
};

struct ActorPackage {
  char lock[8];
  TESPackage *pPackage;
  char data[0x24 - 0x10];
  unsigned uiModifiedPackageFlag;
  bool GetFlag(unsigned bit) const {
    return (uiModifiedPackageFlag >> bit) & 1;
  }
};

class AIProcess {
public:
  AIProcess *ResetProcRetThis() {
    TESPackage *pRunning = FUN_140e2a710();
    if (pRunning && pRunning->cPackType == 6)
      SetProcedureIndexRunning(0);
    return this;
  }
public:
  char data[0x18];
  ActorPackage CurrentPackage;
  char more[0xdf - 0x40];
  unsigned char cProcessLevel;
  ActorPackage *GetCurrentPackage() {
    return CurrentPackage.pPackage ? &CurrentPackage : 0;
  }
  void ClearFurniture(Actor &arActor, SIT_SLEEP_STATE aNewState);
  void SetSitSleepState(Actor *apActor, SIT_SLEEP_STATE aeState);
  bool CheckforNewPackage(Actor *apActor, bool abFlag);
  void MoveToHigh(Actor &arActor);
  void FadeOut(Actor *apActor, TESObjectREFR *apRef, bool abTeleport);
  bool FadeUpdate(Actor *apActor, float afFadeDuration);
  void SetElevatorFadeTimer(float afTime);
  void ClearFaceAnimationData();
  bool FUN_140e2adb0() const;
  void SetLastSeenLocationFromTarget();
  TESPackage *FUN_140e2a710();
  void SetProcedureIndexRunning(int ainumb);
  bool IsAFollower() const;
  ObjectRefHandle FUN_140e2a230();
  void FUN_140e2aff0(bool abFlag);
  void CheckCachedValueFlags(Actor *apActor);
  void FUN_140e78c30(Actor &arActor);
  void FadeIn(Actor *apActor, bool abTeleport);
};

inline TESPackage *GetRunningPackage(AIProcess *apProcess) {
  return apProcess ? apProcess->FUN_140e2a710() : 0;
}

inline void ResetProcedure(AIProcess *apProcess) {
  if (!apProcess)
    return;
  TESPackage *pPackage = apProcess->FUN_140e2a710();
  if (!pPackage || pPackage->cPackType != 6)
    return;
  apProcess->SetProcedureIndexRunning(0);
}
inline TESPackage *GetRunningPackage2(AIProcess *apProcess) {
  if (!apProcess)
    return 0;
  return apProcess->FUN_140e2a710();
}
struct IMovementPlayerControls {
  virtual void ControlsMethod0();
  virtual void ControlsMethod1();
  virtual void OnMoveToHigh();
};
struct MovementControllerBase {
  virtual ~MovementControllerBase();
  char data[0x120];
};
class MovementControllerNPC : public MovementControllerBase,
                              public IMovementPlayerControls {
public:
  void FUN_140f28710();
};

class TESObjectCELL {
public:
  char form[0x10];
  unsigned uiFormFlags;
  bool GetFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
};

class TESRace {
public:
  char data[0x1d8];
  unsigned uiRaceFlags;
  bool GetFlag(unsigned bit) const { return (uiRaceFlags >> bit) & 1; }
};

class TESActorBaseData {
public:
  void *vtable;
  unsigned uiActorBaseFlags;
  bool GetFlag(unsigned bit) const { return (uiActorBaseFlags >> bit) & 1; }
  void FUN_140149720(int aiFlag, bool abVal, bool abAddChange);
};
class TESNPC {
public:
  char form[0x68];
  TESActorBaseData ActorData;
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
  virtual bool AddChange(unsigned auiChangeFlags);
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
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  unsigned short usInGameFormFlags;
  unsigned char cFormType;
  bool GetFormFlag(unsigned bit) const { return (uiFormFlags >> bit) & 1; }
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
  bool HasAnimationGraphManager() const;
};
struct IKeywordFormBase {
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual void OwnerMethod0();
  virtual void OwnerMethod1();
  virtual void OwnerMethod2();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const;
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
  virtual void MoveHavok(bool abForceRec);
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
  char rotation[0xd0 - 0xc0];
  NiPoint3 Location;
  char padding[4];
  TESNPC *pObjectReference;
  char more[0x100 - 0xe8];
  ExtraDataList *pExtraList;
  char tail[8];
  bool GetEditorDead() const;
  bool HasLocationRefType(BGSLocationRefType *apType) const;
};
extern NiAVObject *FUN_140405e50(TESObjectREFR const *self);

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
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  virtual void ActorMethod198();
  virtual void ActorMethod199();
  virtual void ActorMethod200();
  virtual void DrawWeaponMagicHands(bool abDraw);
  virtual void ActorMethod202();
  virtual void ActorMethod203();
  virtual void ActorMethod204();
  virtual void ActorMethod205();
  virtual void ActorMethod206();
  virtual void ActorMethod207();
  virtual void ActorMethod208();
  virtual void ActorMethod209();
  virtual void ActorMethod210();
  virtual void PotentiallyFixRagdollState();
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
  virtual void UpdateAlpha();
  virtual void ActorMethod252();
  virtual void ActorMethod253();
  virtual bool IsInCombat() const;
  char sinks[0x2d0 - 0x138];
  unsigned m_uFlags;
  char editorLoc[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char mover[0x318 - 0x308];
  MovementControllerNPC *spMovementController;
  char more[0x418 - 0x320];
  TESRace *pRace;
  char perks[0x43c - 0x420];
  unsigned uiFlags;
  char modifiers[0x478 - 0x440];
  unsigned iLastSeenTime;
  bool GetFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
  int GetProcessLevel() const {
    return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
  }
  void SetLastSeenTime(unsigned auiTime) {
    iLastSeenTime = auiTime;
    if (HasLocationRefType(0))
      BGSLocation::SetRefMetaDataSeenTime(uiFormID, iLastSeenTime);
  }
  void SetFaceToArchetypeExpression();
  bool IsFleeing();
  ActorHandle GetActorHandle();
  ActorMover *GetCurrentActorMover() const;
  bool IsFollowing(Actor *apLeader);
  bool MoveToSafePoint(bool abForceMove);
  void UpdatePackageStartLocation();
  void UnlockLockDoorsProcedure();
  void HandleCombatProcessLevelChange(PROCESS_TYPE aeOldLevel,
                                      PROCESS_TYPE aeNewLevel);
  void StartDeferredKill(bool abFromScript);
  void InitValues();
  bool MovetoHigh();

protected:
  void Repath(bool aSkipIfComplete);
  void CheckActorValueDamaged(const ActorValueInfo &arInfo);
};

// src: PC_PDB_2019 0x140d9a170
bool Actor::MovetoHigh() {
  MemoryContext context(0x6d);
  SetFaceToArchetypeExpression();
  if (pCurrentProcess && pCurrentProcess->cProcessLevel != 0 &&
      (!GetEditorDead() || GetThreadFlag(3))) {
    bool bLoading = DAT_145a73360->GetFlag(1) || GetFormFlag(21);
    SetLastSeenTime(0);
    if (GetProcessLevel() != 1 && !DAT_145a73360->GetFlag(1)) {
      pCurrentProcess->ClearFurniture(*this, (SIT_SLEEP_STATE)9);
      pCurrentProcess->SetSitSleepState(this, (SIT_SLEEP_STATE)0);
    }
    if (!IsInCombat() && pCurrentProcess && !bLoading)
      pCurrentProcess->CheckforNewPackage(this, true);
    IsFleeing();
    if (!IsDead(false))
      GetProcessLists()->InsertAliveActor(GetActorHandle());
    bool bWeaponDrawn = false;
    int eOldLevel = 3;
    if (pCurrentProcess) {
      eOldLevel = pCurrentProcess->cProcessLevel;
      ActorPackage *pPackage = pCurrentProcess->GetCurrentPackage();
      if (pPackage)
        bWeaponDrawn = pPackage->GetFlag(23);
      GetProcessLists()->RemoveReference(GetActorHandle(),
                                     (PROCESS_TYPE)eOldLevel);
    }
    bool bMove = false;
    bool bForce = false;
    if (!GetFormFlag(14)) {
      if (pExtraList->FUN_14008fc90()) {
        bMove = true;
        pExtraList->FUN_14008fc80();
        const ActorValueInfo *pHealth =
            BSTSingletonImplicit<ActorValue>::QInstance().health;
        if (GetActorValue(*pHealth) > 0.0f)
          bForce = bMove;
      } else if (NiPoint3::ZERO == Location) {
        bMove = true;
      } else if (!DAT_145a73360->GetFlag(1)) {
        if (eOldLevel == 2 || eOldLevel == 3)
          bMove = true;
      }
    }
    if (GetCurrentActorMover()->IsPathing() &&
        (flyState == 0 || flyState == 5)) {
      bForce = true;
      bMove = true;
    }
    if (bMove && !IsFollowing(DAT_145aa4388))
      MoveToSafePoint(bForce);
    UpdatePackageStartLocation();
    pCurrentProcess->MoveToHigh(*this);
    GetProcessLists()->AddReference(ActorManager::GetHandle(this),
                                (PROCESS_TYPE)0);
    if (pParentCell && pParentCell->GetFlag(4)) {
      pCurrentProcess->FadeOut(this, 0, false);
      pCurrentProcess->FadeUpdate(this, DAT_14371a0a0);
      pCurrentProcess->SetElevatorFadeTimer(DAT_1437926d0);
    }
    pCurrentProcess->ClearFaceAnimationData();
    if (!IsDead(false) && !GetFlag(11) &&
        (pCurrentProcess->FUN_140e2adb0() || bWeaponDrawn))
      DrawWeaponMagicHands(true);
    pCurrentProcess->SetLastSeenLocationFromTarget();
    UnlockLockDoorsProcedure();
    HandleCombatProcessLevelChange((PROCESS_TYPE)eOldLevel, (PROCESS_TYPE)0);
    NiAVObject *p3D = FUN_140405e50(this);
    if (IsDead(true) && !pExtraList->GetRagDollData() &&
        !pExtraList->GetSavedHavokData().pBuffer)
      m_uFlags |= 0x800;
    MoveHavok(false);
    PotentiallyFixRagdollState();
    if (lifeState == 7 || lifeState == 8)
      uiFlags |= 0x40;
    if (p3D)
      UpdateAlpha();
    AIProcess *pProcess = pCurrentProcess ? pCurrentProcess->ResetProcRetThis() : 0;
    if (pProcess && pProcess->IsAFollower()) {
      RefSmartPointer sptarget(pProcess->FUN_140e2a230());
      if (sptarget) {
        Actor *pLeader =
            sptarget->cFormType == 0x41 ? static_cast<Actor *>(static_cast<TESObjectREFR *>(sptarget)) : 0;
        if (pLeader && pLeader->GetProcessLevel() != 0) {
          pProcess->FUN_140e2aff0(false);
          GetProcessLists()->RemoveReference(GetActorHandle(), (PROCESS_TYPE)0);
          pProcess->FUN_140e2aff0(true);
        }
      }
    }
    pCurrentProcess->CheckCachedValueFlags(this);
    if (spMovementController) {
      spMovementController->FUN_140f28710();
      spMovementController->OnMoveToHigh();
    }
    TESObjectCELL *pCell = pParentCell;
    if (eOldLevel > 1 && pCell && pCell->GetFlag(13))
      Repath(true);
    if (HasAnimationGraphManager())
      AddChange(0x10000000);
    TESRace *pRaceLocal = pRace;
    if (flyState != 0 && pRaceLocal && pRaceLocal->GetFlag(13))
      StartDeferredKill(false);
    if (DoGetSitSleepState() != 7)
      uiFlags |= 0x100;
    TESNPC *pNPC = pObjectReference;
    if (!IsDead(false) && pNPC->ActorData.GetFlag(7) &&
        !pNPC->ActorData.GetFlag(22)) {
      InitValues();
      pNPC->ActorData.FUN_140149720(0x400000, true, true);
    }
    CheckActorValueDamaged(*BSTSingletonImplicit<ActorValue>::QInstance().health);
    CheckActorValueDamaged(
        *BSTSingletonImplicit<ActorValue>::QInstance().actionPoints);
    CheckActorValueDamaged(
        *BSTSingletonImplicit<ActorValue>::QInstance().stamina);
  } else if (pCurrentProcess) {
    int eLevel = pCurrentProcess->cProcessLevel;
    if (eLevel != 0)
      GetProcessLists()->RemoveReference(ActorManager::GetHandle(this),
                                     (PROCESS_TYPE)eLevel);
    if (GetEditorDead()) {
      const int iHandleBits = static_cast<int>(ActorManager::GetHandle(this).iBits);
      if (GetProcessLists()->HighActorHandleArray.FindHandleBits(iHandleBits) == 0xffffffff) {
        GetProcessLists()->AddReference(ActorManager::GetHandle(this),
                                    (PROCESS_TYPE)0);
        pCurrentProcess->FUN_140e78c30(*this);
      }
    }
    pCurrentProcess->FadeIn(this, false);
    if (!IsDead(false) && !GetFlag(11)) {
      ActorPackage *pPackage = pCurrentProcess->GetCurrentPackage();
      if (pCurrentProcess->FUN_140e2adb0() ||
          (pPackage && pPackage->GetFlag(23)))
        DrawWeaponMagicHands(true);
    }
  }
  return true;
}
}   // namespace f4m_140d9a170
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
