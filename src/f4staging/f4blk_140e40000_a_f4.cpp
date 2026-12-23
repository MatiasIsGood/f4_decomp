// src/f4staging/f4blk_140e40000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSSimpleList.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"

// @f4 0x140e4a020
namespace f4m_140e4a020 {
class AIProcess;
class Actor;
class ExtraDataList;
class HandleManager;
class ProcessLists;
class TBO_InstanceData;
class TESBoundObject;
class TESNPC;
class TESObjectREFR;
class TESPackage;
struct REFR_LOCK;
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
  inline NiPointer<T> get() const;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
extern const unsigned DAT_1438cce04;
template <class T, class Handle> inline BSPointerHandle<T, Handle>::BSPointerHandle() {
  hHandle.uiHandle = DAT_1438cce04;
}
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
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
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Ref74(); virtual void Ref75(); virtual void Ref76(); virtual void Ref77(); virtual void Ref78(); virtual void Ref79();
  virtual void Ref80(); virtual void Ref81(); virtual void Ref82(); virtual void Ref83(); virtual void Ref84(); virtual void Ref85();
  virtual void Ref86(); virtual void Ref87(); virtual void Ref88(); virtual void Ref89(); virtual void Ref90(); virtual void Ref91();
  virtual void Ref92(); virtual void Ref93(); virtual void Ref94(); virtual void Ref95(); virtual void Ref96(); virtual void Ref97();
  virtual void Ref98(); virtual void Ref99(); virtual void Ref100(); virtual void Ref101(); virtual void Ref102(); virtual void Ref103();
  virtual void Ref104(); virtual void Ref105(); virtual void Ref106(); virtual void Ref107(); virtual void Ref108(); virtual void Ref109();
  virtual void Ref110(); virtual void Ref111(); virtual void Ref112(); virtual void Ref113(); virtual void Ref114(); virtual void Ref115();
  virtual void Ref116(); virtual void Ref117(); virtual void Ref118(); virtual void Ref119(); virtual void Ref120(); virtual void Ref121();
  virtual void Ref122(); virtual void Ref123(); virtual void Ref124(); virtual void Ref125(); virtual void Ref126(); virtual void Ref127();
  virtual void Ref128(); virtual void Ref129(); virtual void Ref130(); virtual void Ref131(); virtual void Ref132(); virtual void Ref133();
  virtual void Ref134(); virtual void Ref135(); virtual void Ref136(); virtual void Ref137(); virtual void Ref138(); virtual void Ref139();
  virtual void Ref140(); virtual void Ref141(); virtual void Ref142(); virtual void Ref143(); virtual void Ref144(); virtual void Ref145();
  virtual void Ref146(); virtual void Ref147(); virtual void Ref148(); virtual void Ref149(); virtual void Ref150(); virtual void Ref151();
  virtual void Ref152(); virtual void Ref153(); virtual void Ref154(); virtual void Ref155(); virtual void Ref156(); virtual void Ref157();
  virtual void Ref158(); virtual void Ref159(); virtual void Ref160(); virtual void Ref161(); virtual void Ref162(); virtual void Ref163();
  virtual void Ref164(); virtual void Ref165(); virtual void Ref166(); virtual void Ref167(); virtual void Ref168(); virtual void Ref169();
  virtual void Ref170(); virtual void Ref171(); virtual void Ref172(); virtual void Ref173(); virtual void Ref174(); virtual void Ref175();
  virtual void Ref176(); virtual void Ref177(); virtual void Ref178(); virtual void Ref179(); virtual void Ref180(); virtual void Ref181();
  virtual void Ref182(); virtual void Ref183(); virtual void Ref184(); virtual void Ref185(); virtual void Ref186(); virtual void Ref187();
  virtual void Ref188(); virtual void Ref189(); virtual void Ref190(); virtual void Ref191();
  virtual bool IsDead(bool abNotEssential) const;
  virtual void Ref193(); virtual void Ref194(); virtual void Ref195(); virtual void Ref196(); virtual void Ref197(); virtual void Ref198();
  virtual void Ref199(); virtual void Ref200(); virtual void Ref201(); virtual void Ref202(); virtual void Ref203(); virtual void Ref204();
  virtual void Ref205(); virtual void Ref206(); virtual void Ref207(); virtual void Ref208(); virtual void Ref209(); virtual void Ref210();
  virtual void Ref211(); virtual void Ref212(); virtual void Ref213(); virtual void Ref214(); virtual void Ref215(); virtual void Ref216();
  virtual void Ref217(); virtual void Ref218(); virtual void Ref219(); virtual void Ref220(); virtual void Ref221(); virtual void Ref222();
  virtual void Ref223(); virtual void Ref224(); virtual void Ref225(); virtual void Ref226(); virtual void Ref227(); virtual void Ref228();
  virtual void Ref229(); virtual void Ref230(); virtual void Ref231(); virtual void Ref232(); virtual void Ref233(); virtual void Ref234();
  virtual void Ref235(); virtual void Ref236(); virtual void Ref237(); virtual void Ref238(); virtual void Ref239(); virtual void Ref240();
  virtual void Ref241(); virtual void Ref242(); virtual void Ref243(); virtual void Ref244(); virtual void Ref245(); virtual void Ref246();
  virtual void Ref247(); virtual void Ref248(); virtual void Ref249(); virtual void Ref250(); virtual void Ref251(); virtual void Ref252();
  virtual void Ref253();
  virtual bool IsInCombat() const;
  Actor *AsActor() { return cFormType == 0x41 ? (Actor *)this : 0; }
};
class Actor : public TESObjectREFR {};
class ProcessLists {
public:
  ActorHandle GetActorRefInHigh(TESNPC *apNpc, bool abDetection);
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer<T> &operator=(const NiPointer<T> &arOther) {
    if (m_pObject != arOther.m_pObject) {
      T *pOld = m_pObject;
      if (arOther.m_pObject)
        arOther.m_pObject->IncRefCount();
      m_pObject = arOther.m_pObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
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
};
struct BSHandleEntry {
  unsigned uiEntryData;
  BSHandleRefObject *pPointer;
};
extern BSHandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
    spSmartPointerOut = rEntry.pPointer ? static_cast<T *>(rEntry.pPointer) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned uiHandle = aHandle.hHandle.uiHandle;
  if (uiHandle) {
    unsigned uiIndex = uiHandle & 0x1fffff;
    unsigned uiAge = uiHandle & 0x3e00000;
    BSHandleEntry &rEntry = DAT_1438cd030[uiIndex];
    spSmartPointerOut = rEntry.pPointer ? static_cast<T *>(rEntry.pPointer) : 0;
    unsigned uiEntryData = rEntry.uiEntryData;
    if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
        ((unsigned)spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != uiIndex)
      spSmartPointerOut = 0;
  } else
    spSmartPointerOut = 0;
  return spSmartPointerOut.m_pObject != 0;
}
template <class T, class Handle> inline NiPointer<T> BSPointerHandle<T, Handle>::get() const {
  NiPointer<T> spResult;
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, spResult);
  return spResult;
}
extern ProcessLists *DAT_1458cee98;
extern TESBoundObject *DAT_1459d6f60;
extern TESPackage *FUN_140e2a710(AIProcess *self);
extern bool FUN_14047f770(TESObjectREFR const *self, Actor const *apTestOwner, bool abUseFaction, bool abRequiresOwner);
extern float FUN_14040f620(TESObjectREFR const *self, TESObjectREFR const *apRef, bool abDisabled, bool abSameSpace);
extern TESForm *FUN_14047ed20(TESObjectREFR const *self);
extern bool FUN_140d7ee00(Actor *self, TESBoundObject *apObject, bool abBuying, bool abStolen, bool abBypassStolenCheck,
                          bool abBypassKeywordCheck);
