// src/f4staging/f4blk_140df0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140dfdf90
namespace f4m_140dfdf90 {
class TESForm;
class TESBoundObject;
class BGSInventoryItem;
class BGSEquipSlot;
class BGSProjectile;

class BGSEquipIndex {
public:
  unsigned int uiIndex;
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  volatile long refCount;
};

class BGSObjectInstance {
public:
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData);
  ~BGSObjectInstance() {
    TBO_InstanceData *p = spInstanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  T *GetObject() const { return reinterpret_cast<T *>(pObject); }
};

struct AMMO_DATA {
  BGSProjectile *projectile;
  unsigned int health;
  char flags;
  float damage;
};
class TESAmmo {
public:
  char pad000[0x160];
  AMMO_DATA data;
};

class TESObjectWEAP {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char pad10[0x58];
    TESAmmo *pAmmo;
  };
  char pad000[0x198];
  InstanceData weaponData;
};

class TESObjectREFR {
public:
  const BGSInventoryItem *GetInventoryItem(const TESBoundObject *apObject) const;
  const BGSEquipSlot *GetEquipSlot(BGSEquipIndex aEquipIndex) const;
};

class Actor;
class ActorEquipManager {
public:
  bool EquipObject(Actor *apActor, const BGSObjectInstance &arObject, unsigned int auiStackID,
                   unsigned int auiNumber, const BGSEquipSlot *apSlot, bool abQueueEquip, bool abForceEquip,
                   bool abPlaySounds, bool abApplyNow, bool abLocked);
};
extern ActorEquipManager *DAT_1459d75c8;

struct FindMaxHealthStack {
  FindMaxHealthStack(float &arMaxHealth, unsigned int &arEquipStackID, unsigned int &arIterStackID)
      : rMaxHealth(arMaxHealth), rEquipStackID(arEquipStackID), rIterStackID(arIterStackID) {}
  float &rMaxHealth;
  unsigned int &rEquipStackID;
  unsigned int &rIterStackID;
};
extern void FUN_140e0c490(const BGSInventoryItem *apItem, FindMaxHealthStack &arFunctor);

class Actor : public TESObjectREFR {
  
public:
  TESAmmo *GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
  template <class T, int TYPE> BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
  bool EquipAmmo(BGSEquipIndex aEquipIndex);
};

// src: PC_PDB_2019 0x140dfdf90
bool Actor::EquipAmmo(BGSEquipIndex aEquipIndex) {
  bool bEquipped = false;
  if (GetCurrentAmmo(aEquipIndex))
    bEquipped = true;
  else {
    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
    if (weapon.pObject) {
      TESAmmo *pAmmo = weapon.spInstanceData
                           ? static_cast<TESObjectWEAP::InstanceData *>(weapon.spInstanceData)->pAmmo
                           : weapon.GetObject()->weaponData.pAmmo;
      if (pAmmo) {
        unsigned int uiequipStackID = 0;
        if (pAmmo->data.health > 0) {
          const BGSInventoryItem *pItem = GetInventoryItem(reinterpret_cast<TESBoundObject *>(pAmmo));
          if (pItem) {
            unsigned int uiiterStackID = 0;
            float fmaxHealth = 0.0f;
            FUN_140e0c490(pItem, FindMaxHealthStack(fmaxHealth, uiequipStackID, uiiterStackID));
          }
        }
        BGSObjectInstance ammo(reinterpret_cast<TESForm *>(pAmmo), 0);
        ActorEquipManager *pManager = DAT_1459d75c8;
        bEquipped = pManager->EquipObject(this, ammo, uiequipStackID, 1, GetEquipSlot(aEquipIndex), false, false,
                                          true, false, false);
      }
    }
  }
  return bEquipped;
}
}   // namespace f4m_140dfdf90
