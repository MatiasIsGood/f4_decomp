// src/f4staging/f4blk_141950000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419566e0
namespace f4m_1419566e0 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
};

struct hkgpMeshBase::Vertex {
  Vertex *m_prev;
  Vertex *m_next;
  hkVector4f m_source, m_position, m_normal, m_data;
  int m_refs, m_tag;
};
struct hkgpMeshBase::Triangle {
  Triangle *m_prev;
  Triangle *m_next;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
};
struct hkgpMeshBase::Edge {
  Triangle *m_triangle;
  unsigned m_index;

  Edge() {}

  Edge(Triangle *t, int i) : m_triangle(t), m_index(i) {}
  Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
  Vertex *end() const { return m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]; }
  Vertex *apex() const { return m_triangle->m_vertices[(hkLong(18) >> (m_index * 2)) & 3]; }
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
  template <class Collector>
  __forceinline bool applyFan(Collector &collector) const {
    Edge start(m_triangle, m_index);
    Edge cursor = start;
    do {
      if (!collector(cursor))
        return false;
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        if (!collector(cursor))
          return false;
        cursor = cursor.link().next();
      }
    }
    return true;
  }
  bool operator!=(const Edge &other) const {
    return hkUlong(m_triangle) + unsigned(m_index) !=
           hkUlong(other.m_triangle) + unsigned(other.m_index);
  }
};
class hkgpMesh : public hkgpMeshBase {
public:
  struct FanEdgeCollector {
    hkInplaceArray<Edge, 16> m_edges;
    bool operator()(const Edge &edge) {
      m_edges.pushBack(edge);
      return true;
    }
  };
  void computeQEM(Edge e);
};

// src: PC_PDB_2019 0x1419566e0
void hkgpMesh::computeQEM(Edge e) {
  hkSimdFloat32 area, error;
  error.setZero();
  area.setZero();
  FanEdgeCollector fan;
  e.applyFan(fan);
  const auto& edges = fan.m_edges;
  for (int i = 0; i < edges.getSize(); ++i) {
    Edge edge = edges[i];
    const Triangle &tri = *edge.m_triangle;
    hkVector4f a, b, normal;
    a.setSub(tri.m_vertices[1]->m_position, tri.m_vertices[0]->m_position);
    b.setSub(tri.m_vertices[2]->m_position, tri.m_vertices[0]->m_position);
    normal.setCross(a, b);
    area.add(normal.length<3>());
    const hkUlong packed = tri.m_links[int(edge.m_index)];
    if (packed >> 2) {
      const hkVector4f pivot = edge.start()->m_position;
      const hkVector4f coords[2] = {edge.end()->m_position, edge.apex()->m_position};
      hkMatrix3f matrix;
      const Edge neighbor = edge.link();
      const hkVector4f oppositePosition = neighbor.apex()->m_position;
      matrix.getColumn(0).setSub(coords[0], pivot);
      matrix.getColumn(1).setSub(coords[1], pivot);
      matrix.getColumn(2).setSub(oppositePosition, pivot);
      const hkSimdFloat32 vol = hkMatrix3f(matrix).getDeterminant();
      error.addMul(vol, vol);
    }
  }
  e.start()->m_data.setComponent<0>(error / area);
}
}   // namespace f4m_1419566e0
