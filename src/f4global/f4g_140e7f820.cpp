#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "AIProcess.h"
#include "Actor.h"
#include "BSTArray.h"

class TESWorldSpace;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectHandle;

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

class ActorEquipManager;
class BSFaceGenAnimationData;
class PackageLocation;
class PlayerCharacter;
extern const __m128 DAT_142c4a520;
extern const float DAT_142c4b1f0;

extern const ObjectHandle DAT_1438cce04;
// CreateHandle writes to the caller's four-byte result slot.
extern ObjectHandle *FUN_14000a8a0(ObjectHandle *, TESObjectREFR *);
static inline ObjectHandle GetHandle(TESObjectREFR *ref) {
  ObjectHandle handle;
  if (!(ref->m_uiRefCount & 0x3ff))
    handle = DAT_1438cce04;
  else
    FUN_14000a8a0(&handle, ref);
  return handle;
}

struct RefMethods {
  void *beforeAngle[105];
  // The virtual call takes a result slot and returns its address.
  NiPoint3 *(*GetLookingAngle)(TESObjectREFR *, NiPoint3 *);
  void *beforePosition[96];
  void (*SetPosition)(TESObjectREFR *, const NiPoint3 &, bool);
  void *beforeStop[46];
  void (*StopMoving)(Actor *);
};
static inline RefMethods *GetMethods(TESObjectREFR *ref) {
  return *reinterpret_cast<RefMethods **>(ref);
}
static inline float Heading(TESObjectREFR *ref) {
  NiPoint3 angle;
  return GetMethods(ref)->GetLookingAngle(ref, &angle)->z;
}
// The state interface follows the reference and magic bases.
struct ActorStateDispatch {
  TESObjectREFR reference;
  MagicTarget magicTarget;
  ActorState state;
};
static inline ActorState *StateOf(Actor &actor) {
  return &reinterpret_cast<ActorStateDispatch &>(actor).state;
}
// Slot 36 returns the state used by the two sitting tests.
static inline int SitSleepState(ActorState *state) {
  struct StateMethods {
    void *preceding[36];
    int (*GetSitSleepState)(ActorState *);
  };
  return (*reinterpret_cast<StateMethods **>(state))->GetSitSleepState(state);
}
class TESBoundObject : public TESForm {};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *apActor, bool abIgnoreDistance, float afExtraRadius, bool abInFurniture);
  unsigned flags;
  unsigned char packType;
  char packData[0x38 - 0x25];
  PackageLocation *pPackLoc;
  char packData2[0xc0 - 0x40];
  int procedureType;
  bool AtLocation(Actor *apActor, float afRadius) { return IsActorAtLocation(apActor, false, afRadius, false); }
  bool QFlag2() const { return ((flags >> 2) & 1) != 0; }
  NiPoint3 const GetLocationCoord(Actor *apActor);
};

struct MiddleHighProcessData {
  char pad000[0x68];
  void *pPathing;
  char pad070[0xdc - 0x70];
  NiPoint3 furnitureEntryPoint;
  NiPoint3 lastTargetLocation;
  char pad0f4[0x3a4 - 0xf4];
  ObjectHandle hOccupiedFurniture;
  char pad3a8[0x418 - 0x3a8];
  float furnitureHeading;
  char pad41c[0x478 - 0x41c];
  unsigned furnitureMarker;
  char pad47c[0x49c - 0x47c];
  bool unequippedForFurniture;
};

class EquippedRefObject : public NiRefObject {};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
struct BGSObjectInstance {
  TESBoundObject *object;
  TBO_InstanceData *instanceData;
  ~BGSObjectInstance() {
    TBO_InstanceData *instance = instanceData;
    if (instance && !instance->DecRef())
      delete instance;
  }
};
class EquippedItem {
public:
  BGSObjectInstance item;
  void *equipSlot;
  void *equipIndex;
  NiPointer<EquippedRefObject> data;
};
extern void FUN_141b10d00(BSTArrayBase *self);
extern void FUN_141b10fc0(BSTArrayBase *self);

