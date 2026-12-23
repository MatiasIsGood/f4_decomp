// src/f4staging/f4blk_140760000_9_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1407692b0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1407692b0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSNavmeshInfo;
class BSPathingCell {
public:
  virtual ~BSPathingCell();
  long refCount;
};

template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U> BSTSmartPointer(U *p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
    ptr = p;
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
  T *ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
    BSPathingCellPtr;

struct FindTriangleForLocationFilter;
class BSNavmesh;
class BSPathingLocation {
public:
  bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &);
  bool GetNavMeshAndTriangle(
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &,
      unsigned short &) const;
  BSPathingLocation();
  BSPathingLocation(const NiPoint3 &arPoint, const BSPathingCellPtr &aspCell);
  BSPathingLocation &operator=(const BSPathingLocation &arLoc);
  ~BSPathingLocation();

  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> *pNavMeshes;
  BSPathingCellPtr spCell;
  unsigned short usTriangle;
  unsigned char uiFlags;
  unsigned char uiClientData;
};

struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
  void SetLocation(const BSPathingLocation &arDestination) {
    unsigned char data = Location.uiClientData;
    Location = arDestination;
    Location.uiClientData = data;
  }
};

struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta;
  float fGoalRadius;
  float fNormalizedSpeedAtGoal;
  void SetLocation(const BSPathingLocation &arLoc) {
    unsigned char data = Location.uiClientData;
    Location = arLoc;
    Location.uiClientData = data;
  }
};

struct BSPathingActorAttributes {
  float fRadius;
  float fHeight;
  float fFloatHeight;
  void *spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};

class __declspec(novtable) BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  virtual void CopyTo(BSPathingRequest *) const;
  long refCount;
  BSPathingStart Start;
  BSPathingGoal Goal;
  unsigned __int64 Restrictions[3];
  unsigned __int64 SearchParameters[2];
  BSPathingActorAttributes ActorAttributes;
  unsigned __int64 ActorAvoidanceParameters[4];
  void *spDefaultParameters;
  unsigned __int64 MeanderSettings[3];
  unsigned __int64 OptionalStartArray[3];
  bool bShouldMotionCorrectStartIdle;
  bool bRequiresPathStartIdle;
  bool bDisablePathEndIdle;
};

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
  PathingRequest();
  ~PathingRequest();
};

class IValidateGoalFunctor {
public:
  virtual ~IValidateGoalFunctor();
  long refCount;
};
class __declspec(novtable) PathingRequestClosePoint : public PathingRequest {
public:
  PathingRequestClosePoint();
  BSTSmartPointer<IValidateGoalFunctor, BSTSmartPointerIntrusiveRefCount>
      spValidGoalFunc;
  BSPathingLocation MinDistLoc;
  float fMinDistance;
  float fMaxDistance;
  bool bPreferredTrisOnly;
  bool NonPreferredTrisOnly;
  bool bStochastic;
  bool bSucceeded;
};

class TESObjectREFR;
class __declspec(novtable) PathingRequestSafeStraightLine
    : public PathingRequestClosePoint {
public:
  PathingRequestSafeStraightLine();
  TESObjectREFR *pTarget;
};

template <class T> class BSPathfindingTemporary : public T {
public:
  BSPathfindingTemporary() { _InterlockedIncrement(&this->refCount); }
  virtual ~BSPathfindingTemporary() { _InterlockedDecrement(&this->refCount); }
};

