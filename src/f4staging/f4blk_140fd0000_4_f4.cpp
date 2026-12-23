// src/f4staging/f4blk_140fd0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "BSTArray_inst.h"
#include "BSPointerHandle.h"

// @f4 0x140fd4ad0
namespace f4m_140fd4ad0 {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The handle lookup takes the input handle and output reference without a manager object.
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
      const unsigned int iIndex = iBits & 0x1fffff;
      const unsigned int iAge = iBits & 0x3e00000;
      HandleEntry &rEntry = DAT_1438cd030[iIndex];
      spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
      if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
          (spSmartPointerOut->m_uiRefCount >> 11) != iIndex)
          spSmartPointerOut = nullptr;
  } else {
      spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut != nullptr;
}

class TESAmmo;
class EnchantmentItem;
class MagicCaster;
struct CasterMethods {
  void *lifetime[2];
  void (*CastSpellImmediate)(MagicCaster *, EnchantmentItem *, bool, Actor *,
                             float, bool, float, TESObjectREFR *);
};
class MagicCaster {
public:
  CasterMethods *methods;
};
struct MagicMethods {
  void *formMethods[105];
  int (*GetCastingType)(const EnchantmentItem *);
  void *SetCastingType;
  int (*GetDelivery)(const EnchantmentItem *);
};
class EnchantmentItem {
public:
  MagicMethods *methods;
};
// The actor dispatch table extends the form slots through GetMagicCaster.
struct RefMethods {
  void *referenceMethods[124];
  MagicCaster *(*GetMagicCaster)(TESObjectREFR *, int);
};
inline MagicCaster *GetMagicCaster(Actor *actor, int source) {
  return (*reinterpret_cast<RefMethods **>(actor))->GetMagicCaster(actor, source);
}
inline Actor *AsActor(TESObjectREFR *obj) {
  return obj ? (obj->cFormType == 65 ? static_cast<Actor *>(obj) : 0) : 0;
}

struct ApplyEnchantment {
  Actor *const &target;
  __forceinline void operator()(EnchantmentItem *item) const {
    if (item && item->methods->GetCastingType(item) == 1 &&
        item->methods->GetDelivery(item) == 1) {
      MagicCaster *caster = GetMagicCaster(target, 3);
      caster->methods->CastSpellImmediate(caster, item, false, target,
                                          1.0f, false, 0.0f, 0);
    }
  }
};

class TESEnchantableForm {
public:
  virtual ~TESEnchantableForm();
  EnchantmentItem *formEnchanting;
};
struct EnchantmentArray : BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> {
  struct Iterator {
    EnchantmentItem **current;
    Iterator(EnchantmentItem **first) : current(first) {}
    EnchantmentItem *operator*() const { return *current; }
    void operator++() { ++current; }
    bool operator!=(const Iterator &other) const { return current != other.current; }
  };
  bool empty() const { return size == 0; }
  Iterator begin() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data);
  }
  Iterator end() const {
    return empty() ? 0 : static_cast<EnchantmentItem **>(data) + size;
  }
};
class InstanceData;
struct InstanceMethods {
  void *dataMethods[7];
  EnchantmentArray *(*GetEnchantments)(InstanceData *);
};
class InstanceData {
public:
  InstanceMethods *methods;
};
struct WeaponMethods {
  void *formMethods[87];
  InstanceData *(*GetBaseInstanceData)(TESForm *);
};
class BGSExplosion {
public:
  char formAndData[0x134];
  unsigned flags;
  bool ignoreArea() const { return ((flags >> 7) & 1) != 0; }
};
class TESObjectWEAP : public TESForm {
public:
  InstanceData *GetBaseInstanceData() {
    return (*reinterpret_cast<WeaponMethods **>(this))->GetBaseInstanceData(this);
  }
};
template<class T> class BGSObjectInstanceT {
public:
  T *pObject;
  InstanceData *spInstanceData;
};
enum COL_LAYER : int;
class Projectile : public TESObjectREFR {
public:
  class ImpactData;
  char impactsAndMovement[0x98];
  ObjectRefHandle hShooter, hDesiredTarget;
  char hSndHandle[8];
  char hSndCountdown[8];
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  char effectAndArt[0x48];
  float fPower, fSpeedMult, fRange, fAge;
  float fDamage, fAlpha, fExplosionTimer, fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  unsigned EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  uint64_t uiFlags;
  bool ignoreSpellCollision() const { return ((uiFlags >> 17) & 1) != 0; }

protected:
  bool HandleSpellCollision(TESObjectREFR *, const NiPoint3 &, const NiPoint3 &,
                            COL_LAYER, unsigned);
  void CastSpell(TESObjectREFR *, const NiPoint3 &, float, float);
  void SpawnCollisionEffects(TESObjectREFR *, const NiPoint3 &,
                             const NiPoint3 &, unsigned, bool, ImpactData *);
};
// src: PC_PDB_2019 0x140fd4ad0
bool Projectile::HandleSpellCollision(TESObjectREFR *apTargetRef,
                                      const NiPoint3 &arHitLocation,
                                      const NiPoint3 &arHitNormal,
                                      COL_LAYER aeCollisionLayer,
                                      unsigned auiMaterial) {
  bool handled = false;
  if (!ignoreSpellCollision()) {
    Actor *ptargetActor = AsActor(apTargetRef);

    NiPointer<TESObjectREFR> spshooter;
    ObjectRefHandle shooterHandle = hShooter;
    FUN_14000ac90(shooterHandle, spshooter);
    Actor *shooterActor = AsActor(spshooter);
    if (pSpell) {
      float area = -1.0f;
      if (pExplosion && pExplosion->ignoreArea())
        area = 0.0f;
      handled = true;
      CastSpell(apTargetRef, arHitLocation, -1.0f, area);
      if (aeCollisionLayer != 12 && aeCollisionLayer != 23 &&
          aeCollisionLayer != 24)
        SpawnCollisionEffects(apTargetRef, arHitLocation, arHitNormal,
                              auiMaterial, false, 0);
    } else if (WeaponSource.pObject && spshooter && !shooterActor &&
               ptargetActor) {
      InstanceData *data = WeaponSource.spInstanceData;
      if (!data)
        data = WeaponSource.pObject->GetBaseInstanceData();
      TESForm *source = WeaponSource.pObject;
      TESEnchantableForm *enchanted = dynamic_cast<TESEnchantableForm *>(source);
      if (enchanted) {
        ApplyEnchantment apply = { ptargetActor };
        EnchantmentArray *items =
            data ? data->methods->GetEnchantments(data) : 0;
        if (items) {
          for (EnchantmentItem *item : *items)
            apply(item);
        }
        apply(enchanted->formEnchanting);
      }
    }
  }
  return handled;
}
}   // namespace f4m_140fd4ad0
