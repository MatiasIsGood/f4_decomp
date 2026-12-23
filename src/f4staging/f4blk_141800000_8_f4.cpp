// src/f4staging/f4blk_141800000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141808880
namespace f4m_141808880 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkGeometryProcessingInternals
{
struct HashedEdgeValue
{
    int m_a;
    int m_b;
    int m_vertex;

    HashedEdgeValue() : m_a(-1), m_b(-1), m_vertex(-1) {}

    HashedEdgeValue(int a, int b) : m_a(hkMath::min2(a, b)), m_b(hkMath::max2(a, b)), m_vertex(-1) {}

    bool operator==(const HashedEdgeValue& other) const { return other.m_a == m_a && other.m_b == m_b; }

    int getHash() const { return ((m_a * 423229u) ^ (m_b * 1808033u)) & 0x7fffffff; }
};
}

class hkGeometryProcessing
{
public:
    template <typename T, typename Allocator = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        explicit __forceinline HashTable(int numBuckets) : m_numEntries(0) { setBucketsCount(numBuckets); }

        __forceinline void setBucketsCount(int numBuckets)
        {
            m_buckets.clear();
            m_numEntries = 0;
            m_buckets.setSize(numBuckets);
            for (int i = 0; i < numBuckets; ++i) {
                m_buckets[i].clear();
            }
        }

        T* find(int hash, const T& key)
        {
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            const int index = bucket.indexOf(key);
            T* result;
            if (index == -1) {
                result = 0;
            } else {
                result = &bucket[index];
            }
            return result;
        }

        __forceinline T* insert(int hash, const T& value)
        {
            ++m_numEntries;
            hkArray<T, Allocator>& bucket = m_buckets[unsigned(hash) % m_buckets.getSize()];
            bucket.expandOne() = value;
            return &bucket.back();
        }

    private:
        hkArray<hkArray<T, Allocator>, Allocator> m_buckets;
        int m_numEntries;
    };

    static void subdivideGeometry(hkGeometry& geometry);
};

extern "C" const __m128 DAT_143828570;

// src: PC_PDB_2019 0x141808880
void hkGeometryProcessing::subdivideGeometry(hkGeometry& geometry)
{
    using hkGeometryProcessingInternals::HashedEdgeValue;
    HashTable<HashedEdgeValue> edges(geometry.m_triangles.getSize());
    const int numTriangles = geometry.m_triangles.getSize();
    for (int i = 0; i < numTriangles; ++i) {
        hkGeometry::Triangle* children = geometry.m_triangles.expandBy(3);
        hkGeometry::Triangle& triangle = geometry.m_triangles[i];
        int midpoints[3] = {-1, -1, -1};
        const int vertices[3] = {triangle.m_a, triangle.m_b, triangle.m_c};
        for (int current = 0, previous = 2; current < 3; previous = current++) {
            HashedEdgeValue key(vertices[previous], vertices[current]);
            const int hash = key.getHash();
            HashedEdgeValue* edge = edges.find(hash, key);
            if (!edge) {
                key.m_vertex = geometry.m_vertices.getSize();
                hkVector4 midpoint;
                midpoint.setInterpolate(geometry.m_vertices[key.m_a], geometry.m_vertices[key.m_b],
                                        hkSimdReal::convert(DAT_143828570));
                geometry.m_vertices.pushBack(midpoint);
                edge = edges.insert(hash, key);
            }
            midpoints[previous] = edge->m_vertex;
        }
        children[0].set(vertices[0], midpoints[0], midpoints[2], triangle.m_material);
        children[1].set(vertices[1], midpoints[1], midpoints[0], triangle.m_material);
        children[2].set(vertices[2], midpoints[2], midpoints[1], triangle.m_material);
        triangle.m_a = midpoints[0];
        triangle.m_b = midpoints[1];
        triangle.m_c = midpoints[2];
    }
}
}   // namespace f4m_141808880

