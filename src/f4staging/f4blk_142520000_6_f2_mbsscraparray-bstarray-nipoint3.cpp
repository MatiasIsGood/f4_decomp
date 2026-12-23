// src/f4staging/f4blk_142520000_6_f2_mbsscraparray-bstarray-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x142526190
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_142526190 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() {
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    InitialReserve(allocator, 0, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
  }
  T *Begin() { return static_cast<T *>(data); }
};
class BSNavmesh;
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  bool GetNavMesh(BSNavmesh *&) const;
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
  ~BSPathingLocation();
  BSPathingLocation &operator=(const BSPathingLocation &);
  const BSNavmeshInfo *GetBestNavMeshInfo() const;
  bool ResolveNavMeshInfoOnly();
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
struct BSNavmeshVertex {
  NiPoint3 location;
};
template <class T, class Allocator> struct BSTArray : Allocator, BSTArrayBase {
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};
class BSNavmesh {
public:
  __forceinline void GetCenter(unsigned short index, NiPoint3 &center) const {
    const BSNavmeshTriangle &triangle = Triangles[index];
    const NiPoint3 &first = Vertices[triangle.Vertices[0]].location;
    center.x = first.x;
    center.y = first.y;
    center.z = first.z;
    const NiPoint3 &second = Vertices[triangle.Vertices[1]].location;
    center.x += second.x;
    center.y += second.y;
    center.z += second.z;
    const NiPoint3 &third = Vertices[triangle.Vertices[2]].location;
    center.x += third.x;
    center.y += third.y;
    center.z += third.z;
    center.x *= 0.333333f;
    center.y *= 0.333333f;
    center.z *= 0.333333f;
  }
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  unsigned refCount;
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  bool FindClosestOpenEdgeForLocation(const NiPoint3 &, float, unsigned short *,
                                      int *, bool);
  bool GetEdgeVertices(unsigned short, int, NiPoint3 *, NiPoint3 *);
  bool FindPortalTriangles(const BSNavmeshInfo *, BSScrapArray<int> &);
};
extern BSNavmeshInfo *FUN_1424acdf0(const BSNavmesh *);
class IPathBuilderTracker {
public:
  void Message(const char *, ...);
};
class NullPathBuilderTracker : public IPathBuilderTracker {};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance();
};
struct BSPathingActorAttributes {
  float fRadius;
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
};
class BSPathingRequest {
public:
  char startData[0x48];
  BSPathingGoal Goal;
  char restrictionsAndSearch[0xc0 - 0x88];
  BSPathingActorAttributes ActorAttributes;
  IPathBuilderTracker &GetPathBuilderTracker() const;
};
class BSPathBuilder {
  void *pathBuilderMethods;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  IPathBuilderTracker &Tracker() const {
    return spRequest
               ? spRequest->GetPathBuilderTracker()
               : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }
  bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &) throw();
};
inline NiPoint3 operator+(const NiPoint3 &a, const NiPoint3 &b) {
  return NiPoint3(a.x + b.x, a.y + b.y, a.z + b.z);
}
inline NiPoint3 operator*(const NiPoint3 &a, float scale) {
  return NiPoint3(a.x * scale, a.y * scale, a.z * scale);
}
inline float Distance(const NiPoint3 &a, const NiPoint3 &b) {
  float x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
  return sqrtf(x * x + y * y + z * z);
}
// src: PC_PDB_2019 0x142526190
bool BSPathBuilder::FindExitPoint(BSVirtualPathingNode *apCurrentNode,
                                  BSVirtualPathingNode *apNextNode,
                                  BSPathingLocation &aRetLocation) throw() {
  apCurrentNode->Location.ResolveNavMeshInfoOnly();
  BSNavmesh *pcurrentMesh = 0;
  if (!apCurrentNode->Location.GetBestNavMeshInfo()->GetNavMesh(pcurrentMesh))
    return false;
  if (apCurrentNode->Location.uiClientData & 2) {
    float radius =
        Distance(apNextNode->Location.Location,
                 apCurrentNode->Location.GetBestNavMeshInfo()->ApproxLocation) *
        2.0f;
    unsigned short usTriIndex = 0xffff;
    int iedge = -1;
    if (pcurrentMesh->FindClosestOpenEdgeForLocation(
            apNextNode->Location.Location, radius, &usTriIndex, &iedge,
            false)) {
      NiPoint3 point1, point2, center;
      pcurrentMesh->GetEdgeVertices(usTriIndex, iedge, &point1, &point2);
      pcurrentMesh->GetCenter(usTriIndex, center);
      NiPoint3 loc = (point1 + point2) * 0.45f + center * 0.1f;
      aRetLocation =
          BSPathingLocation(loc, FUN_1424acdf0(pcurrentMesh), usTriIndex);
      return true;
    }
  } else {
    unsigned nextID = apNextNode->Location.GetBestNavMeshInfo()->NavMeshID;
    IPathBuilderTracker &tracker = Tracker();
    tracker.Message("Searching through the list of Portals from navmesh %08x "
                    "to navmesh %08x",
                    pcurrentMesh->QNavmeshID(), nextID);
    BSScrapArray<int> portalTriangles;
    pcurrentMesh->FindPortalTriangles(apNextNode->Location.GetBestNavMeshInfo(),
                                      portalTriangles);
    int best = 0xffff;
    int *first = portalTriangles.Begin();
    for (unsigned i = 0; i < portalTriangles.size; ++i) {
      const int &index = first[i];

      if (spRequest->ActorAttributes.fRadius > 150.0f &&
          (pcurrentMesh->Triangles[static_cast<unsigned short>(index)]
               .ucTraversalFlags &
           1))
        continue;
      NiPoint3 center;
      pcurrentMesh->GetCenter(static_cast<unsigned short>(index), center);
      if (Distance(center, spRequest->Goal.Location.Location) < FLT_MAX)
        best = index;
    }
    if (best != 0xffff) {
      Tracker().Message("Found valid portal");
      NiPoint3 loc;
      pcurrentMesh->GetCenter(static_cast<unsigned short>(best), loc);
      aRetLocation =
          BSPathingLocation(loc, apCurrentNode->Location.GetBestNavMeshInfo(),
                            static_cast<unsigned short>(best));
      return true;
    }
  }
  return false;
}
}   // namespace f4m_142526190
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