template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  BSScrapArray() { FUN_141b10d00(&elements); }
  __forceinline ~BSScrapArray() {
    if (data) {
      DestructItems(static_cast<T *>(data), elements.size);
      Deallocate();
      elements.size = 0;
    }
    FUN_141b10fc0(&elements);
  }
  static __forceinline void DestructItems(T *items, unsigned count) {
    for (unsigned i = 0; i < count; ++i)
      items[i].~T();
  }
  BSTArrayBase elements;
};
struct EquippedItemCollector {
  explicit EquippedItemCollector(BSScrapArray<EquippedItem> &items) : items(&items) {}
  BSScrapArray<EquippedItem> *items;
};

extern TESPackage *FUN_140e2a710(AIProcess *self);
extern bool FUN_140daf7c0(Actor const *self);
extern bool FUN_140daf860(Actor const *self);
extern bool FUN_140e22fe0(ActorState *self, unsigned short anMoveMode);
extern TESWorldSpace *FUN_14071a150(TESPackage *self, Actor *apActor);
extern TESObjectCELL *FUN_14071a3c0(TESPackage *self, Actor *apActor);
extern float FUN_14040f5b0(TESObjectREFR const *self, NiPoint3 const &aPt);
extern float FUN_14071e690(TESPackage *self, Actor *apMobileObject, bool abSecondLoc);

extern TESObjectREFR *FUN_140726700(PackageLocation const *self);
// The procedure type and sit states travel as 32-bit enum values.
extern int FUN_140f02c80(int aetype);
extern TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern void FUN_140e1c650(ActorEquipManager *self, Actor *apActor,
                          const BSScrapArray<EquippedItem> &arEquippedItemArray, bool abQueueEquip);
extern bool FUN_140e99520(PlayerCharacter *self);
extern void FUN_140d720c0(Actor *self, float afAngle);
extern bool FUN_14047bec0(TESObjectREFR *self, unsigned int aiMarkerIndex, Actor &arActor, bool abVal,
                          bool abIgnoreReservations);
extern void FUN_140668840(BSFaceGenAnimationData *self, bool abDead, bool abInstant);
extern int FUN_140726610(PackageLocation const *self);
extern void FUN_140e8a4a0(AIProcess *self, unsigned char aSlot, const EquippedItemCollector &arFunctor);
extern ActorEquipManager *DAT_1459d75c8;
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_14371afb8;

class BSFaceGenAnimationData {
public:
  char pad[0x2db];
  bool dead;
};

extern bool FUN_14047c9a0(const TESObjectREFR *);
extern bool FUN_14047bc70(TESObjectREFR *, unsigned, bool);
// Both handle arguments use the same caller-owned result slot.
extern ObjectHandle *FUN_140411410(TESObjectREFR *, ObjectHandle *);
extern void FUN_140e77e90(AIProcess *, Actor &, ObjectHandle *);
extern bool FUN_140e2d190(AIProcess *self, Actor *apActor, NiPoint3 const &aDestPoint, TESObjectCELL *apDestIntCell,
                          TESWorldSpace *apDestWorld);
// The state argument is the 32-bit sit or sleep enum.
extern void FUN_140e6fbc0(AIProcess *self, Actor &arActor, int aNewState);
extern bool FUN_140e75840(AIProcess *self, Actor &arActor, bool abPreferStandingEnters);
extern void FUN_140e2a770(AIProcess *self, int ainumb);
// This call passes a 32-bit sit or sleep state.
extern void FUN_140e749c0(AIProcess *self, Actor *apActor, int aeState);
extern void FUN_140e700a0(AIProcess *self, Actor *apActor, bool abInterateIndex);
extern BSFaceGenAnimationData *FUN_140e703c0(AIProcess *self, Actor &arActor);
extern void FUN_140e73370(AIProcess *self, Actor &arActor);
extern void FUN_140e2a800(AIProcess *self, Actor *apActor, int ainumb);

