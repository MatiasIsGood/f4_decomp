#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"
#include "Setting.h"
#include "Actor.h"
#include "AIProcess.h"

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
template <class T> class BGSInstanceDataPointer {
public:
  T *ptr;
  ~BGSInstanceDataPointer() {
    T *object = ptr;
    if (object && !object->DecRef())
      delete object;
  }
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apData);
  TESForm *pObject;
  BGSInstanceDataPointer<TBO_InstanceData> spInstanceData;
};

class BGSEquipSlot : public TESForm {
public:
  BSTArray<BGSEquipSlot *, BSTArrayHeapAllocator> ParentSlotA;
  unsigned int uiFlags;
  bool TestFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
};
class BGSEquipType : public BaseFormComponent {
public:
  static BGSEquipType *GetFormAsEquipType(TESForm *apForm);
  virtual BGSEquipSlot *GetEquipSlot(const TBO_InstanceData *apData) const;
};
class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class TESRace {
public:
  char formAndData[0x1d8];
  unsigned int uiDataFlags;
  bool IgnoresLimbDamage() const { return ((uiDataFlags >> 19) & 1) != 0; }
};
class MagicItem : public TESForm {};
class SpellItem : public MagicItem {};
namespace MagicSystem {
enum CastingSource {};
}

class EquippedItemData : public NiRefObject {};
class EquippedItem {
public:
  BGSObjectInstance Item;
  const BGSEquipSlot *pEquipSlot;
  BGSEquipIndex EquipIndex;
  NiPointer<EquippedItemData> spData;
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
class BSTArrayIteratorBase {
public:
  ~BSTArrayIteratorBase() {}
};
template <class T> class BSTArrayIterator : public BSTArrayIteratorBase {
public:
  T *current;
  BSTArrayIterator(T *p) : current(p) {}
  T &operator*() const { return *current; }
  BSTArrayIterator &operator++() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const { return current != other.current; }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->data)[auiIndex]; }
  BSTArrayIterator<T> begin() {
    T *first = static_cast<T *>(this->data);
    if (!this->size)
      first = 0;
    return first;
  }
  BSTArrayIterator<T> end() { return !this->size ? 0 : static_cast<T *>(this->data) + this->size; }
  template <class Functor>
  __forceinline BSContainer::ForEachResult ForEach(const Functor &arFunctor) {
    for (auto it = begin(), last = end(); it != last; ++it) {
      BSContainer::ForEachResult result = arFunctor(*it);
      if (result != BSContainer::Continue)
        return result;
    }
    return BSContainer::Continue;
  }
  void DestructItems(unsigned int auiStart, unsigned int auiCount) {
    T *item = static_cast<T *>(this->data) + auiStart;
    for (unsigned int i = 0; i < auiCount; ++i, ++item)
      item->~T();
  }
  ~BSScrapArray() {
    if (this->data) {
      DestructItems(0, this->size);
      this->Deallocate();
      this->size = 0;
    }
  }
};

class PlayerCharacter : public Actor {
public:
  char playerData[0xc98 - sizeof(Actor)];
  BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;
  void ClearLastOneHandItems();
  void AddLastOneHandItem(const EquippedItem &arItem);
};

extern bool FUN_1403fb640(const TESObjectREFR *apRef, const BGSObjectInstance &arObject,
                          const BGSEquipSlot *apSlot);
struct CanUnequipVisitor {
  bool &ballowEquip;
  Actor *&apEquipper;
  __forceinline BSContainer::ForEachResult operator()(const EquippedItem &arItem) const {
    ballowEquip = ballowEquip && FUN_1403fb640(apEquipper, arItem.Item, arItem.pEquipSlot);
    return ballowEquip ? BSContainer::Continue : BSContainer::Stop;
  }
};

struct MagicEquipParams {
  const BGSEquipSlot *pEquipSlot;
  bool bQueueEquip;
  bool bForceEquip;
};