extern int FUN_14071e420(TESForm *apForm);
extern TBO_InstanceData *FUN_14008a430(ExtraDataList const *self);
extern int FUN_140169b10(TESForm const *apForm, TBO_InstanceData const *apData);
extern unsigned FUN_1403fa8d0(TESObjectREFR const *self);
extern bool FUN_140d90410(Actor const *self, TESBoundObject *apObj, int aeFormID, int ainumber, unsigned aId,
                          int &aeMatchId);
extern REFR_LOCK *FUN_14047fee0(TESObjectREFR const *self);
extern void FUN_1403f4c10(TESObjectREFR *self, bool abVal);
class ExtraDataList {
public:
  volatile long uiRefCount;
  void IncRef() { _InterlockedIncrement(&uiRefCount); }
};
template <class T> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer &arOther) : pObject(arOther.pObject) {
    if (arOther.pObject)
      arOther.pObject->IncRef();
  }
  operator T *() const { return pObject; }
  T *pObject;
};
struct EvaluateForAcquire_Item {
  EvaluateForAcquire_Item(const EvaluateForAcquire_Item &o)
      : hRef(o.hRef), pObject(o.pObject), uiCount(o.uiCount), iDistance(o.iDistance), pExtra(o.pExtra),
        eState(o.eState), bSteal(o.bSteal), bPickpocket(o.bPickpocket) {}
  ObjectRefHandle hRef;
  TESForm *pObject;
  unsigned uiCount;
  int iDistance;
  BSTSmartPointer<ExtraDataList> pExtra;
  unsigned eState;
  bool bSteal;
  bool bPickpocket;
};
struct EvaluateForAcquire_Results {
  Actor *pRef;
  char resultData[0x28];
  EvaluateForAcquire_Item *pItems;
  unsigned uiAllocSize;
  unsigned uiPad;
  unsigned uiSize;
};
class TESPackage {
public:
  char packageData[0x2a];
  unsigned short usFlags;
  bool GetFlag(unsigned auiBit) const { return (usFlags >> auiBit) & 1; }
};
class AIProcess {
public:
  char processData[0x68];
  BSSimpleList<EvaluateForAcquire_Item *> ObjectList;

private:
  void SortObjectListByType();
  void SortObjectListByDistance();
  void EvaluateOrderAcquireList_High(EvaluateForAcquire_Results &arResults);
};

