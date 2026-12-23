// src/f4staging/f4blk_140e70000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <xmmintrin.h>

// @f4 0x140e7e530
namespace f4m_140e7e530 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
  public:
    NiPoint3A(float xValue, float yValue, float zValue) {
        x = xValue;
        y = yValue;
        z = zValue;
    }
    float SqrLength() const {
        __m128 v = _mm_load_ps(&x);
        v = _mm_mul_ps(v, v);
        __m128 yz = _mm_shuffle_ps(v, v, 0x99);
        v = _mm_add_ss(v, yz);
        yz = _mm_shuffle_ps(yz, yz, 0x55);
        return _mm_cvtss_f32(_mm_add_ss(v, yz));
    }
};
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
  public:
    void ReleaseHandleRef() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
        if (!(remaining & 0x3ff))
            DeleteThis();
    }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
  public:
    unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->ReleaseHandleRef();
    }
    NiPointer &operator=(T *other) {
        if (ptr != other) {
            T *old = ptr;
            if (other)
                other->IncRefCount();
            ptr = other;
            if (old)
                old->ReleaseHandleRef();
        }
        return *this;
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
  public:
    char refBases[0xb8 - 0x30];
    TESObjectCELL *pParentCell;
    OBJ_REFR data;
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
    float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool, bool) const;
    TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
  public:
    static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
    unsigned iHandleEntryBits;
    BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T> &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) {
    unsigned bits = aHandle.handle;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<T *>(entry.pointer);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
            aHandle.handle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ReferenceHandles;
class ActorState {};
extern bool FUN_140e22fe0(ActorState *, unsigned short);
class Actor : public TESObjectREFR {
  public:
    char actorComponents[0x128 - sizeof(TESObjectREFR)];
    ActorState actorState;
};
class PlayerCharacter : public Actor {
  public:
    bool IsPlayerFollower(Actor *);
    int GetNumberOfFollowers();
};
extern PlayerCharacter *DAT_145aa4388;
extern int DAT_14371af28;
extern float DAT_14371afb8;
enum PACK_LOC_TYPE {};
class PackageLocation {
  public:
    PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType, cInterruptOverrideType;
    unsigned char ucMaxSpeed;
    unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
  public:
    virtual bool IsActorAtLocation(Actor *, bool, float, bool);
    PACKAGE_DATA PackData;
    class TESPackageData *pPackData;
    PackageLocation *pPackLoc;
    void SetWaiting(bool);
    bool GetIsCreated() const;
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
  public:
    BSSpinLock PackageLock;
    TESPackage *pPackage;
    void Clear(Actor &);
};
class MiddleHighProcessData {
  public:
    char packageState[0x60];
    ActorPackage RunOncePackage;
    char followState[0xe8 - 0x70];
    NiPoint3 lastSeenPosition;
};
class AIProcess {
  public:
    class MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    char packageState[0xbc - 0x10];
    BSPointerHandle<TESObjectREFR> hTarget;
    TESPackage *FUN_140e2a710();
    bool SetTargetForPackage(Actor *);
    void AddToProcedureIndexRunning(Actor *, int);
    void SetEvalTimer(float);
    void SetProcedureEvalTimer(float);
    void SetupNewPackage();
    bool CheckforNewPackage(Actor *, bool);
    void ClearCurrentPackage(Actor &);

  private:
    bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *, TESWorldSpace *);
    void ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw();
};
extern bool FUN_140daf7c0(const Actor *);
// src: PC_PDB_2019 0x140e7e530
void AIProcess::ProcessFollow_MiddleHigh(Actor *apActor, bool abflag, int emovemode) throw() {
    TESPackage *package = FUN_140e2a710();
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
        if (!DAT_145aa4388->IsPlayerFollower(apActor)) {
            int limit = DAT_14371af28;
            if (DAT_145aa4388->GetNumberOfFollowers() < limit)
                package->SetWaiting(false);
            else
                return;
        } else
            return;
    }
    if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
        if (sptarget.ptr)
            pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
    }
    if (sptarget.ptr) {
        if (package && package->PackData.cPackType == 1 && package->pPackLoc &&
            package->pPackLoc->GetLocType() < 2 && package->IsActorAtLocation(apActor, false, -1.0f, false)) {
            if (abflag) {
                AddToProcedureIndexRunning(apActor, 1);
                if (package->GetIsCreated()) {
                    if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
                        TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
                        pMiddleHigh->RunOncePackage.Clear(*apActor);
                        SetEvalTimer(0);
                        SetProcedureEvalTimer(0);
                        if (previous)
                            SetupNewPackage();
                    } else
                        ClearCurrentPackage(*apActor);
                    CheckforNewPackage(apActor, false);
                } else
                    FUN_140daf7c0(apActor);
            }
        } else {
            float distance = apActor->GetDistanceSqFromReference(sptarget.ptr, false, false, true);
            float radius = 0.0f;
            if (package)
                radius = package->GetPackageRadiusActorToRefTarget(apActor, false);
            const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
            const NiPoint3 &to = sptarget.ptr->data.Location;
            NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
            if (delta.SqrLength() > DAT_14371afb8 * DAT_14371afb8 ||
                (distance > radius * radius && FUN_140daf7c0(apActor))) {
                FUN_140e22fe0(&apActor->actorState, static_cast<unsigned short>(emovemode));
                TESObjectCELL *cell = sptarget.ptr->pParentCell;
                TESWorldSpace *world = sptarget.ptr->GetWorldspace();
                if (SetupPathFinding(apActor, sptarget.ptr->data.Location, cell, world))
                    pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
            }
        }
    } else if (abflag)
        AddToProcedureIndexRunning(apActor, 1);
}
}   // namespace f4m_140e7e530

