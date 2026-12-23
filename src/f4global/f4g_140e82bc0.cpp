#include <math.h>
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSTArray.h"

class DoorTeleportData;
class TESWorldSpace;
class TESNPC : public TESForm {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  unsigned bits = aHandle.iBits;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<TESObjectREFR *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut->m_uiRefCount >> 11) != index) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class ExtraDataList {
public:
  void GetUniqueID(unsigned short &ausOutUniqueID, unsigned int &auiOutBaseID) const;
  TBO_InstanceData *GetInstanceData() const;
};

// The first argument points to the allocator base of the small array.
extern void FUN_141b11be0(void *self);
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);

// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void *DAT_142c52e70[];
extern const void *DAT_142c496c8[];

struct SmallArrayFunctor {
  const void *const *vtable;
  void *allocator;
};

struct SmallAllocator16 {
  SmallAllocator16() {
    capacity = 0;
    local = 1;
  }
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    unsigned char buffer[16];
  };
  void *GetData() { return local ? static_cast<void *>(buffer) : heap; }
};

class SmallUIntArray : public SmallAllocator16, public BSTArrayBase {
public:
  SmallUIntArray() { FUN_141b10d00(this); }
  ~SmallUIntArray() {
    if (GetData()) {
      FUN_141b11be0(this);
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  void Push(const unsigned &item) {
    SmallArrayFunctor functor;
    functor.vtable = DAT_142c52e70;
    functor.allocator = static_cast<SmallAllocator16 *>(this);
    unsigned index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(functor), capacity, 4);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffffu) {
      unsigned *slot = static_cast<unsigned *>(GetData()) + index;
      if (slot)
        *slot = item;
    }
  }
};

struct RemoveItemData {
  RemoveItemData(TESBoundObject *object, int count, unsigned reason, Actor *recipient)
      : object(object), count(count), reason(reason), recipient(recipient), dropPosition(0), dropRotation(0) {}
  SmallUIntArray stackData;
  TESBoundObject *object;
  int count;
  unsigned reason;
  Actor *recipient;
  void *dropPosition;
  void *dropRotation;
};

#define VF1(n) virtual void vf##n();
#define VF8(a) VF1(a##0) VF1(a##1) VF1(a##2) VF1(a##3) VF1(a##4) VF1(a##5) VF1(a##6) VF1(a##7)

class TESPackage {
public:
  VF8(a0) VF8(a1) VF8(a2) VF8(a3) VF8(a4) VF8(a5) VF8(a6) VF8(a7)
  VF8(b0) VF1(g0) VF1(g1) VF1(g2) VF1(g3)
  virtual bool IsAtTarget(Actor *apActor, bool abArg);
};

#undef VF8
#undef VF1

extern bool FUN_140daf7c0(Actor const *self);
extern bool FUN_140daf860(Actor const *self);
extern const NiPoint3 &FUN_14047fc40(TESObjectREFR *self);

class ProcessLists;
// GetActorRefInHigh passes a result address and returns the same pointer.
extern ActorHandle *FUN_140f08030(ProcessLists *, ActorHandle *, TESNPC *, bool);
extern ProcessLists *DAT_1458cee98;

extern bool FUN_14000ac90(const ObjectHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut);
extern bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut);
extern void FUN_1404374f0(const NiPointer<TESObjectREFR> &apSellerActor, unsigned auiBuyerContainerID,
                          unsigned short ausUniqueID);
extern int FUN_140169b10(const TESForm *apForm, const TBO_InstanceData *apData);
extern const float DAT_142c4cfe4;

struct ObjectstoAcquire {
  ObjectHandle handle;
  TESBoundObject *item;
  int count;
  ExtraDataList *extra;
};
extern void *FUN_140e33e70(ObjectstoAcquire *self, unsigned deleteFlags);

