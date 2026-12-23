// src/f4staging/f4blk_141830000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <new>

// @f4 0x141834030
namespace f4m_141834030 {
struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_indices[3];
        int m_material;
    };

    hkArray<hkVector4> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    enum GetGeometryInsideAabbMode
    {
        RESERVE_OUTPUT,
        WRITE_OUTPUT
    };

    static hkResult getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                         hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode);
};

// src: PC_PDB_2019 0x141834030
hkResult hkGeometryUtils::getGeometryInsideAabb(const hkGeometry& input, hkGeometry& output, const hkAabb& aabb,
                                              hkArray<int>& vertexRemap, GetGeometryInsideAabbMode mode)
{
    const int unmappedVertex = -1;
    vertexRemap.clear();
    const hkResult reserveRemap = vertexRemap.reserve(input.m_vertices.getSize());
    if (reserveRemap != HK_SUCCESS) {
        return HK_FAILURE;
    }
    vertexRemap.setSize(input.m_vertices.getSize(), unmappedVertex);

    int numVertices = 0;
    int numTriangles = 0;
    for (int i = 0; i < input.m_triangles.getSize(); ++i) {
        const hkGeometry::Triangle& triangle = input.m_triangles[i];
        const hkVector4 vertices[3] = {
            input.m_vertices[triangle.m_indices[0]],
            input.m_vertices[triangle.m_indices[1]],
            input.m_vertices[triangle.m_indices[2]],
        };
        hkAabb triangleBounds;
        triangleBounds.setFromTriangle(vertices[0], vertices[1], vertices[2]);
        if (!triangleBounds.overlaps(aabb)) {
            continue;
        }

        ++numTriangles;
        for (int corner = 0; corner < 3; ++corner) {
            const int index = triangle.m_indices[corner];
            if (vertexRemap[index] != unmappedVertex) {
                continue;
            }
            vertexRemap[index] = numVertices;
            ++numVertices;
            if (mode == WRITE_OUTPUT) {
                output.m_vertices.pushBack(vertices[corner]);
            }
        }
        if (mode == WRITE_OUTPUT) {
            hkGeometry::Triangle& remapped = output.m_triangles.expandOne();
            remapped.m_indices[0] = vertexRemap[triangle.m_indices[0]];
            remapped.m_indices[1] = vertexRemap[triangle.m_indices[1]];
            remapped.m_indices[2] = vertexRemap[triangle.m_indices[2]];
            remapped.m_material = triangle.m_material;
        }
    }

    if (mode == RESERVE_OUTPUT) {
        const hkResult reserveTriangles = output.m_triangles.reserve(numTriangles);
        if (reserveTriangles != HK_SUCCESS) {
            return HK_FAILURE;
        }
        if (output.m_vertices.reserve(numVertices) != HK_SUCCESS) {
            return HK_FAILURE;
        }
    }
    return HK_SUCCESS;
}
}   // namespace f4m_141834030

// @f4 0x1418343c0
namespace f4m_1418343c0 {
struct hkGeometryTriangle
{
    int m_a;
    int m_b;
    int m_c;
    int m_padding;
};

struct hkGeometry
{
    void* m_vtable;
    unsigned __int64 m_referenceCount;
    hkVector4f* m_vertices;
    int m_vertexCount;
    int m_vertexCapacity;
    hkGeometryTriangle* m_triangles;
    int m_triangleCount;
    int m_triangleCapacity;
};

extern const hkQuadFloat32 DAT_1438285b0;

struct hkGeometryUtils
{
    static void computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume);
};

void hkGeometryUtils::computeVolume(const hkGeometry& geometry, hkSimdFloat32& volume) // src: PC_PDB_2019 0x1418343c0
{
    int triangleIndex = 0;
    volume.m_real = _mm_setzero_ps();
    if (geometry.m_triangleCount > 0)
    {
        do
        {
            const hkGeometryTriangle& triangle = geometry.m_triangles[triangleIndex];
            const __int64 c = triangle.m_c;
            const __int64 b = triangle.m_b;
            __m128 cross = _mm_sub_ps(_mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[c].m_quad, geometry.m_vertices[c].m_quad, 0xC9),
                                                 geometry.m_vertices[b].m_quad),
                                      _mm_mul_ps(_mm_shuffle_ps(geometry.m_vertices[b].m_quad, geometry.m_vertices[b].m_quad, 0xC9),
                                                 geometry.m_vertices[c].m_quad));
            cross = _mm_shuffle_ps(cross, cross, 0xC9);
            const __int64 a = triangle.m_a;
            const __m128 scaled = _mm_mul_ps(cross, geometry.m_vertices[a].m_quad);
            const __m128 sum = _mm_add_ps(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(scaled, scaled, 0x55),
                                                                _mm_shuffle_ps(scaled, scaled, 0x00)),
                                                    _mm_shuffle_ps(scaled, scaled, 0xAA)),
                                          volume.m_real);
            volume.m_real = sum;
            ++triangleIndex;
        } while (triangleIndex < geometry.m_triangleCount);
    }
    const hkQuadFloat32 total = volume.m_real;
    volume.m_real = _mm_mul_ps(total, DAT_1438285b0);
}
}   // namespace f4m_1418343c0

