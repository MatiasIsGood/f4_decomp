// src/f4staging/f4blk_142540000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "IMovementState.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>

// @f4 0x142543110
namespace f4m_142543110 {
template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
  static void Release(T *apPtr) {
    if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
      delete apPtr;
  }
};
template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *pOld = pPtr;
    if (pOld)
      Policy<T>::Release(pOld);
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &arRhs) {
    T *pOld = pPtr, *pNew = arRhs.pPtr;
    if (pNew != pOld) {
      if (pNew)
        Policy<T>::Acquire(pNew);
      pPtr = pNew;
      if (pOld)
        Policy<T>::Release(pOld);
    }
    return *this;
  }
  T *operator->() const { return pPtr; }
  T *pPtr;
};

class BSIntrusiveRefCountedVirtual {
public:
  virtual ~BSIntrusiveRefCountedVirtual();
  long uiRefCount;
};
class IMovementParameters : public BSIntrusiveRefCountedVirtual {
public:
  virtual float GetSpeed() const;
};
class MovementMessage : public BSIntrusiveRefCountedVirtual {};

// The location constructors and destructor operate on the shared location storage.
extern BSPathingLocation *FUN_142488da0(BSPathingLocation *);
extern BSPathingLocation *FUN_142488de0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
extern bool FUN_14248af80(const BSPathingLocation *, const BSPathingLocation &, float);

struct ScopedPathingLocation : BSPathingLocation {
  ScopedPathingLocation() { FUN_142488da0(this); }
  explicit ScopedPathingLocation(const BSPathingLocation &src) { FUN_142488de0(this, src); }
  ~ScopedPathingLocation() { FUN_1424891c0(this); }
};

class BSPathingGoal {
public:
  float GetZAngle(const NiPoint3 &arLocation, float afOnFailureValue) const;
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
};
class BSPathingActorAttributes {
public:
  float fRadius;
  float fHeight;
  float fFloatHeight;
  void *spLockData;
  bool IsVirtualPathPaused() const { return (uiData >> 7) & 1; }
  unsigned int uiData;
  unsigned char ucTraversalFlags;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char Start[0x38];
  BSPathingGoal Goal;
  char Restrictions[0x18];
  char SearchParameters[0x10];
  BSPathingActorAttributes ActorAttributes;
  char ActorAvoidanceParameters[0x20];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
};
class BSVirtualPathingNode {
public:
  bool GetActionAtNode(BSTSmartPointer<MovementMessage> &aspRetAction) const;
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};
class BSPathingSolution {
public:
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter);
  void GetPrevAndNextNodeIndex(float afParameter, int &airRetPrevIndex, int &airRetNextIndex) const;
  float ComputeVirtualDistanceBetweenParameters(float afStartParameter, float afGoalParameter) const;
  float ComputeVirtualPathLength(unsigned int aiFirstNode, unsigned int aiLastNode) const;
  bool ComputeApproxLocationForParameter(float afParameter, BSPathingLocation &arRetLocation) const;
  const BSVirtualPathingNode &GetVirtualNode(unsigned int auiIndex) const {
    return ((uiCapacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(acLocal) : pHeap)[auiIndex];
  }
  unsigned int GetVirtualNodeCount() const { return uiSize; }
  unsigned int uiRefCount;
  unsigned int uiPad;
  unsigned int uiCapacity;
  union {
    BSVirtualPathingNode *pHeap;
    char acLocal[0x70];
  };
  unsigned int uiSize;
};

