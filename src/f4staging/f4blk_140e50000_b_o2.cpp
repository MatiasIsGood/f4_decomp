// src/f4staging/f4blk_140e50000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e5b540
namespace f4m_140e5b540 {
class IMovementParameters {
public:
  virtual ~IMovementParameters() throw();
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U, Policy> &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    T *value = rhs.ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char pathData[0x100 - 12];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderSettingsAndOptions[0x140 - 0x108];
  bool IsValid() const throw();
};
void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  PathingRequest() throw();
};
class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList {
public:
  char GetPowerArmorState() const throw();
};
class TESObjectREFR {
public:
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  NiPoint3 location;
  char bounds[0x100 - 0xdc];
  ExtraDataList *extraList;
  TESWorldSpace *GetWorldspace() throw();
};
class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR {
public:
  void StopMoving(float) throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  void
  MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters> &) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
extern bool FUN_140dae8e0(const Actor *,
                          BSTSmartPointer<BSPathingRequest> &) throw();
extern bool FUN_140daf7c0(const Actor *) throw();
extern bool FUN_140daf860(const Actor *) throw();
namespace PowerArmor {
bool IsExitLocationClear(const Actor &, TESObjectREFR **) throw();
void SwitchFromPowerArmorStart(Actor &) throw();
} // namespace PowerArmor
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
};
extern Pathing *DAT_1458cd038;
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();

private:
  void ProcessClearPowerArmorExit_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5b540
void AIProcess::ProcessClearPowerArmorExit_High(Actor *apActor) {
  if (!apActor)
    return;
  char state = apActor->extraList->GetPowerArmorState();
  if (state == 6 || state == 7 || state == 0)
    AddToProcedureIndexRunning(apActor, 1);
  else if (state <= 2) {
    TESObjectREFR *prefInWay = 0;
    BSTSmartPointer<BSPathingRequest> spcurrentPathRequest;
    FUN_140dae8e0(apActor, spcurrentPathRequest);
    if (PowerArmor::IsExitLocationClear(*apActor, &prefInWay)) {
      apActor->StopMoving(1.0f);
      PowerArmor::SwitchFromPowerArmorStart(*apActor);
    } else if (!spcurrentPathRequest.ptr ||
               !spcurrentPathRequest.ptr->IsValid() || FUN_140daf7c0(apActor) ||
               FUN_140daf860(apActor)) {
      NiPoint3 gotoPoint;
      Pathing *pathing = DAT_1458cd038;
      TESObjectCELL *cell = apActor->parentCell;
      pathing->FindPointOnNavMesh(apActor->GetWorldspace(), cell,
                                  apActor->location, 200.0f, &gotoPoint);
      BSTSmartPointer<PathingRequest> request(new PathingRequest);
      {
        BSTSmartPointer<BSPathingRequest> baseRequest(request);
        TESObjectCELL *goalCell = apActor->parentCell;
        apActor->BuildRequest(baseRequest, gotoPoint, goalCell,
                              apActor->GetWorldspace(), -1.0f, 0, false);
      }
      BSTSmartPointer<IMovementParameters> spparameters;
      apActor->MakeMovementParametersWalk(spparameters);
      request.ptr->spDefaultParameters = spparameters;
      apActor->SetPathfindingGoal(request);
    }
  }
}
}   // namespace f4m_140e5b540
