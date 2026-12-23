// src/f4staging/f4blk_141800000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141801e50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141801e50 {
#define HK_DISABLE_MATH_CONSTRUCTORS

#define g_vectorfConstants DAT_143828450

class hkcdVertex : public hkVector4f {};

extern const float DAT_142c68f04;
extern const float DAT_142cbf224;
class hkcdWingedEdge {
public:
  struct Vertex;
  struct Triangle;
  struct Edge {
    // Each edge begins on a 16-byte boundary when the triangle is restored.
    __declspec(align(16)) Vertex *m_vertex;
    Edge *m_next;
    Edge *m_neighbour;
    Triangle *m_triangle;
  };
  struct Vertex {
    hkVector4f m_position;
    hkcdVertex m_pointAinA, m_pointBinX;
    hkPadSpu<Edge *> m_referee;
  };
  struct Triangle {
    hkVector4f m_normal;
    Edge m_edge[3];
    float m_distanceToOrigin;
    enum TriangleState { Unknown, Visible, Hidden, Uncertain = 4 };
    TriangleState m_state;
    void calculateTriangleData();
    __forceinline hkResult
    calculateTriangleDataWithCheck(const hkVector4f &v1, const hkVector4f &v2,
                                   const hkVector4f &v3) {
      hkVector4f ab, bc, normal;
      ab.setSub(v1, v2);
      bc.setSub(v2, v3);
      normal.setCross(ab, bc);
      if (normal.lengthSquared<3>().isLessEqualZero())
        return HK_FAILURE;
      normal.normalize<3>();
      normal.dot<3>(v1).store<1>(&m_distanceToOrigin);
      m_normal = normal;
      return HK_SUCCESS;
    }
  };
  hkPadSpu<float> m_toleranceBorder, m_previousMinimumDistance;
  hkPadSpu<int> m_numVertices, m_numFreeTriangle, m_numTriangles;
  Vertex m_vertex[55];
  Triangle *m_freeTriangle[100];
  Triangle m_triangles[100];
  enum WingedEdgeStatus { Valid, Invalid = 2 };
  friend class hkcdConvexPenetrationUtil;

protected:
  WingedEdgeStatus findVisibleTriangles(Triangle *, const hkVector4f &,
                                        hkPadSpu<int> &, hkPadSpu<Edge *> &);
  __forceinline WingedEdgeStatus findVisibilityBoundaryEdges(
      Triangle *nearestTriangle, const hkVector4f &pointOfView,
      hkPadSpu<int> &chainLength, hkPadSpu<Edge *> &edgeChain) {
    m_toleranceBorder = 1e-7f;
    m_previousMinimumDistance = 3.40282e38f;
    hkVector4f delta;
    delta.setSub(pointOfView, nearestTriangle->m_edge[0].m_vertex->m_position);
    float d = delta.dot<3>(nearestTriangle->m_normal).getReal();
    Triangle::TriangleState state = Triangle::Visible;
    if (d > DAT_142c68f04) {
      if (!(d >= DAT_142cbf224))
        m_previousMinimumDistance = d;
    } else {
      if (d + DAT_142c68f04 > DAT_142c68f04)
        m_toleranceBorder = d + DAT_142c68f04;
      state = hkcdWingedEdge::Triangle::Hidden;
    }
    if (!(m_previousMinimumDistance > m_toleranceBorder))
      state = hkcdWingedEdge::Triangle::Uncertain;
    nearestTriangle->m_state = state;
    if (state != Triangle::Visible)
      return Invalid;
    return findVisibleTriangles(nearestTriangle, pointOfView, chainLength,
                                edgeChain);
  }
  __forceinline int numFreeTriangles() const {
    return m_numFreeTriangle + 100 - m_numTriangles;
  }
  __forceinline WingedEdgeStatus
  initializePolytopeExpansion(Triangle **newTriangles, int chainLength,
                              Edge *edgeChain, Vertex *&pointOfView) {
    Edge *edge = edgeChain;
    for (int i = 0; i < chainLength; ++i) {
      if (!edge)
        return Invalid;
      Triangle &tri = *newTriangles[i];
      Triangle &next =
          *(i + 1 < chainLength ? newTriangles[i + 1] : newTriangles[0]);
      tri.m_edge[0].m_triangle = &tri;
      tri.m_edge[1].m_triangle = &tri;
      tri.m_edge[2].m_triangle = &tri;
      tri.m_edge[0].m_next = &tri.m_edge[1];
      tri.m_edge[1].m_next = &tri.m_edge[2];
      tri.m_edge[2].m_next = &tri.m_edge[0];
      Vertex *first = edge->m_next->m_vertex;
      Vertex *second = edge->m_vertex;
      tri.m_edge[0].m_vertex = first;
      tri.m_edge[1].m_vertex = second;
      tri.m_edge[2].m_vertex = pointOfView;
      edge->m_neighbour = &tri.m_edge[0];
      tri.m_edge[0].m_neighbour = edge;
      next.m_edge[1].m_neighbour = &tri.m_edge[2];
      tri.m_edge[2].m_neighbour = &next.m_edge[1];
      if (tri.calculateTriangleDataWithCheck(
              first->m_position, second->m_position, pointOfView->m_position) ==
          HK_FAILURE)
        return Invalid;
      Vertex *vertex = edge->m_next->m_vertex;
      edge = vertex->m_referee;
      vertex->m_referee = 0;
    }
    for (int i = 0; i < m_numTriangles; ++i)
      m_triangles[i].m_state = Triangle::Unknown;
    for (int i = 0; i < m_numVertices; ++i)
      m_vertex[i].m_referee = 0;
    if (edgeChain != edge)
      return Invalid;
    return Valid;
  }
};