// @f4 0x140e7e8b0
namespace f4m_140e7e8b0 {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A(float xValue, float yValue, float zValue) {
    x = xValue;
    y = yValue;
    z = zValue;
  }
  float SqrLength() const {
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, v);
    __m128 yz = _mm_shuffle_ps(v, v, 0x99);
    v = _mm_add_ss(v, yz);
    yz = _mm_shuffle_ps(yz, yz, 0x55);
    return _mm_cvtss_f32(_mm_add_ss(v, yz));
  }
};
struct OBJ_REFR {
  NiPoint3A Angle;
  NiPoint3A Location;
  class TESBoundObject *pObjectReference;
};
class TESObjectCELL;
class TESWorldSpace;
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() {
    unsigned remaining =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->ReleaseHandleRef();
  }
  NiPointer &operator=(T *other) {
    if (ptr != other) {
      T *old = ptr;
      if (other)
        other->IncRefCount();
      ptr = other;
      if (old)
        old->ReleaseHandleRef();
    }
    return *this;
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refBases[0xb8 - 0x30];
  TESObjectCELL *pParentCell;
  OBJ_REFR data;
  bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }
  float GetDistanceSqFromReference(const TESObjectREFR *, bool, bool,
                                   bool) const;
  TESWorldSpace *GetWorldspace();
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T> &, NiPointer<T> &);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pointer;
};
extern HandleEntry DAT_1438cd030[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) {
  unsigned bits = aHandle.handle;
  if (bits) {
    unsigned index = bits & 0x1fffff;
    unsigned age = bits & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    spSmartPointerOut = static_cast<T *>(entry.pointer);
    if (!(entry.iHandleEntryBits & 0x4000000) ||
        (entry.iHandleEntryBits & 0x3e00000) != age ||
        (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index) {
      aHandle.handle = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}
class HandleManager;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;
class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *);
  int GetNumberOfFollowers();
};
extern PlayerCharacter *DAT_145aa4388;
extern int DAT_14371af28;
extern float DAT_14371afb8;
enum PACK_LOC_TYPE {};
class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const;
};
struct PACKAGE_DATA {
  unsigned iPackFlags;
  char cPackType, cInterruptOverrideType;
  unsigned char ucMaxSpeed;
  unsigned short iFOBehaviorFlags, iPackageSpecificFlags;
};
class TESPackage : public TESForm {
public:
  virtual bool IsActorAtLocation(Actor *, bool, float, bool);
  PACKAGE_DATA PackData;
  class TESPackageData *pPackData;
  PackageLocation *pPackLoc;
  void SetWaiting(bool);
  bool GetIsCreated() const;
  float GetPackageRadiusActorToRefTarget(Actor *, bool);
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  void Clear(Actor &);
};
class MiddleHighProcessData {
public:
  char packageState[0x60];
  ActorPackage RunOncePackage;
  char followState[0xe8 - 0x70];
  NiPoint3 lastSeenPosition;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  MiddleHighProcessData *pMiddleHigh;
  char packageState[0xbc - 0x10];
  BSPointerHandle<TESObjectREFR> hTarget;
  TESPackage *FUN_140e2a710();
  bool SetTargetForPackage(Actor *);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetEvalTimer(float);
  void SetProcedureEvalTimer(float);
  void SetupNewPackage();
  bool CheckforNewPackage(Actor *, bool);
  void ClearCurrentPackage(Actor &);

private:
  bool SetupPathFinding(Actor *, const NiPoint3 &, TESObjectCELL *,
                        TESWorldSpace *);
  bool ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                       bool abInterateIndex) throw();
};
extern bool FUN_140daf7c0(const Actor *);
// src: PC_PDB_2019 0x140e7e8b0
bool AIProcess::ProcessFollowOneHour_MiddleHigh(Actor *apActor,
                                                bool abInterateIndex) throw() {
  TESPackage *package = FUN_140e2a710();
  if (package && ((package->PackData.iPackFlags >> 16) & 1)) {
    if (!DAT_145aa4388->IsPlayerFollower(apActor)) {
      int limit = DAT_14371af28;
      if (DAT_145aa4388->GetNumberOfFollowers() < limit)
        package->SetWaiting(false);
      else
        return false;
    } else
      return false;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr || sptarget.ptr->IsDeleted()) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (sptarget.ptr)
      pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
  }
  if (sptarget.ptr) {
    if (package) {
      if (package->PackData.cPackType == 1 && package->pPackLoc &&
          package->pPackLoc->GetLocType() < 2 &&
          package->IsActorAtLocation(apActor, false, -1.0f, false)) {
        if (abInterateIndex) {
          AddToProcedureIndexRunning(apActor, 1);
          if (package->GetIsCreated()) {
            if (pMiddleHigh && pMiddleHigh->RunOncePackage.pPackage) {
              TESPackage *previous = pMiddleHigh->RunOncePackage.pPackage;
              pMiddleHigh->RunOncePackage.Clear(*apActor);
              SetEvalTimer(0);
              SetProcedureEvalTimer(0);
              if (previous)
                SetupNewPackage();
            } else
              ClearCurrentPackage(*apActor);
            CheckforNewPackage(apActor, false);
          } else
            FUN_140daf7c0(apActor);
        }
      } else {
        float distance = apActor->GetDistanceSqFromReference(
            sptarget.ptr, false, false, true);
        float radius =
            package->GetPackageRadiusActorToRefTarget(apActor, false);
        const NiPoint3 &from = pMiddleHigh->lastSeenPosition;
        const NiPoint3 &to = sptarget.ptr->data.Location;
        NiPoint3A delta(from.x - to.x, from.y - to.y, from.z - to.z);
        if (delta.SqrLength() > DAT_14371afb8 * DAT_14371afb8 ||
            (distance > radius * radius && FUN_140daf7c0(apActor))) {
          TESObjectCELL *cell = sptarget.ptr->pParentCell;
          TESWorldSpace *world = sptarget.ptr->GetWorldspace();
          if (!SetupPathFinding(apActor, sptarget.ptr->data.Location, cell,
                                world))
            return true;
          pMiddleHigh->lastSeenPosition = sptarget.ptr->data.Location;
        }
      }
    }
  } else if (abInterateIndex)
    AddToProcedureIndexRunning(apActor, 1);
  return false;
}
}   // namespace f4m_140e7e8b0
