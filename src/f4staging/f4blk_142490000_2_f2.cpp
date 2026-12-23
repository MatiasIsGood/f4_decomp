// src/f4staging/f4blk_142490000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <math.h>

// @f4 0x142492330
namespace f4m_142492330 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  __forceinline void Unitize() {
    float length = sqrtf(x * x + y * y + z * z);
    if (length > 1e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0;
      y = 0;
      z = 0;
    }
  }
};
extern const NiPoint3 DAT_145c08da0;
class BSNavmesh {
public:
  virtual void Destroy(unsigned) throw();
  long refCount;
};
struct MeshPtr {
  BSNavmesh *ptr;
  MeshPtr() : ptr(0) {}
  MeshPtr(const MeshPtr &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~MeshPtr() throw() {
    BSNavmesh *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->refCount))
      mesh->Destroy(1);
  }
};
struct BSFastNavmeshEdgeLocation {
  BSNavmesh *mesh;
  unsigned short triangle;
  unsigned link;
  int edge;
  unsigned edgeData;
  NiPoint3 position;
  BSFastNavmeshEdgeLocation() {}
  BSFastNavmeshEdgeLocation(BSNavmesh *m, unsigned short t, const NiPoint3 &pt)
      : mesh(m), triangle(t), edge(-1), position(pt) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const BSFastNavmeshEdgeLocation &) throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool FUN_1424898f0(const BSPathingLocation *, MeshPtr *,
                          unsigned short &) throw();
