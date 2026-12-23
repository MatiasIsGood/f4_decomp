// src/f4staging/f4blk_140780000_1_f5_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <math.h>
#include <new>

// @f4 0x140781120
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140781120 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshVertex {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriHandle;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  static bool GetMatchingTri(const BSFastNavmeshEdgeHandle &arThisEdge,
                             BSFastNavmeshTriHandle &arRetOtherTri);
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  BSNavmeshTriangle &Triangle(unsigned index) {
    return static_cast<BSNavmeshTriangle *>(Triangles.data)[index];
  }
  const NiPoint3 &Vertex(unsigned index) const {
    return static_cast<const BSNavmeshVertex *>(Vertices.data)[index].Location;
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short i)
      : pNavMesh(m), usTriangle(i) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &h)
      : pNavMesh(h.pNavMesh), usTriangle(h.usTriangle) {}
  bool operator==(const BSFastNavmeshTriHandle &h) const {
    return pNavMesh == h.pNavMesh && usTriangle == h.usTriangle;
  }
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
  BSFastNavmeshEdgeHandle &operator=(const BSFastNavmeshEdgeHandle &e) {
    pNavMesh = e.pNavMesh;
    usTriangle = e.usTriangle;
    iEdgeIndex = e.iEdgeIndex;
    return *this;
  }
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &h, const NiPoint3 &p)
      : BSFastNavmeshTriHandle(h), Location(p) {}
};
struct NavmeshSearchTraversalData {
  NiPoint3 FromNodeCenter, ToNodeCenter;
  BSFastNavmeshEdgeHandle hFromTriAndEdge;
  BSFastNavmeshTriHandle hToTri;
  BSNavmeshTriangle *pFromTriangle, *pToTriangle;
  float fCostUpToFromNode;
};
template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  void unlink() {
    if (ppPrevNode)
      *ppPrevNode = pNextNode;
    if (pNextNode)
      pNextNode->ppPrevNode = ppPrevNode;
    ppPrevNode = 0;
    pNextNode = 0;
  }
  AStarNode()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;
template <class T, int N> class BSTSmallArray;
typedef BSTSmallArray<Node *, 3> Connections;
namespace BSRandom {
unsigned UnsignedInt(unsigned aMax);
}
class NavmeshSearchClosePointFilters {
public:
  bool CanCrossEdge(const NavmeshSearchTraversalData &arTraversalData,
                    float &arfInOutCost);
};
// The small array passes its base at the same address and takes the node
// pointer by reference.
extern unsigned FUN_140783b10(Connections *, Node *const &);

struct BSTObjectArenaHeapAlloc;
template <class T, class Allocator, unsigned N> class BSTObjectArena {
  void *Reserve();
  struct Page;
  Page *pHead, **ppTail, *pCurr, *pAvail;
  char *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;

public:
  T *Create() { return new (Reserve()) T; }
};
template <class Data, class Link, int N> class AStarNodeHeap {
public:
  BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, N> Arena;
  AStarNode<Data, Link> *AllocateNode() { return Arena.Create(); }
};
template <class Data, class Link> struct DefaultConstructNodeHelper {
  typedef AStarNodeHeap<Data, Link, 512> Heap;
  Heap &rHeap;
  explicit DefaultConstructNodeHelper(Heap &arHeap) : rHeap(arHeap) {}
  AStarNode<Data, Link> *Create() const { return rHeap.AllocateNode(); }
};
struct NodeIndex;
// The insertion passes the map policy and the addresses of both stack slots.
extern bool FUN_1407854d0(NodeIndex *self, const unsigned __int64 &arKey,
                          Node *const &arValue);
struct NodeIndex {
  struct Entry {
    unsigned __int64 key;
    Node *value;
  };
  struct Page {
    Entry entries[84];
    Page *children[85];
    unsigned count;
  };
  unsigned uiActiveEntry, uiAllocatedSize;
  Page *root, *pAvailNodes;
  bool Find(unsigned __int64 k, Node *&out) const {
    for (Page *page = root; page;) {
      const unsigned count = page->count;
      unsigned low = 0, high = count;
      while (low < high) {
        unsigned mid = (low + high) / 2;
        if (k <= page->entries[mid].key)
          high = mid;
        else
          low = mid + 1;
      }
      if (high < count && page->entries[high].key == k) {
        out = page->entries[high].value;
        return true;
      }
      page = page->children[high];
    }
    return false;
  }
};

