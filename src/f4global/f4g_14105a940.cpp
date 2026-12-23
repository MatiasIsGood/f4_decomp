#include "Actor.h"
#include "BSPointerHandle.h"
class HandleManager;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->BSHandleRefObject::DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->BSHandleRefObject::IncRefCount();
      ptr = value;
      if (old)
        old->BSHandleRefObject::DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.iBits) {
      unsigned index = handle.iBits & 0x1fffff;
      unsigned age = handle.iBits & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;


struct ActorHandleValue : ActorHandle {
  ActorHandleValue(unsigned bits = 0) { iBits = bits; }
  ActorHandleValue(const ActorHandleValue& value) { iBits = value.iBits; }
};
extern const ActorHandleValue DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandleValue handle;
  ActorSource(Actor *ptr, ActorHandleValue h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.iBits) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

class CombatController {
public:
  char state[0x58];
  class CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandleValue(hAttacker));
  }
  ActorSource Target() const throw() {
    return ActorSource(spCachedTarget, ActorHandleValue(hTarget));
  }
};

class MagicItem {
public:
  struct Methods {
    void *magicItemMethods[107];
    int (*GetDelivery)(const MagicItem *) throw();
  } *methods;
  int GetDelivery() const throw() { return methods->GetDelivery(this); }
};
class CombatInventoryItemMagic {
public:
  struct Methods {
    void *inventoryItemMethods[22];
    MagicItem *(*GetMagicItem)(const CombatInventoryItemMagic *) throw();
  } *methods;
  char itemState[0x30];
  class EffectItem* pEffectItem;
  MagicItem *GetMagicItem() const throw() { return methods->GetMagicItem(this); }
};


class EffectSetting {
public:
  char effectData[0xf4];
  int eDelivery;
};
class EffectItem {
public:
  char data[0x10];
  EffectSetting* pEffectSetting;
  int GetArea() const throw();
};
extern float DAT_14372d328;
struct TargetFilter;
extern bool FUN_14105a0a0(const TargetFilter*, Actor*, Actor*) throw();
extern ActorHandleValue FUN_14105c670(const CombatController*, const CombatInventoryItemMagic*, const NiPoint3&, float, const TargetFilter&) throw();
struct TargetFilter {
  bool operator()(Actor* caster, Actor* target) const throw() { return FUN_14105a0a0(this, caster, target); }
};
class CombatMagicCaster {
public:
  template<class Filter> static bool CheckTargetValid(const CombatController*, const CombatInventoryItemMagic*, const Filter&) throw();
};

// src: PC_PDB_2019 0x14105a940
template<> bool CombatMagicCaster::CheckTargetValid<TargetFilter>(
    const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem,
    const TargetFilter& arFunctor) throw() {
  ActorRef spattacker(apCombatController->Attacker());
  if (apMagicItem->pEffectItem->pEffectSetting->eDelivery == 0 && apMagicItem->pEffectItem->GetArea() > 0) {
    const float scale = DAT_14372d328;
    float radius = apMagicItem->pEffectItem->GetArea() * scale;
    return FUN_14105c670(apCombatController, apMagicItem, spattacker.actor->data.Location, radius, arFunctor).iBits != DAT_1438cce04.iBits;
  }
  ActorSource target = apMagicItem->GetMagicItem()->GetDelivery() == 0
                       ? apCombatController->Attacker() : apCombatController->Target();
  ActorRef sptarget(target);
  return sptarget.actor && arFunctor(spattacker.actor, sptarget.actor);
}
