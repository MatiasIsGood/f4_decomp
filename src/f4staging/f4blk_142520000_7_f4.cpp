// src/f4staging/f4blk_142520000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1425270f0
namespace f4m_1425270f0 {
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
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
    NiPoint3 r(x - p.x, y - p.y, z - p.z);
    return r;
  }
  NiPoint3 operator*(float f) const {
    NiPoint3 r(x * f, y * f, z * f);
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
  long refCount;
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
struct INavmeshSearchFilterSet {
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

extern char DAT_142c49db8[], DAT_142c496c8[], DAT_142c49158[];
extern void FUN_141b10d00(BSTArrayBase *);
extern bool FUN_141b10d50(BSTArrayBase *, const void *, unsigned, unsigned);
class BSScrapArrayAllocator {
public:
  void *heap, *data;
  unsigned capacity;
  void Deallocate();
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    void *vtable;
    BSScrapArrayAllocator *array;
  };

public:
  explicit BSScrapArray(unsigned n) {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
    Functor f = {DAT_142c49db8, this};
    FUN_141b10d50(this, &f, n, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  unsigned GetSize() const { return size; }
  void append() {
    Functor f = {DAT_142c49db8, this};
    AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                     sizeof(T));
    f.vtable = DAT_142c496c8;
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class BSPathingLocation {
public:
  NiPoint3 point;
  char locationData[36];
};
struct OptionalStart {
  BSPathingLocation location;
  float costs[2];
};
class BSPathingRequest {
public:
  char request[0xdc];
  unsigned char traversal;
  char goalData[0x120 - 0xdd];
  OptionalStart *starts;
  size_t capacity;
  unsigned count;
};
struct FindTriangleForLocationFilter {
  void *vtable;
  ~FindTriangleForLocationFilter() { vtable = DAT_142c49158; }
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  char data[16];
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class BSNavmeshSearch {
public:
  char openAndClosedNodes[432];
  BSNavmeshSearch();
  virtual ~BSNavmeshSearch();
};
class IPathBuilderTracker {
public:
  void Message(const char *, ...);
  void FUN_1425204b0(const char *, ...);
  void FUN_1425204f0(const char *, ...);
};
extern IPathBuilderTracker &FUN_1424c2a60(BSPathingRequest *);
extern IPathBuilderTracker &FUN_1424c3d40();
extern void FUN_142520480(IPathBuilderTracker *, const char *, ...);
extern void FUN_1425204b0(IPathBuilderTracker *, const char *, ...);
extern void FUN_1425204f0(IPathBuilderTracker *, const char *, ...);
extern bool FUN_142489890(const BSPathingLocation *, BSNavmesh *&,
                          unsigned short &);
extern bool FUN_142489a60(const BSPathingLocation *);
extern bool FUN_142489f70(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool FUN_14251a600(BSNavmeshSearch *, const BSFastNavmeshTriLocation &,
                          const BSFastNavmeshTriLocation &,
                          BSScrapArray<BSFastNavmeshTriLocation> &,
                          BSScrapArray<BSFastNavmeshEdgeHandle> &,
                          INavmeshSearchFilterSet &,
                          const BSScrapArray<BSFastNavmeshTriLocation> *);
class BSPathBuilder {
  void *vtable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  IPathBuilderTracker *tracker() {
    return &(spRequest ? FUN_1424c2a60(spRequest) : FUN_1424c3d40());
  }
  bool RunNavMeshSearch(BSPathingLocation &, BSPathingLocation &,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        BSScrapArray<BSFastNavmeshTriLocation> &,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x1425270f0
bool BSPathBuilder::RunNavMeshSearch(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
    const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
    BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
    BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
    const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos) {
  BSFastNavmeshTriLocation startNode, goalNode;
  if (FUN_142489890(&aStartLocation, startNode.mesh, startNode.triangle)) {
    startNode.position.Copy(aStartLocation.point);
    if (FUN_142489890(&aGoalLocation, goalNode.mesh, goalNode.triangle)) {
      goalNode.position.Copy(aGoalLocation.point);
      tracker()->Message("Running A* search");
      IPathBuilderTracker *startTracker = tracker();
      FUN_142520480(startTracker, "Start triangle: 0x%08x, %u",
                    startNode.mesh->GetID(), startNode.triangle);
      IPathBuilderTracker *goalTracker = tracker();
      FUN_142520480(goalTracker, "Goal triangle: 0x%08x, %u",
                    goalNode.mesh->GetID(), goalNode.triangle);
      BSNavmeshSearchFilters standardFilters(*spRequest, arDetailedPathInfos,
                                             arBadNodes);
      BSNavmeshSearch navmeshSearch;
      BSScrapArray<BSFastNavmeshTriLocation> optionalStarts(spRequest->count);
      FindTriangleForLocationTraversableFilter filter(spRequest->traversal, 0,
                                                      64.0f);
      for (unsigned i = 0; i < spRequest->count; ++i) {
        if (FUN_142489f70(&spRequest->starts[i].location, filter) &&
            FUN_142489a60(&spRequest->starts[i].location)) {
          optionalStarts.append();
          FUN_142489890(&spRequest->starts[i].location,
                        optionalStarts.back().mesh,
                        optionalStarts.back().triangle);
          optionalStarts.back().position.Copy(
              spRequest->starts[i].location.point);
        }
      }
      bool success = FUN_14251a600(&navmeshSearch, startNode, goalNode, aNodes,
                                   aLinks, standardFilters, &optionalStarts);
      if (success)
        tracker()->Message("A* search succeeded and returned %u triangles",
                           aNodes.GetSize());
      else
        tracker()->FUN_1425204b0("A* search failed and returned %u triangles",
                                 aNodes.GetSize());
      return success;
    }
    tracker()->FUN_1425204f0(
        "A* search failed because the goal navmesh isn't loaded");
  } else {
    tracker()->FUN_1425204f0(
        "A* search failed because the start navmesh isn't loaded");
  }
  return false;
}
}   // namespace f4m_1425270f0
