// src/f4staging/f4blk_141950000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141955010
namespace f4m_141955010 {
namespace hkAabbUtil
{
void calcAabb(const hkVector4f* points, int count, hkAabb& bounds);
}

hkUint32 hkcdIntersectTriangleTriangle(const hkVector4f (&a)[3], const hkVector4f (&b)[3]);

struct hkgpMeshBase
{
    struct MeshVertex
    {
        unsigned char m_vertexLinks[0x20];
        hkVector4f m_position;
    };

    struct Triangle
    {
        unsigned char m_triangleLinks[0x10];
        MeshVertex* m_vertices[3];
    };
};

namespace hkgpMeshInternals
{
struct SimpleCollector : hkArray<hkgpMeshBase::Triangle*>
{
};
}

namespace hkcdDynamicTree
{
struct DynamicStoragePtr;
template <typename Storage> struct Tree;
}

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    explicit __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        T* buffer = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_data = buffer;
        m_localData = buffer;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localData == this->m_data) {
            this->clear();
        }
        hkDeallocateStack(m_localData, m_initialCapacity);
    }

private:
    T* m_localData;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
    template <int MinCapacity, typename T>
    struct Dynamic : hkLocalArray<T>
    {
        explicit __forceinline Dynamic(int capacity)
            : hkLocalArray<T>(capacity > MinCapacity ? capacity : MinCapacity)
        {
        }

        __forceinline ~Dynamic() {}
    };
}

template <template <int, typename> class StackPolicy, int StackCapacity, int Options>
struct hkcdTreeQueries
{
    template <typename Collector>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        __forceinline AabbOverlapsWithEarlyExitWrapper(const hkAabb& aabb, Collector& collector)
        {
            m_aabb = aabb;
            m_collector = &collector;
            m_continue = 1;
        }

        Collector* m_collector;
        hkBool32 m_continue;
        hkAabb m_aabb;
    };

    template <typename Tree, typename Stack, typename Visitor>
    static void unary(const Tree& tree, Stack& stack, Visitor& visitor);

    template <typename Tree, typename Collector>
    static __forceinline void aabbOverlapsWithEarlyExit(const Tree& tree, const hkAabb& aabb, Collector& collector)
    {
        AabbOverlapsWithEarlyExitWrapper<Collector> visitor(aabb, collector);
        StackPolicy<StackCapacity, hkUint64> stack(StackCapacity);
        unary(tree, stack, visitor);
    }
};

class hkgpMesh
{
public:
    void enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                   hkArray<hkgpMeshBase::Triangle*>& overlaps) const;

private:
    unsigned char m_meshBase[0x48];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>* m_trianglesTree;
};

static inline void copyPosition(const hkVector4f& source, hkVector4f& destination)
{
    const hkQuadFloat32 value = _mm_load_ps(source.getQuad().m128_f32);
    _mm_store_si128(reinterpret_cast<__m128i*>(&destination.getQuad()), _mm_castps_si128(value));
}

// src: PC_PDB_2019 0x141955010
void hkgpMesh::enumerateTriangleOverlaps(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
                                       hkArray<hkgpMeshBase::Triangle*>& overlaps) const
{
    hkVector4f query[3];
    copyPosition(a, query[0]);
    copyPosition(b, query[1]);
    copyPosition(c, query[2]);
    hkAabb bounds;
    hkgpMeshInternals::SimpleCollector candidates;
    hkAabbUtil::calcAabb(query, 3, bounds);
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsWithEarlyExit(*m_trianglesTree, bounds,
                                                                                  candidates);

    for (int i = 0; i < candidates.getSize(); ++i) {
        hkVector4f triangle[3];
        copyPosition(candidates[i]->m_vertices[0]->m_position, triangle[0]);
        copyPosition(candidates[i]->m_vertices[1]->m_position, triangle[1]);
        copyPosition(candidates[i]->m_vertices[2]->m_position, triangle[2]);
        if (hkcdIntersectTriangleTriangle(query, triangle)) {
            overlaps.pushBack(candidates[i]);
        }
    }
}
}   // namespace f4m_141955010

// @f4 0x1419552b0
namespace f4m_1419552b0 {
// hkLocalArray: an hkArray whose first buffer comes from the memory router's
// stack allocator.  // src: PDB 1.10.155
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline ~hkLocalArray()
    {
        if (m_localMemory == this->m_data)
            this->clear();
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkgpMeshInternals
{
    // Tests whether a triangle overlaps the mesh's triangle tree.
    struct TriangleOverlap
    {
        int m_found;
        hkVector4f m_vertices[3];
    };
}

// Wraps a query functor so the tree walk stops at the first hit.
template <typename Query>
struct AabbOverlapsWithEarlyExitWrapper
{
    Query* m_query;
    hkBool32 m_continue;
    hkAabb m_aabb;
};

namespace hkAabbUtil
{
    void calcAabb(const hkVector4f* vertices, int numVertices, hkAabb& aabb);
}

extern "C" void FUN_14195f1b0(const void* tree, void* stack, void* query);

class hkgpMesh
{
public:
    unsigned int checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const;

private:
    unsigned char m_baseClass[0x48];
    const void* m_trianglesTree;   // 0x48
};

// src: PC_PDB_2019 0x1419552b0
unsigned int hkgpMesh::checkTriangleOverlap(hkVector4f const& a, hkVector4f const& b, hkVector4f const& c) const
{
    hkgpMeshInternals::TriangleOverlap overlap;
    hkAabb aabb;
    AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap> query;

    overlap.m_found = 0;
    overlap.m_vertices[0] = a;
    overlap.m_vertices[1] = b;
    overlap.m_vertices[2] = c;
    hkAabbUtil::calcAabb(overlap.m_vertices, 3, aabb);

    query.m_aabb = aabb;
    query.m_query = &overlap;
    query.m_continue = 1;

    const void* trianglesTree = m_trianglesTree;

    {
        hkLocalArray<unsigned __int64> stackInstance(64);
        FUN_14195f1b0(trianglesTree, &stackInstance, &query);
    }

    return overlap.m_found;
}
}   // namespace f4m_1419552b0

// @f4 0x141955940
namespace f4m_141955940 {
namespace hkgpTopology
{
    template <typename EdgeType, typename Vertex, typename Triangle, typename Link>
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        bool isValid() const { return m_triangle != 0; }

