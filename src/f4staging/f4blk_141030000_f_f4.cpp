// src/f4staging/f4blk_141030000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14103f760
namespace f4m_14103f760 {
class CombatController;
class MagicItem;
class TESAmmo;
class TESObjectLIGH;
class TESObjectARMO;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *aForm, TBO_InstanceData *aData);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

template <class T> class BGSObjectInstanceT : public BGSObjectInstance {};

class TESObjectWEAP : public TESForm {
public:
  char pad[0xd0 - sizeof(TESForm)];
  MagicItem *pEnchanting;
  char pad2[0x2cf - 0xd8];
  char eType;
};

class CombatInventoryItem {
public:
  enum TYPE { TYPE_MAX };
};
class CombatInventoryItemMelee {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &);
};
class CombatInventoryItemRanged {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectWEAP> &, TESAmmo *);
};
class CombatInventoryItemShield {
public:
  static float CalculateScore(CombatController *, const BGSObjectInstanceT<TESObjectARMO> &);
};
class CombatInventoryItemTorch {
public:
  static float CalculateScore(CombatController *, TESObjectLIGH *);
};
class CombatInventoryItemMagic {
public:
  static float CalculateScore(CombatController *, MagicItem *, CombatInventoryItem::TYPE);
};

class CombatInventory {
public:
  CombatController *pCombatController;
  float CalculateItemScore(const BGSObjectInstance &arItem, TESForm *apSecondaryItem) const;
};

// src: PC_PDB_2019 0x14103f760
float CombatInventory::CalculateItemScore(const BGSObjectInstance &arItem, TESForm *apSecondaryItem) const {
  float fScore = 0.0f;
  TESForm *pObject = arItem.pObject;
  switch (pObject->cFormType) {
  case 0x2b: {
    const BGSObjectInstanceT<TESObjectWEAP> &weapon = reinterpret_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(arItem);
    TESObjectWEAP *pWeapon = static_cast<TESObjectWEAP *>(pObject);
    int eType = pWeapon->eType;
    switch (eType) {
    case 7:
    case 9:
    case 10:
      fScore = CombatInventoryItemRanged::CalculateScore(pCombatController, weapon, reinterpret_cast<TESAmmo *>(apSecondaryItem));
      break;
    case 8:
      fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, pWeapon->pEnchanting, static_cast<CombatInventoryItem::TYPE>(6));
      break;
    default:
      fScore = CombatInventoryItemMelee::CalculateScore(pCombatController, weapon);
      break;
    }
    break;
  }
  case 0x1d: {
    BGSObjectInstance instance(pObject, 0);
    fScore = CombatInventoryItemShield::CalculateScore(pCombatController, reinterpret_cast<const BGSObjectInstanceT<TESObjectARMO> &>(instance));
    break;
  }
  case 0x22:
    fScore = CombatInventoryItemTorch::CalculateScore(pCombatController, reinterpret_cast<TESObjectLIGH *>(pObject));
    break;
  case 0x19:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(4));
    break;
  case 0x30:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(7));
    break;
  case 0x1a:
    fScore = CombatInventoryItemMagic::CalculateScore(pCombatController, reinterpret_cast<MagicItem *>(pObject), static_cast<CombatInventoryItem::TYPE>(8));
    break;
  }
  return fScore;
}
}   // namespace f4m_14103f760