// Calls through slots 2, 4 and 18 pass output references to the movement state.
struct MovementStateMethods {
  void (*reserved[2])();
  void (*GetPathingLocation)(const IMovementState *, BSPathingLocation &);
  void (*GetLocation)(const IMovementState *, NiPoint3 &);
  void (*GetEulerAngles)(const IMovementState *, NiPoint3 &);
  void (*otherMethods[13])();
  void (*GetMovementParameters)(const IMovementState *, BSTSmartPointer<IMovementParameters> &);
};
static inline const MovementStateMethods &Methods(const IMovementState *state) {
  return **reinterpret_cast<const MovementStateMethods *const *>(state);
}
extern float FUN_1424cbc30(const IMovementState *, float);
class IMovementMessageInterface {
public:
  virtual ~IMovementMessageInterface();
  virtual void WarpToLocation(const BSPathingLocation &arLocation, const NiPoint3 &arEulerAngles);
  virtual void PostMessage(const BSTSmartPointer<MovementMessage> &aspMessage);
};
struct MovementInterfaceName;
extern MovementInterfaceName DAT_1465946a0;
class IMovementControllerRegisterInterface {
public:
  template <class T> T *QueryInterface() { return static_cast<T *>(GetInterface(DAT_1465946a0)); }
  virtual ~IMovementControllerRegisterInterface();
  virtual void vf1();
  virtual void vf2();
  virtual IMovementMessageInterface *GetInterface(const MovementInterfaceName &arName);
};
class IVirtualPathingManager {
public:
  virtual ~IVirtualPathingManager();
  virtual void vf1();
  virtual void vf2();
  virtual void vf3();
  virtual bool IsVirtualPathingPaused();
};
extern IVirtualPathingManager *DAT_145ad27f8;
extern const float DAT_142c52e94;

struct MovementPlannerUpdateDataLargeDelta {
  float fDeltaTime;
};

class MovementAgentPathFollowerVirtual {
  enum PATH_FOLLOWER_STATE { kFollowingPath = 1, kGoalReached = 2, kFailed = 3 };
  enum PROCESS_STATE_RESULT { kContinue, kStateChanged };
  char agentBase[0x10];
  IMovementState *pMovementState;
  char interfaces[0x20];
  unsigned int Lock[2];
  PATH_FOLLOWER_STATE eState;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
  IMovementControllerRegisterInterface *pRegisterInterface;
  PROCESS_STATE_RESULT ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData);
};