struct EmptySlotVisitor {};
struct CrippledSlotVisitor {
  bool *bcrippled;
  Actor **ppEquipper;
};

// Only this thread tracks the slot being replaced during the equipment change.
static __declspec(thread) const BGSEquipSlot *DAT_146a8c8c8;
extern PlayerCharacter *DAT_1459d6fd0;
extern PlayerCharacter *DAT_145aa4388;
extern Setting DAT_14372e790;
extern Setting DAT_14372e6b8;

// The slot walk receives two closures by reference. Only the second captures state.
extern void FUN_140e1fab0(const BGSEquipSlot *apSlot, const EmptySlotVisitor &arFirst,
                          const CrippledSlotVisitor &arSecond);
extern void FUN_140ae1e90(const char *apcMessage, const char *apcSound, bool abThrottle,
                          bool abWarning);
extern void FUN_140e2c220(const AIProcess *apProcess, const BGSEquipSlot *apSlot,
                          BSScrapArray<EquippedItem> &arItems);
// The method returns its index through the output buffer in the second argument.
extern void FUN_1403fe540(const TESObjectREFR *apRef, BGSEquipIndex *apResult,
                          const BGSEquipSlot *apSlot);
extern bool FUN_140e00a20(const Actor *apActor, BGSEquipIndex aEquipIndex);
extern void FUN_140dfd2e0(Actor *apActor);
extern void FUN_140e2c3e0(AIProcess *apProcess, Actor *apActor, const BGSObjectInstance &arItem,
                          const BGSEquipSlot *apSlot);
extern const EquippedItem &FUN_140effa80(const PlayerCharacter *apPlayer, unsigned int auiIndex);
// The second argument passes the full slot pointer after a null check.
extern MagicSystem::CastingSource FUN_140e11730(const Actor *apActor, const BGSEquipSlot *apSlot);
extern void FUN_140e13c90(Actor *apActor, MagicSystem::CastingSource aeSource, MagicItem *apSpell);
extern void FUN_1412be320(const char *apcSound);
extern void FUN_140d7eb20(Actor *apActor, bool abAllowCulling);
extern unsigned int FUN_140011500(BSTArray<EquippedItem, BSScrapArrayAllocator> *apArray,
                                  const EquippedItem &arItem);
extern void FUN_140dfe930(Actor *apActor, Actor *apTarget);

static __forceinline void SelectEquippedSpell(Actor *apActor, MagicItem *apSpell,
                                              const BGSEquipSlot *const &apSlot) {
  if (apActor && apSpell && apSlot) {
    FUN_140e13c90(apActor, FUN_140e11730(apActor, apSlot), apSpell);
    if (apActor == DAT_1459d6fd0)
      FUN_1412be320("UIMagicSelect");
  }
}

static inline ENUM_FORM_ID FormType(const TESForm *apForm) {
  return static_cast<ENUM_FORM_ID>(apForm->cFormType);
}

namespace ActorEquipManagerEvent {
struct Event;
}
class ActorEquipManager : public BSTSingletonSDM<ActorEquipManager, BSTSingletonSDMOpStaticBuffer>,
                          public BSTEventSource<ActorEquipManagerEvent::Event> {
public:
  bool UnequipSlot(Actor *apActor, const BGSEquipSlot *apSlot, bool abQueueEquip,
                   bool abForceEquip);

protected:
  template <class T, class P> bool Equip(Actor *apEquipper, T apEquipItem, P &arParams);
  void RestoreLastOneHandItem(Actor *apEquipper, const BGSObjectInstance &arItem,
                              const BGSEquipSlot *apSlot);
};

