// src/f4staging/f4blk_141820000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14182bdd0
namespace f4m_14182bdd0 {
// src: PC_PDB_2019 0x14182bdd0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and method names and layouts of the stand-in types below); the class is in
// a source file the Havok 2014.1.0 SDK does not ship

// src: PDB 1.10.155 (class with its nested Vertex and Plane, makePlane)
class hkgpConvexHullImpl
{
public:
    // an integer point of the hull
    struct Vertex
    {
        unsigned char unknown000[0x20];
        int m_x[3];
        unsigned char unknown02c[0x14];
    };

    // an integer plane: the normal and the offset
    struct Plane
    {
        int m_c[3];
        unsigned char unknown00c[4];
        hkInt64 m_d;
        unsigned char unknown018[8];
    };

    static bool makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p);
};

// the plane through three points; false when they are on one line
bool hkgpConvexHullImpl::makePlane(const Vertex& a, const Vertex& b, const Vertex& c, Plane& p)
{
    const int ab[3] = { b.m_x[0] - a.m_x[0], b.m_x[1] - a.m_x[1], b.m_x[2] - a.m_x[2] };
    const int ac[3] = { c.m_x[0] - a.m_x[0], c.m_x[1] - a.m_x[1], c.m_x[2] - a.m_x[2] };

    p.m_c[0] = ab[1] * ac[2] - ab[2] * ac[1];
    p.m_c[1] = ab[2] * ac[0] - ab[0] * ac[2];
    p.m_c[2] = ab[0] * ac[1] - ab[1] * ac[0];
    p.m_d = 0;

    if ((p.m_c[0] | p.m_c[1] | p.m_c[2]) != 0)
    {
        p.m_d = -(static_cast<hkInt64>(a.m_x[0]) * p.m_c[0] + static_cast<hkInt64>(a.m_x[1]) * p.m_c[1] +
                  static_cast<hkInt64>(a.m_x[2]) * p.m_c[2]);
        return true;
    }
    return false;
}
}   // namespace f4m_14182bdd0

// @f4 0x14182beb0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14182beb0 {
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
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_vertices[3];
  };
  struct TriangleIterator {
    const HullTriangle *triangle;
    TriangleIterator(const HullTriangle *t) : triangle(t) {}
    operator const void *() const { return triangle ? this : 0; }
    void operator++() { triangle = triangle->m_next; }
    const HullTriangle *operator->() const { return triangle; }
  };
  hkSimdFloat32 maxDistance(const hkArray<hkVector4f> &points,
                            hkVector4f &planeOut) const;
  char m_config[16];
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
  int m_dimensions;
};

// src: PC_PDB_2019 0x14182beb0
hkSimdFloat32 hkgpConvexHullImpl::maxDistance(const hkArray<hkVector4f> &points,
                                              hkVector4f &planeOut) const {
  hkSimdFloat32 distance;
  distance = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>();
  switch (m_dimensions) {
  case 2: {
    const HullVertex *last = m_mesh.vertices.first;
    if (!last)
      return distance;
    while (last->m_next)
      last = last->m_next;
    for (const HullVertex *current = m_mesh.vertices.first; current;
         current = current->m_next) {
      hkVector4f edge, plane;
      edge.setSub(current->m_source, last->m_source);
      plane.setCross(m_projectionPlane, edge);
      if (plane.normalizeIfNotZero<3>()) {
        plane.setW(-plane.dot<3>(last->m_source));
        for (int i = 0; i < points.getSize(); ++i) {
          hkSimdFloat32 d = plane.dot4xyz1(points[i]);
          hkVector4fComparison further = distance.less(d);
          distance.setSelect(further, d, distance);
          planeOut.setSelect(further, plane, planeOut);
        }
      }
      last = current;
    }
    break;
  }
  case 3: {
    for (TriangleIterator tri = m_mesh.triangles.first; tri; ++tri) {
      const hkVector4f &a = tri->m_vertices[0]->m_source;
      hkVector4f ab, ac, plane;
      ab.setSub(tri->m_vertices[1]->m_source, a);
      ac.setSub(tri->m_vertices[2]->m_source, a);
      plane.setCross(ab, ac);
      hkVector4f normal = plane;
      plane.setMul(normal, normal.lengthInverse<3>());
      plane.setW(-plane.dot<3>(a));
      for (int i = 0; i < points.getSize(); ++i) {
        hkSimdFloat32 d = plane.dot4xyz1(points[i]);
        hkVector4fComparison further = distance.less(d);
        distance.setSelect(further, d, distance);
        planeOut.setSelect(further, plane, planeOut);
      }
    }
    break;
  }
  }
  return distance;
}
}   // namespace f4m_14182beb0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