// src: PC_PDB_2019 0x140e4a020
void AIProcess::EvaluateOrderAcquireList_High(EvaluateForAcquire_Results &arResults) {
  bool bBuy;
  bool bPickpocket;
  bool bSteal;
  TESPackage *pPackage = FUN_140e2a710(this);
  if (pPackage) {
    bBuy = (pPackage->usFlags >> 8) & 1;
    bSteal = (pPackage->usFlags >> 10) & 1;
    bPickpocket = (pPackage->usFlags >> 9) & 1;
  } else {
    bBuy = false;
    bSteal = false;
    bPickpocket = false;
  }
  for (unsigned i = 0; i < arResults.uiSize; ++i) {
    EvaluateForAcquire_Item &rItem = arResults.pItems[i];
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rItem.hRef, spref);
    TESForm *pObject = rItem.pObject;
    if (spref) {
      bool badd = true;
      if (pObject->cFormType != 0x2d) {
        if (FUN_14047f770(spref, arResults.pRef, true, false) && !spref->AsActor()) {
          rItem.iDistance = (int)FUN_14040f620(arResults.pRef, spref, false, false);
        } else {
          bool bpickpocket = false;
          bool bsteal = false;
          NiPointer<Actor> spbuyactor = ActorHandle().get();
          bool bdone = false;
          if (!spref->IsDead(false)) {
            spbuyactor = spref->AsActor();
          } else {
            TESForm *pOwner = FUN_14047ed20(spref);
            if (pOwner && pOwner->cFormType == 0x2d)
              spbuyactor = DAT_1458cee98->GetActorRefInHigh((TESNPC *)pOwner, false).get();
          }
          if (spbuyactor && !spbuyactor->IsDead(false)) {
            if (bBuy && FUN_140d7ee00(spbuyactor, (TESBoundObject *)pObject, false, false, false, false) &&
                (FUN_14071e420(pObject) == 15 ||
                 (int)FUN_1403fa8d0(arResults.pRef) >=
                     FUN_140169b10(rItem.pObject, rItem.pExtra ? FUN_14008a430(rItem.pExtra) : 0))) {
              if (!arResults.pRef->IsInCombat()) {
                rItem.eState = 3;
                rItem.iDistance = (int)FUN_14040f620(arResults.pRef, spref, false, false);
                bdone = true;
              } else {
                badd = false;
              }
            }
          } else if (spref->AsActor()) {
            badd = true;
            rItem.eState = 1;
            bdone = true;
          }
          if (!bdone) {
            if (!spref->AsActor()) {
              if (bSteal)
                bsteal = true;
            } else if (!spref->IsDead(false) && spref->AsActor()) {
              if (bSteal)
                bsteal = true;
              if (bPickpocket)
                bpickpocket = true;
            }
            if (bsteal || bpickpocket) {
              if (!spref->AsActor()) {
                if (rItem.eState == 2) {
                  rItem.eState = 5;
                  int eacquireItem = 0;
                  if (!FUN_140d90410(arResults.pRef, DAT_1459d6f60, 0, 1, 0, eacquireItem) && FUN_14047fee0(spref))
                    badd = false;
                } else {
                  rItem.eState = 4;
                }
              } else if (bsteal) {
                if (!arResults.pRef->IsInCombat())
                  rItem.eState = 5;
                else
                  badd = false;
              } else if (bpickpocket) {
                if (!arResults.pRef->IsInCombat())
                  rItem.eState = 6;
                else
                  badd = false;
              }
              rItem.bSteal = bsteal;
              rItem.bPickpocket = bpickpocket;
            } else {
              badd = false;
            }
          }
        }
      }
      if (badd) {
        FUN_1403f4c10(spref, true);
        void *pMem = MemoryManager::Instance().Allocate(sizeof(EvaluateForAcquire_Item), 0, false);
        if (pMem) {
          EvaluateForAcquire_Item *pNew = new (pMem) EvaluateForAcquire_Item(rItem);
          BSSimpleList<EvaluateForAcquire_Item *> *pNode = &ObjectList;
          while (pNode->m_pkNext)
            pNode = pNode->m_pkNext;
          if (pNode->m_item) {
            typedef BSSimpleList<EvaluateForAcquire_Item *> Node;
            void *pNodeMem = MemoryManager::Instance().Allocate(sizeof(Node), 0, false);
            Node value = {pNew, 0};
            pNode->m_pkNext = pNodeMem ? new (pNodeMem) Node(value) : 0;
          } else {
            pNode->m_item = pNew;
          }
        }
      }
    }
  }
  SortObjectListByType();
  SortObjectListByDistance();
}
}   // namespace f4m_140e4a020

