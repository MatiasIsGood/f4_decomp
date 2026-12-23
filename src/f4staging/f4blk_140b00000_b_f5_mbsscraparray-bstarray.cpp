// src/f4staging/f4blk_140b00000_b_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140b0b070
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b0b070 {
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class NiAVObject;
class TESWaterForm;
template <class T> class NiPointer;
class TESObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
  virtual bool IsAutoCalc() const;
  virtual void SetAutoCalc(bool);
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
  virtual void UnClone3D(TESObjectREFR *);
  virtual bool IsMarker();
  virtual bool IsOcclusionMarker();
  virtual bool ReplaceModel();
  virtual unsigned int IncRef();
  virtual unsigned int DecRef();
  virtual NiAVObject *LoadGraphics(TESObjectREFR *);
};
class TESBoundObject : public TESObject {
public:
  virtual TBO_InstanceData *CreateInstanceData(const TBO_InstanceData *) const;
  virtual const TBO_InstanceData *GetBaseInstanceData() const;
};
class TESObjectWEAP : public TESBoundObject {};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *old = instanceData;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  const TBO_InstanceData *GetInstanceData() const {
    if (instanceData)
      return instanceData;
    return pObject ? static_cast<TESBoundObject *>(pObject)->GetBaseInstanceData() : 0;
  }
};
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  class Stack {
  public:
    char stackData[32];
    unsigned count;
  };
  const Stack *GetStackAt(unsigned) const;
  TBO_InstanceData *GetInstanceData(unsigned) const;
  const char *GetDisplayFullName(unsigned) const;
  int GetInventoryValue(unsigned, bool) const;
};
class BGSInventoryInterface {
public:
  const BGSInventoryItem *RequestInventoryItem(const unsigned &) const;
};
extern BGSInventoryInterface *DAT_1458d4980;
struct DamageValue {
  unsigned type;
  float value;
};
struct DamageIterator {
  DamageValue *ptr;
  DamageIterator(DamageValue *value) : ptr(value) {}
  DamageIterator(const DamageIterator &other) : ptr(other.ptr) {}
  DamageValue &operator*() const { return *ptr; }
  DamageIterator &operator++() {
    ++ptr;
    return *this;
  }
  bool operator!=(const DamageIterator &rhs) const { return ptr != rhs.ptr; }
};
class DamageValues : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~DamageValues() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  DamageValue *buffer() const { return static_cast<DamageValue *>(data); }
  bool empty() const { return size == 0; }
  DamageIterator begin() const { return empty() ? 0 : buffer(); }
  DamageIterator end() const { return empty() ? 0 : buffer() + size; }
};
extern void FUN_140c0ac70(const BGSInventoryItem &, const BGSInventoryItem::Stack *, DamageValues &);
extern void FUN_140c0b0d0(const BGSInventoryItem &, const BGSInventoryItem::Stack *, DamageValues &,
                          float);
extern float FUN_140661e80(const TESObjectWEAP &, const TBO_InstanceData *);
extern float FUN_140661dd0(const BGSObjectInstance &);
extern float FUN_140661eb0(const BGSObjectInstance &, class Actor *);
struct WeightCompare {};
struct HealthCompare {};
extern int FUN_140b0ca50(const WeightCompare *, const BGSInventoryItem *, unsigned,
                         const BGSInventoryItem *, unsigned);
extern int FUN_140b0cc80(const HealthCompare *, const BGSInventoryItem *, unsigned,
                         const BGSInventoryItem *, unsigned);
class ContainerMenuBase {
public:
  class ItemSorter {
    enum SORT_ON_FIELD { Name, Damage, Rate, Range, Accuracy, Value, Weight };
    SORT_ON_FIELD CurrentSortA[14];
    unsigned CurrentTab;
    static int Sort(unsigned, unsigned, unsigned, unsigned, SORT_ON_FIELD);
  };
};
static inline int Compare(float a, float b) {
  if (a < b)
    return -1;
  return a > b ? 1 : 0;
}
static __forceinline int CompareNames(const BGSInventoryItem *first, unsigned firstID,
                                      const BGSInventoryItem *second, unsigned secondID) {
  const char *a = first->GetDisplayFullName(firstID);
  const char *b = second->GetDisplayFullName(secondID);
  if (a)
    return b ? strncmp(a, b, 260) : -1;
  return b ? 1 : 0;
}
static __forceinline int CompareValues(const BGSInventoryItem *first, unsigned firstID,
                                       const BGSInventoryItem *second, unsigned secondID) {
  int a = first->GetInventoryValue(firstID, false);
  int b = second->GetInventoryValue(secondID, false);
  return b > a ? 1 : a > b ? -1 : 0;
}