// @f4 0x141808fd0
namespace f4m_141808fd0 {
struct hkGeometry : hkReferencedObject {
  struct Triangle {
    int m_a, m_b, m_c, m_material;
  };
  hkArray<hkVector4f> m_vertices;
  hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex {
  Vertex *m_next, *m_prev;
  union {
    hkUlong m_uid;
    int m_index;
  };
};
struct Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  int m_index;
};
struct Edge {
  Triangle *triangle;
  int index;
  Vertex *start() const { return triangle->m_vertices[index]; }
  Vertex *end() const {
    return triangle->m_vertices[(hkLong(9) >> (2 * index)) & 3];
  }
  static int compareVertices(const Vertex *a, const Vertex *b) {
    return a->m_uid < b->m_uid ? -1 : a->m_uid > b->m_uid ? 1 : 0;
  }
  Edge nextEdge() const {
    Edge e = {triangle, (9 >> (2 * index)) & 3};
    return e;
  }
  Edge nextFace() const {
    Edge e = {triangle->m_next, 0};
    return e;
  }
  bool hasTwin() const { return (triangle->m_links[index] & ~hkUlong(3)) != 0; }
  bool isMaster() const {
    int order = compareVertices(start(), end());
    if (order < 0)
      return true;
    if (order > 0)
      return false;
    return true;
  }
};
} // namespace hkgpIndexedMeshDefinitions
template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject {
public:
  template <class Item> struct List {
    void *m_allocator;
    Item *m_first;
    int m_size;
  };
  List<V> m_vertices;
  List<T> m_triangles;
  class EdgeIterator {
    void FUN_14180ff80();

  public:
    E m_edge;
    EdgeIterator(E first) : m_edge(first) {
      if (first.triangle && !first.isMaster() && first.hasTwin())
        FUN_14180ff80();
    }
    operator const void *() const { return m_edge.triangle ? this : 0; }
    void operator++() { FUN_14180ff80(); }
  };
  EdgeIterator getEdgeIterator() const {
    E first = {m_triangles.m_first, 0};
    return EdgeIterator(first);
  }
};
class hkgpIndexedMesh
    : public hkgpAbstractMesh<
          hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
          hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> {
public:
  char m_mapsAndSets[0x50];
  hkgpIndexedMesh();
  virtual ~hkgpIndexedMesh();
  void appendFromGeometry(const hkGeometry &);
};
typedef hkgpAbstractMesh<
    hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex,
    hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
    Mesh;

// @f4-second-body 0x14180ff80
template <> void Mesh::EdgeIterator::FUN_14180ff80() {
  if (!m_edge.triangle)
    return;
  do {
    do {
      m_edge = m_edge.nextEdge();
    } while (m_edge.index && !m_edge.isMaster() && m_edge.hasTwin());
    if (m_edge.index && (m_edge.isMaster() || !m_edge.hasTwin()))
      return;
    m_edge = m_edge.nextFace();
  } while (m_edge.triangle && !m_edge.isMaster() && m_edge.hasTwin());
}

extern const hkVector4f DAT_143828470;

class hkGeometryProcessing {
public:
  static void laplacianSmoothing(hkGeometry &, int, float);
};

// src: PC_PDB_2019 0x141808fd0
void hkGeometryProcessing::laplacianSmoothing(hkGeometry &geometry,
                                              int iterations, float factor) {
  hkArray<hkVector4f> vertices;
  vertices.setSize(geometry.m_vertices.getSize(), DAT_143828470);
  hkArray<int> counts;
  counts.setSize(geometry.m_vertices.getSize(), 0);
  hkgpIndexedMesh mesh;
  mesh.appendFromGeometry(geometry);
  hkSimdFloat32 blend = hkSimdFloat32::fromFloat(factor);

  for (int n = 0; n < iterations; ++n) {
    for (Mesh::EdgeIterator it = mesh.getEdgeIterator(); it; ++it) {
      const hkgpIndexedMeshDefinitions::Edge &edge = it.m_edge;
      vertices[edge.start()->m_index].add(geometry.m_vertices[edge.end()->m_index]);
      ++counts[edge.start()->m_index];
      vertices[edge.end()->m_index].add(geometry.m_vertices[edge.start()->m_index]);
      ++counts[edge.end()->m_index];
    }

    hkArray<hkVector4f> &sums = vertices;
    hkArray<int> &neighborCounts = counts;
    hkArray<hkVector4f> &positions = geometry.m_vertices;
    for (int i = 0; i < sums.getSize(); ++i) {
      if (neighborCounts[i] > 0) {
        hkVector4f &sum = sums[i];
        hkSimdFloat32 degree;
        degree.setFromInt32(neighborCounts[i]);
        hkSimdFloat32 scale;
        scale.setReciprocal(degree);
        sum.mul(scale);
        positions[i].setInterpolate(positions[i], sums[i], blend);
        neighborCounts[i] = 0;
        sums[i].setZero();
      }
    }
  }
}
}   // namespace f4m_141808fd0
