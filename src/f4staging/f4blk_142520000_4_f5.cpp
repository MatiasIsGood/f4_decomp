// src/f4staging/f4blk_142520000_4_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSTSingletonImplicit.h"

// @f4 0x142524870
namespace f4m_142524870 {
enum RAYCASTPATH_RESULT { Pending, Success, Failure };
class BSNavmeshInfo;

struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() {}
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMaxDistAbove, fMaxDistBelow;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
// Location calls pass the object first. Each constructor returns its
// destination.
extern BSPathingLocation *FUN_142488da0(BSPathingLocation *);
extern BSPathingLocation *FUN_142488de0(BSPathingLocation *,
                                        const BSPathingLocation &);
extern BSPathingLocation *FUN_1424890c0(BSPathingLocation *, const NiPoint3 &,
                                        const BSNavmeshInfo *, unsigned short);
extern void FUN_1424891c0(BSPathingLocation *);
extern BSPathingLocation &FUN_1424891f0(BSPathingLocation *,
                                        const BSPathingLocation &);
extern bool FUN_142489ab0(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool FUN_142489a60(const BSPathingLocation *);
class ScopedPathingLocation : public BSPathingLocation {
public:
  ScopedPathingLocation() { FUN_142488da0(this); }
  ScopedPathingLocation(const NiPoint3 &point, const BSNavmeshInfo *mesh,
                        unsigned short tri) {
    FUN_1424890c0(this, point, mesh, tri);
  }
  ~ScopedPathingLocation() { FUN_1424891c0(this); }
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  bool IsVirtualTeleportDoorNode() const;
};
class BSPathingNode;
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
// Add receives the copy constructor's result and takes ownership of that copy.
extern unsigned FUN_142527f60(BSTArray<BSPathingNode, BSScrapArrayAllocator> *,
                              BSPathingLocation *);
template <class T, int Count> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T *heap;
    char local[sizeof(T) * Count];
  };
  unsigned size;
  T &operator[](unsigned i) {
    return ((capacity & 0x80000000) ? reinterpret_cast<T *>(local) : heap)[i];
  }
};
class BSPathingSolution {
public:
  unsigned refCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex, iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
};
struct BSNavmeshTriHandle {
  const BSNavmeshInfo *pNavMeshInfo;
  unsigned short usTriangle;
};
struct BSNavmeshEdgeHandle : BSNavmeshTriHandle {
  int iEdgeIndex;
};
struct BSNavmeshEdgeLocation : BSNavmeshEdgeHandle {
  NiPoint3 Location;
};
class IPathBuilderTracker {};
class NullPathBuilderTracker : public IPathBuilderTracker {};
class BSPathingRequest {
public:
  char requestParameters[192];
  struct {
    float fRadius, fHeight, fFloatHeight;
    void *spLockData;
    unsigned uiData;
    unsigned char ucTraversalFlags;
  } ActorAttributes;
  IPathBuilderTracker &GetPathBuilderTracker() const;
};
extern const char DAT_1430317c0[], DAT_143031798[];
extern const float DAT_142c4b1c4, DAT_142c48d68;
// Each diagnostic calls a distinct tracker entry with the tracker first.
extern void FUN_1425204f0(IPathBuilderTracker *, const char *, ...);
extern void FUN_1425204b0(IPathBuilderTracker *, const char *, ...);

