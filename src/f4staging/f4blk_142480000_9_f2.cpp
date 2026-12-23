// src/f4staging/f4blk_142480000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include <intrin.h>

// @f4 0x142489490
namespace f4m_142489490 {
extern const float DAT_1438a65a8;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
struct BSNavmeshTriangle {
    unsigned short vertices[3], neighbors[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;
};
template<class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};
struct BSNavmesh {
    virtual ~BSNavmesh();
    unsigned refCount;
    NavArray<NiPoint3> vertices;
    NavArray<BSNavmeshTriangle> triangles;
};
struct NavMeshInfo {
    unsigned char infoData[64];
    const BSNavmesh* mesh;
};
struct PathingLocation {
    NiPoint3 point;
    const NavMeshInfo* meshRef;
    const void* meshes;
    const void* cell;
    unsigned short triangle;
};
bool FUN_142489490(const PathingLocation& location, float* heights) {
    heights[0] = location.point.z;
    heights[1] = location.point.z;
    if (!location.meshRef || !location.meshRef->mesh)
        return false;
    const BSNavmesh* mesh = location.meshRef->mesh;
    const unsigned short index = location.triangle;
    const BSNavmeshTriangle* triangle = index < mesh->triangles.size ? &mesh->triangles[index] : 0;
    if (!triangle)
        return false;

    const float height = triangle->height > DAT_1438a65a8 ? triangle->height : DAT_1438a65a8;
    heights[1] = height < FLT_MAX ? location.point.z + height : FLT_MAX;
    const NiPoint3 a = mesh->vertices[triangle->vertices[0]];
    const NiPoint3 b = mesh->vertices[triangle->vertices[1]];
    const NiPoint3 c = mesh->vertices[triangle->vertices[2]];
    const float area = (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
    if (fabsf(area) > 1.0e-4f) {
        const float bx = b.x - location.point.x;
        const float cx = c.x - location.point.x;
        const float by = b.y - location.point.y;
        const float cy = c.y - location.point.y;
        const float ax = a.x - location.point.x;
        const float ay = a.y - location.point.y;

        const auto clampWeight = [](float w) {
            const float value = w < 0.0f ? 0.0f : w;
            if (value > 1.0f) return 1.0f;
            return value;
        };
        float wa = (bx * cy - by * cx) / area;
        wa = clampWeight(wa);
        float wb = (cx * ay - cy * ax) / area;
        wb = clampWeight(wb);
        float wc = (ax * by - ay * bx) / area;
        wc = clampWeight(wc);

        heights[0] = (a.z * wa + b.z * wb + c.z * wc) / (wa + wb + wc);
        heights[1] = height < FLT_MAX ? heights[0] + height : FLT_MAX;
        return true;
    }
    return false;
}
}   // namespace f4m_142489490

// @f4 0x142489ab0
namespace f4m_142489ab0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  float SqrLength() const { return x * x + y * y + z * z; }
};
struct FindTriangleForLocationFilter;
class BSNavmesh {
public:
  virtual void Destroy(unsigned) throw();
  long refCount;
  unsigned short FindTriangleForLocation(const NiPoint3 &,
                                         FindTriangleForLocationFilter &) const
      throw();
  unsigned short FindTriangleForLocation(const NiPoint3 &,
                                         FindTriangleForLocationFilter &,
                                         float &) const throw();
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && !_InterlockedDecrement(&p->refCount))
      p->Destroy(1);
  }
  T *operator->() const { return ptr; }
};
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  BSNavmeshBounds() throw();
  ~BSNavmeshBounds() throw();
  bool IsPointInBounds(const NiPoint3 &) const throw();
  NiPoint3 DistanceFromPointToBounds(const NiPoint3 &) const throw();
};
struct MeshArray : BSTArrayHeapAllocator, BSTArrayBase {
  const class BSNavmeshInfo *operator[](unsigned i) const {
    return static_cast<const BSNavmeshInfo **>(data)[i];
  }
};
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
  void *pConnectedDoorsA;
  unsigned *pAdjacentMeshesA;
  MeshArray AdjacentDynamicMeshesA;
  unsigned short usConnectedDoorCount, usAdjacentMeshCount;
  float fPreferredPercent;
  BSNavmesh *pNavMesh;
  void *pBounds, *spCell;
  unsigned short usPreferredStartIndex;
  unsigned char uiFlags;
  unsigned short GetAdjacentMeshCount() const {
    return static_cast<unsigned short>(usAdjacentMeshCount +
                                       AdjacentDynamicMeshesA.size);
  }
  bool GetNavMesh(BSTSmartPointer<BSNavmesh> &) const throw();
  bool GetBounds(BSNavmeshBounds &) const throw();
};
class BSPathingCell;
struct PathingCellMethods {
  void *queries[10];
  bool (*IsAttached)(const BSPathingCell *);
};
class BSPathingCell {
public:
  PathingCellMethods *methods;
};
class BSPathingLocation {
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const MeshArray *pNavMeshes;
  BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void Select(unsigned index) {
    pNavMesh = (*pNavMeshes)[index];
    pNavMeshes = 0;
  }
  void SetReachable(unsigned value) { uiFlags = (uiFlags & ~1u) | value; }
  bool AreAllMeshesReachable() const throw();

public:
  bool
  ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter &) throw();
  bool ResolveNavMeshInfo(FindTriangleForLocationFilter &);
};
// src: PC_PDB_2019 0x142489ab0
bool BSPathingLocation::ResolveNavMeshInfo(
    FindTriangleForLocationFilter &arFilter) {
  bool resolved = false;
  if ((uiFlags & 2u) <= 0u) {
    if (pNavMesh) {
      if (usTriangle == 0xffff) {
        BSTSmartPointer<BSNavmesh> spmesh;
        if (pNavMesh->GetNavMesh(spmesh))
          usTriangle = spmesh->FindTriangleForLocation(Location, arFilter);
      }
      resolved = true;
    } else if (pNavMeshes) {
      if (spCell && spCell->methods->IsAttached(spCell)) {
        const unsigned count = pNavMeshes->size;
        unsigned best = ~0u;
        unsigned short bestTriangle = 0xffff;
        float bestDiff = FLT_MAX;
        for (unsigned i = 0; i < count && !resolved; ++i) {
          BSTSmartPointer<BSNavmesh> spmesh;
          if ((*pNavMeshes)[i]->GetNavMesh(spmesh)) {
            float fzdiff = FLT_MAX;
            unsigned short triangle =
                spmesh->FindTriangleForLocation(Location, arFilter, fzdiff);
            if (triangle != 0xffff) {
              if (fzdiff < 1.0f) {
                Select(i);
                usTriangle = triangle;
                SetReachable(true);
                resolved = true;
              } else if (fzdiff < bestDiff) {
                best = i;
                bestTriangle = triangle;
                bestDiff = fzdiff;
              }
            }
          }
        }
        if (!resolved) {
          if (best != ~0u) {
            Select(best);
            usTriangle = bestTriangle;
            SetReachable(true);
            resolved = true;
          } else {
            NiPoint3 saved = Location;
            resolved = ResolveToClosestNavmeshAndTriangle(arFilter);
            usTriangle = 0xffff;
            Location = saved;
            if (resolved)
              SetReachable(resolved);
          }
        }
      } else {
        const unsigned count = pNavMeshes->size;
        for (unsigned i = 0; i < count && !resolved; ++i) {
          const BSNavmeshInfo *info = (*pNavMeshes)[i];
          BSNavmeshBounds bounds;
          if (info->GetBounds(bounds) && bounds.IsPointInBounds(Location)) {
            Select(i);
            BSTSmartPointer<BSNavmesh> spmesh;
            if (pNavMesh->GetNavMesh(spmesh))
              usTriangle = spmesh->FindTriangleForLocation(Location, arFilter);
            SetReachable(true);
            resolved = true;
          }
        }
        if (!resolved) {
          unsigned fallback = ~0u, closest = ~0u;
          float distance = FLT_MAX;
          for (unsigned i = 0; i < pNavMeshes->size; ++i) {
            const BSNavmeshInfo *info = (*pNavMeshes)[i];
            BSNavmeshBounds bounds;
            if (info->GetBounds(bounds)) {
              NiPoint3 delta = bounds.DistanceFromPointToBounds(Location);
              float d = delta.SqrLength();
              if (d < distance) {
                distance = d;
                closest = i;
              }
            } else if ((info->usConnectedDoorCount ||
                        info->GetAdjacentMeshCount()) &&
                       !(info->uiFlags & 0x80)) {
              fallback = i;
            }
          }
          if (distance < 16384.0f) {
            Select(closest);
            usTriangle = 0xffff;
            SetReachable(true);
            resolved = true;
          } else if (fallback != ~0u) {
            Select(fallback);
            SetReachable(AreAllMeshesReachable());
            resolved = (uiFlags & 1u) != 0;
          }
        }
      }
    }
  }
  return resolved;
}
}   // namespace f4m_142489ab0