static inline ActorPackage *GetCurrentPackage(AIProcess *self) {
  return self->CurrentPackage.pPackage ? &self->CurrentPackage : 0;
}
static inline bool HasFlag21(ActorPackage *current) {
  return ((current->iModifiedPackageFlag >> 21) & 1) != 0;
}

// The shared process layout has no methods. The process arrives in the first argument.
// src: PC_PDB_2019 0x140e7f820
void ProcessTravel_MiddleHigh(AIProcess *self, Actor *apActor, bool abNewpackage, bool abInterateindex,
                              int aemovemode) {
  TESPackage *package = FUN_140e2a710(self);
  const float fradius = DAT_142c4b1f0;
  if ((abNewpackage && !package->AtLocation(apActor, fradius)) ||
      (FUN_140daf7c0(apActor) && !package->AtLocation(apActor, fradius) && !FUN_140daf860(apActor))) {
    FUN_140e22fe0(StateOf(*apActor), (unsigned short)aemovemode);
    if (!FUN_140e2d190(self, apActor, package->GetLocationCoord(apActor), FUN_14071a3c0(package, apActor),
                       FUN_14071a150(package, apActor)))
      return;
  }
  float distanceSq = FUN_14040f5b0(apActor, package->GetLocationCoord(apActor));
  float radius = FUN_14071e690(package, apActor, false);
  TESObjectREFR *pref = 0;
  NiPointer<TESObjectREFR> spref;
  FUN_14000ab60(self->hGenericLocation, spref);
  if (package->pPackLoc)
    pref = FUN_140726700(package->pPackLoc);
  if (spref && (!self->pMiddleHigh || !self->pMiddleHigh->pPathing))
    pref = spref;
  if (package->packType == 5)
    radius = 20.0f;
  NiPointer<TESObjectREFR> spcurrentFurniture;
  FUN_14000ab60(self->pMiddleHigh->hOccupiedFurniture, spcurrentFurniture);
  int state = SitSleepState(StateOf(*apActor));
  if (pref && FUN_14047c9a0(pref) && package->packType != 5) {
    if (!spcurrentFurniture)
      self->pMiddleHigh->hOccupiedFurniture = GetHandle(pref);
    FUN_14000ab60(self->pMiddleHigh->hOccupiedFurniture, spcurrentFurniture);
    if (state != 0)
      goto arrived; // An occupied marker joins the arrival path.
    if (FUN_14047bc70(spcurrentFurniture, self->pMiddleHigh->furnitureMarker, true) && !FUN_140daf7c0(apActor)) {
      FUN_140e6fbc0(self, *apActor, 9);
      goto advance; // Clearing the marker skips the usual index test.
    }
  }
  if (!package->AtLocation(apActor, fradius) && !FUN_140daf860(apActor)) {
    if (state != 3 && state != 7) {
      if (pref && FUN_14047c9a0(pref)) {
        NiPointer<TESObjectREFR> spcurrentfurn;
        FUN_14000ab60(self->pMiddleHigh->hOccupiedFurniture, spcurrentfurn);
        if (!spcurrentFurniture) {
          self->pMiddleHigh->hOccupiedFurniture = GetHandle(pref);
          FUN_14000ab60(self->pMiddleHigh->hOccupiedFurniture, spcurrentfurn);
        }
        if (spcurrentfurn && FUN_140e75840(self, *apActor, false)) {
          if (NiPoint3::ZERO == self->pMiddleHigh->furnitureEntryPoint ||
              FUN_140e2d190(self, apActor, self->pMiddleHigh->furnitureEntryPoint, FUN_14071a3c0(package, apActor),
                            FUN_14071a150(package, apActor)))
            return;
        } else {
          FUN_140e6fbc0(self, *apActor, 9);
          FUN_140e2a770(self, FUN_140f02c80(package->procedureType) - 1);
          return;
        }
      } else if (package->pPackLoc && FUN_140726700(package->pPackLoc)) {
        Actor *target = dynamic_cast<Actor *>(FUN_140726700(package->pPackLoc));
        if (target) {
          const NiPoint3 &last = self->pMiddleHigh->lastTargetLocation;
          const NiPoint3 &current = target->data.Location;
          __declspec(align(16)) NiPoint3A offset;
          offset.x = last.x - current.x;
          offset.y = last.y - current.y;
          offset.z = last.z - current.z;
          __m128 v = _mm_load_ps(&offset.x);
          __m128 squares = _mm_mul_ps(v, v);
          __m128 zy = _mm_shuffle_ps(squares, squares, 0x66);
          squares = _mm_add_ss(squares, zy);
          zy = _mm_shuffle_ps(zy, zy, 0x55);
          __m128 sum = _mm_add_ss(squares, zy);
          __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
          float lengthToTarget = _mm_cvtss_f32(_mm_and_ps(_mm_cmpneq_ps(length, DAT_142c4a520), length));
          if (lengthToTarget > DAT_14371afb8 || (distanceSq > radius * radius && FUN_140daf7c0(apActor))) {
            TESObjectCELL *cell = target->pParentCell;
            if (FUN_140e2d190(self, apActor, target->data.Location, cell, FUN_14040f290(target)))
              self->pMiddleHigh->lastTargetLocation = target->data.Location;
          }
        }
      }
    } else {
      GetMethods(apActor)->StopMoving(apActor);
    }
  } else {
  arrived: {
    ActorPackage *current = GetCurrentPackage(self);
    if (current && !self->pMiddleHigh->unequippedForFurniture && HasFlag21(current)) {
      self->pMiddleHigh->unequippedForFurniture = true;
      BSScrapArray<EquippedItem> itemArray;
      FUN_140e8a4a0(apActor->pCurrentProcess, 0x2b, EquippedItemCollector(itemArray));
      FUN_140e8a4a0(apActor->pCurrentProcess, 0x2c, EquippedItemCollector(itemArray));
      FUN_140e1c650(DAT_1459d75c8, apActor, itemArray, false);
    }
  }
    if (pref && FUN_14047c9a0(pref)) {
      if (state != 3 && state != 7) {
        if (FUN_140e99520(DAT_145aa4388)) {
          ObjectHandle handle;
          FUN_140e77e90(self, *apActor, FUN_140411410(pref, &handle));
          FUN_140e75840(self, *apActor, false);
          FUN_140d720c0(apActor, self->pMiddleHigh->furnitureHeading);
          FUN_14047bec0(pref, self->pMiddleHigh->furnitureMarker, *apActor, true, true);
          GetMethods(apActor)->SetPosition(apActor, self->pMiddleHigh->furnitureEntryPoint, true);
          if (package->packType == 4) {
            FUN_140e749c0(self, apActor, 5);
            FUN_140e2a770(apActor->pCurrentProcess, 1);
            FUN_140e700a0(apActor->pCurrentProcess, apActor, false);
            BSFaceGenAnimationData *face = FUN_140e703c0(self, *apActor);
            if (face && !face->dead)
              FUN_140668840(face, true, false);
            FUN_140e749c0(self, apActor, 7);
          } else {
            FUN_140e749c0(self, apActor, 1);
            FUN_140e749c0(self, apActor, 3);
          }
        } else {
          FUN_140e73370(self, *apActor);
        }
      } else if (abInterateindex) {
        FUN_140e2a800(self, apActor, 1);
      }
    } else {
      if ((pref && pref->data.pObjectReference->IsHeadingMarker()) ||
          (package->pPackLoc && FUN_140726610(package->pPackLoc) == 3)) {
        if (!FUN_140daf860(apActor) && state == 0)
          FUN_140d720c0(apActor, pref ? pref->data.Angle.z : Heading(apActor));
      }
      if (abInterateindex && (!FUN_140daf860(apActor) || !package->QFlag2())) {
      advance:
        FUN_140e2a800(self, apActor, 1);
      }
    }
  }
}