static __forceinline int CompareStacks(const BGSInventoryItem *first, unsigned firstID,
                                       const BGSInventoryItem *second, unsigned secondID) {
  int r = 0;
  const BGSInventoryItem::Stack *a = first->GetStackAt(firstID);
  const BGSInventoryItem::Stack *b = second->GetStackAt(secondID);
  if (a && b) {
    unsigned right = b->count, left = a->count;
    if (left < right)
      r = 1;
    else if (left > right)
      r = -1;
  }
  return r;
}
static __forceinline int CompareForms(const BGSInventoryItem *first, const BGSInventoryItem *second) {
  int r = 0;
  unsigned left = first->pObject->iFormID, right = second->pObject->iFormID;
  if (left < right)
    r = -1;
  else if (left > right)
    r = 1;
  return r;
}

// src: PC_PDB_2019 0x140b0b070
int ContainerMenuBase::ItemSorter::Sort(unsigned aEntry1HandleID, unsigned aEntry2HandleID,
                                        unsigned auiEntry1StackID, unsigned auiEntry2StackID,
                                        SORT_ON_FIELD aSortField) {
  int result = 0;
  const BGSInventoryItem *pitemA[2] = {DAT_1458d4980->RequestInventoryItem(aEntry1HandleID),
                                       DAT_1458d4980->RequestInventoryItem(aEntry2HandleID)};
  TESBoundObject *pobjA[2];
  for (unsigned i = 0; i < 2; ++i)
    pobjA[i] = pitemA[i] ? pitemA[i]->pObject : 0;
  if (pobjA[0] && !pobjA[1])
    result = -1;
  else if (!pobjA[0] && pobjA[1])
    result = 1;
  else {
    WeightCompare WeightSorter;
    HealthCompare HealthSorter;
    switch (aSortField) {
    case Name:
      result = CompareNames(pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
      break;
    case Damage: {
      float damageA[2] = {0.0f, 0.0f};
      for (unsigned i = 0; i < 2; ++i) {
        const BGSInventoryItem *item = pitemA[i];
        if (item->pObject->cFormType == 43) {
          DamageValues itemDamageInfo;
          FUN_140c0ac70(*item, item->GetStackAt(i == 0 ? auiEntry1StackID : auiEntry2StackID),
                        itemDamageInfo);
          for (const DamageValue &value : itemDamageInfo)
            damageA[i] += value.value;
        } else if (item->pObject->cFormType == 29) {
          DamageValues itemResistInfo;
          FUN_140c0b0d0(*item, item->GetStackAt(i == 0 ? auiEntry1StackID : auiEntry2StackID),
                        itemResistInfo, 1.0f);
          for (const DamageValue &value : itemResistInfo)
            damageA[i] += value.value;
        }
      }
      result = Compare(damageA[1], damageA[0]);
      break;
    }
    case Rate:
    case Range:
    case Accuracy: {
      float itemValueA[2] = {0.0f, 0.0f};
      bool itemValueValidA[2] = {false, false};
      for (unsigned i = 0; i < 2; ++i) {
        const BGSInventoryItem *item = pitemA[i];
        if (item->pObject->cFormType == 43) {
          TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(item->pObject);
          BGSObjectInstance itemInstance(
              weapon, item->GetInstanceData(i == 0 ? auiEntry1StackID : auiEntry2StackID));
          BGSObjectInstance weapInstance(itemInstance.pObject, itemInstance.instanceData);
          const TBO_InstanceData *data = weapInstance.GetInstanceData();
          if (aSortField == Rate) {
            itemValueValidA[i] = true;
            itemValueA[i] = FUN_140661e80(*weapon, data);
          } else if (aSortField == Range) {
            itemValueValidA[i] = true;
            itemValueA[i] = FUN_140661dd0(weapInstance);
          } else if (aSortField == Accuracy) {
            itemValueValidA[i] = true;
            itemValueA[i] = FUN_140661eb0(weapInstance, 0);
          }
        }
      }
      if (!itemValueValidA[0] && itemValueValidA[1])
        result = 1;
      else if (itemValueValidA[0] && !itemValueValidA[1])
        result = -1;
      else if (itemValueValidA[0] && itemValueValidA[1])
        result = Compare(itemValueA[0], itemValueA[1]);
      else
        result = 0;
      break;
    }
    case Value:
      result = CompareValues(pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
      break;
    case Weight:
      result = FUN_140b0ca50(&WeightSorter, pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
      break;
    }
    for (unsigned i = 0; !result && i < 6; ++i) {
      switch (i) {
      case 0:
        result = CompareNames(pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
        break;
      case 1:
        result = CompareStacks(pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
        break;
      case 2:
        result = CompareForms(pitemA[0], pitemA[1]);
        break;
      case 3:
        result = CompareValues(pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
        break;
      case 4:
        result = FUN_140b0ca50(&WeightSorter, pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
        break;
      case 5:
        result = FUN_140b0cc80(&HealthSorter, pitemA[0], auiEntry1StackID, pitemA[1], auiEntry2StackID);
        break;
      }
    }
  }
  return result;
}
}   // namespace f4m_140b0b070
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
