// src/f4staging/f4blk_1409d0000_5_o2_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include <intrin.h>

// @f4 0x1409d5820
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1409d5820 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TESBoundObject : public TESForm {};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {}
  explicit BSScrapArray(unsigned count) throw() {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, count, sizeof(T));
  }
  bool empty() const { return size == 0; }
  T *begin() { return empty() ? 0 : static_cast<T *>(QBuffer()); }
  T *end() { return empty() ? 0 : static_cast<T *>(QBuffer()) + size; }
  ~BSScrapArray() throw() {
    if (data) {
      T *item = static_cast<T *>(data);
      for (unsigned i = 0, count = size; i < count; ++i, ++item)
        item->~T();
      Deallocate();
      size = 0;
    }
  }
};
class ContainerItemExtra {
public:
  ~ContainerItemExtra() throw();
  TESForm *ownerForm;
  union {
    TESForm *ownerGlobal;
    int ownerRank;
  } conditional;
  float healthMult;
};
class BGSKeyword;
struct KeywordChance {
  BGSKeyword *keyword;
  unsigned chance;
};
struct INSTANCE_FILTER {
  unsigned levelOverride;
  unsigned char tierStartLevel, altLevelsPerTier;
  bool epic;
  BSScrapArray<KeywordChance> keywordChances;
};
struct CALCED_OBJECT {
  TESBoundObject *object;
  const char *overrideName;
  int count;
  ContainerItemExtra itemExtra;
  INSTANCE_FILTER instanceFilter;
};
class TESLeveledList {};
class TESLevItem : public TESBoundObject {
public:
  char objectData[0x68 - sizeof(TESBoundObject)];
  TESLeveledList leveledList;
};

struct ContainerObject {
  int count;
  TESBoundObject *object;
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() {
    TBO_InstanceData *data = instanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESForm *object;
  TBO_InstanceData *instanceData;
};
class ActorEquipManager;
class BGSEquipSlot;
extern ActorEquipManager *DAT_1459d75c8;
extern unsigned short FUN_14047f570(TESObjectREFR const *self,
                                    bool abAllowShift) throw();
extern void FUN_14015bdb0(TESLeveledList *self, unsigned short asLevel,
                          unsigned short asCount, void *arOutCont,
                          int aeAllBelowForce, bool abClampToPlayer,
                          struct INSTANCE_FILTER *apInstanceFilter,
                          char const *apOverrideName) throw();
extern void FUN_1403fcbb0(TESObjectREFR *self, void *arObjects, bool abSilent,
                          class TESForm *apLevItemSource) throw();
extern bool FUN_140e1bcd0(ActorEquipManager *self, class Actor *apActor,
                          class BGSObjectInstance const &arObject,
                          unsigned int auiStackID, unsigned int auiNumber,
                          class BGSEquipSlot const *apSlot, bool abQueueEquip,
                          bool abForceEquip, bool abPlaySounds, bool abApplyNow,
                          bool abLocked) throw();
extern bool FUN_1409cb2f0(class TESBoundObject const *apItemData) throw();
extern void FUN_1409d5320(class TESBoundObject &arBattery,
                          void *arspNewArmorExtra) throw();

typedef BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount>
    InventoryExtra;
extern void FUN_1403fbb00(TESObjectREFR *, TESBoundObject *,
                          const InventoryExtra &, unsigned, TESObjectREFR *,
                          const INSTANCE_FILTER *, const TESForm *) throw();
struct EquipCalculatedItem {
  Actor *actor;
  int *batteryCount;
  void *equipment;
  InventoryExtra *batteryExtra;
};
extern int FUN_1409d5b80(EquipCalculatedItem *, CALCED_OBJECT &) throw();
struct lambda_ccdf11394f32ab79a8fea2f7eef785f5 : EquipCalculatedItem {
  int operator()(ContainerObject *apContObj) const;
};
// src: PC_PDB_2019 0x1409d5820
int lambda_ccdf11394f32ab79a8fea2f7eef785f5::operator()(
    ContainerObject *apContObj) const {
  if (apContObj && apContObj->object) {
    if (apContObj->object->cFormType == 0x38) {
      unsigned short level = FUN_14047f570(actor, false);
      TESLevItem *leveled = static_cast<TESLevItem *>(apContObj->object);
      BSScrapArray<CALCED_OBJECT> calcobjA(16);
      FUN_14015bdb0(&leveled->leveledList, level, 1, &calcobjA, 0, true, 0, 0);
      FUN_1403fcbb0(actor, &calcobjA, true, 0);
      EquipCalculatedItem equip = *this;
      for (CALCED_OBJECT *it = calcobjA.begin(), *end = calcobjA.end();
           it != end; ++it)
        if (FUN_1409d5b80(&equip, *it) != 1)
          break;
    } else if (apContObj->object->cFormType == 0x1d) {
      InventoryExtra extra = {0};
      FUN_1403fbb00(actor, apContObj->object, extra, 1, 0, 0, 0);
      BGSObjectInstance instance(apContObj->object, 0);
      FUN_140e1bcd0(DAT_1459d75c8, actor, instance, 0, 1, 0, false, false,
                    false, false, false);
    } else if (FUN_1409cb2f0(apContObj->object) && !*batteryCount) {
      FUN_1409d5320(*apContObj->object, batteryExtra);
      ++*batteryCount;
    }
  }
  return 1;
}
}   // namespace f4m_1409d5820
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