class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
};
struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() {}
  char conditions[8];
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class ExpiredNavmeshesAutoReadLock {
public:
  ExpiredNavmeshesAutoReadLock();
  ~ExpiredNavmeshesAutoReadLock();
};
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
  dest.x = src.x;
  dest.y = src.y;
  dest.z = src.z;
}
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation(BSNavmesh *m, unsigned short t, const NiPoint3 &p) {
    mesh = m;
    triangle = t;
    CopyPoint(position, p);
  }
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
};
class NavMeshSearchSLPoint {
public:
  virtual ~NavMeshSearchSLPoint();
  char searchState[0x1b8 - 8];
  NiPoint3 GoalLocation;
  char searchParameters[0x200 - 0x1c4];
  NavMeshSearchSLPoint(const PathingRequestSafeStraightLine &,
                       const BSScrapArray<const BSNavmeshInfo *> &,
                       const BSScrapArray<BSFastNavmeshEdgeHandle> &);
  bool FindStraightLinePath(BSFastNavmeshTriLocation &,
                            BSFastNavmeshTriLocation &);
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class BSPathingSolution;
extern void FUN_14249c4f0(BSPathingSolution *);
class BSPathingSolution {
public:
  long refCount;
  char pathNodes[0x90 - 4];
  struct CurrentNodes {
    void *buffer;
    unsigned capacity;
    unsigned reserved;
    unsigned size;
  } CurrentPathingNodes;
  float fGoalRadius;
  unsigned pathState;
  BSPathingSolution();
  ~BSPathingSolution() { FUN_14249c4f0(this); }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  bool FindPointOnPath(float, float, bool, float &, NiPoint3A &, float) const;
};
typedef BSTSmartPointerIntrusiveRefCount Policy;
class BSPathing {
public:
  virtual ~BSPathing();
  virtual void slot1();
  virtual void slot2();
  virtual void GetLoadedMeshes(BSScrapArray<const BSNavmeshInfo *> &);
  bool Pathfind(const BSTSmartPointer<BSPathingRequest, Policy> &,
                const BSTSmartPointer<BSPathingSolution, Policy> &);
};
class Pathing : public BSPathing {
public:
  bool FindClosePointViaNavMesh(
      const BSTSmartPointer<PathingRequestClosePoint, Policy> &, NiPoint3 *);
  bool FindSafeStraightLinePathPoint(
      const BSTSmartPointer<PathingRequestSafeStraightLine, Policy> &,
      NiPoint3 *, BSTArray<NiPoint3, BSTArrayHeapAllocator> *);
};

// src: PC_PDB_2019 0x1407692b0
bool Pathing::FindSafeStraightLinePathPoint(
    const BSTSmartPointer<PathingRequestSafeStraightLine, Policy> &aspRequest,
    NiPoint3 *apRetPt,
    BSTArray<NiPoint3, BSTArrayHeapAllocator> *pDebugPointsArray) {
  FindTriangleForLocationTraversableFilter filter(
      aspRequest.ptr->ActorAttributes.ucTraversalFlags, 0.0f, 64.0f);
  if (!aspRequest.ptr->Start.Location.ResolveToClosestNavmeshAndTriangle(
          filter))
    return false;
  BSTSmartPointer<BSNavmesh, Policy> spstartNavMesh;
  unsigned short istartTri = 0xffff;
  if (!aspRequest.ptr->Start.Location.GetNavMeshAndTriangle(spstartNavMesh,
                                                            istartTri))
    return false;
  BSFastNavmeshTriLocation startNode(spstartNavMesh.ptr, istartTri,
                                     aspRequest.ptr->Start.Location.Location);
  if (!aspRequest.ptr->Goal.Location.ResolveToClosestNavmeshAndTriangle(filter))
    return false;
  BSTSmartPointer<BSNavmesh, Policy> spgoalNavMesh;
  unsigned short sgoalTri = 0xffff;
  if (!aspRequest.ptr->Goal.Location.GetNavMeshAndTriangle(spgoalNavMesh,
                                                           sgoalTri))
    return false;
  BSFastNavmeshTriLocation goalNode(spgoalNavMesh.ptr, sgoalTri,
                                    aspRequest.ptr->Goal.Location.Location);
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSScrapArray<const BSNavmeshInfo *> loadedMeshes;
  GetLoadedMeshes(loadedMeshes);
  BSScrapArray<BSFastNavmeshEdgeHandle> ignoreBadNodes;
  NavMeshSearchSLPoint straightLinePointSearch(*aspRequest.ptr, loadedMeshes,
                                               ignoreBadNodes);
  if (!straightLinePointSearch.FindStraightLinePath(startNode, goalNode)) {
    BSPathfindingTemporary<PathingRequest> request;
    aspRequest.ptr->BSPathingRequest::CopyTo(&request);
    BSPathfindingTemporary<BSPathingSolution> solution;
    bool found;
    {
      BSTSmartPointer<BSPathingRequest, Policy> requestPtr(&request);
      BSTSmartPointer<BSPathingSolution, Policy> solutionPtr(
          static_cast<BSPathingSolution *>(&solution));
      found = Pathfind(requestPtr, solutionPtr);
    }
    if (found) {
      NiPoint3A retPoint;
      float fparam;
      float distance = aspRequest.ptr->fMinDistance;
      if (solution.FindPointOnPath(float(solution.CurrentPathingNodes.size - 1),
                                   distance, false, fparam, retPoint, 1.0f)) {
        if (apRetPt)
          CopyPoint(*apRetPt, retPoint);
        return true;
      }
      BSPathfindingTemporary<PathingRequestClosePoint> closePointRequest;
      aspRequest.ptr->BSPathingRequest::CopyTo(&closePointRequest);
      closePointRequest.Start.SetLocation(aspRequest.ptr->Goal.Location);
      closePointRequest.fMinDistance = aspRequest.ptr->fMinDistance;
      closePointRequest.fMaxDistance = aspRequest.ptr->fMaxDistance;
      if (FindClosePointViaNavMesh(
              static_cast<PathingRequestClosePoint *>(&closePointRequest),
              apRetPt))
        return true;
    }
    return false;
  }
  CopyPoint(*apRetPt, straightLinePointSearch.GoalLocation);
  return true;
}
}   // namespace f4m_1407692b0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
