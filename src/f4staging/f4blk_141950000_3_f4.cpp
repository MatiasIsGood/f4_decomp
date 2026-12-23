// src/f4staging/f4blk_141950000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1419535e0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1419535e0 {
#define g_vectorfConstants DAT_143828450

template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;

public:
  __forceinline hkLocalArray(int n) : m_initialCapacity(n) {
    this->m_data = n ? hkAllocateStack<T>(n) : 0;
    this->m_capacityAndFlags = n | this->DONT_DEALLOCATE_FLAG;
    m_localMemory = this->m_data;
  }
  __forceinline ~hkLocalArray() {
    if (m_localMemory == this->m_data)
      this->clear();
    hkDeallocateStack(m_localMemory, m_initialCapacity);
  }
};
struct hkgpMeshBase {
  struct Vertex {
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position;
  };
  struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
  };
  struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge(Triangle *tri, int index) : m_triangle(tri), m_index(index) {}
    bool isNaked() const {
      return !(m_triangle->m_links[int(m_index)] & ~hkUlong(3));
    }
    Vertex *start() const { return m_triangle->m_vertices[int(m_index)]; }
    Vertex *end() const {
      return m_triangle->m_vertices[(hkLong(9) >> (m_index << 1)) & 3];
    }
    Edge prev() const { return Edge(m_triangle, (18 >> (m_index << 1)) & 3); }
  };
};
namespace hkgpMeshInternals {
struct SimpleCollector {
  hkArray<hkgpMeshBase::Triangle *> m_triangles;
};
} // namespace hkgpMeshInternals
namespace hkcdDynamicTree {
struct DynamicStoragePtr;
template <class Storage> struct Tree {};
} // namespace hkcdDynamicTree
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> TrianglesTree;
namespace hkcdTreeQueriesStacks {
template <int N, class Value> struct Dynamic {
  hkLocalArray<Value> m_stack;
  __forceinline Dynamic() : m_stack(N) {}
  __forceinline ~Dynamic() {}
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class Stack, int N, int Options>
struct hkcdTreeQueries {
  template <class Collector> struct AabbOverlapsWithEarlyExitWrapper {
    Collector &m_query;
    int m_continue;
    hkAabb m_aabb;
  };
  template <class Tree, class StackType, class Query>
  static void unary(const Tree &, StackType &, Query &);
  template <class Tree, class Collector>
  static __forceinline void aabbOverlaps(const Tree &tree, const hkAabb &aabb,
                                         Collector &collector) {
    AabbOverlapsWithEarlyExitWrapper<Collector> query = {collector, 1, aabb};
    Stack<N, hkUlong> stack;
    unary(tree, stack, query);
  }
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
extern const char DAT_142de1190[];
extern int FUN_1416ddfb0(int, const char *, const char *, int);
class hkGeometryProcessing {
public:
  static hkSimdFloat32 squaredDistanceFromPointToLine(const hkVector4f &,
                                                      const hkVector4f &,
                                                      const hkVector4f &,
                                                      hkSimdFloat32 &);
};
template <class Item> struct MeshList {
  void *m_allocator;
  Item *m_first;
  int m_size;
};
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh : public hkReferencedObject {
protected:
  MeshList<Vertex> m_vertices;
  MeshList<Triangle> m_triangles;
};
class hkgpMesh
    : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                              hkgpMeshBase::Triangle,
                              hkContainerHeapAllocator> {
  typedef hkgpMeshBase::Triangle Triangle;
  typedef hkgpMeshBase::Edge Edge;
  typedef hkgpMeshBase::Vertex Vertex;
  const void *m_iconvexoverlap;
  void *m_trianglesTree;
  hkArray<hkVector4f> m_randSamples, m_planes;
  hkArray<Triangle *> m_planeRoots;
  void *m_convexHull;
  bool m_hasErrors, m_hasPerVertexNormals;

public:
  void rebuildTrianglesTree(float);
  Edge splitEdge(Edge, Vertex *, bool);
  void fixBindings();
  void fixTJunctions(float maxDistanceToEdgeR, bool report);
};
// src: PC_PDB_2019 0x1419535e0
void hkgpMesh::fixTJunctions(float maxDistanceToEdgeR, bool report) {
  {
    char assertBuf[512];
    hkErrStream ostr(assertBuf, sizeof(assertBuf));
    ostr << DAT_142de1190;
    FUN_1416ddfb0(0xbdc2708e, assertBuf,
                  "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2789);
  }
  hkSimdFloat32 maxDistanceToEdge =
      hkSimdFloat32::fromFloat(maxDistanceToEdgeR);
  hkSimdFloat32 maxDistanceSquared = maxDistanceToEdge * maxDistanceToEdge;
  int numFixed = 0;
  rebuildTrianglesTree(0);
  bool changed;
  do {
    changed = false;
    for (Triangle *tri = m_triangles.m_first; tri; tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        Edge e(tri, i);
        if (e.isNaked()) {
          const hkVector4f &start = e.start()->m_position;
          hkgpMeshInternals::SimpleCollector triangles;
          hkAabb bounds(start, start);
          bounds.includePoint(e.end()->m_position);
          bounds.expandBy(maxDistanceToEdge + maxDistanceToEdge);
          MeshQueries::aabbOverlaps(
              *static_cast<const TrianglesTree *>(m_trianglesTree), bounds,
              triangles);
          for (int j = 0; j < triangles.m_triangles.getSize() && !changed;
               ++j) {
            Triangle *other = triangles.m_triangles[j];
            if (other != tri) {

              for (int k = 0; k < 3; ++k) {
                Edge otherEdge(other, k);
                if (otherEdge.isNaked() || otherEdge.prev().isNaked()) {
                  Vertex *vertex = other->m_vertices[k];
                  const hkVector4f &p = vertex->m_position;
                  if (p.distanceToSquared(e.start()->m_position)
                          .isGreater(maxDistanceSquared) &&
                      p.distanceToSquared(e.end()->m_position)
                          .isGreater(maxDistanceSquared)) {
                    hkSimdFloat32 toi;
                    hkSimdFloat32 sqDistance =
                        hkGeometryProcessing::squaredDistanceFromPointToLine(
                            p, e.start()->m_position, e.end()->m_position, toi);

                    if (toi.isGreater(
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        toi.isLess(
                            hkSimdFloat32::getConstant<HK_QUADREAL_1>() -
                            hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()) &&
                        sqDistance.isLessEqual(maxDistanceSquared)) {
                      splitEdge(e, vertex, false);
                      rebuildTrianglesTree(0);
                      changed = true;
                      ++numFixed;
                      break;
                    }
                  }
                }
              }
            }
          }
        }
      }
    }
  } while (changed);
  if (report && numFixed) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << "T-Junctions fixed: " << numFixed;
      hkError::messageReport(-1, reportBuf,
                             "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 2847);
    }
    fixBindings();
    m_hasPerVertexNormals = false;
  }
}
}   // namespace f4m_1419535e0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141953b00
namespace f4m_141953b00 {
struct hkgpMeshBase {
  struct Vertex;
  struct Triangle;
  struct Edge;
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
  bool canBind(const Edge& b) const {
    return !b.m_triangle || (start() == b.m_triangle->m_vertices[(hkLong(9) >> (b.m_index*2)) & 3] &&
      m_triangle->m_vertices[(hkLong(9) >> (m_index*2)) & 3] == b.start());
  }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
  }
};
class hkgpMesh : public hkgpMeshBase {
  char m_vertexStorage[48];
  Triangle* m_triangles;
  char m_meshState[81];
  bool m_hasPerVertexNormals;
public:
  void fixBindings();
};
// src: PC_PDB_2019 0x141953b00
void hkgpMesh::fixBindings() {
  hkArray<Edge> nakedEdges;
  int numFixed = 0;
  nakedEdges.reserve(1024);
  for (Triangle* tri = m_triangles; tri; tri = tri->m_prev) {
    for (int i = 0; i < 3; ++i) {
      if (!Edge(tri,i).link().m_triangle) nakedEdges.pushBack(Edge(tri,i));
    }
  }
  int count = nakedEdges.getSize();
  for (int i = 0; i < nakedEdges.getSize(); ++i) {
    for (int j = i + 1; j < nakedEdges.getSize(); ++j) {
      Edge& a = nakedEdges[i];
      Edge& b = nakedEdges[j];
      if (a.canBind(b)) {
        a.m_triangle->m_links[int(a.m_index)] = hkUlong(b.m_triangle) + b.m_index;
        if (b.m_triangle) b.m_triangle->m_links[int(b.m_index)] = hkUlong(a.m_triangle) + a.m_index;
        nakedEdges.removeAt(j);
        ++numFixed;
        --i;
        break;
      }
    }
  }
  if (count) {
    char reportBuf[512];
    hkErrStream ostr(reportBuf, sizeof(reportBuf));
    ostr << "Naked edges found: " << count << " fixed:" << (numFixed * 2);
    hkError::messageReport(-1,reportBuf,"GeometryProcessing\\Mesh\\hkgpMesh.cpp",2881);
  }
  m_hasPerVertexNormals = false;
}
}   // namespace f4m_141953b00
