// src/f4staging/f4blk_141160000_4_f2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>

// @f4 0x141164e50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141164e50 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {}
  explicit BSScrapArray(uint32_t auiReserve) { InitialReserve(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), auiReserve, sizeof(T)); }
  ~BSScrapArray() {
    if (data) {
      Clear();
      Deallocate();
      size = 0;
    }
  }
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
  void Clear() {
    if (const uint32_t uiCount = size) {
      T *pItem = static_cast<T *>(data);
      unsigned __int64 uiLeft = uiCount;
      do {
        pItem->~T();
        ++pItem;
      } while (--uiLeft);
    }
  }
  void Add(const T &arItem) {
    uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), capacity, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (&static_cast<T *>(data)[uiIndex]) T(arItem);
  }
  void RemoveFast(uint32_t auiIndex, uint32_t auiCount) {
    uint32_t uiTail = size - auiIndex - auiCount;
    uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
    MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
    size -= auiCount;
  }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](uint32_t auiIndex) { return static_cast<T *>(data)[auiIndex]; }
};

class BSFixedString {
public:
  ~BSFixedString() throw();
  BSFixedString &operator=(const BSFixedString &aRhs) throw();
  const char *pData;
};

class ActorValueInfo;
class ActorValue {
public:
  ActorValueInfo *pFirst;
  ActorValueInfo *pActionPoints;
};
template <class T> struct BSTSingletonImplicit {
  static T &QInstance() throw();
};
class ActorValueOwner {
public:
  virtual float GetActorValueBase(const ActorValueInfo &arInfo) const throw();
  virtual float GetActorValue(const ActorValueInfo &arInfo) const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long uiRefCount;
};
class TESForm;
class BGSObjectInstance {
public:
  ~BGSObjectInstance() {
    TBO_InstanceData *pData = pInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      delete pData;
  }
  TESForm *pObject;
  TBO_InstanceData *pInstanceData;
};
class TESObjectWEAP;
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class TESObjectREFR {
public:
  virtual ~TESObjectREFR() throw();
  char formData[0x50];
};
class Actor : public TESObjectREFR, public ActorValueOwner {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentMeleeAttackWeapon() const throw();
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const throw();
};
extern bool FUN_140daf800(const Actor *self) throw();

class BGSAttackData {
public:
  char data[0x10];
  BSFixedString event;
  char data2[0x14];
  float fStrikeAngle;
  char data3[0x14];
  float fRecoveryTime;
};
extern float DAT_145ac7a08;
template <class T> class NiPointer {
public:
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
  T *pObject;
};
class CombatAttackData {
public:
  struct AttackTimer {
    void Start(float afLength) {
      fStart = DAT_145ac7a08;
      fLength = afLength;
    }
    float fStart;
    float fLength;
  };
  NiPointer<BGSAttackData> pAttackData;
  float attackVector[3];
  float attackTranslation[3];
  float fAttackLength;
  float fAttackTime;
  AttackTimer Timer;
};

class AITimeStamp {
public:
  AITimeStamp() throw();
  float fTimeStamp;
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &arKey) const throw();
};
extern const CombatBlackboardKey<AITimeStamp> DAT_145ad99f0;

struct CombatInventory {
  char data[0x1bc];
  float fReach;
};
struct CombatController {
  char data[0x50];
  CombatInventory *pInventory;
  CombatBlackboard *pBlackboard;
  CombatBlackboard &Blackboard() const { return *pBlackboard; }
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

class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2) throw();
  static bool CalculateAnticipatedMeleeAttackResult(Actor *apAttacker, Actor *apTarget) throw();
  static bool IsTargetWithinStrikeAngle(Actor *apAttacker, TESObjectREFR *apTarget, BGSAttackData *apAttackData, float afAngleMult, float *afDelta, bool abStriking) throw();
};
enum STAGGER_MAGNITUDE {};
class CombatFormulas {
public:
  static STAGGER_MAGNITUDE CalcAttackStagger(ActorValueOwner *apAttacker, ActorValueOwner *apTarget, const BGSObjectInstance &arItem) throw();
  static float CalcAttackActionPointsDrain(ActorValueOwner *apActor, BGSAttackData *apAttackData, const BGSObjectInstanceT<TESObjectWEAP> &arWeapon) throw();
};
class CombatAIFormulas {
public:
  static float CalcAttackChance(Actor *apActor, Actor *apTarget, BGSAttackData *apAttackData) throw();
};
namespace BSRandom {
float Float(float aMin, float aMax) throw();
float Float0To1() throw();
}

