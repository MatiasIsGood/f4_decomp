// src/f4staging/f4blk_1408b0000_b_f4_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"

// @f4 0x1408bb3b0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408bb3b0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline float DistanceSquared(const NiPoint3 &point, const NiPoint3 &goal) {
  NiPoint3 delta = point - goal;
  return delta.Dot(delta);
}

struct BSNavmeshVertex {
  NiPoint3 Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool CanTunnel() const { return ((TriangleFlags >> 6) & 1) != 0; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

  const BSNavmeshTriangle &GetTriangle(unsigned short index) const {
    return static_cast<const BSNavmeshTriangle *>(Triangles.data)[index];
  }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *mesh, unsigned short triangle) : pNavMesh(mesh), usTriangle(triangle) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &other)
      : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
  BSFastNavmeshEdgeHandle() : BSFastNavmeshTriHandle(nullptr, 0xffff), iEdgeIndex(0xffff) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short triangle, const NiPoint3 &point)
      : BSFastNavmeshTriHandle(mesh, triangle), Location(point) {}
};
template <class T> class CombatFlagsT {
public:
  T Flags;
  CombatFlagsT(T flags = 0) : Flags(flags) {}
};
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
  float fDistance;
  unsigned short usUserData;
  unsigned char ucGoalIndex;
  CombatFlagsT<char> Flags;
  CombatNavmeshSearchNode(BSNavmesh *mesh, unsigned short triangle, const NiPoint3 &point, float distance,
                          unsigned short userData, unsigned char goalIndex, CombatFlagsT<char> flags)
      : BSFastNavmeshTriLocation(mesh, triangle, point), fDistance(distance), usUserData(userData),
        ucGoalIndex(goalIndex), Flags(flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
};
template <class A, class B> struct BSTTuple;
template <class T> class BSScrapArray;
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>> ConnectionArray;

namespace CombatMathUtilities {
class ShapeCollection {
  char ShapeArray[0x150];
};
} // namespace CombatMathUtilities
class CombatObject {
  char padObject[16];
};
class CombatPathingSearchArea : public CombatObject, public CombatMathUtilities::ShapeCollection {
public:
  bool CheckPreferredLocation(const NiPoint3 &arLocation, float afRadius) const;
};
class BSPathingSearchParameters {
public:
  float fPreferredCostFactor, fTangentSmoothingFactor;
  unsigned short uiRetryCount, uiFlags;
  bool CheckGoal() const { return (uiFlags >> 4) & 1; }
};
class BSPathingActorAttributes {
public:
  float fRadius;
  char padMovement[24];
  unsigned char ucTraversalFlags;
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  char padGoal[16];
};
class CombatPathingRequest {
public:
  char padStart[0x48];
  BSPathingGoal Goal;
  char padRestrictions[0x18];
  BSPathingSearchParameters SearchParameters;
  char padAlignment[4];
  BSPathingActorAttributes ActorAttributes;
  char padSearch[0x78];
  CombatPathingSearchArea *spSearchArea;
};
class CombatNavmeshSearch {
public:
  char padSearch[0x170];
  CombatPathingRequest *spRequest;
};
class CombatPathingSearchPolicy {
public:
  CombatNavmeshSearch *pSearch;
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};
template <class Base> class CombatPathingSearchPolicyTunnel : public Base {
public:
  float fTunnelCost;
  bool bTunneled;
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arConnectionArray);
};

struct BSTObjectArenaScrapAllocBase {
  ScrapHeap *pScrapHeap;
  BSTObjectArenaScrapAllocBase();
};
struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {};

template <> class BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> {
public:
  BSNavmesh *pPtr;
  BSNavmesh *operator->() const { return pPtr; }
};
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;

