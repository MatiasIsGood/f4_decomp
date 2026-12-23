// src/f4staging/f4blk_140780000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x14078c5b0
namespace f4m_14078c5b0 {
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
class NiPoint3 {
public:
  float x, y, z;
  void Copy(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 r = {x - p.x, y - p.y, z - p.z};
    return r;
  }
  NiPoint3 operator*(float f) const {
    NiPoint3 r = {x * f, y * f, z * f};
    return r;
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmesh {
public:
  typedef NiPoint3 Vertex;
  struct Triangle {
    unsigned short vertices[3];
    char rest[18];
  };
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  char pad08[8];
  const Vertex *pVertices;
  char pad18[16];
  const Triangle *pTriangles;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  unsigned __int64 Key() const {
    return static_cast<unsigned __int64>(mesh->GetID() << 16) | triangle;
  }
};
template <class T> class BSScrapArray;
extern void *FUN_140783ea0(void *self, unsigned __int64 aiKey,
                           const BSFastNavmeshTriLocation &aNodeData,
                           float afCost, float afHeuristic);
extern void FUN_1406d84d0(void *self);
extern void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore *self);
extern void FUN_141b10fc0(BSTArrayBase *self);
extern void FUN_140783350(void *self);

class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refCount;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char stack[64];
  };
  void Deallocate() { FUN_141b11be0(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  struct NavmeshArray {
    char storage[272];
    ~NavmeshArray() { FUN_140783350(this); }
  } LockMeshes;
};
struct NavmeshSearchLedgeFilter {
  char pad;
};
struct NavmeshSearchDistFromCenterFilter {
  const NiPoint3 *rCenter;
  float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
  BSPathingLockData *spActorLockData;
  bool bCanOpenDoors;
  bool IgnoreLocks;
  ~NavmeshSearchDoorFilter() {
    BSPathingLockData *p = spActorLockData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct NavmeshSearchBadNodeFilter {
  const BSScrapArray<BSFastNavmeshEdgeHandle> *rBadNodes;
  float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
  BSTSmallArrayHeapAllocatorCore allocator;
  BSTArrayBase base;
  unsigned uiMustHaveFlags;
  unsigned uiCantHaveFlags;
  ~NavmeshSearchTriangleFlagFilter() {
    if (allocator.local || allocator.heap) {
      allocator.Deallocate();
      base.size = 0;
    }
    FUN_141b10fc0(&base);
  }
};
struct NavmeshSearchAvoidNodeFilter {
  BSPathingAvoidNodeArray *spAvoidNodes;
  ~NavmeshSearchAvoidNodeFilter() {
    if (spAvoidNodes)
      FUN_1406d84d0(spAvoidNodes);
  }
};
struct NavmeshSearchEdgeLengthFilter {
  float fMaxEdgeLength;
};
class BSPathingRequest;
class INavmeshSearchFilterSet {
public:
  virtual ~INavmeshSearchFilterSet();
};
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
public:
  BSNavmeshSearchFilters(
      const BSPathingRequest &arRequest,
      const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
      const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes);
  NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
  NavmeshSearchLedgeFilter LedgeFilter;
  NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
  NavmeshSearchDoorFilter DoorFilter;
  NavmeshSearchBadNodeFilter BadNodeFilter;
  NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
  NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
  NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

class BSNavmeshSearchMaxCostFilters : public BSNavmeshSearchFilters {
public:
  BSNavmeshSearchMaxCostFilters(
      const BSPathingRequest &request,
      const BSScrapArray<const BSNavmeshInfo *> &solution,
      const BSScrapArray<BSFastNavmeshEdgeHandle> &bad, float maxCost)
      : BSNavmeshSearchFilters(request, solution, bad), MaxCostFilter(maxCost) {
  }
  float MaxCostFilter;
};
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
extern void FUN_141b11250(BSTArrayHeapAllocator *);
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  PathArray() {
    FUN_141b10fd0(this);
    FUN_141b10d00(this);
  }
  ~PathArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
  }
};
struct PathNode {
  char links[0x18];
  NiPoint3 position;
};
extern bool FUN_1424a4370();
extern void FUN_140784390(void *);
extern __int64 FUN_141b158f0();
extern bool FUN_140784410(void *);
extern void FUN_14078b890(void *, const PathNode *,
                          PathArray<BSFastNavmeshTriLocation> *,
                          PathArray<BSFastNavmeshEdgeHandle> *);
class NavMeshSearchMaxCost {
  char searchQueue[0x110];
  PathNode *pBestNodeSoFar, *pLastSearchedNode;
  void *pStartAStarNode;
  __int64 startTime, timeLimit;
  char connectedNodes[0x28];
  bool bIsRunningInTasklet;
  BSFastNavmeshTriLocation StartNode, GoalNode;
  INavmeshSearchFilterSet *pFilters;
  float fPreferredTriangleMultiplier;
  BSPathingRequest &rCurrentRequest;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  float fMaxDist;
  bool bHasGoalNode;

public:
  NiPoint3 FindClosestPoint(const NiPoint3 &, const BSFastNavmeshTriLocation &,
                            const NiPoint3 &, const BSFastNavmeshTriLocation &,
                            float) throw();
};
// src: PC_PDB_2019 0x14078c5b0
NiPoint3 NavMeshSearchMaxCost::FindClosestPoint(
    const NiPoint3 &, const BSFastNavmeshTriLocation &aStartNode,
    const NiPoint3 &aGoalLocation, const BSFastNavmeshTriLocation &aGoalNode,
    float afMaxDist) throw() {
  {
    BSNavmesh *mesh = aStartNode.mesh;
    StartNode.mesh = mesh;
    StartNode.triangle = aStartNode.triangle;
    const NiPoint3 *vertices = StartNode.mesh->pVertices;
    const BSNavmesh::Triangle &tri =
        StartNode.mesh->pTriangles[StartNode.triangle];
    NiPoint3 sum = vertices[tri.vertices[0]];
    sum += vertices[tri.vertices[1]];
    sum += vertices[tri.vertices[2]];
    StartNode.position.Copy(sum * 0.333333f);
  }
  float cost = (StartNode.position - GoalNode.position).Length();
  void *first = FUN_140783ea0(this, StartNode.Key(), StartNode, 0, cost);
  if (!pStartAStarNode)
    pStartAStarNode = first;
  if (aGoalNode.mesh && aGoalNode.triangle != 0xffff) {
    bHasGoalNode = true;
    BSNavmesh *mesh = aGoalNode.mesh;
    GoalNode.mesh = mesh;
    GoalNode.triangle = aGoalNode.triangle;
    const NiPoint3 *vertices = mesh->pVertices;
    const BSNavmesh::Triangle &tri = mesh->pTriangles[GoalNode.triangle];
    NiPoint3 sum = vertices[tri.vertices[0]];
    sum += vertices[tri.vertices[1]];
    sum += vertices[tri.vertices[2]];
    GoalNode.position = sum * 0.333333f;
  } else {
    bHasGoalNode = false;
  }
  fMaxDist = afMaxDist;
  PathArray<BSFastNavmeshTriLocation> nodes;
  PathArray<BSFastNavmeshEdgeHandle> links;
  NiPoint3 result = aGoalLocation;
  BSNavmeshSearchMaxCostFilters filters(rCurrentRequest, rHighLevelSolution,
                                        rBadNodes, fMaxDist);
  pFilters = &filters;
  bIsRunningInTasklet = FUN_1424a4370();
  FUN_140784390(this);
  do {
    if (!pLastSearchedNode ||
        (timeLimit && FUN_141b158f0() - startTime > timeLimit))
      goto noPath;
  } while (!FUN_140784410(this));
  if (pBestNodeSoFar) {
    if (!pLastSearchedNode)
      FUN_14078b890(this, pBestNodeSoFar, &nodes, &links);
  } else {
  noPath:
    result = pBestNodeSoFar->position;
  }
  pFilters = 0;
  return result;
}
}   // namespace f4m_14078c5b0

// @f4 0x14078cba0
namespace f4m_14078cba0 {
struct Arg1;
struct Arg2;
struct Object;

struct Arg1
{
	char pad00[0x50];
	float f50;
};

struct Arg2
{
	float f0;
};

struct Object
{
	char pad00[0x1c0];
	float f1c0;
};

unsigned char FUN_142519fe0();

unsigned char FUN_14078cba0(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	unsigned char r0 = FUN_142519fe0();
	if ((unsigned char)r0)
	{
	float v0 = apArg1->f50 + apArg2->f0;
	if ((v0) < apThis->f1c0)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_14078cba0