        Link getPackedLink() const
        {
            return reinterpret_cast<Link>(reinterpret_cast<hkUlong>(m_triangle) + static_cast<hkUint32>(m_index));
        }

        bool operator==(const EdgeType& other) const
        {
            return getPackedLink() == other.getPackedLink();
        }

        EdgeType getPrev() const { return EdgeType(m_triangle, (0x12 >> (2 * m_index)) & 3); }
        EdgeType getNext() const { return EdgeType(m_triangle, (0x09 >> (2 * m_index)) & 3); }

        EdgeType getLink() const
        {
            const hkUlong link = reinterpret_cast<hkUlong>(m_triangle->m_links[m_index]);
            EdgeType result;
            result.m_index = static_cast<int>(link) & 3;
            result.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
            return result;
        }

        template <typename Policy>
        __forceinline bool applyFan(Policy& policy) const
        {
            const EdgeType start(m_triangle, m_index);
            EdgeType current(start);
            for (;;) {
                if (!policy(current)) {
                    return false;
                }
                current = current.getPrev().getLink();
                if (!current.isValid()) {
                    break;
                }
                if (current == start) {
                    return true;
                }
            }

            for (current = start.getLink().getNext(); current.isValid(); current = current.getLink().getNext()) {
                if (!policy(current)) {
                    return false;
                }
            }
            return true;
        }

        Triangle* m_triangle;
        int m_index;
    };
}

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;

    struct Edge : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : hkgpTopology::Edge<Edge, Vertex, Triangle, Triangle*>(triangle, index) {}
    };

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        Triangle* m_links[3];
        char m_planeData[0x14];
        int m_planeIndex;
    };
};

class hkgpMesh
{
public:
    struct FanEdgeCollector
    {
        bool operator()(const hkgpMeshBase::Edge& edge)
        {
            m_edges.pushBack(edge);
            return true;
        }

        __forceinline int countPlanes() const
        {
            hkPointerMap<hkUlong, int> planes;
            planes.reserve(16);
            for (int i = 0; i < m_edges.getSize(); ++i) {
                if (!planes.getWithDefault(m_edges[i].m_triangle->m_planeIndex, 0)) {
                    planes.insert(m_edges[i].m_triangle->m_planeIndex, 1);
                }
            }
            return planes.getSize();
        }

        hkInplaceArray<hkgpMeshBase::Edge, 16> m_edges;
    };

    int countFanPlanes(hkgpMeshBase::Edge edge) const;
};

// src: shared mesh symbols (reasoned from the fan collector and plane remapping)
int hkgpMesh::countFanPlanes(hkgpMeshBase::Edge edge) const
{
    FanEdgeCollector fan;
    edge.applyFan(fan);
    return fan.countPlanes();
}
}   // namespace f4m_141955940

// @f4 0x141955d50
namespace f4m_141955d50 {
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
  Edge next() const { return Edge(m_triangle, (9 >> (m_index * 2)) & 3); }
  Edge prev() const { return Edge(m_triangle, (18 >> (m_index * 2)) & 3); }
  Edge link() const {
    const hkUlong packed = m_triangle->m_links[int(m_index)];
    Edge result;
    result.m_index = unsigned(packed) & 3;
    result.m_triangle = reinterpret_cast<Triangle *>(packed & ~hkUlong(3));
    return result;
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
  hkBool checkEdgeCollapseConvex(const FanEdgeCollector& fan, Edge edge) const;
  hkBool checkEdgeCollapseConvex(Edge edge) const;
};
// src: PC_PDB_2019 0x141955d50
hkBool hkgpMesh::checkEdgeCollapseConvex(Edge edge) const {
  FanEdgeCollector fan;
    Edge start(edge.m_triangle, edge.m_index);
    Edge cursor = start;
    do {
      fan(cursor);
      cursor = cursor.prev().link();
    } while (cursor.m_triangle && cursor != start);
    if (!cursor.m_triangle) {
      cursor = start.link().next();
      while (cursor.m_triangle) {
        fan(cursor);
        cursor = cursor.link().next();
      }
    }
  return checkEdgeCollapseConvex(fan, edge);
}
}   // namespace f4m_141955d50
