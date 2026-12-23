// src/f4staging/f4blk_140780000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x14078a3d0
namespace f4m_14078a3d0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &other) : x(other.x), y(other.y), z(other.z) {}
  NiPoint3 operator-(const NiPoint3 &other) const {
    NiPoint3 result;
    result.x = x - other.x;
    result.y = y - other.y;
    result.z = z - other.z;
    return result;
  }
  float XYLength() const { return sqrtf(x * x + y * y); }
};
class BSNavmesh {
public:
  struct Triangle {
    unsigned short vertices[3];
    char edgeData[10];
    unsigned flags;
    unsigned otherData;
  };
  char navmeshState[16];
  NiPoint3 *vertices;
  char vertexState[16];
  Triangle *triangles;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 location;
};
struct BSFastNavmeshEdgeHandle;
template <class Location, class Edge> class AStarNode {
public:
  void *searchState;
  Location location;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> SearchNode;
class BSPathingAvoidNodeArray;
class PathingRequestHide {
public:
  char pathState[0x98];
  BSPathingAvoidNodeArray *avoidNodes;
  char hideState[0xd0];
  float minDistance;
};
class NavMeshSearchHide {
  char searchData[0x1b0];
  PathingRequestHide &rCurrentHideRequest;
  char nodeState[0x40];
  NiPoint3 ThreatLocation;

public:
  virtual bool IsGoalNode(const SearchNode *apNode);
};
extern unsigned DAT_143745778;
extern bool FUN_1424c5100(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, NiPoint3 &);
extern float FUN_142519750(const BSPathingAvoidNodeArray *, const NiPoint3 &);

// src: PC_PDB_2019 0x14078a3d0
bool NavMeshSearchHide::IsGoalNode(const SearchNode *apNode) {
  const BSNavmesh *mesh = apNode->location.mesh;
  const BSNavmesh::Triangle &tri = mesh->triangles[apNode->location.triangle];
  if (!((tri.flags & DAT_143745778) > 0))
    return false;
  NiPoint3 nodeCenter = apNode->location.location;
  if ((ThreatLocation - nodeCenter).XYLength() <
      rCurrentHideRequest.minDistance)
    return false;
  NiPoint3 barycentricCoords;
  FUN_1424c5100(
      mesh->vertices[tri.vertices[0]], mesh->vertices[tri.vertices[1]],
      mesh->vertices[tri.vertices[2]], ThreatLocation, barycentricCoords);
  if ((barycentricCoords.x < 0 && (tri.flags & 0x20000) > 0) ||
      (barycentricCoords.z < 0 && (tri.flags & 0x10000) > 0)) {
    float cost = 0;
    if (rCurrentHideRequest.avoidNodes)
      cost = FUN_142519750(rCurrentHideRequest.avoidNodes, nodeCenter);
    return cost <= 0.0f;
  }
  return false;
}
}   // namespace f4m_14078a3d0

// @f4 0x14078a730
namespace f4m_14078a730 {
// src: PC_PDB_2019 0x14078a730

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    NiPoint3 operator-(const NiPoint3& arPoint) const { NiPoint3 result; result.x = x - arPoint.x; result.y = y - arPoint.y; result.z = z - arPoint.z; return result; }
    float operator*(const NiPoint3& arPoint) const { return x * arPoint.x + y * arPoint.y + z * arPoint.z; }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};

struct NavmeshSearchTraversalData
{
    NiPoint3 FromNodeCenter;
    NiPoint3 ToNodeCenter;
    // later fields (edge and triangle handles, triangles, cost) are not used here
};

struct NavmeshSearchHideFilter
{
    const NiPoint3& rThreatLocation;

    bool CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost);
};

bool NavmeshSearchHideFilter::CanCrossEdge(const NavmeshSearchTraversalData& arTraversalData, float& arfInOutCost)
{
    // Cost for staying close to the threat (flat distance, falls off over 512 units).
    float fDeltaX = arTraversalData.ToNodeCenter.x - rThreatLocation.x;
    float fDeltaY = arTraversalData.ToNodeCenter.y - rThreatLocation.y;
    float fNearCost = 1.0f - sqrtf(fDeltaX * fDeltaX + fDeltaY * fDeltaY) * (1.0f / 512.0f);
    if (fNearCost <= 0.0f)
    {
        fNearCost = 0.0f;
    }
    arfInOutCost += fNearCost;

    // Cost for moving toward the threat.
    NiPoint3 edgeVector = arTraversalData.ToNodeCenter - arTraversalData.FromNodeCenter;
    NiPoint3 threatVector = rThreatLocation - arTraversalData.FromNodeCenter;
    float fThreatLength = threatVector.Length();
    float fEdgeLength = edgeVector.Length();
    float fTowardCost;
    if (fThreatLength != 0.0f && fEdgeLength != 0.0f)
    {
        fTowardCost = (threatVector * edgeVector) / (fEdgeLength * fThreatLength);
    }
    else
    {
        fTowardCost = 0.0f;
    }
    if (fTowardCost <= 0.0f)
    {
        fTowardCost = 0.0f;
    }
    arfInOutCost += fTowardCost;
    return true;
}
}   // namespace f4m_14078a730