class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode() throw();
};
class BSScrapArrayAllocator {
public:
  void *pScrapHeap, *pBuffer;
  unsigned uiAllocSize;
  void Deallocate() throw();
};
extern void FUN_141b10d00(BSTArrayBase *) throw();
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern bool FUN_141b10d50(BSTArrayBase *, void *, unsigned, unsigned) throw();
extern const void *DAT_142c49db8[];
struct NodeArray : BSScrapArrayAllocator, BSTArrayBase {
  NodeArray() {
    pScrapHeap = 0;
    pBuffer = 0;
    uiAllocSize = 0;
    FUN_141b10d00(this);
    struct {
      const void **table;
      BSScrapArrayAllocator *allocator;
    } functor = {DAT_142c49db8, this};
    FUN_141b10d50(this, &functor, 32, sizeof(BSPathingNode));
  }
  ~NodeArray() throw() {
    BSPathingNode *node = static_cast<BSPathingNode *>(pBuffer);
    if (node) {
      if (size) {
        size_t count = size;
        do {
          node->~BSPathingNode();
          ++node;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
};
struct BSPathSmootherRayCastParams {
  float cost;
  MeshPtr filter;
  bool checkHeight, useCost;
};
class BSPathingRequest {
public:
  char requestData[192];
  struct {
    float radius, height;
    char movement[20];
    unsigned char flags;
  } ActorAttributes;
  void GetSmoothingParameters(BSPathSmootherRayCastParams &) const throw();
  bool GetLargeCreature() const throw();
};
extern unsigned FUN_1407990d0(void *, BSPathingLocation, NiPoint3) throw();
class BSPathingSolution {
public:
  char pathData[144];
  struct CurrentNodes : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Add(const BSPathingLocation &location) {
      FUN_1407990d0(this, location, DAT_145c08da0);
    }
  } CurrentPathingNodes;
};
class BSPathing {
public:
  struct CheckLineOfSightFilter;
  bool BuildStraightPath(BSPathingLocation &, BSPathingLocation &,
                         const BSPathingRequest &, CheckLineOfSightFilter &,
                         BSPathingSolution *) const;
};
struct RayState : BSScrapArrayAllocator, BSTArrayBase {
  char castData[48];
  BSPathing::CheckLineOfSightFilter *filter;
};
extern void FUN_142557c50(RayState *, NodeArray *, BSFastNavmeshEdgeLocation *,
                          BSFastNavmeshEdgeLocation *, NiPoint3 *, float, float,
                          bool) throw();
extern void FUN_14252a0e0(void *) throw();
extern const void *DAT_14302e0c0[];
struct PathSmootherRayCastBuildNodesForLargeZDelta {
  const void **vtable;
  char status;
  bool checkHeight;
  RayState state;
  ~PathSmootherRayCastBuildNodesForLargeZDelta() throw() {
    vtable = DAT_14302e0c0;
    if (state.pBuffer) {
      state.Deallocate();
      state.size = 0;
    }
    FUN_141b10fc0(&state);
    FUN_14252a0e0(this);
  }
};
class PathSmootherActorWidthCast {
public:
  BSPathSmootherRayCastParams SmoothingParams;
  PathSmootherRayCastBuildNodesForLargeZDelta &rCostComputingRaycast;
  float fRadius;
  PathSmootherActorWidthCast(const BSPathSmootherRayCastParams &p,
                             PathSmootherRayCastBuildNodesForLargeZDelta &cast,
                             float radius)
      : SmoothingParams(p), rCostComputingRaycast(cast), fRadius(radius) {}
  bool TripleCheckSegmentAgainstNavMesh(const BSFastNavmeshEdgeLocation &,
                                        const NiPoint3 &,
                                        BSFastNavmeshEdgeLocation &, bool, bool,
                                        bool, bool, bool, float &) const
      throw();
};
extern bool FUN_1424959e0(void *, void *) throw();

// src: PC_PDB_2019 0x142492330
bool BSPathing::BuildStraightPath(BSPathingLocation &arStart,
                                  BSPathingLocation &arGoal,
                                  const BSPathingRequest &arRequest,
                                  CheckLineOfSightFilter &arFilter,
                                  BSPathingSolution *apOutPath) const {
  MeshPtr spstartMesh;
  unsigned short usstartTri = 0xffff;
  MeshPtr spgoalMesh;
  unsigned short usgoalTri = 0xffff;
  if (!FUN_1424898f0(&arStart, &spstartMesh, usstartTri) ||
      !FUN_1424898f0(&arGoal, &spgoalMesh, usgoalTri))
    return false;
  BSPathSmootherRayCastParams rayCastParams;
  arRequest.GetSmoothingParameters(rayCastParams);
  BSFastNavmeshEdgeLocation startEdge(spstartMesh.ptr, usstartTri,
                                      arStart.Location);
  NiPoint3 goalLoc(arGoal.Location);
  BSFastNavmeshEdgeLocation endEdge(spgoalMesh.ptr, usgoalTri, goalLoc);
  NiPoint3 unitDelta(goalLoc.x - startEdge.position.x,
                     goalLoc.y - startEdge.position.y,
                     goalLoc.z - startEdge.position.z);
  unitDelta.Unitize();
  NodeArray nodes;
  PathSmootherRayCastBuildNodesForLargeZDelta rayCastFunctor;
  rayCastFunctor.vtable = DAT_14302e0c0;
  rayCastFunctor.checkHeight = rayCastParams.checkHeight;
  FUN_142557c50(&rayCastFunctor.state, &nodes, &startEdge, &endEdge, &unitDelta,
                arRequest.ActorAttributes.radius,
                arRequest.ActorAttributes.height,
                (arRequest.ActorAttributes.flags & 8) != 0);
  rayCastFunctor.state.filter = &arFilter;
  PathSmootherActorWidthCast actorCast(rayCastParams, rayCastFunctor,
                                       arRequest.ActorAttributes.radius);
  float fignoreCost = 0;
  BSFastNavmeshEdgeLocation outLocation;
  bool success = actorCast.TripleCheckSegmentAgainstNavMesh(
                     startEdge, goalLoc, outLocation, true, true, false, false,
                     arRequest.GetLargeCreature(), fignoreCost) &&
                 outLocation.mesh == endEdge.mesh &&
                 outLocation.triangle == endEdge.triangle;
  if (success && apOutPath) {
    apOutPath->CurrentPathingNodes.Add(BSPathingLocation(startEdge));
    FUN_1424959e0(&nodes, &apOutPath->CurrentPathingNodes);
    apOutPath->CurrentPathingNodes.Add(BSPathingLocation(endEdge));
  }
  return success;
}
}   // namespace f4m_142492330