// @f4 0x141834560
namespace f4m_141834560 {
// src: PC_PDB_2019 0x141834560 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

struct hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564
{
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

namespace hkGeometryUtils {
class Node
{
public:
    Node(unsigned int);

    unsigned int m_vertexIndex;   // 00
    hkArray_hkGeometryUtils_Node_Edge_hkContainerHea_d564 m_edges;   // 08 hkArray<hkGeometryUtils::Node::Edge,hkContainerHeapAllocator>
};
}


hkGeometryUtils::Node::Node(unsigned int vertexIndex)
    : m_vertexIndex((unsigned int)vertexIndex), m_edges()
{
}
}   // namespace f4m_141834560

// @f4 0x1418348f0
namespace f4m_1418348f0 {
struct SortTriple_1418348f0
{
    uint32_t unk00;                 
    uint32_t unk04;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;                 
    uint32_t unk14;                 
};

SortTriple_1418348f0* FUN_1418348f0(SortTriple_1418348f0* state, uint32_t a, uint32_t b, uint32_t c)
{
    state->unk00 = a;
    state->unk0c = a;
    state->unk04 = b;
    state->unk10 = b;
    state->unk08 = c;
    state->unk14 = c;

    if (b < a)
    {
        state->unk10 = a;
        state->unk0c = b;
    }

    uint32_t middle = state->unk10;
    if (c < middle)
    {
        state->unk14 = middle;
        state->unk10 = c;
    }

    if (state->unk10 < state->unk0c)
    {
        uint32_t temp = state->unk10;
        state->unk10 = state->unk0c;
        state->unk0c = temp;
    }

    return state;
}
}   // namespace f4m_1418348f0

// @f4 0x141834940
namespace f4m_141834940 {
// src: PC_PDB_2019 0x141834940

extern char DAT_14382a4d0[];
extern void FUN_1414d7200(char* allocator, void* arrayBase, int elementSize);

template <class T>
class LocalArray {
public:
    LocalArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(T const& value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int>(sizeof(T)));
        T* destination = m_data + m_size;
        if (destination != 0)
            *destination = value;
        ++m_size;
    }

private:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class IntArray {
public:
    IntArray() : m_capacityAndFlags(0x80000000), m_data(0), m_size(0) {}

    __forceinline void pushBack(unsigned int value) {
        if (m_size == (m_capacityAndFlags & 0x3fffffff))
            FUN_1414d7200(DAT_14382a4d0, this, static_cast<int>(sizeof(unsigned int)));
        m_data[m_size] = value;
        ++m_size;
    }

private:
    unsigned int* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryUtils {
    class Node {
    public:
        struct Triangle {
            unsigned int m_indices[3];
            unsigned int m_sortedIndices[3];
        };

        class Edge {
        public:
            Edge(unsigned int endpointIndex, Triangle const& triangle, unsigned int triangleIndex);

        private:
            unsigned int m_endpointIndex;
            LocalArray<Triangle> m_triangles;
            IntArray m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

hkGeometryUtils::Node::Edge::Edge(unsigned int endpointIndex,
    hkGeometryUtils::Node::Triangle const& triangle, unsigned int triangleIndex)
    : m_endpointIndex(endpointIndex), m_triangles(), m_triangleIndices(), m_numIncoming(0),
      m_numOutgoing(0), m_nonManifold(false), m_inconsistentWinding(false), m_processed(false) {
    m_triangles.pushBack(triangle);
    m_triangleIndices.pushBack(triangleIndex);
}
}   // namespace f4m_141834940

// @f4 0x141834a50
namespace f4m_141834a50 {
// An edge of a geometry node graph: its endpoint, the triangles that use it, their indices, the in/out counts and
// the manifold/winding flags. Assignment copies every member.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class hkGeometryUtils
{
public:
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            Edge& operator=(const Edge& other);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, ContainerHeap> m_triangles;
            hkArray<hkUint32, ContainerHeap> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

// src: PC_PDB_2019 0x141834a50
hkGeometryUtils::Node::Edge& hkGeometryUtils::Node::Edge::operator=(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
    return *this;
}
}   // namespace f4m_141834a50

// @f4 0x141834c30
namespace f4m_141834c30 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

struct hkResult
{
    hkResult() {}
    int m_enum;
};

template <typename T>
T* hkMemHeapBufAlloc(hkMemoryAllocator& alloc, int& numElemsInOut)
{
    int numBytes = numElemsInOut * int(sizeof(T));
    T* p = static_cast<T*>(alloc.bufAlloc(numBytes));
    numElemsInOut = numBytes / int(sizeof(T));
    return p;
}

template <typename T>
void hkMemHeapBufFree(hkMemoryAllocator& alloc, T* p, int numElems)
{
    alloc.bufFree(p, numElems * int(sizeof(T)));
}

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElems, int sizeElem);

    template <typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }
    template <typename T>
    static void constructWithArray(T* dst, int n, const T* src)
    {
        for (int i = 0; i < n; ++i)
            new (dst + i) T(src[i]);
    }
};

struct hkTypeIsPod {};
struct hkTypeIsClass {};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsPod)
    {
        if (getCapacity() < a.getSize())
        {
            if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
                hkMemHeapBufFree<T>(alloc, m_data, getCapacity());
            int n = a.getSize();
            m_data = hkMemHeapBufAlloc<T>(alloc, n);
            m_capacityAndFlags = n;
        }
        m_size = a.getSize();
        hkArrayUtil::copy<T>(m_data, a.m_data, m_size);
    }