template <>
// src: PC_PDB_2019 0x140e1e530
bool ActorEquipManager::Equip(Actor *apEquipper, SpellItem *apEquipItem,
                              MagicEquipParams &arParams) {
  bool ballowEquip = true;
  BGSEquipType *equipType = BGSEquipType::GetFormAsEquipType(apEquipItem);
  const BGSEquipSlot *slot = equipType ? equipType->GetEquipSlot(0) : 0;
  AIProcess *process = apEquipper->pCurrentProcess;
  if (slot && !apEquipper->pRace->IgnoresLimbDamage()) {
    if (arParams.pEquipSlot)
      slot = arParams.pEquipSlot;
    else
      arParams.pEquipSlot = slot;
    bool bcrippled = false;
    CrippledSlotVisitor visitor = {&bcrippled, &apEquipper};
    FUN_140e1fab0(slot, EmptySlotVisitor(), visitor);
    if (bcrippled) {
      ballowEquip = false;
      if (apEquipper == DAT_1459d6fd0)
        FUN_140ae1e90(DAT_14372e790.uValue.str, 0, true, true);
    }
  }
  if (ballowEquip && slot && process && !arParams.bForceEquip) {
    BSScrapArray<EquippedItem> itemsToUnequipA;
    FUN_140e2c220(process, slot, itemsToUnequipA);
    CanUnequipVisitor canUnequip = {ballowEquip, apEquipper};
    itemsToUnequipA.ForEach(canUnequip);
    if (!ballowEquip && apEquipper == DAT_1459d6fd0)
      FUN_140ae1e90(DAT_14372e6b8.uValue.str, 0, true, true);
  }
  if (ballowEquip) {
    BGSEquipIndex equipIndex;
    FUN_1403fe540(apEquipper, &equipIndex, slot);
    if (!arParams.bQueueEquip && FUN_140e00a20(apEquipper, equipIndex)) {
      switch (FormType(apEquipItem)) {
      case 25:
      case 26:
      case 43:
      case 44:
        FUN_140dfd2e0(apEquipper);
        break;
      }
    }
    BSScrapArray<EquippedItem> restoreItemArray;
    if (slot && process) {
      BSScrapArray<EquippedItem> prevItemArray;
      if (apEquipper == DAT_1459d6fd0 && slot->TestFlag(2) && slot->ParentSlotA.size > 1)
        FUN_140e2c220(apEquipper->pCurrentProcess, slot, prevItemArray);
      DAT_146a8c8c8 = slot;
      UnequipSlot(apEquipper, slot, arParams.bQueueEquip, arParams.bForceEquip);
      if (!arParams.bQueueEquip) {
        {
          BGSObjectInstance instance(apEquipItem, 0);
          FUN_140e2c3e0(process, apEquipper, instance, slot);
        }
        if (apEquipper == DAT_1459d6fd0 && slot->TestFlag(2)) {
          if (slot->ParentSlotA.size > 1) {
            DAT_145aa4388->ClearLastOneHandItems();
            for (EquippedItem &item : prevItemArray)
              DAT_145aa4388->AddLastOneHandItem(item);
          } else {
            for (unsigned int i = 0; i < DAT_145aa4388->LastOneHandItemArray.size; ++i) {
              const EquippedItem &item = FUN_140effa80(DAT_145aa4388, i);
              if (item.pEquipSlot != slot)
                FUN_140011500(&restoreItemArray, item);
            }
            DAT_145aa4388->ClearLastOneHandItems();
          }
        }
      }
    }
    SelectEquippedSpell(apEquipper, apEquipItem, arParams.pEquipSlot);
    DAT_146a8c8c8 = 0;
    if (!arParams.bQueueEquip) {
      if (slot) {
        if (slot->TestFlag(2))
          FUN_140d7eb20(apEquipper, true);
        for (unsigned int i = 0; i < restoreItemArray.size; ++i)
          RestoreLastOneHandItem(apEquipper, restoreItemArray[i].Item,
                                 restoreItemArray[i].pEquipSlot);
      }
      FUN_140dfe930(apEquipper, 0);
    }
  }
  return ballowEquip;
}
