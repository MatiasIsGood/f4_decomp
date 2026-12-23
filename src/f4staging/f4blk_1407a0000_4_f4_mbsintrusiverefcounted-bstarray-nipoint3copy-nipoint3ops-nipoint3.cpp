// src/f4staging/f4blk_1407a0000_4_f4_mbsintrusiverefcounted-bstarray-nipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSPathingLocation.h"
#include "MemoryManager.h"

// @f4 0x1407a4f60
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1407a4f60 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

class BSNavmeshInfo;

extern BSNavmeshInfo *FUN_1424acdf0(const class BSNavmesh *);

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags, traversal;
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  void DeleteThis() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const { return FUN_1424acdf0(this); }
  BSTArray<NiPoint3, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  const NiPoint3 &Vertex(unsigned short index) const {
    return static_cast<const NiPoint3 *>(Vertices.data)[index];
  }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(reinterpret_cast<long *>(&ptr->uiRefCount));
  }
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p && p->DecRef() == 0)
      p->DeleteThis();
  }
  T *operator->() const { return ptr; }
  T &operator*() const { return *ptr; }
  operator T *() const { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs) : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t) : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t) : BSFastNavmeshTriHandle(p, t) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o) : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
struct BSFastNavmeshEdgeHandle {
  char edgeData[24];
};
template <class T> struct NodeArray : BSTArray<T, BSTArrayHeapAllocator> {
  NodeArray(unsigned count) {

    size = 0;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    InitialReserve(functor, count, sizeof(T));
  }
  ~NodeArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
struct FindTriangleForLocationFilter {
  virtual bool Accept();
  ~FindTriangleForLocationFilter() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a, float b);
  unsigned char flags;
};

extern void FUN_142494ca0(struct ExpiredNavmeshesAutoReadLock *);
extern void FUN_142494cd0(struct ExpiredNavmeshesAutoReadLock *);

struct ExpiredNavmeshesAutoReadLock {
  ExpiredNavmeshesAutoReadLock() { FUN_142494ca0(this); }
  ~ExpiredNavmeshesAutoReadLock() { FUN_142494cd0(this); }
  char data;
};

