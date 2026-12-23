// src/f4staging/f4blk_140010000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1400178d0
namespace f4m_1400178d0 {
class IMovementState {
public:
  virtual ~IMovementState() throw();
  virtual unsigned DoGetNumericID() const throw();
  virtual void DoGetPathingLocation(void *arLocation) const throw();
  virtual void DoGetLocation(NiPoint3 &arLocation) const throw();
};

class Actor {
public:
  char pad0[0x128];
  IMovementState movementState;
};
extern bool FUN_140daf800(const Actor *self) throw();
extern float FUN_14001b110(Actor &arActor, const Actor &arLeader,
                           float aDeltaTime, float afDistanceToRangeTarget,
                           bool aActorWasVisible) throw();

class BSPathingSolution {
public:
  bool IsValid() const throw();
  float ComputeTotalPathLength() const throw();
  char pad0[0xa0];
  unsigned uiPointCount;
};
extern void FUN_14249e350(BSPathingSolution *self, const NiPoint3 &arPoint,
                          float afMinParameter, float &arfReturnParameter,
                          NiPoint3 &arReturnPoint) throw();

class RangeSpeed {
public:
  virtual ~RangeSpeed() throw();
  long refCount;
  char padC[0x1c - 0xc];
  float fSpeed;
};

template <class T> class BSTSmartPointer {
public:
  T *pObject;
  BSTSmartPointer(const BSTSmartPointer &other) throw() : pObject(other.pObject) {
    if (pObject)
      _InterlockedIncrement(&pObject->refCount);
  }
  ~BSTSmartPointer() throw() {
    if (pObject && _InterlockedDecrement(&pObject->refCount) == 0)
      delete pObject;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &other) throw() {
    T *previous = pObject;
    if (other.pObject != previous) {
      if (other.pObject)
        _InterlockedIncrement(&other.pObject->refCount);
      pObject = other.pObject;
      if (previous && _InterlockedDecrement(&previous->refCount) == 0)
        delete previous;
    }
    return *this;
  }
  T *operator->() const throw() { return pObject; }
};

class RangeMovement {
public:
  char pad0[0x100];
  BSTSmartPointer<RangeSpeed> spSpeed;
};

class BGSProcedureRangeExecState {
public:
  char pad0[0xa0];
  RangeMovement *pMovement;
  BSTSmartPointer<RangeSpeed> spSpeed;
  char padB0[0xc8 - 0xb0];
  BSPathingSolution *pSolution;
};

struct PackageContext {
  Actor *actor;
  void *package;
  void *data;
  char pad18[0x28 - 0x18];
  float fDeltaTime;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureRangeExecState *state;
  float GetDeltaTime() const { return package->fDeltaTime; }
};

extern const float DAT_142c48d60;

class BGSProcedureBase {
public:
  virtual ~BGSProcedureBase();
};

class BGSProcedureRange : public BGSProcedureBase {
public:
  void UpdateSpeed(BGSProcessContext &arContext, const Actor &arLeader,
                   float afdistToIdealLocSqr, bool aActorWasVisible) const;
};

// src: PC_PDB_2019 0x1400178d0
void BGSProcedureRange::UpdateSpeed(BGSProcessContext &arContext,
                                    const Actor &arLeader,
                                    float afdistToIdealLocSqr,
                                    bool aActorWasVisible) const {
  BGSProcedureRangeExecState *pState = arContext.state;
  Actor &actor = *arContext.package->actor;
  if (pState->pMovement) {
    if (FUN_140daf800(&actor)) {
      float fdist;
      if (pState->pSolution && pState->pSolution->IsValid() &&
          pState->pSolution->uiPointCount >= 2) {
        float fpathLength = pState->pSolution->ComputeTotalPathLength();
        NiPoint3 startP;
        actor.movementState.DoGetLocation(startP);
        NiPoint3 offsetP;
        float foffsetT;
        FUN_14249e350(pState->pSolution, startP, 0.0f, foffsetT, offsetP);
        fdist = (DAT_142c48d60 - foffsetT / (float)(pState->pSolution->uiPointCount - 1)) * fpathLength;
      } else {
        fdist = sqrtf(afdistToIdealLocSqr);
      }
      pState->spSpeed->fSpeed =
          FUN_14001b110(actor, arLeader, arContext.GetDeltaTime(), fdist,
                        aActorWasVisible);
    } else {
      pState->spSpeed->fSpeed = 0.0f;
    }
    BSTSmartPointer<RangeSpeed> spSpeed(pState->spSpeed);
    pState->pMovement->spSpeed = spSpeed;
  }
}
}   // namespace f4m_1400178d0