// @f4 0x14078a9e0
namespace f4m_14078a9e0 {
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
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float length2D() const { return sqrtf(x * x + y * y); }
  NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float height;
  unsigned flags;
  unsigned char traversalFlags;
};
class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  virtual unsigned GetID() const;
  volatile long refs;
  void Release() throw() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
  NiPoint3 *Vertices;
  unsigned char vertexArray[16];
  BSNavmeshTriangle *Triangles;
  __forceinline void GetCenter(unsigned short index, NiPoint3 &point) const {
    const BSNavmeshTriangle &tri = Triangles[index];
    NiPoint3 sum = Vertices[tri.Vertices[0]];
    sum += Vertices[tri.Vertices[1]];
    sum += Vertices[tri.Vertices[2]];
    point = sum * 0.333333f;
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short i)
      : mesh(m), triangle(i) {}
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &h)
      : mesh(h.mesh), triangle(h.triangle) {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  BSFastNavmeshTriLocation() {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &h, const NiPoint3 &p)
      : BSFastNavmeshTriHandle(h), position(p) {}
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Release();
  }
  void assign(T *next) {
    T *old = ptr;
    if (next != old) {
      if (next)
        _InterlockedIncrement(&next->refs);
      ptr = next;
      if (old)
        old->Release();
    }
  }
};
template <class T, class Allocator> class BSTArray;
class BSPathingLocation;
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, unsigned *);
extern void *FUN_141b0efd0(MemoryManager *, size_t, unsigned, bool);
extern void FUN_142488de0(BSPathingLocation *,
                          const BSPathingLocation &) throw();
extern void FUN_1424891c0(BSPathingLocation *) throw();
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *mesh;
  void *meshes;
  void *cell;
  unsigned short triangle;
  unsigned char flags, client;
  BSPathingLocation(const BSPathingLocation &s) throw() {
    FUN_142488de0(this, s);
  }
  ~BSPathingLocation() throw() { FUN_1424891c0(this); }
};
class BSPathingLOSGridMap {
public:
  char state[64];
  BSPathingLocation Center;
  float fRadius;
  float GetRadius() const { return fRadius; }
  NiPoint3 GetCenter() const { return Center.Location; }
};
class BSPathingLOSMap {
public:
  char storage[93];
  signed char iMinScore;
  char mapData[26];
  BSPathingLOSMap(NiPoint3, float) throw();
  static void operator delete(void *) throw();
  static void *operator new(size_t n) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, n, 0, false);
  }
};
class PathingRequestLOS {
public:
  virtual ~PathingRequestLOS() throw();
  volatile long refs;
  void Release() throw() {
    if (!_InterlockedDecrement(&refs))
      delete this;
  }
  char start[76];
  BSPathingLocation goal;
  char searchData[184];
  BSPathingLOSGridMap *grid;
};
typedef BSTSmartPointer<PathingRequestLOS, BSTSmartPointerIntrusiveRefCount>
    RequestPtr;
typedef BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> MeshPtr;
typedef BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator> NodeArray;
typedef BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;
class NavMeshSearchLOS {
public:
  char search[288];
  void *start;
  char searchState[64];
  RequestPtr spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  BSPathingLOSMap *spLOSMap;
  bool bHasGoalNode;
  BSFastNavmeshTriLocation GoalNode;
  signed char cMinLOSScore;
  void *pFirstIgnoredGoal;
  bool BuildNodePath(const RequestPtr &, const BSFastNavmeshTriLocation &,
                     NodeArray &, LinkArray &);
};
extern void *FUN_14078bc40(BSPathingLOSMap **, BSPathingLOSMap *);
extern bool FUN_14251b6d0(BSPathingLOSGridMap *, BSPathingLOSMap **);
extern void *FUN_140783ea0(NavMeshSearchLOS *, unsigned __int64,
                           const BSFastNavmeshTriLocation &, float, float);
extern bool FUN_142489a90(BSPathingLocation *) throw();
extern bool FUN_1424898f0(const BSPathingLocation *, MeshPtr &,
                          unsigned short &) throw();
extern bool FUN_14078bad0(NavMeshSearchLOS *, NodeArray &, LinkArray &,
                          bool) throw();