namespace AnimationSystemUtils {
class UtilsClipData {
public:
  ~UtilsClipData() throw();
  char data[0x20];
};
}
class ActionInput {
public:
  struct Data {
    Data(BGSEquipIndex aIndex) : uiData(aIndex.uiIndex) {}
    unsigned int uiData;
  };
  virtual ~ActionInput() throw();
  char inputData[0x20];
};
class ActionOutput {
public:
  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  char outputData[0x20];
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() {}
  unsigned int uiFlags;
};
class CombatAnimation {
public:
  enum ANIM { ANIM_ATTACK = 0 };
  CombatAnimation(Actor *apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
  bool Execute() throw();
  static float CalculateEventTime(const Actor &arActor, const BSFixedString &arEvent) throw();
  void SetAnimEvent(const BSFixedString &arEvent) {
    ActionData.AnimEvent = arEvent;
    if (Clips.data) {
      Clips.Clear();
      Clips.size = 0;
    }
    uiClipIndex = 0;
  }
  BGSActionData ActionData;
  BSScrapArray<AnimationSystemUtils::UtilsClipData> Clips;
  unsigned int uiClipIndex;
};

extern const BSFixedString DAT_1458d50a8;
extern float DAT_14371d4f8, DAT_14371d3a8, DAT_14371d3c0;

class CombatBehaviorContextMelee {
public:
  struct PotentialAttack {
    PotentialAttack(CombatAttackData *apAttack, float afChance) : pAttack(apAttack), fChance(afChance) {}
    PotentialAttack(const PotentialAttack &arOther) : pAttack(arOther.pAttack), fChance(arOther.fChance) {}
    CombatAttackData *pAttack;
    float fChance;
  };
  const CombatAttackData *StartAttack(Actor &arAttacker, Actor &arTarget) throw();
  bool CheckLimbCrippled(const CombatAttackData &arAttackData) const throw();
  bool CheckAttack(Actor &arAttacker, Actor &arTarget, const CombatAttackData &arAttackData) throw();

protected:
  void CalculateAnimationData() throw();

public:
  BSTArray<CombatAttackData> AttackDataArray;
  BSTArray<CombatAttackData> ChargeAttackDataArray;
  int eType;
  float fReach;
  float fMinAttackDistance;
  float fMaxAttackDistance;
  float fSpeedMult;
  unsigned __int64 CurrentEquipmentSet;
  BGSObjectInstance Item;
  BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x141164e50
const CombatAttackData *CombatBehaviorContextMelee::StartAttack(Actor &arAttacker, Actor &arTarget) {
  CalculateAnimationData();
  CombatAttackData *pResult = 0;
  if (fMaxAttackDistance >= 0.0f) {
    if (DAT_145ac7a08 - DAT_146a8c8f0->pController->pCombatController->Blackboard().GetValue(DAT_145ad99f0).fTimeStamp > DAT_14371d4f8 ||
        !FUN_140daf800(&arAttacker)) {
      float fRange = fReach + fMaxAttackDistance + DAT_146a8c8f0->pController->pCombatController->pInventory->fReach + DAT_14371d3a8;
      if (CombatUtilities::CalculateDistanceSquared(&arAttacker, &arTarget) < fRange * fRange) {
        float fTargetAttackTime = 3.402823466e+38f;
        if (CombatUtilities::CalculateAnticipatedMeleeAttackResult(&arTarget, &arAttacker) &&
            CombatFormulas::CalcAttackStagger(&arTarget, &arAttacker, arTarget.GetCurrentMeleeAttackWeapon()) > 0)
          fTargetAttackTime = CombatAnimation::CalculateEventTime(arTarget, DAT_1458d50a8);
        float fTotalChance = 0.0f;
        const ActorValueInfo *pActionPoints = BSTSingletonImplicit<ActorValue>::QInstance().pActionPoints;
        bool bHasActionPoints = arAttacker.GetActorValue(*pActionPoints) > 0.0f;
        BSScrapArray<PotentialAttack> potentialAttackArray(AttackDataArray.size);
        for (unsigned int i = 0; i < AttackDataArray.size; ++i) {
          CombatAttackData &rAttackData = AttackDataArray[i];
          if (rAttackData.fAttackTime > 0.0f && DAT_145ac7a08 - rAttackData.Timer.fStart >= rAttackData.Timer.fLength &&
              rAttackData.fAttackTime < fTargetAttackTime) {
            if (!bHasActionPoints &&
                CombatFormulas::CalcAttackActionPointsDrain(&arAttacker, rAttackData.pAttackData, arAttacker.GetCurrentWeapon(EquipIndex)) > 0.0f)
              continue;
            float fChance = CombatAIFormulas::CalcAttackChance(&arAttacker, &arTarget, rAttackData.pAttackData);
            if (fChance > 0.0f) {
              potentialAttackArray.Add(PotentialAttack(&rAttackData, fChance));
              fTotalChance += fChance;
            }
          }
        }
        while (!pResult && potentialAttackArray.size) {
          float fRandom = BSRandom::Float(0.0f, fTotalChance);
          unsigned int uiIndex = 0xffffffff;
          unsigned int uiCount = potentialAttackArray.size;
          for (unsigned int i = 0; i < uiCount && uiIndex == 0xffffffff; ++i) {
            fRandom -= potentialAttackArray[i].fChance;
            uiIndex = fRandom < 0.0f ? i : 0xffffffff;
          }
          float fChance = potentialAttackArray[uiIndex].fChance;
          if (BSRandom::Float0To1() <= fChance) {
            CombatAttackData *pAttack = potentialAttackArray[uiIndex].pAttack;
            if (!CheckLimbCrippled(*pAttack) &&
                (pAttack->pAttackData->fStrikeAngle != 0.0f ||
                 CombatUtilities::IsTargetWithinStrikeAngle(&arAttacker, &arTarget, pAttack->pAttackData, DAT_14371d3c0, 0, false)) &&
                CheckAttack(arAttacker, arTarget, *pAttack)) {
              CombatAnimation attackAnim(&arAttacker, CombatAnimation::ANIM_ATTACK, EquipIndex);
              attackAnim.SetAnimEvent(pAttack->pAttackData->event);
              if (attackAnim.Execute()) {
                pResult = pAttack;
                pAttack->Timer.Start(pAttack->pAttackData->fRecoveryTime);
              }
            }
          }
          fTotalChance -= potentialAttackArray[uiIndex].fChance;
          potentialAttackArray.RemoveFast(uiIndex, 1);
        }
      }
    }
  }
  return pResult;
}
}   // namespace f4m_141164e50
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