// @f4 0x140e4a620
namespace f4m_140e4a620 {
class AIProcess;
class Actor;
class BGSDialogueBranch;
class CombatGroup;
class Crime;
class DetectionState;
class TESFaction;
class TESObjectREFR;

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  unsigned int QRefCount() const { return m_uiRefCount; }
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
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

struct HandleEntry {
  unsigned int iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) {
    if (aHandle.iBits) {
      unsigned int uiIndex = aHandle.iBits & 0x1fffff;
      unsigned int uiAge = aHandle.iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut = static_cast<T *>(rEntry.pObject);
      if (!(rEntry.iHandleEntryBits & 0x4000000) ||
          (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
          (spSmartPointerOut->QRefCount() >> 11) != uiIndex) {
        spSmartPointerOut = 0;
      }
    } else
      spSmartPointerOut = 0;
    return spSmartPointerOut.m_pObject != 0;
  }
};

class BGSWorldLocation {
public:
  NiPoint3 Point;
  class TESForm *pSpace;
};

class TESForm {
public:
  struct Methods {
    void *precedingMethods[0xfe];
    bool (*IsInCombat)(const Actor *);
  };
  virtual ~TESForm();
  Methods *GetMethods() const {
    return *reinterpret_cast<Methods *const *>(this);
  }
  char formFlagsAndID[0x1a - 8];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
};
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
};

class Crime {
public:
  ObjectRefHandle GetCrimeTarget() const { return hCrimetarget; }
  ActorHandle GetCriminal() const { return hCriminal; }
  void AddtoActorKnowList(ActorHandle ahActor);
  void RemoveActorKnowList(ActorHandle ahActor);

  unsigned int iRefCount;
  int ecrime;
  ObjectRefHandle hCrimetarget;
  ActorHandle hCriminal;
  char crimeObjectData[0x58 - 0x10];
  unsigned int iCrimeGoldAdded;
  TESFaction *pCrimeFaction;
  bool bCanNotRemove;
  unsigned short iNumberComments;
  unsigned int iValue;
  float fWeight;
  bool bProcessed;
};

class Actor : public TESObjectREFR {
public:
  bool IsInCombat() const { return GetMethods()->IsInCombat(this); }
  bool GetActorFlag(unsigned auiBit) const { return (m_uFlags >> auiBit) & 1; }
  ActorHandle GetActorHandle();