// src: PC_PDB_2019 0x14078a9e0
bool NavMeshSearchLOS::BuildNodePath(
    const RequestPtr &aspRequest, const BSFastNavmeshTriLocation &arStartNode,
    NodeArray &arReturnNodeArray, LinkArray &arReturnLinkArray) {
  spCurrentRequest.assign(aspRequest.ptr);
  StartNode = arStartNode;
  if (!aspRequest.ptr->grid)
    return false;
  BSPathingLOSMap *&map = spLOSMap;
  FUN_14078bc40(&map, new BSPathingLOSMap(aspRequest.ptr->grid->GetCenter(),
                                          aspRequest.ptr->grid->GetRadius()));
  FUN_14251b6d0(aspRequest.ptr->grid, &map);
  pFirstIgnoredGoal = 0;
  StartNode.mesh = arStartNode.mesh;
  StartNode.triangle = arStartNode.triangle;
  StartNode.mesh->GetCenter(StartNode.triangle, StartNode.position);
  float h =
      bHasGoalNode ? (StartNode.position - GoalNode.position).length2D() : 0.0f;
  const BSFastNavmeshTriLocation &startNode = StartNode;
  void *node =
      FUN_140783ea0(this,
                    (startNode.mesh->GetID() << 16) |
                        static_cast<unsigned __int64>(startNode.triangle),
                    startNode, 0, h);
  if (!start)
    start = node;
  MeshPtr spgoalNodeMesh;
  unsigned short usgoalNodeTri;
  bHasGoalNode = false;
  BSPathingLocation goalLoc(spCurrentRequest.ptr->goal);
  if (FUN_142489a90(&goalLoc) &&
      FUN_1424898f0(&goalLoc, spgoalNodeMesh, usgoalNodeTri)) {
    bHasGoalNode = true;
    GoalNode.mesh = spgoalNodeMesh.ptr;
    GoalNode.triangle = usgoalNodeTri;
    GoalNode.mesh->GetCenter(usgoalNodeTri, GoalNode.position);
  }
  int score = map->iMinScore + 1;
  cMinLOSScore = static_cast<signed char>(score < -1 ? score : -1);
  return FUN_14078bad0(this, arReturnNodeArray, arReturnLinkArray, false) !=
         false;
}
}   // namespace f4m_14078a9e0

// @f4 0x14078ade0
namespace f4m_14078ade0 {
struct BSNavmesh;    // src: PDB 1.10.155

// src: PDB 1.10.155
struct BSNavmeshVertex
{
    NiPoint3 Location;
};

// src: PDB 1.10.155
struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

// src: PDB 1.10.155
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

// src: PDB 1.10.155
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

// src: PDB 1.10.155
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

// src: PDB 1.10.155
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PDB 1.10.155
struct BSNavmesh
{
    void* pVtbl;                    // 0x00
    char pad08[8];                  // 0x08 BSIntrusiveRefCounted
    BSNavmeshVertexArray Vertices;    // 0x10
    BSNavmeshTriangleArray Triangles; // 0x28
};

// src: PDB 1.10.155
template <class TLocation, class TEdge>
struct AStarNode
{
    float fCost;
    float fHeuristic;
    TLocation NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

// src: PDB 1.10.155
struct NavMeshSearchLOS
{
    char pad00[0x168];                       // AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>
    void* spCurrentRequest;                  // 0x168
    BSFastNavmeshTriLocation StartNode;      // 0x170
    void* spLOSMap;                          // 0x190
    bool bHasGoalNode;                       // 0x198
    BSFastNavmeshTriLocation GoalNode;       // 0x1a0

    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                     BSNavmesh* apNavMesh, unsigned short aiTriangle) const;
};

// src: PC_PDB_2019 0x14078ade0
void NavMeshSearchLOS::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode,
                                   BSNavmesh* apNavMesh, unsigned short aiTriangle) const
{
    apNode->NodeData.pNavMesh = apNavMesh;
    apNode->NodeData.usTriangle = aiTriangle;

    const BSNavmeshVertex* pVertices = (const BSNavmeshVertex*)apNavMesh->Vertices.data;
    const BSNavmeshTriangle* pTriangles = (const BSNavmeshTriangle*)apNavMesh->Triangles.data;
    const BSNavmeshTriangle& triangle = pTriangles[aiTriangle];

    NiPoint3 vCenter = pVertices[triangle.Vertices[0]].Location;
    vCenter.x += pVertices[triangle.Vertices[1]].Location.x;
    vCenter.y += pVertices[triangle.Vertices[1]].Location.y;
    vCenter.z += pVertices[triangle.Vertices[1]].Location.z;
    vCenter.x += pVertices[triangle.Vertices[2]].Location.x;
    vCenter.y += pVertices[triangle.Vertices[2]].Location.y;
    vCenter.z += pVertices[triangle.Vertices[2]].Location.z;
    vCenter.x *= 0.333333f;
    vCenter.y *= 0.333333f;
    vCenter.z *= 0.333333f;

    NiPoint3& location = apNode->NodeData.Location;
    location.x = vCenter.x;
    location.y = vCenter.y;
    location.z = vCenter.z;

    if (bHasGoalNode)
    {
        float fDeltaX = vCenter.x - GoalNode.Location.x;
        float fDeltaY = vCenter.y - GoalNode.Location.y;
        apNode->fHeuristic = sqrtf(fDeltaY * fDeltaY + fDeltaX * fDeltaX);
    }
    else
    {
        apNode->fHeuristic = 0.0f;
    }
}
}   // namespace f4m_14078ade0
