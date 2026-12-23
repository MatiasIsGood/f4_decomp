// src/f4staging/f4blk_140e90000_c_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140e9c730
namespace f4m_140e9c730 {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount));
  }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) &
         0x3ff) == 0)
      DeleteThis();
  }
  uint32_t uiRefCount;
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class H> class BSPointerHandle : public H {};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class BGSKeyword;
class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
  virtual float GetActorValue(const ActorValueInfo &) const;
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, unsigned) const;
};
class MagicTarget {
public:
  virtual ~MagicTarget();
  bool IsTakingHealthDamageFromActiveEffect();
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x50 - 0x30];
  IKeywordFormBase keywords;
  ActorValueOwner actorValues;
  char worldState[0xb8 - 0x60];
  TESObjectCELL *parentCell;
  char cellState[0x110 - 0xc0];
  ObjectHandle GetHandle();
};
class Actor : public TESObjectREFR, public MagicTarget {
public:
  char actorState[0x43c - 0x118];
  unsigned uiFlags;
  bool IsRestrained() const { return ((uiFlags >> 3) & 1) != 0; }
};
class RefrInteraction {
public:
  virtual ~RefrInteraction();
  virtual void slot1();
  virtual void slot2();
  virtual int GetType() const;
  long refCount;
};
struct InteractionPtr {
  RefrInteraction *pObject;
  InteractionPtr() : pObject(0) {}
  ~InteractionPtr() {
    RefrInteraction *p = pObject;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class DynamicMemoryManagementPol;
template <class Char, int N, class Policy> class BSStringT {
public:
  bool Set(const Char *, unsigned __int64 = 0);
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
class ProcessLists;
class BSInputEnableManager;
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(ObjectHandle) const;
};
class PipboyMapData {
public:
  ObjectHandle GetTravelLocationRefr(unsigned) const;
};
class PipboyDataManager {
public:
  char otherData[0x7f0];
  PipboyMapData map;
};
class PlayerCharacter : public Actor {
public:
  char playerState[0xdfe - 0x440];
  unsigned char travelFlags;
  bool GetCanTravelToDestByFlyingMount(ObjectHandle) const;
  bool CanFastTravel(unsigned auiMarkerID, BSString &arFailureMessage);
};
extern ProcessLists *DAT_1458cee98;
extern PlayerCharacter *DAT_145aa4388;
extern BSInputEnableManager *DAT_1458d0780;
extern ActorValueInfo *DAT_1459dd940;
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
extern BGSKeyword *DAT_1458df158;
extern PipboyDataManager *DAT_1458d0af0;
extern bool FUN_140e0fe20(Actor const *self);
extern bool FUN_140f0e900(ProcessLists *self, void *apHostileActorArray);
extern bool FUN_140f06c10(ProcessLists *self,
                          class TESObjectREFR const *apActor, int apType,
                          bool bOnlyHigh);

extern bool FUN_141b20d70(BSInputEnableManager const *self,
                          unsigned int auiOtherEventFlags);
extern bool FUN_140d87240(Actor const *self);
extern bool FUN_140d72930(Actor *self);
extern bool FUN_140d89d90(Actor const *self);
extern bool FUN_1403f74a0(TESObjectREFR const *self, void *arspOut);
extern bool FUN_140f1c960(RefrInteraction const *self, void *arspActor);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern bool FUN_1403b56f0(TESObjectCELL *self);
extern bool FUN_140493160(TESWorldSpace const *self);
extern bool FUN_140024370(Actor const *self);
extern const char *DAT_143731f60;
extern const char *DAT_143731f90;
extern const char *DAT_143731f78;
extern const char *DAT_14372efd8;
extern const char *DAT_14372eff0;
extern const char *DAT_14372f020;
extern const char *DAT_14372ef90;
extern const char *DAT_14372efc0;
extern const char *DAT_143731fa8;
inline bool IsInScene(BGSSynchronizedAnimationManager *mgr,
                      TESObjectREFR &ref) {
  return mgr->IsReferenceInSynchronizedScene(ref.GetHandle());
}
// src: PC_PDB_2019 0x140e9c730
bool PlayerCharacter::CanFastTravel(unsigned auiMarkerID,
                                    BSString &arFailureMessage) {
  bool allowed = true;
  bool passenger = FUN_140e0fe20(this);
  if (!passenger && FUN_140f0e900(DAT_1458cee98, 0)) {
    arFailureMessage.Set(DAT_143731f60);
    allowed = false;
  } else if (FUN_140f06c10(DAT_1458cee98, DAT_145aa4388, 21, false)) {
    arFailureMessage.Set(DAT_143731f90);
    allowed = false;
  } else if (IsTakingHealthDamageFromActiveEffect()) {
    arFailureMessage.Set(DAT_143731f78);
    allowed = false;
  } else if (!FUN_141b20d70(DAT_1458d0780, 4)) {
    arFailureMessage.Set(DAT_14372efd8);
    allowed = false;
  } else if ((!DAT_1459dd940 ||
              actorValues.GetActorValue(*DAT_1459dd940) == 0.f) &&
             FUN_140d87240(DAT_145aa4388)) {
    arFailureMessage.Set(DAT_14372eff0);
    allowed = false;
  } else if (!passenger && FUN_140d72930(this)) {
    arFailureMessage.Set(DAT_14372f020);
    allowed = false;
  } else if (FUN_140d89d90(this) || IsRestrained() ||
             IsInScene(DAT_1459d7608, *this) || (travelFlags & 2)) {
    arFailureMessage.Set(DAT_14372ef90);
    allowed = false;
  } else {
    if (passenger) {
      InteractionPtr spint;
      if (FUN_1403f74a0(this, &spint) && spint.pObject->GetType() == 1) {
        NiPointer<Actor> spmount;
        if (FUN_140f1c960(spint.pObject, &spmount) &&
            !spmount->keywords.HasKeyword(DAT_1458df158, 0)) {
          arFailureMessage.Set(DAT_14372ef90);
          allowed = false;
        }
      }
    }
    if (allowed) {
      TESObjectCELL *cell = parentCell;
      TESWorldSpace *world = FUN_14040f290(this);
      if ((cell && FUN_1403b56f0(cell)) || (world && FUN_140493160(world))) {
        arFailureMessage.Set(DAT_14372efc0);
        allowed = false;
      } else if (auiMarkerID != ~0u && FUN_140024370(this) &&
                 !GetCanTravelToDestByFlyingMount(
                     DAT_1458d0af0->map.GetTravelLocationRefr(auiMarkerID))) {
        arFailureMessage.Set(DAT_143731fa8);
        allowed = false;
      }
    }
  }
  return allowed;
}
}   // namespace f4m_140e9c730