  char referenceAndActorState[0x2d0 - 0x30];
  unsigned int m_uFlags;
  char timers[0x300 - 0x2d4];
  AIProcess *pCurrentProcess;
  char processState[0x328 - 0x308];
  CombatController *pCombatController;
  char combatState[0x43c - 0x330];
  unsigned int uiFlags;
};

extern void FUN_140da3dd0(Actor *self, Crime *apCrime);
extern void FUN_140da7450(Actor *self, bool abFlag);
extern int FUN_140daa580(Actor *self, Actor *apTarget, int aePriority);
extern bool FUN_140da42e0(Actor *self, TESFaction *apFaction);
extern bool FUN_140d75700(Actor *self, int aeType, Actor *apCriminal,
                          TESObjectREFR *apTarget, unsigned int aiCrimeGold);
extern bool FUN_140d906e0(Actor *self, Actor *apActor, char acAttacked);
extern bool FUN_140d90cc0(Actor *self, Actor *apActor);
extern void FUN_140d7e5f0(Actor *self, int aeType, Actor *apCriminal,
                          TESObjectREFR *apTarget, int eSubType);
extern void FUN_140d949c0(Actor *self, Crime *apCrime, int aiProcedureIndex,
                          bool abSendAlarm, Actor *apActor);
extern void FUN_140d87870(Actor *self, bool abFlag);
extern void FUN_14102d720(CombatGroup *self, Actor *apActor,
                          const BGSWorldLocation &arLocation, int aeType,
                          float afRadius, float afTime);
extern DetectionState *FUN_140daa310(Actor *self, Actor *apTarget);

extern Actor *DAT_145aa4388;
extern Setting DAT_14371a020;

class HighProcessData {
public:
  char highState[0x550];
  Crime *pCrimeToReactTo;
};

class AIProcess {
public:
  bool EnterCombat(Actor *apActor, Actor *apTarget, Actor *apAlly);
  bool ProcessGreet(Actor *apActor, int aeType, int aeSubtype,
                    TESObjectREFR *apTarget, BGSDialogueBranch *apBranch,
                    bool abForceSub, bool abStop, bool abQue,
                    bool abSayCallBack);

  void *pMiddleLow;
  void *pMiddleHigh;
  HighProcessData *pHigh;

private:
  void ReactToCrime(Actor *apActor);
};
extern bool FUN_140e3b430(AIProcess *self, Actor *apActor, Actor *apTarget,
                          Actor *apAlly);
extern bool FUN_140e3a4d0(AIProcess *self, Actor *apActor, int aeType,
                          int aeSubtype, TESObjectREFR *apTarget,
                          BGSDialogueBranch *apBranch, bool abForceSub,
                          bool abStop, bool abQue, bool abSayCallBack);

