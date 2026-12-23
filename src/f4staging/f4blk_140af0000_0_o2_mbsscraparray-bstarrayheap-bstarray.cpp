// src/f4staging/f4blk_140af0000_0_o2_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140af0630
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140af0630 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class TESObjectWEAP : public TESForm {
public:
  char weaponState[0x198 - sizeof(TESForm)];
  struct Data {
    char instanceData[0x137];
    unsigned char eType;
  } WeaponData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;
class BGSInventoryItem {
public:
  TESForm *pObject;
  int GetInventoryValue(unsigned, bool) const;
  bool IsEquipped(unsigned) const;
};
class Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  float CalcArmorRating(const BGSInventoryItem &, unsigned) const;
};
extern Actor *DAT_145aa4388;
namespace nsInventoryUserUIInterface {
float GetInventoryDisplayDamageHelper(const BGSInventoryItem &, unsigned);
}
extern float DAT_145a66b70, DAT_145a66b74, DAT_145a66b78;
extern int DAT_145a66b7c, DAT_145a66b80, DAT_145a66b84;
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned i) const { return static_cast<T *>(this->data)[i]; }
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    unsigned i = 0;
    if (i < size) {
      T *p = static_cast<T *>(this->data);
      do {
        if (found != ~0u)
          break;
        if (*p == value)
          found = i;
        ++p;
      } while (++i < size);
    }
    return found;
  }
  void Add(const T &value) {
    unsigned i = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this),
                                  this->capacity, sizeof(T));
    if (i != ~0u)
      new (&(*this)[i]) T(value);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      size = 0;
    }
  }
};
template <class T, class U> struct BSTTuple {
  T first;
  U second;
};
namespace InventoryUserUIUtils {
class ItemChangeComparator {
public:
  BSTArray<BSTTuple<float, TESForm *>, BSTArrayHeapAllocator> ArmorRatingsA;
  int ArmorValuesA[32];
  void CompareItem(const BGSInventoryItem &, unsigned, float &, int &, bool,
                   bool) const throw();
};

// src: PC_PDB_2019 0x140af0630
void ItemChangeComparator::CompareItem(const BGSInventoryItem &arItem,
                                       unsigned auiStackID, float &arfStatDelta,
                                       int &ariValueDelta, bool abReturnDelta,
                                       bool abInContainer) const throw() {
  TESForm *object = arItem.pObject;
  switch (object->cFormType) {
  case 44: // Ammunition
    arfStatDelta = nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(
                       arItem, auiStackID) -
                   (abReturnDelta ? DAT_145a66b78 : 0.0f);
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false) -
                    (abReturnDelta ? DAT_145a66b84 : 0);
    break;
  case 43: { // Weapon
    arfStatDelta = nsInventoryUserUIInterface::GetInventoryDisplayDamageHelper(
        arItem, auiStackID);
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false);
    if (abReturnDelta) {
      arfStatDelta -= DAT_145a66b70 + DAT_145a66b74;
      ariValueDelta -= DAT_145a66b7c + DAT_145a66b80;
      TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(arItem.pObject);
      TESObjectWEAP *current;
      {
        BGSObjectInstanceT<TESObjectWEAP> equippedWeapon =
            DAT_145aa4388->GetCurrentWeapon(DAT_1458e2998);
        current = static_cast<TESObjectWEAP *>(equippedWeapon.pObject);
      }
      if (current) {
        if (current->WeaponData.eType == 7 && weapon->WeaponData.eType != 7)
          arfStatDelta -= DAT_145a66b78;
        else if (current->WeaponData.eType != 7 &&
                 weapon->WeaponData.eType == 7)
          arfStatDelta += DAT_145a66b78;
      }
    }
    break;
  }
  case 29: { // Armor
    BGSObjectInstance armorInst(object, 0);
    unsigned slots = object->GetFilledSlots();
    bool equipped = !abInContainer && arItem.IsEquipped(auiStackID);
    float armorRating;
    if (equipped && abReturnDelta)
      armorRating = 0.0f;
    else {
      float rating = DAT_145aa4388->CalcArmorRating(arItem, ~0u);
      int base = static_cast<int>(rating);
      armorRating = static_cast<float>(base + (rating - base >= 0.5f));
    }
    arfStatDelta = armorRating;
    ariValueDelta = arItem.GetInventoryValue(auiStackID, false);
    if (abReturnDelta) {
      BSTArray<TESForm *, BSScrapArrayAllocator> formsA;
      for (unsigned i = 0; !equipped && i < 32; ++i) {
        if ((slots & (1u << i)) == 0)
          continue;
        const BSTTuple<float, TESForm *> *ratings =
            static_cast<const BSTTuple<float, TESForm *> *>(ArmorRatingsA.data);
        if (formsA.Find(ratings[i].second) == ~0u) {
          arfStatDelta -= ratings[i].first;
          formsA.Add(ratings[i].second);
          ariValueDelta -= ArmorValuesA[i];
        }
      }
    }
    break;
  }
  }
}
} // namespace InventoryUserUIUtils
}   // namespace f4m_140af0630
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
