// src/f4staging/f4blk_141820000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182b5b0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182b5b0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_floatThree DAT_142db9ea0


class hkFourTransposedPointsf;
class hkGeometryProcessing {
public:
  static void buildTransposedArray(const hkArray<hkVector4f>&, hkArray<hkFourTransposedPointsf>&);
  static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>&, const hkVector4f&, hkVector4f&);
};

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
  hkSimdFloat32 getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const;
};

// src: PC_PDB_2019 0x14182b5b0
hkSimdFloat32 hkgpConvexHullImpl::getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const {
  hkVector4f negAxis, maxSv, minSv;
  negAxis.setNeg<4>(axis);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, axis, maxSv);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, negAxis, minSv);
  maxBound = axis.dot<3>(maxSv);
  minBound = axis.dot<3>(minSv);
  return maxBound - minBound;
}
}   // namespace f4m_14182b5b0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b800
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14182b800 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode_14182b800 {
    VertexNode_14182b800* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Obj_14182b800 {
    char pad[0x30];
    VertexNode_14182b800* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;

    void FUN_14182b800(const hkVector4f& dir, hkVector4f& out);
};

void Obj_14182b800::FUN_14182b800(const hkVector4f& dir, hkVector4f& out) {
    if (m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(m_numVerts);
        for (VertexNode_14182b800* n = m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(m_transposed, dir, out);
}
}   // namespace f4m_14182b800
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182bb30
namespace f4m_14182bb30 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      hkInt64 side(const HullVertex &x) const {
        return (hkInt64)m_c[0] * x.m_x[0] + (hkInt64)m_c[1] * x.m_x[1] +
               (hkInt64)m_c[2] * x.m_x[2] + m_d;
      }
      int m_index;
    } m_plane;
    int m_pid, m_index;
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
      Triangle *first;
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
  bool isPointInside(const hkVector4f &point, bool usePlanes,
                     float epsilon) const;
};

extern const hkVector4f DAT_142dcb4b0;
extern const char DAT_142dcb1b0[], DAT_142dcb200[];

// src: PC_PDB_2019 0x14182bb30
bool hkgpConvexHullImpl::isPointInside(const hkVector4f &point, bool usePlanes,
                                       float epsilon) const {
  if (!usePlanes) {
    HullVertex x;
    hkVector4f local;
    local.setSub(point, m_origin);
    local.mul(m_scale);
    hkVector4f lower;
    lower.setAll(-8192.0f);
    const bool outside =
        ((local.less(lower).getMask() |
          _mm_movemask_ps(_mm_cmplt_ps(DAT_142dcb4b0.m_quad, local.m_quad))) &
         hkVector4ComparisonMask::MASK_XYZ) != 0;
    hkVector4f clipped;
    clipped.setClamped(local, lower, DAT_142dcb4b0);
    const hkVector4f &half = hkVector4f::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f below, above, rounded;
    below.setSub(clipped, half);
    above.setAdd(clipped, half);
    rounded.setSelect(clipped.lessZero(), below, above);
    hkIntVector xi;
    xi.setConvertF32toS32(rounded);
    xi.store<3>(x.m_x);
    if (outside)
      return false;
    for (const Triangle *t = m_mesh.triangles.first; t; t = t->m_next) {
      if (t->m_plane.side(x) > 0)
        return false;
    }
  } else {
    if (!m_hasIndexing) {
      char message[512];
      hkErrStream out(message, sizeof(message));
      out << "No index available (" << m_uid << DAT_142dcb1b0;
      if (hkError::messageError(0x79f9d886, message, DAT_142dcb200, 358))
        __debugbreak();
    }
    hkSimdFloat32 tolerance;
    tolerance.setFromFloat(epsilon);
    for (int i = 0; i < m_planes.getSize(); ++i) {
      if ((m_planes[i].dot<3>(point) + m_planes[i].getComponent<3>())
              .isGreater(tolerance))
        return false;
    }
  }
  return true;
}
}   // namespace f4m_14182bb30