// src: PC_PDB_2019 0x140e4a620
void AIProcess::ReactToCrime(Actor *apActor) {
  Crime *pCrime = pHigh->pCrimeToReactTo;
  if (!pCrime || !pCrime->bProcessed)
    return;
  if ((apActor->uiFlags >> 24) & 1) {
    if (apActor->IsInCombat() && apActor->GetActorFlag(14) &&
        pHigh->pCrimeToReactTo->iCrimeGoldAdded <= 0)
      FUN_140da3dd0(apActor, pHigh->pCrimeToReactTo);
    FUN_140da7450(apActor, false);
    pHigh->pCrimeToReactTo = 0;
    return;
  }
  TESFaction *pFaction = pCrime->pCrimeFaction;
  NiPointer<Actor> spcriminal;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      pCrime->GetCriminal(), spcriminal);
  NiPointer<TESObjectREFR> sptarget;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
      pHigh->pCrimeToReactTo->GetCrimeTarget(), sptarget);
  Actor *pTargetActor = 0;
  if (sptarget && sptarget->cFormType == 0x41)
    pTargetActor = static_cast<Actor *>(sptarget.m_pObject);
  bool bDone = false;
  if (spcriminal && FUN_140daa580(apActor, spcriminal, 3) > 0 && pFaction &&
      FUN_140da42e0(apActor, pFaction)) {
    bool bReact = !FUN_140d75700(apActor, pHigh->pCrimeToReactTo->ecrime,
                                 spcriminal, sptarget,
                                 pHigh->pCrimeToReactTo->iCrimeGoldAdded);
    if (!apActor->IsInCombat()) {
      int eSubType = 0x2e;
      int eIgnoreSubType = 0x37;
      bool bSay = false;
      if (pHigh->pCrimeToReactTo->iNumberComments <
          DAT_14371a020.uValue.i) {
        switch (pHigh->pCrimeToReactTo->ecrime) {
        case 1:
          eSubType = 0x31;
          eIgnoreSubType = 0x36;
          break;
        case 2:
          eSubType = 0x39;
          eIgnoreSubType = 0x38;
          break;
        case 3:
          eSubType = 0x32;
          eIgnoreSubType = 0x34;
          break;
        case 4:
          eSubType = 0x33;
          eIgnoreSubType = 0x35;
          break;
        case 5:
          eSubType = 0x33;
          eIgnoreSubType = 0x35;
          break;
        }
        bSay = true;
      }
      if (bReact) {
        pHigh->pCrimeToReactTo->AddtoActorKnowList(apActor->GetActorHandle());
        if (!apActor->GetActorFlag(30) &&
            (FUN_140d906e0(apActor, spcriminal, -1) ||
             (eSubType == 0x33 && FUN_140d90cc0(apActor, pTargetActor)))) {
          FUN_140e3b430(apActor->pCurrentProcess, apActor, spcriminal, 0);
          pHigh->pCrimeToReactTo = 0;
        } else {
          if (bSay) {
            FUN_140d7e5f0(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                          sptarget, eSubType);
            ++pHigh->pCrimeToReactTo->iNumberComments;
          }
          FUN_140d949c0(apActor, pHigh->pCrimeToReactTo, 0, true, 0);
          pHigh->pCrimeToReactTo = 0;
        }
      } else {
        if (bSay) {
          FUN_140d7e5f0(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                        sptarget, eIgnoreSubType);
          ++pHigh->pCrimeToReactTo->iNumberComments;
          pHigh->pCrimeToReactTo->RemoveActorKnowList(
              apActor->GetActorHandle());
        }
        pHigh->pCrimeToReactTo = 0;
      }
      bDone = true;
    } else if (bReact) {
      pHigh->pCrimeToReactTo = 0;
      bDone = true;
    }
  }
  if (!bDone && pTargetActor && FUN_140daa580(apActor, pTargetActor, 3) > 0) {
    if (spcriminal &&
        ((pFaction && apActor->GetActorFlag(30) &&
          FUN_140da42e0(apActor, pFaction)) ||
         FUN_140d906e0(apActor, spcriminal, -1) ||
         (FUN_140d90cc0(apActor, pTargetActor) &&
          (!FUN_140d90cc0(apActor, spcriminal) ||
           (pFaction && FUN_140da42e0(apActor, pFaction)))))) {
      if (spcriminal == DAT_145aa4388)
        FUN_140d87870(apActor, true);
      FUN_140e3b430(apActor->pCurrentProcess, apActor, spcriminal, 0);
      if (apActor->pCombatController) {
        CombatGroup *pGroup = apActor->pCombatController->pCombatGroup;
        FUN_14102d720(pGroup, spcriminal, spcriminal->GetWorldLocation(), 2,
                      0.0f, -3.402823466e+38f);
      }
      if (pHigh->pCrimeToReactTo->ecrime == 4)
        FUN_140e3a4d0(this, apActor, 5, 0x4a, sptarget, 0, false, false, true,
                      false);
      FUN_140da7450(apActor, true);
      return;
    } else if (pHigh->pCrimeToReactTo->ecrime == 4 &&
               pHigh->pCrimeToReactTo->iNumberComments <
                   DAT_14371a020.uValue.i) {
      FUN_140d7e5f0(apActor, pHigh->pCrimeToReactTo->ecrime, spcriminal,
                    sptarget, 0x33);
      ++pHigh->pCrimeToReactTo->iNumberComments;
    }
  }
  if (pHigh->pCrimeToReactTo) {
    if ((!spcriminal || FUN_140daa310(apActor, spcriminal)) &&
        (!pTargetActor || FUN_140daa310(apActor, pTargetActor))) {
      pHigh->pCrimeToReactTo->RemoveActorKnowList(apActor->GetActorHandle());
      pHigh->pCrimeToReactTo = 0;
    }
  }
}
}   // namespace f4m_140e4a620