// src: PC_PDB_2019 0x142543110
MovementAgentPathFollowerVirtual::PROCESS_STATE_RESULT
MovementAgentPathFollowerVirtual::ProcessFollowingVirtualPath(const MovementPlannerUpdateDataLargeDelta &arUpdateData) {
  PROCESS_STATE_RESULT eResult = kContinue;
  if (arUpdateData.fDeltaTime > 0.0f &&
      !(spRequest->ActorAttributes.IsVirtualPathPaused() && DAT_145ad27f8->IsVirtualPathingPaused())) {
    ScopedPathingLocation actorLoc;
    Methods(pMovementState).GetPathingLocation(pMovementState, actorLoc);
    if (((spRequest->Goal.Location.uiFlags & 2u) > 0) ||
        FUN_14248af80(&actorLoc, spRequest->Goal.Location, spRequest->Goal.fGoalRadius)) {
      eState = kGoalReached;
      eResult = kStateChanged;
    } else {
      ScopedPathingLocation closestPointLoc;
      float fparameter = FLT_MAX;
      if (spPath->FindClosestPointOnVirtualPath(actorLoc, closestPointLoc, fparameter)) {
        int iprevNodeIndex = INT_MAX;
        int inextNodeIndex = INT_MAX;
        spPath->GetPrevAndNextNodeIndex(fparameter, iprevNodeIndex, inextNodeIndex);
        if (!spRequest->spDefaultParameters.pPtr) {
          BSTSmartPointer<IMovementParameters> spmovementParameters;
          Methods(pMovementState).GetMovementParameters(pMovementState, spmovementParameters);
          spRequest->spDefaultParameters = spmovementParameters;
        }
        IMovementState *pState = pMovementState;
        float fDistance = FUN_1424cbc30(pState, spRequest->spDefaultParameters->GetSpeed());
        if (fDistance > 0.0f) {
          fDistance *= arUpdateData.fDeltaTime;
          float fDistanceToGoal = spPath->ComputeVirtualDistanceBetweenParameters(
              fparameter, (float)(spPath->GetVirtualNodeCount() - 1));
          if ((spRequest->Goal.Location.uiClientData & 3) != 1)
            fDistanceToGoal -= spRequest->Goal.fGoalRadius;
          bool bReachesGoal = false;
          if (fDistanceToGoal >= 0.0f && fDistance > fDistanceToGoal) {
            fDistance = fDistanceToGoal;
            bReachesGoal = true;
          }
          unsigned int uiNodeIndex = iprevNodeIndex;
          float fNodeParameter = fparameter - (float)iprevNodeIndex;
          float fRemaining = 1.0f - fNodeParameter;
          while (fDistance > 0.0f && uiNodeIndex < spPath->GetVirtualNodeCount() - 1) {
            unsigned int uiNextIndex = uiNodeIndex + 1;
            float fLength = spPath->ComputeVirtualPathLength(uiNodeIndex, uiNextIndex);
            if (fLength * fRemaining <= fDistance) {
              uiNodeIndex = uiNextIndex;
              if (pRegisterInterface) {
                IMovementMessageInterface *pInterface = pRegisterInterface->QueryInterface<IMovementMessageInterface>();
                if (pInterface) {
                  NiPoint3 eulerAngles;
                  eulerAngles.x = 0.0f;
                  Methods(pMovementState).GetEulerAngles(pMovementState, eulerAngles);
                  if (spRequest->Goal.Location.uiClientData & 0xc) {
                    NiPoint3 currentActorOrientation;
                    Methods(pMovementState).GetEulerAngles(pMovementState, currentActorOrientation);
                    const BSPathingGoal &rGoal = spRequest->Goal;
                    eulerAngles.z = rGoal.GetZAngle(rGoal.Location.Location, currentActorOrientation.z);
                  }
                  ScopedPathingLocation warpLoc(spPath->GetVirtualNode(uiNodeIndex).Location);
                  if (spRequest && (spRequest->ActorAttributes.ucTraversalFlags & 8))
                    warpLoc.Location.z += spRequest->ActorAttributes.fFloatHeight;
                  pInterface->WarpToLocation(warpLoc, eulerAngles);
                  BSTSmartPointer<MovementMessage> spactionAtNode;
                  if (spPath->GetVirtualNode(uiNodeIndex).GetActionAtNode(spactionAtNode))
                    pInterface->PostMessage(spactionAtNode);
                }
              }
              fNodeParameter = 0.0f;
              fDistance -= fLength;
            } else {
              float fInvLength = 1.0f / fLength;
              fNodeParameter += fInvLength * fDistance;
              ScopedPathingLocation pathingLoc;
              float fNode = (float)uiNodeIndex;
              bool bValid = spPath->ComputeApproxLocationForParameter(fNode + fNodeParameter, pathingLoc);
              if (bReachesGoal && !((spRequest->Goal.Location.uiFlags & 2u) > 0)) {
                float fStep = fInvLength * DAT_142c52e94;
                bool bAtNodeEnd = false;
                while (!bAtNodeEnd && bValid &&
                       !FUN_14248af80(&pathingLoc, spRequest->Goal.Location, spRequest->Goal.fGoalRadius)) {
                  fNodeParameter += fStep;
                  if (fNodeParameter >= 1.0f) {
                    fNodeParameter = 1.0f;
                    bAtNodeEnd = true;
                  }
                  bValid = spPath->ComputeApproxLocationForParameter(fNode + fNodeParameter, pathingLoc);
                }
              }
              if (bValid) {
                NiPoint3 eulerAngles;
                if (bReachesGoal && (spRequest->Goal.Location.uiClientData & 0xc) == 4) {
                  eulerAngles = NiPoint3::ZERO;
                  NiPoint3 currentActorOrientation;
                  Methods(pMovementState).GetEulerAngles(pMovementState, currentActorOrientation);
                  const BSPathingGoal &rGoal = spRequest->Goal;
                  eulerAngles.z = rGoal.GetZAngle(rGoal.Location.Location, currentActorOrientation.z);
                } else {
                  Methods(pMovementState).GetEulerAngles(pMovementState, eulerAngles);
                  eulerAngles.x = 0.0f;
                }
                if (spRequest && (spRequest->ActorAttributes.ucTraversalFlags & 8))
                  pathingLoc.Location.z += spRequest->ActorAttributes.fFloatHeight;
                if (pRegisterInterface) {
                  IMovementMessageInterface *pInterface = pRegisterInterface->QueryInterface<IMovementMessageInterface>();
                  if (pInterface)
                    pInterface->WarpToLocation(pathingLoc, eulerAngles);
                }
              }
              fDistance = 0.0f;
            }
            fRemaining = 1.0f - fNodeParameter;
            uiNodeIndex = uiNextIndex;
          }
        }
      } else {
        eState = kFailed;
        eResult = kContinue;
      }
    }
  }
  return eResult;
}
}   // namespace f4m_142543110
