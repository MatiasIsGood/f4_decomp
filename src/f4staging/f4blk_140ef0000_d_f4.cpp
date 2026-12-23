// src/f4staging/f4blk_140ef0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140efd1b0
namespace f4m_140efd1b0 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class Actor;
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
  BSPointerHandle &operator=(const BSPointerHandle &h) {
    value = h.value;
    return *this;
  }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

struct RefMethods;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsDead(bool flag);
  RefHandle GetHandle();
};
class TESAmmo;
class WeaponInstance;
class BGSEquipIndex;
class Actor : public TESObjectREFR {
public:
  TESAmmo *GetCurrentAmmo(BGSEquipIndex) const;
  WeaponInstance FUN_140dffd00(BGSEquipIndex) const;
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

extern RefHandle DAT_1438cce04;
struct RefMethods {
  void *other[192];
  bool (*isDead)(TESObjectREFR *, bool);
};
inline bool TESObjectREFR::IsDead(bool flag) {
  return (*reinterpret_cast<RefMethods **>(this))->isDead(this, flag);
}

struct InstanceData {
  virtual ~InstanceData();
  long count;
};
class BGSProjectile;
class TESObjectWEAP {
public:
  BGSProjectile *FUN_14034c870(const TESAmmo *, const InstanceData *) const;
};
class BGSEquipIndex {
public:
  unsigned index;
};
extern BGSEquipIndex DAT_1458e2998;
class WeaponInstance {
public:
  TESObjectWEAP *object;
  InstanceData *data;
  ~WeaponInstance() {
    InstanceData *old = data;
    if (old && !_InterlockedDecrement(&old->count))
      delete old;
  }
};

class TESAmmo;

class BGSProjectile {
public:
  char form[0xc0];
  unsigned flags;
  bool isHoming() const { return ((flags >> 13) & 1) != 0; }
};
extern BGSProjectile *FUN_14034c870(const TESObjectWEAP *, const TESAmmo *,
                                    const InstanceData *);
struct VATS {
  char state[0x40];
  unsigned mode;
};
extern VATS *DAT_1458e2a30;
extern float DAT_145b5b6d0, DAT_143726858;
extern void FUN_1412be320(const char *);
class PlayerCharacter : public Actor {
public:
  char control[0x134 - sizeof(Actor)];
  unsigned gunStateFlags;
  char targeting[0xc58 - 0x138];
  ActorHandle hAutoAimActor;
  char targets[12];
  RefHandle hHomingTarget;
  float fHomingTargetTimer;
  bool aiming() const {
    return ((gunStateFlags >> 14) & 15) == 6 ||
           ((gunStateFlags >> 14) & 15) == 8;
  }
  void UpdateHomingTargetActor();
};
// src: PC_PDB_2019 0x140efd1b0
void PlayerCharacter::UpdateHomingTargetActor() {
  WeaponInstance weapon = FUN_140dffd00(DAT_1458e2998);
  bool homing;
  if (weapon.object) {
    InstanceData *data = weapon.data;
    TESAmmo *ammo = GetCurrentAmmo(DAT_1458e2998);
    BGSProjectile *projectile = FUN_14034c870(weapon.object, ammo, data);
    homing = projectile && projectile->isHoming();
  } else
    homing = false;
  NiPointer<Actor> spautoAimActor;
  ActorManager::GetSmartPointer(static_cast<const ActorHandle &>(hAutoAimActor),
                                spautoAimActor);
  if (homing && !DAT_1458e2a30->mode) {

    if (spautoAimActor.ptr &&
        hHomingTarget.value != spautoAimActor.ptr->GetHandle().value &&
        aiming()) {
      fHomingTargetTimer = 0;
      hHomingTarget.value = spautoAimActor.ptr->GetHandle().value;
      FUN_1412be320("UIVATSTargetLock");
    } else if (hHomingTarget.value != DAT_1438cce04.value) {
      if (aiming() && hHomingTarget.value == hAutoAimActor.value)
        fHomingTargetTimer = 0;
      else
        fHomingTargetTimer += DAT_145b5b6d0;
      NiPointer<TESObjectREFR> sphomingTarget;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(hHomingTarget,
                                                         sphomingTarget);
      if (!(DAT_143726858 >= fHomingTargetTimer) || !sphomingTarget.ptr ||
          sphomingTarget.ptr->IsDead(false)) {
        hHomingTarget = DAT_1438cce04;
        fHomingTargetTimer = 0;
        FUN_1412be320("UIVATSTargetLost");
      }
    }
  } else
    hHomingTarget = DAT_1438cce04;
}
}   // namespace f4m_140efd1b0
