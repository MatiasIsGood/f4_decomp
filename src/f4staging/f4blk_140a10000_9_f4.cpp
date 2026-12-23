// src/f4staging/f4blk_140a10000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <new>

// @f4 0x140a19c00
namespace f4m_140a19c00 {
class BGSEquipIndex {
public:
  unsigned uiIndex;
};
extern BGSEquipIndex DAT_1458e2998;
class TESWaterForm;
class NiAVObject;
template <class T> class NiPointer;
class TBO_InstanceData;
class TESObject : public TESForm {
public:
  virtual bool IsBoundAnimObject();
  virtual TESWaterForm *GetWaterType() const;
  virtual bool IsAutoCalc() const;
  virtual void SetAutoCalc(bool __formal);
  virtual void Clone3D(TESObjectREFR *, NiPointer<NiAVObject> &, bool);
  virtual void UnClone3D(TESObjectREFR *apRequester);
  virtual bool IsMarker();
  virtual bool IsOcclusionMarker();
  virtual bool ReplaceModel();
  virtual unsigned int IncRef();
  virtual unsigned int DecRef();
  virtual NiAVObject *LoadGraphics(TESObjectREFR *apRef);
};
class TESBoundObject : public TESObject {
public:
  virtual TBO_InstanceData *
  CreateInstanceData(TBO_InstanceData const *__formal) const;
  virtual TBO_InstanceData const *GetBaseInstanceData() const;
};

class TESAmmo : public TESBoundObject {
public:
  char itemData[0x168 - sizeof(TESBoundObject)];
  unsigned uiHealth;
  unsigned char flags;
  static bool GetReloadsWithAmmoRef(const TESAmmo *);
  bool IsPlayable() const { return !((flags >> 1) & 1); }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectWEAP : public TESBoundObject {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char firingData[0x68 - sizeof(TBO_InstanceData)];
    TESAmmo *pAmmo;
    char attackData[0x110 - 0x70];
    unsigned uiFlags;
    char equipData[0x137 - 0x114];
    signed char eType;
    bool IsFlagSet(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char modelData[0x198 - sizeof(TESBoundObject)];
  InstanceData WeaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  TESObjectWEAP::InstanceData *spInstanceData;
  ~BGSObjectInstanceT() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
  TESAmmo *GetAmmo() {
    const TESObjectWEAP::InstanceData *data =
        spInstanceData ? spInstanceData
                       : static_cast<const TESObjectWEAP::InstanceData *>(
                             pObject->GetBaseInstanceData());
    return data ? data->pAmmo : pObject->WeaponData.pAmmo;
  }
  bool IsFlagSet(unsigned flag) {
    return (spInstanceData ? spInstanceData->IsFlagSet(flag)
                           : pObject->WeaponData.IsFlagSet(flag)) != 0;
  }
};
class TESObjectREFR : public TESForm {
public:
  unsigned GetInventoryObjectCount(const TESBoundObject *) const;
};
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - sizeof(TESObjectREFR)];
  AIProcess *pCurrentProcess;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  TESAmmo *GetCurrentAmmo(BGSEquipIndex) const;
  unsigned GetCurrentAmmoCount(BGSEquipIndex) const;
};
extern Actor *DAT_145aa4388;
struct PlayerAmmoCounts {
  unsigned clip, reserve;
};
struct HUDExplosiveAmmoCounterData {
  unsigned type, count;
};
class PlayerAmmoCountEvent;
template <class E> class BSTValueEventSource {
public:
  void *eventSource;
  PlayerAmmoCounts storedValue;
  bool hasValue;
  BSSpinLock lock;
  bool HasValue() {
    BSAutoLock<BSSpinLock> guard(lock);
    return hasValue;
  }
  bool SetValueIfDifferent(const PlayerAmmoCounts &);
  void ClearValue();
};
template <class E> class BSTEventSource {
public:
  void Notify(const E &);
};
class EquippedItems;
extern BSSpinLock *FUN_140e7ace0(const AIProcess *);
extern EquippedItems *FUN_140e7ad00(const AIProcess *);
struct HUDFindThrownWeaponFunctor {
  HUDExplosiveAmmoCounterData &data;
};
struct EquippedVisitor {
  const HUDFindThrownWeaponFunctor &functor;
};
struct EquippedDispatch {
  const unsigned char &type;
  const EquippedVisitor &visitor;
};
extern int FUN_140a1a630(const EquippedItems *, const EquippedDispatch &);
class BSTGlobalEvent {
public:
  class KillSDMEventSource {};
  template <class E> class EventSource {
    char sink[16];

  public:
    BSTEventSource<E> source;
    EventSource(KillSDMEventSource *);
  };
  char singleton[16];
  KillSDMEventSource killer;
};
typedef BSTGlobalEvent::EventSource<HUDExplosiveAmmoCounterData>
    ExplosiveEventSource;
extern BSTGlobalEvent *DAT_1458cec18;
extern ExplosiveEventSource *DAT_145a60558;
extern unsigned char DAT_145a605a0[];
class HUDAmmoCountModel {
  BSTValueEventSource<PlayerAmmoCountEvent> NextAmmoCount;
  unsigned ExplosiveCount, ExplosiveType;
  void UpdateAmmoCount();
};
// src: PC_PDB_2019 0x140a19c00
void HUDAmmoCountModel::UpdateAmmoCount() {
  Actor *player = DAT_145aa4388;
  unsigned clip = 0, total = 0;
  BGSObjectInstanceT<TESObjectWEAP> currentWeapon =
      player->GetCurrentWeapon(DAT_1458e2998);
  TESAmmo *ammo = player->GetCurrentAmmo(DAT_1458e2998);
  TESAmmo *baseAmmo = currentWeapon.pObject ? currentWeapon.GetAmmo() : 0;
  if (currentWeapon.pObject &&
      static_cast<unsigned>(currentWeapon.pObject->WeaponData.eType + 1) > 7 &&
      baseAmmo &&
      (baseAmmo->IsPlayable() || TESAmmo::GetReloadsWithAmmoRef(ammo))) {
    if (ammo) {
      clip = player->GetCurrentAmmoCount(DAT_1458e2998);
      total = TESAmmo::GetReloadsWithAmmoRef(ammo)
                  ? clip
                  : player->GetInventoryObjectCount(ammo);
    }
    PlayerAmmoCounts nextAmmoCount;
    bool infinite = currentWeapon.IsFlagSet(20);
    if (infinite) {
      total = ~0u;
      nextAmmoCount.clip = total;
    } else
      nextAmmoCount.clip = clip;
    if (!infinite && (!ammo || !(ammo->uiHealth > 0)))
      total -= clip;
    nextAmmoCount.reserve = total;
    NextAmmoCount.SetValueIfDifferent(nextAmmoCount);
  } else if (NextAmmoCount.HasValue())
    NextAmmoCount.ClearValue();
  HUDExplosiveAmmoCounterData data = {1, 0};
  unsigned char weaponType = 43;
  HUDFindThrownWeaponFunctor functor = {data};
  AIProcess *process = DAT_145aa4388->pCurrentProcess;
  EquippedVisitor visitor = {functor};
  int result;
  {
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0(process));
    EquippedItems *items = FUN_140e7ad00(process);
    if (items) {
      EquippedDispatch dispatch = {weaponType, visitor};
      result = FUN_140a1a630(items, dispatch);
    } else
      result = 1;
  }
  bool found = result == 0;
  if ((!found && ExplosiveCount > 0) ||
      (found && (data.type != ExplosiveType || data.count != ExplosiveCount))) {
    if (!DAT_145a60558)
      DAT_145a60558 =
          new (DAT_145a605a0) ExplosiveEventSource(&DAT_1458cec18->killer);
    DAT_145a60558->source.Notify(data);
    ExplosiveCount = data.count;
    ExplosiveType = data.type;
  }
}
}   // namespace f4m_140a19c00
