// src/f4staging/f4blk_141820000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141827b00
#pragma push_macro("g_vectorfConstants")
namespace f4m_141827b00 {
#define g_vectorfConstants DAT_143828450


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
  bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &,
                float) const;
};
extern const char DAT_142dcb200[];
// src: PC_PDB_2019 0x141827b00
bool hkgpConvexHullImpl::clipLine(const hkVector4f &aIn, const hkVector4f &bIn,
                                  float &t0, float &t1, float epsilon) const {
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream message(text, sizeof(text));
    message << "No index available (" << m_uid
            << ") hkgpConvexHull::buildIndices need to be called before this "
               "operation.";
    if (hkError::messageError(0x79f9d886, text, DAT_142dcb200, 358))
      __debugbreak();
  }

  hkVector4f start = aIn;
  hkVector4f delta;
  delta.setSub(bIn, start);
  hkVector4f enter, leave, eps, negativeEps;
  enter.setZero();
  leave = hkVector4f::getConstant<HK_QUADREAL_1>();
  eps.setAll(hkSimdFloat32::fromFloat(epsilon));
  hkVector4f zero;
  zero.setZero();
  negativeEps.setSub(zero, eps);
  const int n = m_planes.getSize();
  for (int i = 0; i < n; i += 4) {
    hkVector4f x = m_planes[i], y = m_planes[(i + 1) % n],
               z = m_planes[(i + 2) % n], w = m_planes[(i + 3) % n];
    _MM_TRANSPOSE4_PS(x.m_quad, y.m_quad, z.m_quad, w.m_quad);
    hkVector4f num, den, t;
    num.setAddMul(w, x, start.getComponent<0>());
    num.addMul(y, start.getComponent<1>());
    num.addMul(z, start.getComponent<2>());
    num.setNeg<4>(num);
    den.setMul(x, delta.getComponent<0>());
    den.addMul(y, delta.getComponent<1>());
    den.addMul(z, delta.getComponent<2>());
    hkVector4fComparison in = den.less(negativeEps), out = eps.less(den);
    t.setDiv<HK_ACC_FULL, HK_DIV_SET_MAX>(num, den);

    in.setAnd(in, enter.less(t));
    out.setAnd(out, t.less(leave));
    enter.setSelect(in, t, enter);
    leave.setSelect(out, t, leave);
  }
  hkSimdFloat32 low = enter.horizontalMax<4>(), high = leave.horizontalMin<4>();
  t0 = low.getReal();
  t1 = high.getReal();
  return low.isLess(high) != 0;
}
}   // namespace f4m_141827b00
#pragma pop_macro("g_vectorfConstants")
