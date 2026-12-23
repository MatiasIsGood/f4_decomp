// src/f4staging/f4blk_142520000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>

// @f4 0x142526b10
namespace f4m_142526b10 {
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
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 DAT_145c08da0, DAT_1438487e0;
class BSNavmesh;
class BSNavmeshInfo {
public:
  bool GetNavMesh(BSNavmesh *&) const throw();
};
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class P> class BSTSmartPointer {
  T *ptr;
};
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>
    CellPtr;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *,
                    unsigned short) throw();
  BSPathingLocation(const BSPathingLocation &) throw();
  const CellPtr &GetCell() const throw();
  BSPathingLocation(const NiPoint3 &, const CellPtr &) throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshEdgeVertices {
  const NiPoint3 *start, *end;
};
class BSNavmesh {
public:
  BSNavmeshEdgeVertices GetEdgeVertices(unsigned short, int) throw();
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
extern void FUN_141b10d00(BSTArrayBase *) throw(),
    FUN_141b10fc0(BSTArrayBase *) throw();
class BSScrapArrayAllocator {
public:
  void *heap, *data;
  unsigned capacity;
  void Deallocate() throw();
};
struct InfoList : BSScrapArrayAllocator, BSTArrayBase {
  InfoList() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    FUN_141b10d00(this);
  }
  ~InfoList() throw() {
    if (data) {
      Deallocate();
      size = 0;
    }
    FUN_141b10fc0(this);
  }
  const BSNavmeshInfo *const &operator[](unsigned i) const {
    return static_cast<const BSNavmeshInfo **>(data)[i];
  }
};
class IPathBuilderTracker;
class BSPathingRequest {
public:
  char settings[140];
  float fRadius;
  IPathBuilderTracker &GetPathBuilderTracker() const throw();
};
extern IPathBuilderTracker &FUN_1424c3d40() throw();
extern void FUN_1425204f0(IPathBuilderTracker *, const char *, ...) throw();
extern bool FUN_142489790(const BSPathingLocation *, InfoList &) throw();
extern bool FUN_14250ee00(const BSNavmeshInfo *, BSNavmesh *&);
extern bool FUN_1424b2d30(BSNavmesh *, const NiPoint3 &, float,
                          unsigned short *, int *, bool) throw();
extern bool FUN_1424c7680(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, NiPoint3 *) throw();
class BSPathBuilder {
  void *methods;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  bool FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &,
                           BSPathingLocation *, bool);
};
// src: PC_PDB_2019 0x142526b10
bool BSPathBuilder::FindClosestOpenEdge(BSVirtualPathingNode *apCurrentNode,
                                        const NiPoint3 &apDestLocation,
                                        BSPathingLocation *apRetPathingLocation,
                                        bool abStartingLocation) {
  NiPoint3 bestLoc(DAT_145c08da0);
  float bestDist = FLT_MAX;
  unsigned bestIndex = ~0u;
  unsigned short bestTri = 0xffff;
  BSPathingLocation tempLoc(apDestLocation, apCurrentNode->Location.GetCell());
  InfoList infos;
  FUN_142489790(&tempLoc, infos);
  for (unsigned i = 0, n = infos.size; i < n; ++i) {
    BSNavmesh *pmesh = 0;
    unsigned short usTriIndex;
    int iedge;
    if (!infos[i]->GetNavMesh(pmesh) ||
        !FUN_1424b2d30(pmesh, apDestLocation, spRequest->fRadius, &usTriIndex,
                       &iedge, abStartingLocation))
      continue;
    BSNavmeshEdgeVertices verts = pmesh->GetEdgeVertices(usTriIndex, iedge);
    const BSNavmeshTriangle &tri = pmesh->Triangles[usTriIndex];
    NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
    center += pmesh->Vertices[tri.Vertices[1]];
    center += pmesh->Vertices[tri.Vertices[2]];
    center *= 0.333333f;
    NiPoint3 loc(center);
    if (FUN_1424c7680(apDestLocation, center, *verts.start, *verts.end, &loc)) {
      NiPoint3 delta(center);
      delta -= loc;
      delta *= 0.1f;
      loc += delta;
    }
    float x = loc.x - apDestLocation.x, y = loc.y - apDestLocation.y,
          z = loc.z - apDestLocation.z;
    float dist = x * x + y * y + z * z;
    if (dist < bestDist) {
      bestLoc = loc;
      bestDist = dist;
      bestIndex = i;
      bestTri = usTriIndex;
    }
  }
  if (bestIndex != ~0u) {
    *apRetPathingLocation =
        BSPathingLocation(bestLoc, infos[bestIndex], bestTri);
    return true;
  }
  IPathBuilderTracker &tracker =
      spRequest ? spRequest->GetPathBuilderTracker() : FUN_1424c3d40();
  FUN_1425204f0(&tracker, "Could not find any open edges nearby");
  return false;
}
}   // namespace f4m_142526b10