    __forceinline void _copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTypeIsClass)
    {
        const int size = a.m_size;
        const int n = (size > m_size) ? m_size : size;
        _reserve(alloc, size);
        hkArrayUtil::copy<T>(m_data, a.m_data, n);
        hkArrayUtil::constructWithArray<T>(m_data + n, size - n, a.m_data + n);
        m_size = size;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator, typename Kind>
class hkArray : public hkArrayBase<T>
{
public:
    __forceinline hkArray& operator=(const hkArray& a)
    {
        this->_copyFromArray(Allocator::get(), a, Kind());
        return *this;
    }
};

// src: PC_PDB_2019 0x141834c30
struct hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            unsigned int m_indices[3];
            unsigned int m_edgeIndices[3];
        };

        struct Edge
        {
            Edge(const Edge& other);

            unsigned int m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator, hkTypeIsClass> m_triangles;
            hkArray<unsigned int, hkContainerHeapAllocator, hkTypeIsPod> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

hkGeometryUtils::Node::Edge::Edge(const Edge& other)
{
    m_endpointIndex = other.m_endpointIndex;
    m_triangles = other.m_triangles;
    m_triangleIndices = other.m_triangleIndices;
    m_numIncoming = other.m_numIncoming;
    m_numOutgoing = other.m_numOutgoing;
    m_nonManifold = other.m_nonManifold;
    m_inconsistentWinding = other.m_inconsistentWinding;
    m_processed = other.m_processed;
}
}   // namespace f4m_141834c30

// @f4 0x141834e50
namespace f4m_141834e50 {
template <class T>
class hkArray {
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkGeometryUtils {
struct Node {
    struct Triangle { int m_a, m_b, m_c, m_d, m_e, m_f; };
    struct Edge {
        bool hasTriangleSameWinding(const Triangle& triangle, int& triIndex);
        uint64_t m_key;                     // 00
        hkArray<Triangle> m_triangles;      // 08
        hkArray<int> m_triangleIndices;     // 18
    };
};
}

// src: PC_PDB_2019 0x141834e50
bool hkGeometryUtils::Node::Edge::hasTriangleSameWinding(const Triangle& triangle, int& triIndex) {
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++) {
        const Triangle& t = m_triangles[i];
        if (triangle.m_a == t.m_a && triangle.m_b == t.m_b && triangle.m_c == t.m_c) {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141834e50

// @f4 0x141834ed0
namespace f4m_141834ed0 {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkGeometryUtils
{
    struct Node
    {
        struct Triangle
        {
            hkUint32 m_indices[3];
            hkUint32 m_sortedIndices[3];
        };

        struct Edge
        {
            bool hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex);

            hkUint32 m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<hkUint32, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
}

// Finds a triangle on this edge with the same vertices in any winding; triIndex gets its index (or -1).
// src: PC_PDB_2019 0x141834ed0
bool hkGeometryUtils::Node::Edge::hasTriangleIgnoreWinding(const Triangle& triangle, int& triIndex)
{
    triIndex = -1;
    for (int i = 0; i < m_triangles.getSize(); i++)
    {
        const Triangle& t = m_triangles[i];
        if (triangle.m_sortedIndices[0] == t.m_sortedIndices[0] && triangle.m_sortedIndices[1] == t.m_sortedIndices[1] &&
            triangle.m_sortedIndices[2] == t.m_sortedIndices[2])
        {
            triIndex = m_triangleIndices[i];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141834ed0