class BSPathing {
public:
  enum FIND_CLOSEST_EDGES_RESULT { NoEdges, OnNavmesh, EdgesFound };
  FIND_CLOSEST_EDGES_RESULT
  FindClosestEdges(BSPathingLocation &, unsigned char, unsigned,
                   BSScrapArray<BSNavmeshEdgeLocation> &);
};
extern BSPathing *DAT_1458ceb18;
class IPathBuilder {
public:
  virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
  BSPathingLocation StartLocation;
  // Both handles are read as single pointers before the member calls.
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &);
  IPathBuilderTracker &tracker() {
    return spRequest
               ? spRequest->GetPathBuilderTracker()
               : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  __forceinline RAYCASTPATH_RESULT
  AppendGoalFromEdges(BSVirtualPathingNode &node,
                      BSScrapArray<BSPathingNode> &aRetPath,
                      BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
    switch (DAT_1458ceb18->FindClosestEdges(
        node.Location, spRequest->ActorAttributes.ucTraversalFlags, 10,
        aRetEdges)) {
    case BSPathing::OnNavmesh:
      BSPathingLocation goalCopy;
      FUN_142527f60(&aRetPath, FUN_142488de0(&goalCopy, node.Location));
      break;
    case BSPathing::EdgesFound: {
      float closest = DAT_142c48d68;
      unsigned best = ~0u;
      for (unsigned i = 0; i < aRetEdges.size; ++i) {
        const NiPoint3 &point = aRetEdges[i].Location;
        float dx = node.Location.Location.x - point.x;
        float dy = node.Location.Location.y - point.y;
        float distance = dx * dx + dy * dy;
        if (distance < closest) {
          best = i;
          closest = distance;
        }
      }
      if (best == ~0u)
        return Failure;
      BSNavmeshEdgeLocation &edge = aRetEdges[best];
      ScopedPathingLocation retPathLoc(edge.Location, edge.pNavMeshInfo,
                                       edge.usTriangle);
      BSPathingLocation copy;
      FUN_142527f60(&aRetPath, FUN_142488de0(&copy, retPathLoc));
      break;
    }
    default:
      return Failure;
    }
    return Success;
  }
  RAYCASTPATH_RESULT
  BuildPathFromNavMeshSearchGoal(unsigned, BSScrapArray<BSPathingNode> &,
                                 BSScrapArray<BSNavmeshEdgeLocation> &);
};

// src: PC_PDB_2019 0x142524870
RAYCASTPATH_RESULT BSPathBuilder::BuildPathFromNavMeshSearchGoal(
    unsigned aiLastVirtualNodeIndex, BSScrapArray<BSPathingNode> &aRetPath,
    BSScrapArray<BSNavmeshEdgeLocation> &aRetEdges) {
  BSVirtualPathingNode &node =
      spSolution->VirtualPathingNodes[aiLastVirtualNodeIndex];
  if (aiLastVirtualNodeIndex != spSolution->VirtualPathingNodes.size - 1) {
    BSVirtualPathingNode &next =
        spSolution->VirtualPathingNodes[aiLastVirtualNodeIndex + 1];
    if (static_cast<int>(aiLastVirtualNodeIndex) <
        spSolution->iLastLoadedVirtualNodeIndex) {
      if (!(next.Location.uiClientData & 2))
        // A loaded successor without the exit flag skips the exit search.
        goto resolveGoal;
    } else if (node.IsVirtualTeleportDoorNode()) {
      // A teleport door also branches directly to goal resolution.
      goto resolveGoal;
    }
    {
      ScopedPathingLocation exitLoc;
      if (FindExitPoint(&node, &next, exitLoc)) {
        FUN_1424891f0(&node.Location, exitLoc);
        BSPathingLocation copy;
        FUN_142527f60(&aRetPath, FUN_142488de0(&copy, exitLoc));
        return Success;
      }
    }
  }
resolveGoal:
  if ((node.Location.uiClientData & 2) || spSolution->bIncompletePath) {
    FindTriangleForLocationTraversableFilter filter(
        spRequest->ActorAttributes.ucTraversalFlags, 0, DAT_142c4b1c4);
    if (!FUN_142489ab0(&node.Location, filter))
      return Failure;
    if (FUN_142489a60(&node.Location)) {
      BSPathingLocation copy;
      FUN_142527f60(&aRetPath, FUN_142488de0(&copy, node.Location));
    } else {
      FUN_1425204b0(&tracker(), DAT_143031798);
      return AppendGoalFromEdges(node, aRetPath, aRetEdges);
    }
  } else {
    FUN_1425204f0(&tracker(), DAT_1430317c0);
    return Failure;
  }
  return Success;
}
}   // namespace f4m_142524870