class AStarSearchBase : public BSIntrusiveRefCounted {};
template <class Data, class Link, int N>
class AStarSearch : public AStarSearchBase {
protected:
  virtual ~AStarSearch();
  AStarNodeHeap<Data, Link, 512> NodeHeap;
  struct NodeMap {
    char traits[8];
    NodeIndex policy;
  } AStarNodeMap;
  char searchData[0x168 - 0x68];
  enum NodeResult { Created, Improved, Unchanged };
  template <class Helper>
  __forceinline NodeResult
  GetOrCreateAStarNode(unsigned __int64 key, float cost, const Helper &arHelper,
                       Node *&pnode) {
    NodeIndex &index = AStarNodeMap.policy;
    if (index.Find(key, pnode)) {
      if (cost >= pnode->fCost)
        return Unchanged;
      pnode->unlink();
      pnode->fCost = cost;
      return Improved;
    }
    pnode = arHelper.Create();
    pnode->iKey = key;
    pnode->fCost = cost;
    FUN_1407854d0(&index, key, pnode);
    return Created;
  }
  __forceinline NodeResult GetOrCreateAStarNode(unsigned __int64 aiKey,
                                                float afCost,
                                                Node *&arpRetNode) {
    DefaultConstructNodeHelper<Data, Link> constructNodeHelper(NodeHeap);
    return GetOrCreateAStarNode(aiKey, afCost, constructNodeHelper, arpRetNode);
  }
};
class PathingRequestClosePoint;
class NavMeshSearchClosePoint
    : public AStarSearch<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle, 3> {
public:
  virtual bool GetNodeConnections(const Node *, Connections &);
  void SetNodeData(Node *apNode, const BSFastNavmeshTriLocation &arTriLocation,
                   const BSNavmeshTriangle *apTriangle) const;
  PathingRequestClosePoint *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  float fMinDistance;
  NiPoint3 Origin, Result, AvoidNodeCenter;
  float fDistanceUpperBound;
  NavmeshSearchClosePointFilters *pFilters;
  bool bAllowWater;
};
// src: PC_PDB_2019 0x140781120
bool NavMeshSearchClosePoint::GetNodeConnections(const Node *apNode,
                                                 Connections &arRetNodes) {
  NavmeshSearchTraversalData traversalData;
  traversalData.hFromTriAndEdge.pNavMesh = apNode->NodeData.pNavMesh;
  traversalData.hFromTriAndEdge.usTriangle = apNode->NodeData.usTriangle;
  traversalData.pFromTriangle =
      &apNode->NodeData.pNavMesh->Triangle(apNode->NodeData.usTriangle);
  traversalData.FromNodeCenter = apNode->NodeData.Location;
  traversalData.fCostUpToFromNode = apNode->fCost;
  BSFastNavmeshTriHandle parent =
      apNode->pParentAStarNode ? static_cast<const BSFastNavmeshTriHandle &>(
                                     apNode->pParentAStarNode->NodeData)
                               : BSFastNavmeshTriHandle(0, 0xffff);
  int permutation = BSRandom::UnsignedInt(~0u) % 6;
  int step = (permutation & 1) + 1;
  int edge = permutation / 2;
  for (int i = 0; i < 3; ++i, edge = (edge + step) % 3) {
    traversalData.hFromTriAndEdge.iEdgeIndex = edge;
    if (!BSNavmesh::GetMatchingTri(traversalData.hFromTriAndEdge,
                                   traversalData.hToTri) ||
        parent == traversalData.hToTri)
      continue;
    BSNavmesh *mesh = traversalData.hToTri.pNavMesh;
    unsigned tri = traversalData.hToTri.usTriangle;
    traversalData.pToTriangle = &mesh->Triangle(tri);
    const BSNavmeshTriangle &t = mesh->Triangle(tri);
    NiPoint3 sum = mesh->Vertex(t.Vertices[0]);
    sum += mesh->Vertex(t.Vertices[1]);
    sum += mesh->Vertex(t.Vertices[2]);
    traversalData.ToNodeCenter = sum * 0.333333f;
    if (!pFilters || !traversalData.pToTriangle || !traversalData.pFromTriangle)
      continue;
    float dx = traversalData.ToNodeCenter.x - traversalData.FromNodeCenter.x,
          dy = traversalData.ToNodeCenter.y - traversalData.FromNodeCenter.y;
    float fcost = sqrtf(dx * dx + dy * dy);
    if (!pFilters->CanCrossEdge(traversalData, fcost))
      continue;
    fcost += apNode->fCost;
    Node *pnode = 0;
    unsigned key = (traversalData.hToTri.pNavMesh->GetID() << 16) |
                   traversalData.hToTri.usTriangle;
    switch (GetOrCreateAStarNode(key, fcost, pnode)) {
    case Created:
      SetNodeData(pnode,
                  BSFastNavmeshTriLocation(traversalData.hToTri,
                                           traversalData.ToNodeCenter),
                  traversalData.pToTriangle);
    case Improved:
      pnode->ParentLink = traversalData.hFromTriAndEdge;
      FUN_140783b10(&arRetNodes, pnode);
      break;
    case Unchanged:
      break;
    }
  }
  return true;
}
}   // namespace f4m_140781120
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
