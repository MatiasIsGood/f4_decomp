// src/f4staging/f4blk_141940000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194c850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14194c850 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

extern void* FUN_1419661e0(void* self);
extern void* FUN_1419660a0(void* self);

namespace hkgpMeshBase
{
template <class T> struct Pool
{
    T m_storage[32];
    T* m_free;
    Pool *m_next, *m_previous;
    int m_count;
};

struct Vertex;
struct VertexData
{
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position, m_normal, m_data;
    int m_refs, m_tag;
    void init() { m_refs = m_tag = -1; }
};

struct Vertex : VertexData
{
    Pool<Vertex>* m_pool;
    static Pool<Vertex>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Vertex>*>(FUN_1419661e0(allocator));
    }
};

struct Triangle
{
    Triangle *m_next, *m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_winding, m_flags, m_material;
    hkUlong m_userData;
    hkUlong m_tag;
    Pool<Triangle>* m_pool;
    void init() {}

    static Pool<Triangle>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Triangle>*>(FUN_1419660a0(allocator));
    }
};

template <class T> struct List
{
    Pool<T>* m_pool;
    T* m_first;
    int m_size;

    __forceinline T* allocate()
    {
        Pool<T>* pool = m_pool;
        if (!pool || !pool->m_free)
            pool = T::allocateNewPool(this);
        if (pool)
        {
            T* item = pool->m_free;
            pool->m_free = item->m_next;
            item->m_pool = pool;
            ++pool->m_count;
            item->init();
            item->m_prev = 0;
            item->m_next = m_first;
            if (m_first)
                m_first->m_prev = item;
            ++m_size;
            m_first = item;
            return item;
        }
        return 0;
    }
};

struct Edge
{
    Triangle* m_triangle;
    unsigned m_index;

    Edge(Triangle* t = 0, int i = 0) : m_triangle(t), m_index(i) {}
    hkUlong encoded() const { return hkUlong(m_triangle) + m_index; }
    void bind(const Edge& other) const
    {
        m_triangle->m_links[int(m_index)] = other.encoded();
        if (other.m_triangle)
            other.m_triangle->m_links[int(other.m_index)] = encoded();
    }
    static const Edge& null();
};
}

using namespace hkgpMeshBase;
extern unsigned DAT_145b07e70;
extern Edge DAT_145b07e60;

__forceinline const Edge& Edge::null()
{
    if (!(DAT_145b07e70 & 1))
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh : public hkReferencedObject
{
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;

  public:
    void invalidateConvexHull();
    void appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip);
};

extern void FUN_141951440(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);
extern void FUN_141951450(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);

struct EdgeRecord
{
    Vertex *m_a, *m_b;
    Edge m_edge;
    int m_count;

    EdgeRecord(Vertex* a = 0, Vertex* b = 0) : m_a(a), m_b(b), m_count(0) {}

    bool operator==(const EdgeRecord& other) const
    {
        return (other.m_a == m_a && other.m_b == m_b) || (other.m_a == m_b && other.m_b == m_a);
    }

    unsigned hash() const
    {
        int a = int(hkUlong(m_a)), b = int(hkUlong(m_b));
        if (a > b)
        {
            int temp = a;
            a = b;
            b = temp;
        }
        return int((a * 0x2b743e5u) ^ (b * 0x5b23451u)) % 0x54e9d7;
    }
};

struct EdgeTable
{
    typedef hkArray<EdgeRecord> Bucket;
    hkArray<Bucket> m_buckets;
    int m_size;
    EdgeTable() : m_size(0) {}
    __forceinline void reset(int capacity)
    {
        m_buckets.clear();
        m_size = 0;
        m_buckets.setSize(capacity);
        for (int i = 0; i < capacity; ++i)
            m_buckets[i].clear();
    }
    EdgeRecord* find(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        int i = bucket.indexOf(key);
        return i == -1 ? 0 : &bucket[i];
    }
    EdgeRecord* insert(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        ++m_size;
        bucket.expandOne() = key;
        return &bucket.back();
    }
};

// src: PC_PDB_2019 0x14194c850
void hkgpMesh::appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip)
{
    const bool identity = transform.isApproximatelyEqual(hkMatrix4f::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkArray<Vertex*> vertices;
    EdgeTable edges;
    vertices.setSize(geometry.m_vertices.getSize(), 0);
    edges.reset(8209);
    for (int i = 0; i < geometry.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& src = geometry.m_triangles[i];
        int indices[3];
        indices[0] = src.m_a;
        if (flip)
        {
            indices[1] = src.m_c;
            indices[2] = src.m_b;
        }
        else
        {
            indices[1] = src.m_b;
            indices[2] = src.m_c;
        }
        Vertex* v[3] = {0, 0, 0};
        for (int j = 0; j < 3; ++j)
        {
            Vertex*& vertex = vertices[indices[j]];
            if (!vertex)
            {
                vertex = m_vertices.allocate();
                vertex->m_source = geometry.m_vertices[indices[j]];
                vertex->m_data.setZero();
                if (identity)
                    vertex->m_position = vertex->m_source;
                else
                    transform.transformPosition(vertex->m_source, vertex->m_position);
                vertex->m_position.setW(vertex->m_source.getComponent<3>());
            }
            v[j] = vertex;
        }

        Vertex* first = v[0];
        hkVector4f ab, ac, plane;
        ab.setSub(v[1]->m_position, first->m_position);
        ac.setSub(v[2]->m_position, first->m_position);
        plane.setCross(ab, ac);
        if (!plane.normalizeIfNotZero<3>())
            continue;
        plane.setW(-first->m_position.dot<3>(plane));

        Triangle* triangle = m_triangles.allocate();
        triangle->m_winding = src.m_a < src.m_b;
        triangle->m_links[2] = triangle->m_links[1] = triangle->m_links[0] = 0;
        triangle->m_material = geometry.m_triangles[i].m_material;
        triangle->m_userData = 0;
        triangle->m_plane = plane;
        triangle->m_vertices[0] = v[0];
        triangle->m_vertices[1] = v[1];
        triangle->m_vertices[2] = v[2];
        for (int j = 0, prev = 2; j < 3; prev = j++)
        {

            EdgeRecord key(triangle->m_vertices[prev], triangle->m_vertices[j]);
            EdgeRecord* record = edges.find(key);
            if (!record)
                record = edges.insert(key);
            Vertex *a = key.m_a, *b = key.m_b;
            switch (++record->m_count)
            {
            case 1:
                record->m_edge = Edge(triangle, prev);
                break;
            case 2:
                if (a == record->m_b && b == record->m_a)
                {
                    Edge(triangle, prev).bind(record->m_edge);
                    record->m_edge = Edge::null();
                }
                else
                    FUN_141951450(this, a->m_position, b->m_position);
                break;
            default:
                FUN_141951440(this, a->m_position, b->m_position);
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace f4m_14194c850
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
