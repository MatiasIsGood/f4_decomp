// src/f4staging/f4blk_140fd0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x140fd3be0
namespace f4m_140fd3be0 {
class TESObjectREFR;
class Actor;
class BGSProjectile;
class TESObjectCELL;
class bhkWorld;
class bhkPhysicsSystem;
struct hknpBodyId { unsigned m_value; };
class CFilter {
public:
    unsigned uiFilter;
    unsigned Layer() const { return uiFilter & 0x7f; }
};
class bhkNPCollisionObject {
public:
    char collisionObject[0x20];
    bhkPhysicsSystem* spSystem;
    unsigned uiSystemBodyIdx;
};
struct BodyCinfo { char bodyData[0x14]; CFilter collisionFilter; };
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned iBits;
};
template<class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
extern const ObjectHandle DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
    void Release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff))
            DeleteThis();
    }
};
struct Explosion;
struct ReferenceMethods {
    void* beforeExplosion[0xb4];
    Explosion* (*IsExplosion)(TESObjectREFR*);
    void* beforeDead[11];
    bool (*IsDead)(const TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    ReferenceMethods* Methods() const { return *reinterpret_cast<ReferenceMethods* const*>(this); }
    ObjectHandle GetHandle();
    char referenceData[0xb8 - 0x30];
    TESObjectCELL* pParentCell;
    char transform[0x20];
    BGSProjectile* pObjectReference;
};
class Actor : public TESObjectREFR {};
struct Explosion { char explosionData[0x590]; ObjectHandle hOwner; };
class Projectile : public TESObjectREFR {
public:
    char projectileData[0x1a8 - 0xe8];
    ObjectHandle hShooter;
    ObjectHandle hDesiredTarget;
    char flightData[0x260 - 0x1b0];
    unsigned long long uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
    __forceinline bool RejectsOtherTarget(TESObjectREFR* collidee) const {
        ObjectHandle target = hDesiredTarget;
        return HasFlag(35) && target.iBits != DAT_1438cce04.iBits && collidee->GetHandle().iBits != target.iBits;
    }
protected:
    static bool IsValidImpact(TESObjectREFR*, CFilter, Projectile*, hknpBodyId);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer &operator=(T *obj) {
    T *old = ptr;
    if (old != obj) {
      if (obj)
        obj->IncRefCount();
      ptr = obj;
      if (old)
        old->Release();
    }
    return *this;
  }
  NiPointer() : ptr(0) {}
  ~NiPointer() throw() { Release(); }
  T *operator->() const { return ptr; }
  void reset() {
    if (ptr) {
      NiPointer<T> previous;
      previous.ptr = ptr;
      ptr = 0;
    }
  }
  void Release() throw() {
    if (ptr)
      ptr->Release();
  }
};
struct HandleEntry {
  uint32_t iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
      NiPointer<T> &spSmartPointerOut) throw();
};

// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.ptr != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefHandles;
extern bhkWorld* FUN_1403b49a0(const TESObjectCELL*);
extern bhkNPCollisionObject* FUN_141d7f2f0(const bhkWorld*, const hknpBodyId&);
extern bool FUN_141d80870(const bhkNPCollisionObject*);
extern bool FUN_1402fac00(const BGSProjectile*);
extern const BodyCinfo& FUN_141d83fb0(const bhkPhysicsSystem*, unsigned);

extern bool FUN_140d73f50(const Actor*);
extern bool FUN_140db4ff0(const Actor*, Actor*);

static inline Actor* AsActor(TESObjectREFR* ref)
{
    if (!ref) return 0;
    return ref->cFormType == 0x41 ? static_cast<Actor*>(ref) : 0;
}

// src: PC_PDB_2019 0x140fd3be0
bool Projectile::IsValidImpact(TESObjectREFR* apCollidee, CFilter aiFilter, Projectile* apProjectile, hknpBodyId aHitBodyId)
{
    bool valid = true;
    bhkNPCollisionObject* collision = 0;
    if (apProjectile) {
        if (apProjectile->pParentCell) {
            collision = FUN_141d7f2f0(FUN_1403b49a0(apProjectile->pParentCell), aHitBodyId);
            valid = !collision || !FUN_141d80870(collision);
        }
        const BGSProjectile* base = apProjectile->pObjectReference;
        if (valid && base && (aiFilter.Layer() == 26 || aiFilter.Layer() == 28) && !FUN_1402fac00(base))
            valid = false;
    }
    if (valid) {
        Actor* actor = AsActor(apCollidee);
        if (actor) {
            if (apProjectile && apProjectile->RejectsOtherTarget(apCollidee))
                valid = false;
            else if (collision && collision->spSystem &&
                FUN_141d83fb0(collision->spSystem, collision->uiSystemBodyIdx).collisionFilter.Layer() == 5 &&
                !actor->Methods()->IsDead(actor, false))
                valid = false;

            const ObjectHandle desired = apProjectile ? apProjectile->hDesiredTarget : DAT_1438cce04;
            NiPointer<TESObjectREFR> spdesiredTarget;
            RefHandles::GetSmartPointer(desired, spdesiredTarget);
            if (valid) {
                if (FUN_140d73f50(actor) || (spdesiredTarget.ptr && spdesiredTarget.ptr == actor &&
                    apProjectile && apProjectile->HasFlag(34))) {
                    valid = false;
                } else if (apProjectile) {
                    const ObjectHandle shooter = apProjectile->hShooter;
                    NiPointer<TESObjectREFR> spshooter;
                    RefHandles::GetSmartPointer(shooter, spshooter);
                    Actor* rider = AsActor(spshooter.ptr);
                    if (rider == actor || FUN_140db4ff0(actor, rider))
                        valid = false;
                }
            }
        } else if (apProjectile && apCollidee) {
            Explosion* explosion = apCollidee->Methods()->IsExplosion(apCollidee);
            if (explosion && explosion->hOwner.iBits != DAT_1438cce04.iBits &&
                explosion->hOwner.iBits == apProjectile->hShooter.iBits)
                valid = false;
        }
    }
    return valid;
}
}   // namespace f4m_140fd3be0
