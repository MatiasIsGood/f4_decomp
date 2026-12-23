// src/f4staging/f4blk_142530000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>
#include "BSTArray.h"

// @f4 0x14253f360
namespace f4m_14253f360 {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
  template <class T> static void Release(T *apObject) {
    if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
      delete apObject;
  }
};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer() : pObject(0) {}
  ~BSTSmartPointer() {
    T *pOld = pObject;
    if (pOld)
      Policy::Release(pOld);
  }
  BSTSmartPointer(const BSTSmartPointer &other) : pObject(other.pObject) {
    T *pNew = other.pObject;
    if (pNew)
      Policy::Acquire(pNew);
  }
  T *operator->() const { return pObject; }
  T *pObject;
};

class BSIntrusiveRefCountedVirtual {
public:
  virtual ~BSIntrusiveRefCountedVirtual();
  long uiRefCount;
};
class MovementMessage : public BSIntrusiveRefCountedVirtual {};

class BSPathingCell : public BSIntrusiveRefCountedVirtual {
public:
  virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
  virtual bool IsEqual(const BSTSmartPointer<BSPathingCell> &) const;
  virtual void Slot6(); virtual void Slot7(); virtual void Slot8();
  virtual bool QLoaded() const; virtual void Slot10();
  virtual bool IsInSameSpace(const BSTSmartPointer<BSPathingCell> &) const;
};
class BSNavmeshInfo;
class BSPathingLocation {
public:
  BSPathingLocation();
  const BSTSmartPointer<BSPathingCell> &GetCell() const;
  ~BSPathingLocation();
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};
class BSPathingGoal {
public:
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
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};
class BSPathingSolution {
public:
  bool FindClosestPointOnVirtualPath(BSPathingLocation &arLocation, BSPathingLocation &arRetClosestPoint,
                                     float &arfRetParameter);
  void GetPrevAndNextNodeIndex(float afParameter, int &airRetPrevIndex, int &airRetNextIndex) const;
  const BSVirtualPathingNode &GetVirtualNode(unsigned int auiIndex) const {
    return ((VirtualPathingNodes.uiCapacity & 0x80000000) ? reinterpret_cast<const BSVirtualPathingNode *>(VirtualPathingNodes.acLocal) : VirtualPathingNodes.pHeap)[auiIndex];
  }
  unsigned int GetVirtualNodeCount() const { return VirtualPathingNodes.uiSize; }
  unsigned int uiRefCount;
  unsigned int uiPad;
  struct VirtualNodeArray {
  unsigned int uiCapacity;
  union {
    BSVirtualPathingNode *pHeap;
    char acLocal[0x70];
  };
  unsigned int uiSize;
  } VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
};

struct IMovementState {
  virtual ~IMovementState();
  virtual void Slot1();
  virtual void GetPathingLocation(BSPathingLocation &) const;
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual float GetMovementHeight() const;
  virtual void Slot15();
  virtual void Slot16();
  virtual float GetPathingRadius() const;
  virtual void Slot18();
  virtual void Slot19();
  virtual void Slot20();
  virtual int GetCharacterState() const;
};
struct MovementPathManagerUpdateData;
struct MovementPathManagerAgentReturnData { int eResult; };
class IMovementPathManagerAgent {
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &) = 0;
};
class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pController;
  IMovementState *pMovementState;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class MovementPathManagerAgentLoadedAreaMonitor : public MovementPathManagerAgent {
  unsigned MyID;
  BSPathingRequest *spRequest;
  BSPathingSolution *spPath;
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &);
};