extern void FUN_1424890c0(BSPathingLocation *, const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *, const BSPathingLocation &);
extern void FUN_1424891c0(BSPathingLocation *);
struct ScopedLocation : BSPathingLocation {
  ScopedLocation(const NiPoint3 &point, const BSNavmeshInfo *info, unsigned short triangle) {
    FUN_1424890c0(this, point, info, triangle);
  }
  ~ScopedLocation() { FUN_1424891c0(this); }
};
extern bool FUN_142489fb0(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool FUN_1424898f0(const BSPathingLocation *, BSTSmartPointer<BSNavmesh> &, unsigned short &);
struct BSPathingGoal {
  void SetLocation(const BSPathingLocation &endLocation) {
    unsigned char client = Location.uiClientData;
    FUN_1424891f0(&Location, endLocation);
    Location.uiClientData = client;
  }
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingStart {
  BSPathingLocation Location;
  float Tangent;
};
struct BSPathingActorAttributes {
  float fRadius, fHeight, fFloatHeight;
  class BSPathingLockData *spLockData;
  unsigned uiData;
  unsigned char ucTraversalFlags;
};
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
  virtual ~BSPathingRequest();
  BSPathingStart Start;
  BSPathingGoal Goal;
  char Restrictions[24], SearchParameters[16];
  BSPathingActorAttributes ActorAttributes;
  char avoidanceAndIdleSettings[96];
  void DeleteThis() { delete this; }
};
class PathingRequest : public BSPathingRequest {
public:
  PathingRequest(const PathingRequest &);
  // Allocation failure skips construction.
  static void *operator new(size_t bytes) throw() {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
};
static_assert(sizeof(PathingRequest) == 0x140, "request size");
class PathingRequestLOS : public PathingRequest {};
class BSVirtualPathingNode {
public:
  char nodeData[56];
  void SetLocation(BSPathingLocation &);
};
struct VirtualNodes {
  unsigned capacity;
  union {
    BSVirtualPathingNode local[2];
    BSVirtualPathingNode *heap;
  };
  unsigned size;
  BSVirtualPathingNode *data() { return capacity & 0x80000000 ? local : heap; }
};
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
  VirtualNodes VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
  void Clear();
  void SetLoadedVirtualNodeIndices(int, int);
};
static_assert(offsetof(BSPathingSolution, iLastLoadedVirtualNodeIndex) == 0x8c, "node index");
extern unsigned FUN_14079af50(VirtualNodes *, NiPoint3, const BSNavmeshInfo *);
class BSPathingLOSMap;
extern bool FUN_14251fc60(const BSPathingLOSMap *, BSTSmartPointer<BSNavmesh> &, unsigned short &);
class NavMeshSearchLOS {
public:
  char searchState[0x190];
  BSPathingLOSMap *spLOSMap;
  char searchGoal[0x30];
  void *pFirstIgnoredGoal;
  void *pLastValidNode;
  void *pClosestNode;
  float fClosestNodeDistanceSquared;
  NavMeshSearchLOS();
  ~NavMeshSearchLOS() { FUN_14078a940(this); }
  static void FUN_14078a940(NavMeshSearchLOS *);
};
extern bool FUN_14078a9e0(NavMeshSearchLOS *, const BSTSmartPointer<PathingRequestLOS> &,
                          const BSFastNavmeshTriLocation &, NodeArray<BSFastNavmeshTriLocation> &,
                          NodeArray<BSFastNavmeshEdgeHandle> &);
extern void FUN_14078b890(NavMeshSearchLOS *, void *, NodeArray<BSFastNavmeshTriLocation> &,
                          NodeArray<BSFastNavmeshEdgeHandle> &);
class BSPathing;
extern BSPathing *DAT_1458ceb18;
extern bool FUN_14248c870(BSPathing *, const BSTSmartPointer<BSPathingRequest> &,
                          const BSTSmartPointer<BSPathingSolution> &);
static __forceinline void TriangleCenter(const BSNavmesh &mesh, unsigned short index, NiPoint3 &point) {
  const BSNavmeshTriangle &t = static_cast<const BSNavmeshTriangle *>(mesh.Triangles.data)[index];
  point = mesh.Vertex(t.Vertices[0]);
  point += mesh.Vertex(t.Vertices[1]);
  point += mesh.Vertex(t.Vertices[2]);
  point *= 0.333333f;
}
namespace PathBuilderLOS {
// src: PC_PDB_2019 0x1407a4f60
bool BuildLOSPath(const BSTSmartPointer<PathingRequestLOS> &aspRequest,
                  const BSTSmartPointer<BSPathingSolution> &aspSolution) {
  FindTriangleForLocationTraversableFilter filter(aspRequest->ActorAttributes.ucTraversalFlags, 0.f, 64.f);
  if (!FUN_142489fb0(&aspRequest->Start.Location, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!FUN_1424898f0(&aspRequest->Start.Location, spNavMesh, stri))
    return false;
  ExpiredNavmeshesAutoReadLock lockNavmeshes;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri);
  NiPoint3 startLocation = aspRequest->Start.Location.Location;
  bool ignored = false, lastValid = false;
  NavMeshSearchLOS losSearch;
  NodeArray<BSFastNavmeshTriLocation> nodes(32);
  NodeArray<BSFastNavmeshEdgeHandle> links(32);
  bool result;
  if (!FUN_14078a9e0(&losSearch, aspRequest, startNode, nodes, links)) {
    if (losSearch.pFirstIgnoredGoal) {
      FUN_14078b890(&losSearch, losSearch.pFirstIgnoredGoal, nodes, links);
      ignored = true;
    } else if (losSearch.pLastValidNode) {
      FUN_14078b890(&losSearch, losSearch.pLastValidNode, nodes, links);
      lastValid = true;
    } else if (losSearch.pClosestNode) {
      FUN_14078b890(&losSearch, losSearch.pClosestNode, nodes, links);
    } else {
      result = false;
      // With no path node, try the unseen triangle directly.
      goto unseen;
    }
  }
  {
    BSFastNavmeshTriLocation endNode = nodes.back();
    NiPoint3 destination;
    TriangleCenter(*endNode.navmesh, endNode.triangle, destination);
    aspSolution->Clear();
    BSTSmartPointer<PathingRequest> request(new PathingRequest(*aspRequest));
    ScopedLocation endLocation(destination, endNode.navmesh->QNavmeshInfo(), endNode.triangle);
    request->Goal.SetLocation(endLocation);
    result = FUN_14248c870(DAT_1458ceb18, BSTSmartPointer<BSPathingRequest>(request.ptr), aspSolution);
  }
  if (!result && (ignored || lastValid)) {
  unseen:
    BSTSmartPointer<BSNavmesh> spnavMesh;
    unsigned short sunseenTriangle = 0;
    if (losSearch.spLOSMap && FUN_14251fc60(losSearch.spLOSMap, spnavMesh, sunseenTriangle)) {
      BSPathingSolution *solution = aspSolution.ptr;
      int index = solution->iLastLoadedVirtualNodeIndex;
      if (index == -1 || !solution->VirtualPathingNodes.size) {
        FUN_14079af50(&solution->VirtualPathingNodes, startLocation, startNode.navmesh->QNavmeshInfo());
        aspSolution->SetLoadedVirtualNodeIndices(0, 0);
        index = 0;
      }
      BSVirtualPathingNode *node = aspSolution->VirtualPathingNodes.data() + static_cast<unsigned>(index);
      if (node) {
        NiPoint3 unseenTriangleCenter;
        TriangleCenter(*spnavMesh, sunseenTriangle, unseenTriangleCenter);
        ScopedLocation unseenTriangleLocation(unseenTriangleCenter, spnavMesh->QNavmeshInfo(),
                                              sunseenTriangle);
        node->SetLocation(unseenTriangleLocation);
      }
    }
  }
  return result;
}
} // namespace PathBuilderLOS
}   // namespace f4m_1407a4f60
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
