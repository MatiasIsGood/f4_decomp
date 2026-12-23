// src/f4staging/f4blk_1406e0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1406ea6d0
namespace f4m_1406ea6d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refCount;
};
struct Handle {
  unsigned value;
  Handle(const Handle &h) : value(h.value) {}
};
class PathingRequestFlyOrbit : public BSPathingRequest {
public:
  char requestData[0x140 - 0x10];
  Handle actor;
  char orbitData[0x24];
  enum DIRECTION { Either, Positive, Negative };
  PathingRequestFlyOrbit(float, DIRECTION) throw();
};
extern void *FUN_1400030d0(size_t) throw();
template <class T> struct RequestPtr {
  T *ptr;
  RequestPtr() : ptr(0) {}
  RequestPtr(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  RequestPtr(const RequestPtr &o) : ptr(o.ptr) {
    if (o.ptr)
      _InterlockedIncrement(&o.ptr->refCount);
  }
  template <class U> RequestPtr(const RequestPtr<U> &o) : ptr(o.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  operator bool() const { return ptr != 0; }
  ~RequestPtr() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void set(T *p) {
    T *old = ptr;
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  void clear() {
    if (ptr)
      set(0);
  }
};
struct MovementPathing {
  virtual void reserved();
  virtual void GetCurrentRequest(RequestPtr<BSPathingRequest> &);
  virtual void reserved2();
  virtual unsigned GoalReached(const RequestPtr<BSPathingRequest> &);
  virtual unsigned GoalFailed(const RequestPtr<BSPathingRequest> &);
};
class MovementControllerNPC {
public:
  virtual ~MovementControllerNPC();
  virtual void reserved1();
  virtual void reserved2();
  virtual MovementPathing *QueryInterface(const void *);
  long refCount;
};
extern char DAT_146594838;
class TESObjectCELL;
class TESWorldSpace;
class IAIWorldLocation {
public:
  virtual ~IAIWorldLocation();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual const NiPoint3 &GetLocation() const;
  virtual TESObjectCELL *GetCell() const;
  virtual TESWorldSpace *GetWorldSpace() const;
};
struct ActorMethods;
class Actor {
public:
  ActorMethods *methods;
  char referenceData[0x130 - 8];
  unsigned state;
  char actorData[0x300 - 0x134];
  void *process;
  Handle FUN_140411410() throw();
  bool FUN_140d71a40() const throw();
  void FUN_140dac770(int) throw();
  bool CanFly() const throw();
  const RequestPtr<MovementControllerNPC> &FUN_140dadbf0() const throw();
  void FUN_140daf050(const RequestPtr<BSPathingRequest> &, const NiPoint3 &,
                     TESObjectCELL *, TESWorldSpace *, float, void *,
                     bool) throw();
  bool FUN_140dae310(const RequestPtr<BSPathingRequest> &) throw();
};
struct ActorMethods {
  void *referenceMethods[140];
  void *(*Get3D)(Actor *);
  void *actorMethods[108];
  void (*InitiateGetUpPackage)(Actor *);
};
struct OrbitState {
  void *methods;
  IAIWorldLocation *location;
  RequestPtr<BSPathingRequest> request;
  bool startFlight;
};
struct BGSPackageDataList;
class BGSProcessContext {
public:
  struct Data {
    Actor *actor;
    void *package;
    BGSPackageDataList *parameters;
  } *data;
  OrbitState *state;
  BGSPackageDataList &Data() const { return *data->parameters; }
  void FUN_1407170e0() throw();
  void FUN_140717100() throw();
};
struct IPackageData {
  char header[16];
  float value;
  float GetValue() const { return value; }
};
struct ParameterArray {
  IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const throw();
};
class BGSProcedureOrbit {
public:
  virtual ~BGSProcedureOrbit();
  virtual void reserved1();
  virtual void reserved2();
  virtual void reserved3();
  virtual void reserved4();
  virtual void reserved5();
  virtual void reserved6();
  virtual void reserved7();
  virtual void reserved8();
  virtual void InitExecState(BGSProcessContext &) const;
  ParameterArray Parameters;
  void ProcessHigh(BGSProcessContext &) const throw();
};
class BGSAIOperationsMeter {
public:
  void LogPathing() throw();
};
extern BGSAIOperationsMeter *DAT_145a01710;
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct ScopedMemoryTag {
  unsigned saved;
  ScopedMemoryTag() : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x4a; }
  ~ScopedMemoryTag() { DAT_146a8c9c0 = saved; }
};
namespace BSRandom {
float Float(float, float) throw();
}

// src: PC_PDB_2019 0x1406ea6d0
void BGSProcedureOrbit::ProcessHigh(BGSProcessContext &arContext) const
    throw() {
  Actor *actor = arContext.data->actor;
  OrbitState *state = arContext.state;
  if (!actor->process)
    return;
  InitExecState(arContext);
  if (!actor->FUN_140d71a40())
    return;
  if (state->startFlight && actor->methods->Get3D(actor)) {
    state->startFlight = false;
    actor->FUN_140dac770(2);
    state->request.clear();
  }
  if ((actor->state & 0x1c000) == 0x8000) {
    bool needsPath = true;
    if (state->request.ptr) {
      RequestPtr<MovementControllerNPC> controller(actor->FUN_140dadbf0());
      if (controller) {
        MovementPathing *pathing =
            controller.ptr->QueryInterface(&DAT_146594838);
        if (pathing) {
          RequestPtr<BSPathingRequest> current;
          pathing->GetCurrentRequest(current);
          if (current.ptr && state->request.ptr == current.ptr) {
            needsPath = false;
            if (pathing->GoalReached(current) == 1) {
              needsPath = true;
              arContext.FUN_1407170e0();
            } else
              needsPath = pathing->GoalFailed(current) == 1;
          }
        }
      }
    }
    if (!needsPath)
      return;
    ScopedMemoryTag tag;
    IAIWorldLocation *location = state->location;
    if (location) {
      DAT_145a01710->LogPathing();
      IPackageData *maxData = Parameters.FUN_1406c09e0(2, arContext.Data());
      IPackageData *minData = Parameters.FUN_1406c09e0(1, arContext.Data());
      float hi = maxData ? maxData->GetValue() : 3500.0f;
      float lo = minData ? minData->GetValue() : 3000.0f;
      if (lo > hi) {
        float t = hi;
        hi = lo;
        lo = t;
      }
      NiPoint3 centerPos(location->GetLocation());
      float radius = BSRandom::Float(lo, hi);
      IPackageData *height = Parameters.FUN_1406c09e0(3, arContext.Data());
      centerPos.z += height ? height->GetValue() : 1000.0f;
      PathingRequestFlyOrbit::DIRECTION dir = PathingRequestFlyOrbit::Either;
      IPackageData *direction = Parameters.FUN_1406c09e0(4, arContext.Data());
      float value = direction ? direction->GetValue() : 0.0f;
      if (value != 0.0f)
        dir = value > 0.0f ? PathingRequestFlyOrbit::Positive
                           : PathingRequestFlyOrbit::Negative;
      RequestPtr<PathingRequestFlyOrbit> sprequest(new (FUN_1400030d0(
          sizeof(PathingRequestFlyOrbit))) PathingRequestFlyOrbit(radius, dir));
      actor->FUN_140daf050(sprequest, centerPos, location->GetCell(),
                           location->GetWorldSpace(), radius, 0, false);
      sprequest.ptr->actor = actor->FUN_140411410();
      if (actor->FUN_140dae310(sprequest))
        state->request.set(sprequest.ptr);
    } else
      arContext.FUN_140717100();
  } else if (actor->CanFly())
    actor->methods->InitiateGetUpPackage(actor);
  else
    arContext.FUN_140717100();
}
}   // namespace f4m_1406ea6d0