template <class T, class Allocator, unsigned Capacity> class BSTObjectArena : public Allocator {
  struct Page {
    T entries[Capacity];
    Page *next;
  };
  Page *pHead, **ppTail, *pCurr, *pAvail;
  // Both cursors advance by complete elements and stop at the page boundary.
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

public:
  BSTObjectArena()
      : pHead(nullptr), ppTail(&pHead), pCurr(nullptr), pAvail(nullptr), pCurrAddPos(nullptr),
        pCurrHeadPos(nullptr), Size(0) {}
  ~BSTObjectArena();

  struct Iterator {
    T *entry;
    Page *block;
    Iterator(T *position, Page *page) : entry(position), block(page) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const { return entry != other.entry; }
    Iterator &operator++() {
      if (++entry >= block->entries + Capacity) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };

  Iterator end() const {
    T *limit = pCurrAddPos;
    if (pCurr && limit >= pCurr->entries + Capacity && pCurr->next)
      limit = pCurr->next->entries;
    return Iterator(limit, nullptr);
  }
  Iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : Iterator(pHead ? pCurrHeadPos : nullptr, pHead);
  }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

template <class Key, class Value> class BSTScrapHashMap;
class Pathing {
public:
  virtual ~Pathing();
  virtual const BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *
  GetPotentialNavMeshInfoForLocation(const BSPathingCell &);
  virtual bool GetAllLoadedNavmeshes(NavmeshArena &arRetNavMeshes);
  virtual bool GetAllLoadedNavmeshes(BSTArray<const BSNavmeshInfo *, BSTArrayHeapAllocator> &);
  virtual bool GetAllLoadedNavmeshes(BSScrapArray<const BSNavmeshInfo *> &);
  virtual bool GetAllLoadedNavmeshes(BSTScrapHashMap<unsigned, MeshPtr> &);
};
extern Pathing *DAT_1458cd038;
extern const float DAT_142c48d68;
extern float DAT_1437248f0;
extern unsigned char DAT_145a5cfb4;

struct LocationQuery {
  unsigned short flags;
  unsigned char mode, status;
  NiPoint3 point;
  float radius;
};
struct LocationQueryRef {
  const LocationQuery *query;
};
namespace BSContainer {
enum ForEachResult : int;
}
// ForEach receives the shape array at the start of the collection and a reference to the captured query.
extern BSContainer::ForEachResult FUN_1408b1760(const CombatMathUtilities::ShapeCollection *shapes,
                                                const LocationQueryRef &functor);
// Add receives the scrap array directly, with the node and edge passed by value.
extern unsigned FUN_140854700(ConnectionArray *self, CombatNavmeshSearchNode node,
                              BSFastNavmeshEdgeHandle edge);

static inline bool Traversable(unsigned char terrain, const BSPathingActorAttributes &attrs) {
  bool canWalk = !((attrs.ucTraversalFlags >> 4) & 1);
  bool canFloat = (attrs.ucTraversalFlags >> 3) & 1;
  bool canSwim = (attrs.ucTraversalFlags >> 1) & 1;
  bool requiresWalk = terrain & 1;
  bool requiresSwim = (terrain >> 2) & 1;
  bool requiresFloat = (terrain & 0x10) != 0;
  if (requiresFloat && !canFloat)
    return false;
  if (requiresWalk && !canWalk)
    return false;
  if (requiresSwim && !canSwim && !canFloat)
    return false;
  return true;
}

static inline bool IsPreferred(const CombatPathingRequest *request, const NiPoint3 &point) {
  return request->spSearchArea &&
         request->spSearchArea->CheckPreferredLocation(point, request->ActorAttributes.fRadius);
}

template <>
// src: PC_PDB_2019 0x1408bb3b0
bool CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::GetNodeConnections(
    const SearchNode *apNode, ConnectionArray &arConnectionArray) {
  if (!bTunneled && fTunnelCost < DAT_142c48d68 &&
      apNode->NodeData.pNavMesh->GetTriangle(apNode->NodeData.usTriangle).CanTunnel()) {
    CombatPathingRequest *request = pSearch->spRequest;
    if (!(request->SearchParameters.CheckGoal() && (request->Goal.Location.uiFlags & 2u) > 0)) {
      NavmeshArena navmeshArray;
      DAT_1458cd038->GetAllLoadedNavmeshes(navmeshArray);
      for (const MeshPtr &current : navmeshArray) {
        for (unsigned short i = 0; i < current->Triangles.size; ++i) {
          const BSNavmeshTriangle &tri = current.pPtr->GetTriangle(i);
          BSNavmesh *mesh = current.pPtr;
          if (!tri.CanTunnel())
            continue;
          if (mesh == apNode->NodeData.pNavMesh && i == apNode->NodeData.usTriangle)
            continue;
          if (!Traversable(tri.ucTraversalFlags, request->ActorAttributes))
            continue;

          BSFastNavmeshTriLocation triangleLocation;
          const BSNavmeshTriangle *triangles = static_cast<const BSNavmeshTriangle *>(mesh->Triangles.data);
          const BSNavmeshVertex *vertices = static_cast<const BSNavmeshVertex *>(mesh->Vertices.data);
          triangleLocation.pNavMesh = mesh;
          unsigned short first = triangles[i].Vertices[0];
          triangleLocation.usTriangle = i;
          NiPoint3 sum = vertices[first].Location;
          sum += vertices[triangles[i].Vertices[1]].Location;
          sum += vertices[triangles[i].Vertices[2]].Location;
          sum *= 0.333333f;
          triangleLocation.Location = sum;

          if (request->SearchParameters.CheckGoal()) {
            if (DistanceSquared(sum, request->Goal.Location.Location) >= DAT_1437248f0 * DAT_1437248f0)
              continue;
          }
          if (request->spSearchArea) {
            LocationQuery q;
            q.flags = 0;
            q.mode = DAT_145a5cfb4;
            q.status = 0;
            q.point = sum;
            q.radius = request->ActorAttributes.fRadius;
            LocationQueryRef ref = {&q};
            if (FUN_1408b1760(request->spSearchArea, ref) != 1)
              continue;
          }

          BSFastNavmeshEdgeHandle edge;
          FUN_140854700(
              &arConnectionArray,
              CombatNavmeshSearchNode(mesh, i, sum, 0, 0, 0,
                                      IsPreferred(pSearch->spRequest, triangleLocation.Location) ? 4 : 0),
              edge);
        }
      }
    }
    bTunneled = true;
  }
  return false;
}
}   // namespace f4m_1408bb3b0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