// src: PC_PDB_2019 0x14253f360
void MovementPathManagerAgentLoadedAreaMonitor::PathManagerUpdate(const MovementPathManagerUpdateData &, MovementPathManagerAgentReturnData &arReturnData) {
  arReturnData.eResult = 0;
  if (!spRequest || !spPath || pMovementState->GetCharacterState() == 4)
    return;
  BSPathingLocation actorLoc;
  pMovementState->GetPathingLocation(actorLoc);
  const BSTSmartPointer<BSPathingCell> &actorCell = actorLoc.GetCell();
  BSPathingLocation closestPointLoc;
  float fparameter = FLT_MAX;
  if (spPath->FindClosestPointOnVirtualPath(actorLoc, closestPointLoc, fparameter)) {
    int iprevNodeIndex = INT_MAX, inextNodeIndex = INT_MAX;
    spPath->GetPrevAndNextNodeIndex(fparameter, iprevNodeIndex, inextNodeIndex);
    enum LoadState { kInside, kBoundary, kOutside };
    LoadState state = kOutside;
    int first = spPath->iFirstLoadedVirtualNodeIndex, last = spPath->iLastLoadedVirtualNodeIndex;
    if (first != -1 && last != -1 && iprevNodeIndex >= first) {
      if (inextNodeIndex < last)
        state = kInside;
      else if (inextNodeIndex <= last + 1)
        state = kBoundary;
    }
    const BSTSmartPointer<BSPathingCell> &prev = spPath->GetVirtualNode(iprevNodeIndex).Location.GetCell();
    const BSTSmartPointer<BSPathingCell> &next = spPath->GetVirtualNode(inextNodeIndex).Location.GetCell();
    if (!actorCell.pObject || !prev.pObject || !next.pObject ||
        !actorCell->IsInSameSpace(prev) || !actorCell->IsInSameSpace(next)) {
      arReturnData.eResult = 3;
    } else {
      switch (state) {
        case kBoundary: {
          BSTSmartPointer<BSPathingCell> cell = spPath->GetVirtualNodeCount() > unsigned(inextNodeIndex + 1) ?
              spPath->GetVirtualNode(inextNodeIndex + 1).Location.GetCell() : BSTSmartPointer<BSPathingCell>();
          if (cell.pObject && !actorCell->IsEqual(cell) && cell->QLoaded())
            arReturnData.eResult = 3;
          break;
        }
        case kOutside:
          if (actorCell.pObject && actorCell->QLoaded()) {
            spRequest->ActorAttributes.fRadius = pMovementState->GetPathingRadius();
            spRequest->ActorAttributes.fHeight = pMovementState->GetMovementHeight();
            arReturnData.eResult = 3;
          }
          break;
      }
    }
  }
}
}   // namespace f4m_14253f360

// @f4 0x14253fb90
namespace f4m_14253fb90 {
class MovementAgent {
public:
    MovementAgent();
    virtual ~MovementAgent();

private:
    unsigned int agentFlags;
    const void* movementState;
};

class IMovementSetState { public: virtual ~IMovementSetState(); };
class IMovementQueryState { public: virtual ~IMovementQueryState(); };
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent { public: virtual ~IMovementPathManagerAgent(); };
class IMovementHandlerAgent { public: virtual ~IMovementHandlerAgent(); };
class IMovementQueryPathFollowing { public: virtual ~IMovementQueryPathFollowing(); };
class IMovementQueryFlight { public: virtual ~IMovementQueryFlight(); };

class BSPathingRequest;
class BSPathingSolution;
class IMovementControllerRegisterInterface;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}

private:
    T* pointer;
};

class BSBezierCurve {
public:
    BSBezierCurve();

private:
    struct CurveArray : BSTArrayHeapAllocator, BSTArrayBase {};
    CurveArray controlPoints;
    CurveArray arcLengths;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

class NiPoint3 {
public:
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    float x, y, z;
};

extern "C" const NiPoint3 DAT_1438487e0;

struct BSPathingFaceTarget {
    unsigned int mode;
    NiPoint3 target;
    float angle;
    float angleTolerance;
    float distanceTolerance;

    BSPathingFaceTarget()
        : mode(0), target(DAT_1438487e0), angle(0.0f), angleTolerance(FLT_MAX), distanceTolerance(FLT_MAX)
    {}
};

class MovementAgentPathFollowerFlight : public MovementAgent,
                                       public IMovementSetState,
                                       public IMovementQueryState,
                                       public IMovementPlannerAgent,
                                       public IMovementPathManagerAgent,
                                       public IMovementHandlerAgent,
                                       public IMovementQueryPathFollowing,
                                       public IMovementQueryFlight {
public:
    MovementAgentPathFollowerFlight();
    ~MovementAgentPathFollowerFlight();

private:
    struct StateData {
        unsigned long long flags;
        StateData() : flags(0) {}
    } State;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    float fApproximateSolutionDistance, fSolutionDistanceTraveled;
    unsigned int uiCurPathNodeIndex, uiLastPathNodeIndex;
    BSBezierCurve Curve;
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    BSReadWriteLock Lock;
    BSPathingFaceTarget CurrentFaceTarget;
};

// src: PC_PDB_2019 0x14253fb90
MovementAgentPathFollowerFlight::MovementAgentPathFollowerFlight()
    : State(), fApproximateSolutionDistance(0.0f),
      fSolutionDistanceTraveled(0.0f), uiCurPathNodeIndex(0), uiLastPathNodeIndex(0),
      MyID(0), pRegisterInterface(nullptr), Lock(BSReadWriteLock())
{}
}   // namespace f4m_14253fb90
