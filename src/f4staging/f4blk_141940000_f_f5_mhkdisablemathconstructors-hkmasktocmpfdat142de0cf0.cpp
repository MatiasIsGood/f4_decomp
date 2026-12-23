// src/f4staging/f4blk_141940000_f_f5_mhkdisablemathconstructors-hkmasktocmpfdat142de0cf0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142de0cf0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194ff60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14194ff60 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142de0cf0

extern int FUN_1416ddfb0(int, const char *, const char *, int);
class hkgpConvexHull {
public:
  hkBool isPointInside(const hkVector4f &, hkBool, float) const;
};
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source;
    hkVector4f m_position, m_normal;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    // Each link stores the opposite edge index in the low two bits.
    Triangle *neighbor(int index, unsigned &opposite) const {
      const hkUlong link = m_links[index];
      opposite = unsigned(link) & 3;
      return reinterpret_cast<Triangle *>(link & ~hkUlong(3));
    }
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned int m_index;
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    // Each pair of bits selects a vertex in cyclic order.
    int nextIndex() const { return int((hkLong(9) >> (hkLong(m_index << 1))) & 3); }
    Vertex *end() const { return m_triangle->m_vertices[nextIndex()]; }
    Vertex *apex() const {
      return m_triangle->m_vertices[(hkLong(18) >> (hkLong(m_index << 1))) & 3];
    }
    const hkVector4f &plane() const { return m_triangle->m_plane; }
    bool isMaster() const {
      const Vertex *a = start(), *b = end();
      for (int i = 0; i < 3; ++i) {
        if (a->m_position(i) < b->m_position(i))
          return true;
        if (a->m_position(i) > b->m_position(i)) {
          if (linked().m_triangle)
            return false;
          break;
        }
      }
      return true;
    }
    Edge linked() const {
      Edge other = {0, 0};
      other.m_triangle = m_triangle->neighbor(int(m_index), other.m_index);
      return other;
    }
  };
};
class hkgpMesh : public hkReferencedObject, public hkgpMeshBase {
  template <typename T> struct List {
    void *m_allocator;
    T *m_used;
    int m_numUsed;
    unsigned m_uid;
  };
  List<Vertex> m_vertices;
  List<Triangle> m_triangles;

public:
  struct SurfaceSamplingConfig {
    hkSimdFloat32 m_offset, m_edgeSamplesSpacing, m_maxCosAngle;
    unsigned int m_discardConvex, m_doVertices, m_doEdges, m_edgeCenterOnly;
  };
  static __forceinline hkSimdFloat32 sixTimesSignedVolume(
      const hkVector4f &start, const hkVector4f &end,
      const hkVector4f &apex, const hkVector4f &opposite) {
    hkMatrix3f matrix;
    matrix.getColumn<0>().setSub(end, start);
    matrix.getColumn<1>().setSub(apex, start);
    matrix.getColumn<2>().setSub(opposite, start);
    return matrix.getDeterminant();
  }
  hkgpConvexHull *getConvexHull() const;
  bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &,
                          hkVector4f &, int, bool) const;
  void generateSurfaceSamples(const SurfaceSamplingConfig &,
                              hkArray<hkVector4f> &, bool) const;
};
// src: PC_PDB_2019 0x14194ff60
void hkgpMesh::generateSurfaceSamples(const SurfaceSamplingConfig &config,
                                      hkArray<hkVector4f> &samplesOut,
                                      bool useWeight) const {
  if (useWeight) {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << "Weighted surface sampling not implemented";
    FUN_1416ddfb0(0xfac164f0, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp",
                  1992);
  }
  hkgpConvexHull *hull = getConvexHull();
  if (config.m_doVertices) {
    for (Vertex *v = m_vertices.m_used; v; v = v->m_next) {
      hkVector4f x = v->m_position;
      if (computeOffsetPoint(config.m_offset, v->m_normal, x, 8, true) &&
          (!hull || hull->isPointInside(x, false, 0.0f)))
        samplesOut.pushBack(x);
    }
  }
  if (!config.m_doEdges)
    return;
  hkVector4fComparison midpoint;
  midpoint.set(config.m_edgeCenterOnly ? hkVector4ComparisonMask::MASK_XYZW
                                      : hkVector4ComparisonMask::MASK_NONE);
  for (Triangle *face = m_triangles.m_used; face; face = face->m_next) {
    if (!face->m_plane.isNormalized<3>())
      continue;
    for (int index = 0; index < 3; ++index) {
      Edge edge = {face, unsigned(index)};
      if (!edge.isMaster())
        continue;
      const bool hasNeighbor = edge.linked().m_triangle != 0;
      hkVector4f sum = face->m_plane;
      if (hasNeighbor) {
        if (!edge.linked().plane().isNormalized<3>())
          continue;
        const hkVector4f adjacent = edge.linked().plane();
        if (adjacent.dot<3>(sum) > config.m_maxCosAngle)
          continue;
        sum.add(adjacent);
        if (config.m_discardConvex) {
          const hkVector4f start = edge.start()->m_position;
          const hkVector4f end = edge.end()->m_position;
          const hkVector4f apex = edge.apex()->m_position;
          const hkVector4f opposite = edge.linked().apex()->m_position;
          if (sixTimesSignedVolume(start, end, apex, opposite) <
              hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())
            continue;
        }
      }
      hkVector4f normal = sum;
      if (!normal.normalizeIfNotZero<3>())
        continue;
      hkSimdFloat32 length =
          edge.start()->m_position.distanceTo(edge.end()->m_position);
      hkSimdFloat32 scaled = length / config.m_edgeSamplesSpacing +
                             hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
      int count;
      scaled.storeSaturateInt32(&count);
      count += 3;
      if (count > 64)
        count = 64;
      hkSimdFloat32 step;
      step.setReciprocal(hkSimdFloat32::fromInt32(count));
      hkSimdFloat32 along;
      along.setZero();
      for (int i = 0; i <= count; ++i) {
        hkSimdFloat32 t;
        t.setSelect(midpoint, hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(),
                    along * step);
        hkVector4f x;
        x.setInterpolate(edge.start()->m_position, edge.end()->m_position, t);
        if (computeOffsetPoint(config.m_offset, normal, x, 8, true) &&
            (!hull || hull->isPointInside(x, false, 0.0f)))
          samplesOut.pushBack(x);
        if (config.m_edgeCenterOnly)
          break;
        along = along + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
      }
    }
  }
}
}   // namespace f4m_14194ff60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