namespace hkcdGsk {
enum GetClosestPointStatus {
  InsufficientExpansion = 1,
  TriangleCapacity = 3,
  InvalidBoundary = 7
};
}

class hkcdConvexPenetrationUtil {
  hkTransformf m_aTb;
  hkVector4f m_epsTol;
  hkResult tryToExpandPolytope(hkcdWingedEdge &we,
                               hkcdWingedEdge::Triangle *nearestTriangle,
                               hkcdWingedEdge::Vertex *newVertex,
                               hkcdGsk::GetClosestPointStatus &failureReason);
};
// src: PC_PDB_2019 0x141801e50
hkResult hkcdConvexPenetrationUtil::tryToExpandPolytope(
    hkcdWingedEdge &we, hkcdWingedEdge::Triangle *nearestTriangle,
    hkcdWingedEdge::Vertex *newVertex,
    hkcdGsk::GetClosestPointStatus &failureReason) {
  hkMatrix3f rot;
  rot.getColumn<0>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[0].m_vertex->m_position);
  rot.getColumn<1>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[1].m_vertex->m_position);
  rot.getColumn<2>().setSub(newVertex->m_position,
                            nearestTriangle->m_edge[2].m_vertex->m_position);
  hkVector4f dot3;
  dot3._setRotatedInverseDir(rot, nearestTriangle->m_normal);
  if (dot3.less(m_epsTol).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>()) {
    failureReason = hkcdGsk::InsufficientExpansion;
    return HK_FAILURE;
  }
  hkcdWingedEdge::Triangle origNearestTriangle = *nearestTriangle;
  int origNumFreeTris = we.numFreeTriangles();
  hkPadSpu<hkcdWingedEdge::Edge *> edgeChain(0);
  hkPadSpu<int> chainLength(0);
  if (we.findVisibilityBoundaryEdges(nearestTriangle, newVertex->m_position,
                                     chainLength,
                                     edgeChain) != hkcdWingedEdge::Valid) {
    failureReason = hkcdGsk::InvalidBoundary;
    return HK_FAILURE;
  }
  int numAllocated = we.m_numTriangles;
  if (100 + we.m_numFreeTriangle - numAllocated < chainLength) {
    while (we.m_numFreeTriangle > origNumFreeTris) {
      we.m_freeTriangle[we.m_numFreeTriangle - 1]->calculateTriangleData();
      --we.m_numFreeTriangle;
    }
    *nearestTriangle = origNearestTriangle;
    failureReason = hkcdGsk::TriangleCapacity;
    return HK_FAILURE;
  }
  hkcdWingedEdge::Triangle *newTriangles[100];
  int remaining = chainLength;
  int used = 0;
  for (int i = we.m_numFreeTriangle - 1; remaining && i >= 0; --i) {
    hkcdWingedEdge::Triangle *freeTriangle = we.m_freeTriangle[i];
    --we.m_numFreeTriangle;
    newTriangles[used++] = freeTriangle;
    --remaining;
  }
  for (int i = 0; i < remaining; ++i) {
    int index = numAllocated;
    we.m_numTriangles = ++numAllocated;
    newTriangles[used++] = &we.m_triangles[index];
  }
  if (we.initializePolytopeExpansion(newTriangles, chainLength, edgeChain,
                                     newVertex) != hkcdWingedEdge::Valid) {
    failureReason = hkcdGsk::InvalidBoundary;
    return HK_FAILURE;
  }
  return HK_SUCCESS;
}
}   // namespace f4m_141801e50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
