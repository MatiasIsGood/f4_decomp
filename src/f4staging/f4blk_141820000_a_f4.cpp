// src/f4staging/f4blk_141820000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182a7b0
namespace f4m_14182a7b0 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getEdgeLengths() const;
};
// src: PC_PDB_2019 0x14182a7b0
hkSimdFloat32 hkgpConvexHullImpl::getEdgeLengths() const {
  hkSimdFloat32 length;
  length.setZero();
  switch (m_dimensions) {
  case 1: {
    const HullVertex *v = m_mesh.vertices.first;
    hkVector4f delta;
    delta.setSub(v->m_source, v->m_next->m_source);
    length = delta.length<3>();
    break;
  }
  case 2: {
    hkArray<hkVector4f> vertices;
    hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
    for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
      *out++ = v->m_source;
    for (int j = vertices.getSize() - 1, i = 0; i < vertices.getSize();
         j = i++) {
      const hkVector4f &current = vertices[i];
      hkVector4f delta;
      delta.setSub(vertices[j], current);
      length.add(delta.length<3>());
    }
    break;
  }
  case 3:
    for (const HullTriangle *tri = m_mesh.triangles.first; tri;
         tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        const hkUlong &link = tri->m_links[i];
        const HullVertex *start = tri->m_vertices[i];
        // The two-bit fields of 9 give the next vertex in cyclic order.
        const HullVertex *end = tri->m_vertices[(hkLong(9) >> ((i & 255) * 2)) & 3];

        bool reverse = false;
        for (int axis = 0; axis < 3; ++axis) {
          if (start->m_x[axis] < end->m_x[axis])
            break;
          if (start->m_x[axis] > end->m_x[axis]) {
            reverse = true;
            break;
          }
        }
        // Count a shared edge once and omit edges internal to a plane.
        if (reverse && (link & ~hkUlong(3)))
          continue;
        if (tri->m_plane.m_index != -1 &&
            tri->m_plane.m_index ==
                reinterpret_cast<const HullTriangle *>(link & ~hkUlong(3))
                    ->m_plane.m_index)
          continue;

        length.add(start->m_source.distanceTo(end->m_source));
      }
    }
  }
  return length;
}
}   // namespace f4m_14182a7b0

// @f4 0x14182ab70
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182ab70 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
  hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &,
                                     hkTransformf &) const;
  hkSimdFloat32 getSpan(const hkVector4f &axis, hkSimdFloat32 &minBound,
                        hkSimdFloat32 &maxBound) const;
};

extern const char DAT_142dcb1b0[], DAT_142dcb200[];
// src: PC_PDB_2019 0x14182ab70
void hkgpConvexHullImpl::getOrientedBoundingBox(
    hkVector4f &halfExtents, hkTransformf &worldTransform) const {
  if (m_dimensions < 3) {
    getOrientedRectangle(m_projectionPlane, halfExtents, worldTransform);
    return;
  }
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No index available (" << m_uid << DAT_142dcb1b0;
    if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
      __debugbreak();
  }
  hkSimdFloat32 bestDepth = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestVolume = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < m_planes.getSize(); ++i) {
    hkSimdFloat32 dBounds[2];
    const hkSimdFloat32 depth = getSpan(m_planes[i], dBounds[0], dBounds[1]);
    if (depth < bestDepth) {
      const hkSimdFloat32 newDepth = depth;
      hkVector4f extents;
      hkTransformf xform;
      hkSimdFloat32 area = getOrientedRectangle(m_planes[i], extents, xform);
      hkSimdFloat32 volume = area * (dBounds[1] - dBounds[0]);
      if (volume < bestVolume) {
        bestVolume = volume;
        bestDepth = newDepth;
        halfExtents = extents;
        halfExtents.setComponent<2>(newDepth);
        worldTransform = xform;
      }
    }
  }
  hkSimdFloat32 halfDepth = halfExtents.getComponent<2>() *
                            hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  halfExtents.setComponent<2>(halfDepth);
  worldTransform.getTranslation().addMul(
      -halfDepth, worldTransform.getRotation().getColumn<2>());
}
}   // namespace f4m_14182ab70
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
