// src/f4staging/f4blk_142520000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142525640
namespace f4m_142525640 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &k) {
    x += k.x;
    y += k.y;
    z += k.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &k) {
    x -= k.x;
    y -= k.y;
    z -= k.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 DAT_145c08da0, DAT_1438487e0;
class BSNavmeshInfo;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};
class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode();
};
struct BSNavmeshEdgeLocation {
  const BSNavmeshInfo *meshInfo;
  unsigned short triangle;
  unsigned locationFlags;
  int edge;
  BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation &v)
      : meshInfo(v.meshInfo), triangle(v.triangle),
        locationFlags(v.locationFlags), edge(v.edge) {}
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  size_t capacity;
  BSTArrayBase count;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  void *methods;
  size_t references;
  NiPoint3 *Vertices;
  size_t vertexCapacity, vertexCount;
  BSNavmeshTriangle *Triangles;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
struct BSPathingSolution {
  size_t referenceCount;
  unsigned capacity;
  union {
    BSVirtualPathingNode *heap;
    unsigned char local[2 * sizeof(BSVirtualPathingNode)];
  };
  const BSVirtualPathingNode &node(unsigned i) const {
    return (capacity >> 31
                ? reinterpret_cast<const BSVirtualPathingNode *>(local)
                : heap)[i];
  }
};
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingRequest {
  void *methods;
  size_t referenceCount;
  char Start[56];
  BSPathingGoal Goal;
};
extern bool FUN_14250ee00(const BSNavmeshInfo *, BSNavmesh *&);
extern bool FUN_1424aedf0(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
extern void FUN_1424c5470(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern unsigned FUN_142527f60(void *, BSPathingLocation);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  bool CheckClosestEdgeToGoal(unsigned,
                              const BSScrapArray<BSNavmeshEdgeLocation> &,
                              BSScrapArray<BSPathingNode> &);
};

// src: PC_PDB_2019 0x142525640
bool BSPathBuilder::CheckClosestEdgeToGoal(
    unsigned aiLastVirtualNodeIndex,
    const BSScrapArray<BSNavmeshEdgeLocation> &aEndEdges,
    BSScrapArray<BSPathingNode> &aEndNodes) {
  BSNavmeshEdgeLocation newClosestEdge = aEndEdges.data[0];
  NiPoint3 vert1(DAT_145c08da0), vert2(DAT_145c08da0);
  BSNavmesh *pmesh = 0;
  if (FUN_14250ee00(newClosestEdge.meshInfo, pmesh)) {
    FUN_1424aedf0(pmesh, newClosestEdge.triangle, newClosestEdge.edge, &vert1,
                  &vert2);
    NiPoint3 goalLoc(
        spSolution->node(aiLastVirtualNodeIndex).Location.Location);
    NiPoint3 pointOnEdge(DAT_1438487e0);
    FUN_1424c5470(goalLoc, vert1, vert2, pointOnEdge);
    float dx = pointOnEdge.x - goalLoc.x;
    float dy = pointOnEdge.y - goalLoc.y;
    float radius = spRequest->Goal.fGoalRadius;
    if (!(dx * dx + dy * dy >= radius * radius) &&
        pointOnEdge.z - goalLoc.z > -64.0f &&
        !(pointOnEdge.z - goalLoc.z >= 180.0f)) {
      const BSNavmeshTriangle &tri = pmesh->Triangles[newClosestEdge.triangle];
      NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
      center += pmesh->Vertices[tri.Vertices[1]];
      center += pmesh->Vertices[tri.Vertices[2]];
      center *= 0.333333f;
      center -= pointOnEdge;
      center *= 0.1f;
      pointOnEdge += center;
      BSPathingNode *node = aEndNodes.data;
      if (node) {
        unsigned count = aEndNodes.count.size;
        if (count) {
          size_t n = count;
          do {
            node->~BSPathingNode();
            ++node;
          } while (--n);
        }
        aEndNodes.count.size = 0;
      }
      BSPathingLocation location(pointOnEdge, newClosestEdge.meshInfo,
                                 newClosestEdge.triangle);
      FUN_142527f60(&aEndNodes, location);
      return true;
    }
  }
  return false;
}
}   // namespace f4m_142525640
