// src/f4staging/f4blk_1424c0000_c_f2_mbsscraparray-bstarray-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424cca70
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_1424cca70 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  BSTArray(unsigned count) {
    InitialReserve(BSTArrayAllocatorFunctor<Alloc>(this), count, sizeof(T));
  }
  ~BSTArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  void Reserve(unsigned count) {
    SetAllocSize(BSTArrayAllocatorFunctor<Alloc>(this), capacity, count,
                 sizeof(T));
  }
};
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  BSScrapArray(unsigned count) : BSTArray<T, BSScrapArrayAllocator>(count) {}
};
class BSNavmesh;
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &h) {
    pNavMesh = h.pNavMesh;
    usTriangle = h.usTriangle;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdge;
};
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
  NiPoint3 Location;
};
struct BSPathSmootherPOV;
struct BSPathSmootherPOVNode {
  const BSPathSmootherPOV *pPOV;
  int eSide;
};
struct AngleSinCos {
  float fCos, fSin;
};
struct BSPathSmootherPOVLink {
  AngleSinCos ExitAngle, EntryAngle;
  BSFastNavmeshEdgeLocation ExitLocation, EntryLocation;
};
class BSPathingAvoidNodeArray {
public:
  char referenceState[0x10];
  unsigned uiSize;
};
class BSPathingRequest {
public:
  char requestData[0x98];
  BSPathingAvoidNodeArray *spAvoidNodeArray;
};
enum CREATE_ASTARNODE_RESULT { created, found, failed };
template <class N, class L> class AStarNode {
public:
  float fCost, fHeuristic;
};
template <class N, class L> struct CopyConstructNodeHelper {
  void *pPool;
  const N *pNode;
};
template <class N, class L> class AStarQueue {
public:
  void AddNode(AStarNode<N, L> *);
};
namespace BSPathManagerUtils {
bool QIsTaskletThread();
}
template <class N, class L, int K> class AStarSearch {
public:
  char searchState[16], NodePool[0x58];
  AStarQueue<N, L> Queue;
  char queueState[0x110 - 0x69];
  AStarNode<N, L> *pBestNode, *pCurrentNode, *pStartNode;
  char nodeState[0x1a8 - 0x128];
  bool bIsTaskletThread;

private:
  template <class H>
  CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(unsigned __int64, float,
                                               const H &, AStarNode<N, L> *&);

public:
  AStarNode<N, L> *BuildNodePath();
  template <class A>
  void GetPathToNode(const AStarNode<N, L> *, BSTArray<N, A> &,
                     BSTArray<L, A> &);
  AStarNode<N, L> *MakeStartNode(const N &node, float heuristic) {
    CopyConstructNodeHelper<N, L> helper = {NodePool, &node};
    AStarNode<N, L> *stored = 0;

    switch (GetOrCreateAStarNode(reinterpret_cast<unsigned __int64>(node.pPOV),
                                 0.0f, helper, stored)) {
    case created:
      stored->fHeuristic = heuristic;
      Queue.AddNode(stored);
    case found:
      return stored;
    case failed:
      return 0;
    }
    return 0;
  }
  void AddStartNode(const N &node, float heuristic) {
    AStarNode<N, L> *start = MakeStartNode(node, heuristic);
    if (!pStartNode)
      pStartNode = start;
  }
};
class BSPathSmootherPOVSearch
    : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
public:
  bool SmoothPath(const BSFastNavmeshTriLocation &,
                  const BSFastNavmeshTriLocation &) throw();

private:
  BSPathingRequest &rRequest;
  BSFastNavmeshTriLocation StartTriLocation, GoalTriLocation;
  void *rPreferredRayCast, *rRayValidator, *rNodeGenerator;
  const BSScrapArray<BSFastNavmeshTriLocation> &rTriangles;
  const BSScrapArray<BSFastNavmeshEdgeHandle> &rEdges;
  BSScrapArray<BSFastNavmeshEdgeHandle> &rBadNodes;
  BSScrapArray<BSPathSmootherPOV *> LeftPOVs, RightPOVs, AvoidNodePOVs,
      StartEdgeHelperPOVs, GoalEdgeHelperPOVs, AvoidNodeHelpers;
  BSPathSmootherPOV *pStartPov;
  void AddStartPOV();
  void AddPOVsFromTrianglePath();
  void AddGoalPOV();
  void AddPOVsFromAvoidNodes();
  void AddPOVsFromStaticAvoidNodes();
  void AddGoalPOVsForGoalsOnNavMeshEdge();
  bool AddIntersectingPOVsAsBadNodes();
  void ClearPOVList();
  void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode> &,
                          const BSScrapArray<BSPathSmootherPOVLink> &);
};
// src: PC_PDB_2019 0x1424cca70
bool BSPathSmootherPOVSearch::SmoothPath(
    const BSFastNavmeshTriLocation &arStartTriLocation,
    const BSFastNavmeshTriLocation &arGoalTriLocation) throw() {
  StartTriLocation = arStartTriLocation;
  GoalTriLocation = arGoalTriLocation;
  LeftPOVs.Reserve(rEdges.size);
  RightPOVs.Reserve(rEdges.size);
  AvoidNodePOVs.Reserve(
      rRequest.spAvoidNodeArray ? 2 * rRequest.spAvoidNodeArray->uiSize : 0);
  StartEdgeHelperPOVs.Reserve(2);
  GoalEdgeHelperPOVs.Reserve(2);
  AddStartPOV();
  AddPOVsFromTrianglePath();
  AddGoalPOV();
  AddPOVsFromAvoidNodes();
  AddPOVsFromStaticAvoidNodes();
  AddGoalPOVsForGoalsOnNavMeshEdge();
  BSPathSmootherPOVNode startNode = {pStartPov, 0};
  NiPoint3 delta = GoalTriLocation.Location - StartTriLocation.Location;
  AddStartNode(startNode, sqrtf(delta.x * delta.x + delta.y * delta.y +
                                delta.z * delta.z));
  BSScrapArray<BSPathSmootherPOVNode> Nodes(rEdges.size);
  BSScrapArray<BSPathSmootherPOVLink> Links(rEdges.size);
  bIsTaskletThread = BSPathManagerUtils::QIsTaskletThread();
  AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink> *end =
      BuildNodePath();
  bool success;
  if (end)
    success = true;
  else {
    end = pBestNode;
    success = false;
  }
  if (end && !pCurrentNode)
    GetPathToNode(end, Nodes, Links);
  if (!success)
    AddIntersectingPOVsAsBadNodes();
  if (Nodes.size >= 2)
    CreatePathingNodes(Nodes, Links);
  ClearPOVList();
  return success;
}
}   // namespace f4m_1424cca70
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
