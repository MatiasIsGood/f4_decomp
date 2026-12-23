// src/f4staging/f4blk_140e60000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e60370
namespace f4m_140e60370 {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
  ~BGSObjectInstance() {
    TBO_InstanceData *data = spInstanceData;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(T *object, TBO_InstanceData *data)
      : BGSObjectInstance(object, data) {}
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex();
};
class TESObjectWEAP : public TESForm {
public:
  char formComponents[0x198 - sizeof(TESForm)];
  struct {
    char properties[0x137];
    unsigned char eType;
  } WeaponData;
};
class BSHandleRefObject : public NiRefObject {
public:
  void DecHandleRef() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor;
struct ActorVTable {
  void *priorMethods[201];
  void (*DrawWeaponMagicHands)(Actor *, bool);
};
class Actor {
public:
  ActorVTable *methods;
  char actorComponents[0x128];
  unsigned movementState : 30;
  unsigned bForceSneak : 1;
  unsigned bHeadTracking : 1;
  BGSEquipIndex
  GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP> &) const;
  BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex) const;
  void ClearLookAtTarget();
  void SetLooking(float);
};
class TESPackage;
class TESUseWeaponPackageData {
public:
  void *packageMethods;
  class PackageTarget *pAttackTarget;
  class PackageLocation *pTargetLocation;
  bool bAlwaysHit, bDoNoDamage, bCrouch, bHoldFire, bVolleyFire;
  bool bRepeatFire;
};
class MiddleLowProcessData;
struct MiddleHighProcessData;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecHandleRef();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecHandleRef();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  operator bool() const { return iBits != 0; }
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

struct HighProcessData {
  char processState[0x234];
  RefHandle HeadTrackingTargets[6];
  bool HeadTrackingTargetFlags[6];
  float fHeadTrackTargetTimer;
};
class BSFaceGenAnimationData;
class AIProcess {
public:
  MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  void ClearProcedureHeadTrackTarget(Actor *, bool);
  RefHandle GetCurrentHeadTrackTarget(unsigned index) const;
  BSFaceGenAnimationData *GetFaceAnimationData(Actor &);

private:
  void CleanUpAfterProcessUseWeapon(Actor *apActor);
};
extern TESPackage *FUN_140e2a710(AIProcess *);
extern const TESUseWeaponPackageData *FUN_14071b650(const TESPackage *);
class BGSEquipSlot;
class ActorEquipManager {
public:
  bool UnequipObject(Actor *, const BGSObjectInstance &, unsigned,
                     const BGSEquipSlot *, unsigned, bool, bool, bool, bool,
                     const BGSEquipSlot *);
};
namespace MiddleHighUtil {
void ClearShootingAction(MiddleHighProcessData &, Actor &);
}
extern ActorEquipManager *DAT_1459d75c8;
extern RefHandle DAT_1438cce04;
extern float DAT_14371b1f8;

extern void FUN_140e62e30(HighProcessData &, MiddleHighProcessData &, Actor *,
                          int, TESObjectREFR *, BSFaceGenAnimationData *);
extern void FUN_140e62b60(HighProcessData &, MiddleHighProcessData &, Actor *,
                          BSFaceGenAnimationData *);
extern bool FUN_140daf7c0(const Actor *);

inline RefHandle AIProcess::GetCurrentHeadTrackTarget(unsigned index) const {
  return pHigh ? pHigh->HeadTrackingTargets[index] : DAT_1438cce04;
}

inline void ClearHeadTrackTarget_OptionalDefaultHold(
    HighProcessData &high, MiddleHighProcessData &middle, Actor *actor,
    int type, bool defaultHold, BSFaceGenAnimationData *face) {
  NiPointer<TESObjectREFR> target;
  BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::
      GetSmartPointer(high.HeadTrackingTargets[type], target);
  high.HeadTrackingTargets[type] = DAT_1438cce04;
  high.HeadTrackingTargetFlags[type] = false;
  if (defaultHold && target)
    FUN_140e62e30(high, middle, actor, 0, target, face);
  else
    FUN_140e62b60(high, middle, actor, face);
}
inline void AIProcess::ClearProcedureHeadTrackTarget(Actor *actor,
                                                     bool defaultHold) {
  if (pHigh) {
    ClearHeadTrackTarget_OptionalDefaultHold(*pHigh, *pMiddleHigh, actor, 5,
                                             defaultHold,
                                             GetFaceAnimationData(*actor));
    if (defaultHold && GetCurrentHeadTrackTarget(0) && pHigh)
      pHigh->fHeadTrackTargetTimer = DAT_14371b1f8;
  }
}

// src: PC_PDB_2019 0x140e60370
void AIProcess::CleanUpAfterProcessUseWeapon(Actor *apActor) {
  bool singleShot = !FUN_14071b650(FUN_140e2a710(this))->bRepeatFire;
  TESObjectWEAP *weapon = static_cast<TESObjectWEAP *>(
      apActor
          ->GetCurrentWeapon(
              apActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>()))
          .pObject);
  if (singleShot && weapon &&
      (weapon->WeaponData.eType == 10 || weapon->WeaponData.eType == 11)) {
    apActor->methods->DrawWeaponMagicHands(apActor, false);
    DAT_1459d75c8->UnequipObject(apActor,
                                 BGSObjectInstanceT<TESObjectWEAP>(weapon, 0),
                                 1, 0, 1, false, false, true, false, 0);
  }
  apActor->ClearLookAtTarget();
  apActor->SetLooking(0.0f);
  apActor->bForceSneak = false;
  MiddleHighUtil::ClearShootingAction(*pMiddleHigh, *apActor);
  ClearProcedureHeadTrackTarget(apActor, true);
  FUN_140daf7c0(apActor);
}
}   // namespace f4m_140e60370
