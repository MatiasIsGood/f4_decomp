// src/f4staging/f4blk_140e00000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140e05300
namespace f4m_140e05300 {
class AIProcess;
class Actor;
class CombatController;
class CombatDialogueManager;
class CombatGroup;
class EffectItem;
class ExtraDataList;
class MagicTarget;
class PlayerCharacter;
class ProcessLists;
class TESActorBase;
class TESActorBaseData;
class TESFaction;
class TESForm;
class TESNPC;
class TESObjectREFR;
template <class T> class NiPointer;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
};
template <class T, class Handle> class BSPointerHandle {
public:
  Handle hHandle;
  BSPointerHandle();
  BSPointerHandle(const BSPointerHandle &h) { hHandle.uiHandle = h.hHandle.uiHandle; }
  bool operator==(const BSPointerHandle &h) const {
    return hHandle.uiHandle == h.hHandle.uiHandle;
  }
  inline NiPointer<T> get() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle DAT_1438cce04;
template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle() {
  hHandle.uiHandle = DAT_1438cce04.hHandle.uiHandle;
}
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESFaction *apFaction, bool abDetection,
                                bool abClosetoPlayer);
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abDetection);
};
extern bool FUN_140d73f50(Actor const *self);
extern void FUN_140c6b820(MagicTarget *self, int aeID, Actor *apCaster);
extern bool FUN_140e2a4d0(AIProcess const *self);
extern bool FUN_141025f90(CombatGroup const *self, Actor *apActor);
extern bool FUN_14089df50(CombatController const *self, Actor *apActor);
extern bool FUN_140d96510(Actor *self);
extern int FUN_140da2fb0(Actor *self, Actor *apActor);
extern void FUN_14008a950(ExtraDataList *self);
extern int FUN_14008a850(ExtraDataList *self);
extern bool FUN_140d72c90(Actor *self, int aeFalloutType);
extern bool FUN_141022e80(CombatDialogueManager const *self, Actor *apSpeaker,
                          TESObjectREFR *apTarget, int aiDialogueType,
                          int aiDialogueTopic, bool abInterrupt,
                          float afOverrideTimer);
extern TESForm *FUN_14047ed20(TESObjectREFR const *self);
extern void FUN_140d84a60(Actor *self, TESObjectREFR *apRef,
                          TESForm *apOwnership, int aiCrime);
extern void FUN_140d83c20(Actor *self, Actor *apAttacker, bool abMinor);
extern bool FUN_140ca6ce0(Actor const &arActor);
extern bool FUN_140024370(Actor const *self);
extern bool FUN_1409cb1f0(Actor &arActor);
extern bool FUN_140db4f80(Actor const *self);
extern void FUN_140e0eaa0(Actor *self, bool abInstant, bool abMoveActor,
                          bool abUpdate3d);
extern bool FUN_140d90600(Actor *self, Actor *apActor);
extern bool FUN_140d8a610(Actor *self);
extern bool FUN_140d97220(Actor *self);
extern bool FUN_140e3b430(AIProcess *self, Actor *apActor, Actor *apTarget,
                          Actor *apAlly);
extern void FUN_140efbc40(PlayerCharacter *self, Actor *apActor);
extern TESActorBase *FUN_140d702a0(Actor const *self);
extern void FUN_14014a0d0(TESActorBaseData *self, int aeflag);
extern void FUN_14089d990(CombatController *self, Actor *apAttacker,
                          EffectItem *apEffectItem);
struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    if (!(_InterlockedDecrement(&m_uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual void Form0(); virtual void Form1(); virtual void Form2(); virtual void Form3();
  virtual void Form4(); virtual void Form5(); virtual void Form6(); virtual void Form7();
  virtual void Form8(); virtual void Form9(); virtual void Form10(); virtual void Form11();
  virtual void Form12();
  virtual bool AddChange(unsigned auiChangeFlags);
  virtual void Form14(); virtual void Form15(); virtual void Form16(); virtual void Form17();
  virtual void Form18(); virtual void Form19(); virtual void Form20(); virtual void Form21();
  virtual void Form22(); virtual void Form23(); virtual void Form24(); virtual void Form25();
  virtual void Form26(); virtual void Form27(); virtual void Form28(); virtual void Form29();
  virtual void Form30(); virtual void Form31(); virtual void Form32(); virtual void Form33();
  virtual void Form34(); virtual void Form35(); virtual void Form36(); virtual void Form37();
  virtual void Form38(); virtual void Form39(); virtual void Form40(); virtual void Form41();
  virtual void Form42(); virtual void Form43(); virtual void Form44(); virtual void Form45();
  virtual void Form46(); virtual void Form47(); virtual void Form48(); virtual void Form49();
  virtual void Form50(); virtual void Form51(); virtual void Form52(); virtual void Form53();
  virtual void Form54(); virtual void Form55(); virtual void Form56(); virtual void Form57();
  virtual void Form58(); virtual void Form59(); virtual void Form60(); virtual void Form61();
  virtual void Form62(); virtual void Form63(); virtual void Form64(); virtual void Form65();
  virtual void Form66(); virtual void Form67(); virtual void Form68(); virtual void Form69();
  virtual void Form70(); virtual void Form71(); virtual void Form72(); virtual void Form73();
  virtual void Form74(); virtual void Form75(); virtual void Form76(); virtual void Form77();
  virtual void Form78(); virtual void Form79(); virtual void Form80(); virtual void Form81();
  virtual void Form82(); virtual void Form83(); virtual void Form84(); virtual void Form85();
  virtual void Form86(); virtual void Form87(); virtual void Form88(); virtual void Form89();
  virtual void Form90(); virtual void Form91(); virtual void Form92(); virtual void Form93();
  virtual void Form94(); virtual void Form95(); virtual void Form96();
  virtual void StopCurrentDialogue(bool abForce);
  virtual void Form98(); virtual void Form99(); virtual void Form100(); virtual void Form101();
  virtual void Form102(); virtual void Form103(); virtual void Form104(); virtual void Form105();
  virtual void Form106(); virtual void Form107(); virtual void Form108(); virtual void Form109();
  virtual void Form110(); virtual void Form111(); virtual void Form112(); virtual void Form113();
  virtual void Form114(); virtual void Form115(); virtual void Form116(); virtual void Form117();
  virtual void Form118(); virtual void Form119(); virtual void Form120(); virtual void Form121();
  virtual void Form122(); virtual void Form123(); virtual void Form124(); virtual void Form125();
  virtual void Form126(); virtual void Form127(); virtual void Form128(); virtual void Form129();
  virtual void Form130(); virtual void Form131(); virtual void Form132(); virtual void Form133();
  virtual void Form134(); virtual void Form135(); virtual void Form136(); virtual void Form137();
  virtual void Form138(); virtual void Form139(); virtual void Form140(); virtual void Form141();
  virtual void Form142(); virtual void Form143(); virtual void Form144(); virtual void Form145();
  virtual void Form146(); virtual void Form147(); virtual void Form148(); virtual void Form149();
  virtual void Form150(); virtual void Form151(); virtual void Form152(); virtual void Form153();
  virtual void Form154(); virtual void Form155(); virtual void Form156(); virtual void Form157();
  virtual void Form158(); virtual void Form159(); virtual void Form160(); virtual void Form161();
  virtual void Form162(); virtual void Form163(); virtual void Form164(); virtual void Form165();
  virtual void Form166(); virtual void Form167(); virtual void Form168(); virtual void Form169();
  virtual void Form170(); virtual void Form171(); virtual void Form172(); virtual void Form173();
  virtual void Form174(); virtual void Form175(); virtual void Form176(); virtual void Form177();
  virtual void Form178(); virtual void Form179(); virtual void Form180(); virtual void Form181();
  virtual void Form182(); virtual void Form183(); virtual void Form184(); virtual void Form185();
  virtual void Form186(); virtual void Form187(); virtual void Form188(); virtual void Form189();
  virtual void Form190(); virtual void Form191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Form193(); virtual void Form194(); virtual void Form195(); virtual void Form196();
  virtual void Form197(); virtual void Form198(); virtual void Form199(); virtual void Form200();
  virtual void Form201(); virtual void Form202(); virtual void Form203(); virtual void Form204();
  virtual void Form205(); virtual void Form206(); virtual void Form207(); virtual void Form208();
  virtual void Form209(); virtual void Form210(); virtual void Form211(); virtual void Form212();
  virtual void Form213(); virtual void Form214(); virtual void Form215(); virtual void Form216();
  virtual void Form217(); virtual void Form218(); virtual void Form219(); virtual void Form220();
  virtual void Form221(); virtual void Form222(); virtual void Form223(); virtual void Form224();
  virtual void Form225(); virtual void Form226(); virtual void Form227(); virtual void Form228();
  virtual void Form229(); virtual void Form230(); virtual void Form231(); virtual void Form232();
  virtual void Form233(); virtual void Form234(); virtual void Form235(); virtual void Form236();
  virtual void Form237(); virtual void Form238(); virtual void Form239(); virtual void Form240();
  virtual void Form241();
  virtual CombatGroup *GetCombatGroup() const;
  virtual void Form243(); virtual void Form244(); virtual void Form245(); virtual void Form246();
  virtual void Form247(); virtual void Form248(); virtual void Form249(); virtual void Form250();
  virtual void Form251(); virtual void Form252(); virtual void Form253();
  virtual bool IsInCombat() const;
  virtual void Form255(); virtual void Form256(); virtual void Form257(); virtual void Form258();
  virtual void Form259(); virtual void Form260(); virtual void Form261(); virtual void Form262();
  virtual void SetBeenAttacked(bool abFlag);
  char formData8[8];
  unsigned iFormFlags;
  unsigned iFormID;
  char formData18[2];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm {
public:
  BSHandleRefObject handleRef;
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  char refData108[8];
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  char targetData[0x10];
};
class ActorState {
public:
  virtual void State0(); virtual void State1(); virtual void State2(); virtual void State3();
  virtual void State4(); virtual void State5(); virtual void State6(); virtual void State7();
  virtual void State8(); virtual void State9(); virtual void State10(); virtual void State11();
  virtual void State12(); virtual void State13(); virtual void State14(); virtual void State15();
  virtual void State16(); virtual void State17(); virtual void State18(); virtual void State19();
  virtual void State20(); virtual void State21(); virtual void State22(); virtual void State23();
  virtual void State24(); virtual void State25(); virtual void State26(); virtual void State27();
  virtual void State28(); virtual void State29(); virtual void State30(); virtual void State31();
  virtual void State32(); virtual void State33(); virtual void State34(); virtual void State35();
  virtual int DoGetSitSleepState() const;
  unsigned moveMode : 14;
  unsigned flyState : 3;
  unsigned lifeState : 4;
  unsigned knockState : 4;
  unsigned meleeAttackState : 3;
  unsigned talkingToPlayer : 1;
  unsigned forceRun : 1;
  unsigned forceSneak : 1;
  unsigned headTracking : 1;
  unsigned moreState;
};
class TESRace {
public:
  char raceData[0x1d8];
  unsigned flags;
  bool GetFlag(unsigned auiBit) const { return (flags >> auiBit) & 1; }
};
class TESActorBase {
public:
  char baseData[0x68];
  char actorData[8];
  TESActorBaseData *GetActorBaseData() { return (TESActorBaseData *)actorData; }
};
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
public:
  char actorData138[0x2d0 - 0x138];
  unsigned m_uFlags;
  char actorData2d4[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char actorData308[0x328 - 0x308];
  CombatController *pCombatController;
  char actorData330[0x418 - 0x330];
  TESRace *pRace;
  char actorData420[0x43c - 0x420];
  unsigned uiFlags;
  unsigned uiMoreFlags;
  bool IsPlayerTeammate() const { return (m_uFlags >> 26) & 1; }
  bool GetActorFlag(unsigned auiBit) const { return (m_uFlags >> auiBit) & 1; }
  bool GetMoreFlag(unsigned auiBit) const { return (uiMoreFlags >> auiBit) & 1; }
  bool GetFormFlag(unsigned auiBit) const { return (iFormFlags >> auiBit) & 1; }
  ActorHandle GetCommandingActor() const;
  void AttackedBy(Actor *apAttacker,
                  const struct BGSObjectInstanceWEAP &arWeapon,
                  EffectItem *apEffectItem);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->handleRef.DecRefCount();
  }
  NiPointer<T> &operator=(const NiPointer<T> &arOther) {
    if (m_pObject != arOther.m_pObject) {
      T *pOld = m_pObject;
      if (arOther.m_pObject)
        arOther.m_pObject->handleRef.IncRefCount();
      m_pObject = arOther.m_pObject;
      if (pOld)
        pOld->handleRef.DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->handleRef.IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->handleRef.DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
    spSmartPointerOut =
        rEntry.pPointer ? (T *)((char *)rEntry.pPointer - 0x20) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->handleRef.m_uiRefCount >> 11) !=
            uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
  NiPointer<T> spResult;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this,
                                                                     spResult);
  return spResult;
}
struct WeaponInstanceData {
  char data[0x110];
  unsigned flags;
  bool GetFlag(unsigned auiBit) const { return (flags >> auiBit) & 1; }
};
struct TESObjectWEAP {
  char formData[0x198];
  WeaponInstanceData weaponData;
};
struct BGSObjectInstanceWEAP {
  TESObjectWEAP *pObject;
  WeaponInstanceData *spInstanceData;
  bool GetFlag(unsigned auiBit) const {
    return spInstanceData ? spInstanceData->GetFlag(auiBit)
                          : pObject->weaponData.GetFlag(auiBit);
  }
};
struct GameplayState {
  char data[0x4c];
  bool bFriendHitsLimited;
};
extern Actor *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern ActorHandle DAT_145aa4390;
extern GameplayState *DAT_1458ceb30;
extern CombatDialogueManager *DAT_145a5c978;
extern ProcessLists *DAT_1458cee98;
extern int DAT_14371a8b0;
extern int DAT_14371a898;
extern int DAT_14371a8e0;
extern int DAT_14371a8c8;
// src: PC_PDB_2019 0x140e05300
void Actor::AttackedBy(Actor *apAttacker, const BGSObjectInstanceWEAP &arWeapon,
                       EffectItem *apEffectItem) {
  bool bAlarmSent = false;
  if (IsDead(true) || FUN_140d73f50(this))
    return;
  if (apAttacker == this || !apAttacker || !apAttacker->pCurrentProcess)
    return;
  if (IsPlayerTeammate() && apAttacker->IsPlayerTeammate())
    return;
  if (arWeapon.pObject && arWeapon.GetFlag(12))
    return;
  FUN_140c6b820(this, 6, 0);
  bool bIgnoreCombat = (uiFlags >> 14) & 1;
  CombatController *pController = pCombatController;
  bool bMinor = false;
  AIProcess *pProcess = pCurrentProcess;
  if (arWeapon.pObject && arWeapon.GetFlag(4))
    bMinor = true;
  bool bAttack;
  CombatGroup *pGroup;
  if (!FUN_140e2a4d0(apAttacker->pCurrentProcess) &&
      (pGroup = GetCombatGroup()) != 0 && FUN_141025f90(pGroup, apAttacker))
    bAttack = false;
  else
    bAttack = true;
  if (!pController || !FUN_14089df50(pController, apAttacker)) {
    if (apAttacker == DAT_1459d6fd0 ||
        (this != DAT_1459d6fd0 && apAttacker->IsPlayerTeammate() &&
         !FUN_140d96510(apAttacker))) {
      if (!pController || !FUN_14089df50(pController, apAttacker)) {
        int iReaction = FUN_140da2fb0(this, (Actor *)DAT_145aa4388);
        if (iReaction == 2 || iReaction == 3 ||
            GetCommandingActor() == DAT_145aa4390 ||
            (GetMoreFlag(3) && DAT_1458ceb30->bFriendHitsLimited)) {
          int iAllowed;
          if (GetFormFlag(20))
            iAllowed = 1000;
          else if (iReaction == 3)
            iAllowed = pController ? DAT_14371a898 : DAT_14371a8b0;
          else
            iAllowed = pController ? DAT_14371a8c8 : DAT_14371a8e0;
          if (iAllowed > 0) {
            if (iAllowed >= 1000)
              FUN_14008a950(spExtraList);
            int iHits = FUN_14008a850(spExtraList);
            AddChange(0x80000000);
            if (iHits <= iAllowed &&
                (!GetMoreFlag(3) || iHits <= 1)) {
              if (!FUN_140d72c90(this, 5)) {
                StopCurrentDialogue(false);
                FUN_141022e80(DAT_145a5c978, this, apAttacker, 3, 0x1c, true,
                              -1.0f);
              }
              return;
            }
          }
        }
        if (FUN_14047ed20(this)) {
          ActorHandle hact;
          NiPointer<Actor> spact = hact.get();
          TESForm *pOwner = FUN_14047ed20(this);
          if (pOwner->cFormType == 0xe)
            spact = DAT_1458cee98->GetActorRefInHigh((TESFaction *)pOwner, false, true).get();
          else
            spact = DAT_1458cee98->GetActorRefInHigh((TESNPC *)pOwner, false).get();
          if (spact) {
            FUN_140d84a60(apAttacker, this, pOwner, -1);
            bAttack = true;
          }
        } else if (bAttack) {
          FUN_140d83c20(this, apAttacker, bMinor);
          bAlarmSent = true;
        }
      }
    }
    if (DoGetSitSleepState() != 0 && !FUN_140ca6ce0(*this) && lifeState != 6 &&
        lifeState != 3 && !(this == DAT_1459d6fd0 && FUN_140024370(this)) &&
        !FUN_1409cb1f0(*this) && !FUN_140db4f80(this))
      FUN_140e0eaa0(this, false, true, true);
    if (bAttack) {
      if (apAttacker != (Actor *)DAT_145aa4388 && GetActorFlag(30) &&
          !pController && apAttacker->pRace) {
        if (!bAlarmSent)
          FUN_140d83c20(this, apAttacker, bMinor);
        return;
      }
      if (FUN_140d90600(this, apAttacker) || FUN_140d8a610(apAttacker)) {
        if (this != (Actor *)DAT_145aa4388) {
          if (!pController && !apAttacker->GetActorFlag(30)) {
            if (!IsInCombat() && !FUN_140d97220(this) && !bAlarmSent)
              FUN_140d83c20(this, apAttacker, bMinor);
            else
              bAttack = true;
          }
          if (!bIgnoreCombat) {
            FUN_140e3b430(pProcess, this, apAttacker, 0);
            if (apAttacker == DAT_1459d6fd0 && pRace->GetFlag(1) &&
                !IsInCombat() && FUN_140d97220(this))
              FUN_140efbc40(DAT_145aa4388, this);
          }
        }
      }
    }
    if (this != (Actor *)DAT_145aa4388)
      SetBeenAttacked(true);
    else if (apAttacker->IsInCombat())
      SetBeenAttacked(true);
    TESActorBase *pBase = FUN_140d702a0(this);
    if (pBase && apAttacker == (Actor *)DAT_145aa4388)
      FUN_14014a0d0(pBase->GetActorBaseData(), 1);
  }
  if (!bAlarmSent && bAttack && !IsInCombat() &&
      apAttacker != (Actor *)DAT_145aa4388)
    FUN_140d83c20(this, apAttacker, bMinor);
  if (!bIgnoreCombat && pCombatController)
    FUN_14089d990(pCombatController, apAttacker, apEffectItem);
}
}   // namespace f4m_140e05300
