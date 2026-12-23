// src/f4staging/f4blk_142510000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <float.h>
#include <stddef.h>

// @f4 0x1425106e0
namespace f4m_1425106e0 {
extern bool FUN_1424c6560(const NiPoint3 &aTriVert1Loc, const NiPoint3 &aTriVert2Loc, const NiPoint3 &aTriVert3Loc,
                          const NiPoint3 &aLocation, float &afZDiff, float afMaxZdistAbove, float afMaxZdistBelow);

// src: PC_PDB_2019 BSNavmeshBounds
class BSNavmeshBounds {
public:
  struct NavMeshBoundsTriangle {
    unsigned short indices[3];
  };
  NiPoint3 BoundingBoxMin, BoundingBoxMax;
  NavMeshBoundsTriangle *pTriangles;
  NiPoint3 *pVertices;
  unsigned short uiNumTriangles, uiNumVertices;
  bool IsPointInBounds(const NiPoint3 &aPoint) const;
};

// src: PC_PDB_2019 0x1425106e0
bool BSNavmeshBounds::IsPointInBounds(const NiPoint3 &aPoint) const {
  bool bResult = true;
  if (aPoint.x < BoundingBoxMin.x || aPoint.x > BoundingBoxMax.x || aPoint.y < BoundingBoxMin.y ||
      aPoint.y > BoundingBoxMax.y || aPoint.z < BoundingBoxMin.z - 64.0f ||
      aPoint.z > BoundingBoxMax.z + 180.0f) {
    bResult = false;
  } else if (pVertices) {
    float zdiff;
    bResult = false;
    for (unsigned int i = 0; i < uiNumTriangles && !bResult; ++i) {
      const NavMeshBoundsTriangle &tri = pTriangles[i];
      const NiPoint3 &v1 = pVertices[tri.indices[0]];
      const NiPoint3 &v2 = pVertices[tri.indices[1]];
      const NiPoint3 &v3 = pVertices[tri.indices[2]];
      bResult = FUN_1424c6560(v1, v2, v3, aPoint, zdiff, 180.0f, 64.0f);
    }
  }
  return bResult;
}
}   // namespace f4m_1425106e0

// @f4 0x142510820
namespace f4m_142510820 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    return NiPoint3(x - p.x, y - p.y, z - p.z);
  }
  float squared() const { return x * x + y * y + z * z; }
};
extern const NiPoint3 DAT_1438487e0, DAT_145c08da0;
extern bool FUN_1424c6560(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          const NiPoint3 &, float &, float, float);
extern void FUN_1424c5470(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
struct Triangle {
  unsigned short index[3];
};
struct Bounds {
  NiPoint3 low, high;
  const Triangle *triangles;
  const NiPoint3 *vertices;
  unsigned short count;
  NiPoint3 FUN_142510820(const NiPoint3 &point) const;
};
NiPoint3 Bounds::FUN_142510820(const NiPoint3 &point) const {
  if (vertices) {
    NiPoint3 nearest;
    float distance = FLT_MAX;
    for (unsigned i = 0; i < count; ++i) {
      const Triangle &tri = triangles[i];
      NiPoint3 corners[3] = {vertices[tri.index[0]], vertices[tri.index[1]],
                             vertices[tri.index[2]]};
      float dz;
      float height = high.z - low.z;
      if (FUN_1424c6560(corners[0], corners[1], corners[2], point, dz, height,
                        height))
        return NiPoint3(0, 0, dz);
      for (int j = 0; j < 3; ++j) {
        NiPoint3 candidate = DAT_1438487e0;
        int next = j + 1;
        if (next == 3)
          next = 0;
        FUN_1424c5470(point, corners[j], corners[next], candidate);
        float d = (point - candidate).squared();
        if (d < distance) {
          nearest = candidate;
          distance = d;
        }
      }
    }
    return nearest - point;
  }
  if (point.x >= low.x && point.x <= high.x && point.y >= low.y &&
      point.y <= high.y && point.z >= low.z && point.z <= high.z)
    return DAT_145c08da0;
  NiPoint3 result;
  if (point.x > high.x)
    result.x = point.x - high.x;
  else if (point.x < low.x)
    result.x = point.x - low.x;
  else
    result.x = 0.f;
  if (point.y > high.y)
    result.y = point.y - high.y;
  else if (point.y < low.y)
    result.y = point.y - low.y;
  else
    result.y = 0.f;
  if (point.z > high.z)
    result.z = point.z - high.z;
  else if (point.z < low.z)
    result.z = point.z - low.z;
  else
    result.z = 0.f;
  return result;
}
}   // namespace f4m_142510820
