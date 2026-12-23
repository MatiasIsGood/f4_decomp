// src/f4staging/f4blk_140f50000_3_f2_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <math.h>

// @f4 0x140f53f10
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("pcombatActor")
#pragma push_macro("spstaticTeleportDoor")
namespace f4m_140f53f10 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
template <unsigned, unsigned> class BSUntypedPointerHandle;
template <class, class> class BSPointerHandle;
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
class TESObjectCELL;
class TESWorldSpace;
class TESDataHandler;
class Pathing;
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) &
          0x3ff))
      DeleteThis();
  }
};
struct __declspec(align(16)) NiPoint3A : NiPoint3 {};
struct __declspec(align(16)) OBJ_REFR {
  NiPoint3A Angle, Location;
  void *pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  OBJ_REFR data;
  ObjectRefHandle GetHandle();
  TESWorldSpace *GetWorldSpace() const
      throw(); // Q14: no exception frame while the door reference is in scope
};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->Release();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits) { this->iBits = bits; }
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &src) { this->iBits = src.iBits; }
};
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
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> CreateHandle(T *);
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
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
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;

extern unsigned DAT_1438cce04;
inline ObjectRefHandle TESObjectREFR::GetHandle() {
  if (!(m_uiRefCount & 0x3ff))
    return ObjectRefHandle(DAT_1438cce04);
  return BSPointerHandleManagerInterface<TESObjectREFR,
                                         HandleManager>::CreateHandle(this);
}

#define pcombatActor DAT_145ad46d8
#define spstaticTeleportDoor DAT_145ad4708
extern TESObjectREFR *pcombatActor;
extern NiPointer<TESObjectREFR> spstaticTeleportDoor;
extern TESDataHandler *DAT_1458cf080;
extern Pathing *DAT_1458cd038;
extern SettingT<GameSettingCollection> fFleeDistanceInterior;

extern bool FUN_1403f4da0(const TESObjectREFR *);
extern const NiPoint3 &
FUN_14047fc40(TESObjectREFR *) throw(); // Q14: no exception frame while the
                                        // door reference is in scope
class TESDataHandler {
public:
  void EnumReferencesCloseToPoint(TESObjectCELL *, const NiPoint3 &, float,
                                  const NiPoint3 &, float,
                                  bool (*)(TESObjectREFR *, __int64), __int64);
};
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
}; // Q14: no exception frame while the door reference is in scope
class PackageLocation;
class PackageTarget;
enum PTYPE { kFlee = 22 };
class TESPackage : public TESForm {
public:
protected:
  TESPackage();

public:
  const NiPoint3 GetLocationCoord(Actor *);

public:
  void SetPackageLocation(const PackageLocation *);
  void SetPackageTarget(PackageTarget *);
  void SetPackType(PTYPE);
  void SetIsCreated(bool);
  struct {
    unsigned flags;
    char data[12];
  } PackData;
  void *pPackData;
  PackageLocation *pPackLoc;
  PackageTarget *pPackTarg;
  void *pIdleCollection;
  char packSched[16];
  void *packConditions, *pCombatStyle, *pOwnerQuest;
  char OnBegin[24], OnEnd[24], OnChange[24];
  int ePROCEDURE_TYPE;
  unsigned uiRefCount;
};

class FleePackage : public TESPackage {
public:
  NiPoint3 CalculateFleePointInterior(Actor *, TESObjectREFR *, bool);
  static bool EvaluateReferenceforTeleportDoor(TESObjectREFR *, __int64);
  virtual ~FleePackage();
  struct AvoidRefs : BSTArrayHeapAllocator, BSTArrayBase {
  } AvoidRefsA;
  NiPoint3 pFleePoint;
  float fFleeTimer;
  ObjectRefHandle hTeleportDoor, hRefFleeTo;
  bool bEvaluatePoint, bCombatMode, bFleeSucceeded, bknowstarget, busehorse;
};
// src: PC_PDB_2019 0x140f53f10
NiPoint3 FleePackage::CalculateFleePointInterior(Actor *apActor,
                                                 TESObjectREFR *aptarget,
                                                 bool abusedoor) {
  NiPoint3 fleepoint;
  if (bEvaluatePoint) {
    if (aptarget) {
      pcombatActor = aptarget;
      hTeleportDoor.iBits = 0;
      if (abusedoor && FUN_1403f4da0(apActor))
        DAT_1458cf080->EnumReferencesCloseToPoint(
            apActor->parentCell, apActor->data.Location, 4000.f,
            apActor->data.Location, 4000.f, EvaluateReferenceforTeleportDoor,
            reinterpret_cast<__int64>(apActor));
      pcombatActor = 0;
      if (spstaticTeleportDoor) {
        hTeleportDoor = spstaticTeleportDoor->GetHandle();
        spstaticTeleportDoor = 0;
      }
      NiPointer<TESObjectREFR> spteldoor;
      BSPointerHandleManagerInterface<
          TESObjectREFR, HandleManager>::GetSmartPointer(hTeleportDoor,
                                                         spteldoor);
      if (!spteldoor) {
        const NiPoint3 origin = apActor->data.Location;
        const NiPoint3 &target = aptarget->data.Location;
        const float distance = fFleeDistanceInterior.uValue.f;
        NiPoint3 direction = origin - target;
        float length =
            sqrtf(direction.x * direction.x + direction.y * direction.y +
                  direction.z * direction.z);
        if (length > 1.e-6f)
          direction *= 1.f / length;
        else {
          direction.x = 0;
          direction.y = 0;
          direction.z = 0;
        }
        fleepoint = origin + distance * direction;
        NiPoint3 probe = fleepoint;
        TESObjectCELL *cell = apActor->parentCell;
        Pathing *pathing = DAT_1458cd038;
        TESWorldSpace *world = apActor->GetWorldSpace();
        pathing->FindPointOnNavMesh(world, cell, probe, 200.f, &fleepoint);
      } else {
        fleepoint = FUN_14047fc40(spteldoor);
      }
    }
  } else {
    fleepoint = GetLocationCoord(apActor);
  }
  pFleePoint = fleepoint;
  return fleepoint;
}
}   // namespace f4m_140f53f10
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("pcombatActor")
#pragma pop_macro("spstaticTeleportDoor")