// RemoveItem writes a returned handle through the second argument.
struct ReferenceVTable {
  void *beforeRemoveItem[109];
  void (*RemoveItem)(TESObjectREFR *, ObjectHandle *, RemoveItemData &);
};
extern bool FUN_140e6fe70(AIProcess *, Actor *);
// SetTarget takes the address of the by-value handle copy.
extern void FUN_140e2a2a0(AIProcess *, Actor *, ObjectHandle *);
extern DoorTeleportData *FUN_14047fc20(const TESObjectREFR *);
extern TESWorldSpace *FUN_14040f290(const TESObjectREFR *);
extern bool FUN_140e2d190(AIProcess *, Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
extern TESForm *FUN_14047ed20(const TESObjectREFR *);
extern bool FUN_14040c750(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int, bool, bool, bool);
extern void FUN_1403fa9c0(TESObjectREFR *, TESObjectREFR *, int);
extern void FUN_140e2a310(AIProcess *);
extern void FUN_140e2a800(AIProcess *, Actor *, int);
// The returned handle uses a caller-owned result slot.
extern ObjectHandle *FUN_140411410(TESObjectREFR *, ObjectHandle *);

static inline bool HasFlag(const TESForm *form, unsigned bit) {
  return (form->iFormFlags >> bit) & 1;
}

static inline Actor *AsActor(TESObjectREFR *ref) {
  if (!ref)
    return 0;
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}

// AIProcess passes its fields through the first parameter. Its shared layout has no methods.
// src: PC_PDB_2019 0x140e82bc0
void ProcessBuyObject_MiddleHigh(AIProcess *self, Actor *apActor) {
  NiPointer<TESObjectREFR> sptarget;
  FUN_14000ab60(self->hTarget, sptarget);
  if (!sptarget) {
    FUN_140e6fe70(self, apActor);
    FUN_14000ab60(self->hTarget, sptarget);
  }
  if (!sptarget || HasFlag(sptarget, 5) || HasFlag(sptarget, 11)) {
    FUN_140e2a800(self, apActor, 1);
    return;
  }

  if (self->pAcquireObject) {
    NiPointer<TESObjectREFR> spref;
    FUN_14000ab60(self->pAcquireObject->handle, spref);
    if (spref && self->pAcquireObject->item == spref->data.pObjectReference) {
      ObjectHandle copy = self->pAcquireObject->handle;
      FUN_140e2a2a0(self, apActor, &copy);
    } else {
      DoorTeleportData *teleport = FUN_14047fc20(sptarget);
      bool atTarget = false;
      if (teleport) {
        const NiPoint3 &door = FUN_14047fc40(sptarget);
        float dy = door.y;
        float dx = door.x;
        float dz = door.z;
        dx -= apActor->data.Location.x;
        dy -= apActor->data.Location.y;
        dz -= apActor->data.Location.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) <= DAT_142c4cfe4)
          atTarget = true;
      } else if (self->CurrentPackage.pPackage->IsAtTarget(apActor, false))
        atTarget = true;
      if (!atTarget && !FUN_140daf860(apActor)) {
        if (FUN_140daf7c0(apActor)) {
          if (!teleport) {
            TESObjectCELL *cell = sptarget->pParentCell;
            FUN_140e2d190(self, apActor, sptarget->data.Location, cell, FUN_14040f290(sptarget));
          } else {
            TESObjectCELL *cell = sptarget->pParentCell;
            FUN_140e2d190(self, apActor, FUN_14047fc40(sptarget), cell, FUN_14040f290(sptarget));
          }
        }
        return;
      }
      FUN_140daf7c0(apActor);
      if (!FUN_140daf860(apActor)) {
        Actor *payee = 0;
        if (AsActor(spref)) {
          payee = AsActor(sptarget);
          if (payee) {
            ObjectHandle dropped;
            RemoveItemData data(self->pAcquireObject->item, 1, 2, apActor);
            data.stackData.Push(0);
            (*reinterpret_cast<ReferenceVTable **>(payee))->RemoveItem(payee, &dropped, data);
          }
        } else {
          TESNPC *npc = dynamic_cast<TESNPC *>(FUN_14047ed20(spref));
          if (npc) {
            ActorHandle h;
            ActorHandle *ownerHandle = FUN_140f08030(DAT_1458cee98, &h, npc, false);
            NiPointer<Actor> spOwner;
            FUN_140023870(*ownerHandle, spOwner);
            payee = spOwner;
          }
          FUN_14040c750(spref, apActor, self->pAcquireObject->item, 1, false, false, false);
          if (payee && self->pAcquireObject->extra) {
            unsigned uicontainerID = 0;
            unsigned short usuniqueID = 0;
            self->pAcquireObject->extra->GetUniqueID(usuniqueID, uicontainerID);
            if (usuniqueID) {
              ObjectHandle handle;
              ObjectHandle *seller = FUN_140411410(payee, &handle);
              NiPointer<TESObjectREFR> sellerPtr;
              FUN_14000ac90(*seller, sellerPtr);
              FUN_1404374f0(sellerPtr, uicontainerID, usuniqueID);
            }
          }
        }
        if (payee) {
          const TBO_InstanceData *instance =
              self->pAcquireObject->extra ? self->pAcquireObject->extra->GetInstanceData() : 0;
          int value = FUN_140169b10(reinterpret_cast<const TESForm *>(self->pAcquireObject->item), instance);
          FUN_1403fa9c0(apActor, payee, self->pAcquireObject->count * value);
        }
      }
      if (self->pAcquireObject)
        FUN_140e33e70(self->pAcquireObject, 1);
      FUN_140e2a310(self);
      self->pAcquireObject = 0;
    }
  }
}
