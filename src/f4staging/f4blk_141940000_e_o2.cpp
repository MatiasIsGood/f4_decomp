// src/f4staging/f4blk_141940000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14194e020
namespace f4m_14194e020 {
// src: PC_PDB_2019 0x14194e020
// Havok/Common/Internal/GeometryProcessing/Mesh/hkgpMesh.cpp: collects every triangle of the mesh (optionally
// resetting its plane id) and sorts them by area.

class hkMemoryAllocator;

// src: Havok (hkContainerHeapAllocator::s_alloc)
extern hkMemoryAllocator DAT_14382a4d0;

// src: Havok (hkResult)
struct hkResult
{
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil)
struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

// src: PC_PDB_2019 (hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    T* begin() { return m_data; }
    void clear() { m_size = 0; }
    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
            hkArrayUtil::_reserve(DAT_14382a4d0, this, n, sizeof(T));
    }
    void pushBackUnchecked(const T& t)
    {
        constructWithCopy(m_data + m_size, 1, t);
        m_size++;
    }
    static void constructWithCopy(T* p, int n, const T& t)
    {
        for (int i = 0; i < n; ++i)
            p[i] = t;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: PC_PDB_2019 (hkgpMeshBase)
namespace hkgpMeshBase
{
    struct Triangle
    {
        Triangle* m_next;      // 00
        Triangle* m_prev;      // 08
        char m_vertexData[0x44];
        int m_planeId;         // 54
    };
}

// src: PC_PDB_2019 (hkgpAbstractMesh<...>::List)
template <class T>
struct hkgpMeshList
{
    T* m_used;                 // 00
    int m_numUsed;             // 08
    T* m_free;                 // 10
    int m_numFree;             // 18
};

// src: PC_PDB_2019 (hkAlgorithm)
namespace hkAlgorithm
{
    template <class T, class L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <class T, class L>
    inline void quickSort(T* pArr, int numElem, L cmpLess)
    {
        if (numElem > 1)
            quickSortRecursive(pArr, 0, numElem - 1, cmpLess);
    }
}

// src: PC_PDB_2019 (hkgpMesh)
class hkgpMesh
{
public:
    struct SortByArea
    {
        bool operator()(const hkgpMeshBase::Triangle* a, const hkgpMeshBase::Triangle* b) const;
    };

    void fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const;

    void* m_vtable;                                  // 00 hkReferencedObject
    int m_memSizeAndRefCount;                        // 08
    hkgpMeshList<hkgpMeshBase::Triangle> m_vertices; // 10
    hkgpMeshList<hkgpMeshBase::Triangle> m_triangles;// 30
};

void hkgpMesh::fetchAreaSortedTriangles(hkArray<hkgpMeshBase::Triangle*>& triangles, bool resetPlaneId) const
{
    triangles.clear();
    triangles.reserve(m_triangles.m_numUsed);
    for (hkgpMeshBase::Triangle* t = m_triangles.m_used; t; t = t->m_next)
    {
        if (resetPlaneId)
            t->m_planeId = -1;
        triangles.pushBackUnchecked(t);
    }
    hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), SortByArea());
}
}   // namespace f4m_14194e020

// @f4 0x14194e7f0
namespace f4m_14194e7f0 {
struct hkMemoryAllocator_14194e7f0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_14195ec70(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb_14194e7f0 {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape_14194e7f0 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb_14194e7f0& getAabb(hkAabb_14194e7f0& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle_14194e7f0 {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape_14194e7f0* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper_14194e7f0 {
    CollideShapeTriangle_14194e7f0* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb_14194e7f0 m_aabb;
};

struct hkLifoAllocator_14194e7f0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14194e7f0 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14194e7f0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14194e7f0* lifo = static_cast<hkLifoAllocator_14194e7f0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14194e7f0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14194e7f0* lifo = static_cast<hkLifoAllocator_14194e7f0*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14194e7f0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh_14194e7f0 {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool checkOverlap(IConvexShape_14194e7f0* shape, float margin, bool earlyExit) const;
};

// Checks whether a convex shape overlaps the mesh dynamic tree using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e7f0
bool hkgpMesh_14194e7f0::checkOverlap(IConvexShape_14194e7f0* shape, float margin, bool earlyExit) const {
    CollideShapeTriangle_14194e7f0 query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_outTriangles = 0;
    query.m_overlaps = false;
    query.m_earlyExit = earlyExit;

    hkAabb_14194e7f0 tmpAabb;
    const hkAabb_14194e7f0& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper_14194e7f0 wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray_14194e7f0 stack(0x40);
        FUN_14195ec70(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace f4m_14194e7f0

// @f4 0x14194e990
namespace f4m_14194e990 {
struct hkMemoryAllocator_14194e990 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_14195ec70(const void* tree, void* stack, void* wrapper);
}

struct __declspec(align(16)) hkAabb_14194e990 {
    __m128 m_min;
    __m128 m_max;
};

struct IConvexShape_14194e990 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual const hkAabb_14194e990& getAabb(hkAabb_14194e990& out) const = 0;
};

struct __declspec(align(16)) CollideShapeTriangle_14194e990 {
    __m128 m_margin;
    void* m_mesh;
    IConvexShape_14194e990* m_shape;
    void* m_outTriangles;
    bool m_overlaps;
    bool m_earlyExit;
};

struct __declspec(align(16)) AabbWrapper_14194e990 {
    CollideShapeTriangle_14194e990* m_query;
    int32_t m_flag;
    uint32_t m_pad0c;
    hkAabb_14194e990 m_aabb;
};

struct hkLifoAllocator_14194e990 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_14194e990 {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_14194e990(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_14194e990* lifo = static_cast<hkLifoAllocator_14194e990*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        uint64_t* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_14194e990() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        uint64_t* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        hkLifoAllocator_14194e990* lifo = static_cast<hkLifoAllocator_14194e990*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_14194e990*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(uint64_t)));
        }
    }
};

struct hkgpMesh_14194e990 {
    uint8_t pad00[0x40];
    void* m_mesh;
    void* m_tree;

    bool enumerateOverlaps(IConvexShape_14194e990* shape, void* outTriangles, float margin, bool earlyExit) const;
};

// Enumerates mesh triangles overlapping a convex shape using a LIFO-backed traversal stack.
// src: PC_PDB_2019 0x14194e990
bool hkgpMesh_14194e990::enumerateOverlaps(IConvexShape_14194e990* shape, void* outTriangles, float margin, bool earlyExit) const {
    CollideShapeTriangle_14194e990 query;
    query.m_margin = _mm_shuffle_ps(_mm_load_ss(&margin), _mm_load_ss(&margin), 0);
    query.m_mesh = m_mesh;
    query.m_shape = shape;
    query.m_earlyExit = earlyExit;
    query.m_overlaps = false;
    query.m_outTriangles = outTriangles;

    hkAabb_14194e990 tmpAabb;
    const hkAabb_14194e990& aabb = shape->getAabb(tmpAabb);
    const void* tree = m_tree;
    {
        AabbWrapper_14194e990 wrapper;
        wrapper.m_query = &query;
        wrapper.m_flag = 1;
        wrapper.m_aabb = aabb;
        hkLocalArray_14194e990 stack(0x40);
        FUN_14195ec70(tree, &stack, &wrapper);
    }
    return query.m_overlaps;
}
}   // namespace f4m_14194e990

// @f4 0x14194eb30
namespace f4m_14194eb30 {
struct hkgpMeshBase
{
    struct Triangle;

    struct Edge
    {
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpMeshBase
{
public:
    static hkSimdFloat32 tetrahedronVolume6(Edge edge);
    bool isConcave(Edge edge, float tolerance) const;
};

// src: PC_PDB_2019 0x14194eb30
bool hkgpMesh::isConcave(Edge edge, float tolerance) const
{
    return tetrahedronVolume6(edge).isLess(hkSimdFloat32::fromFloat(tolerance));
}
}   // namespace f4m_14194eb30

// @f4 0x14194eb80
namespace f4m_14194eb80 {
struct hkgpMeshBaseVertex
{
    char pad00[0x20];
    hkVector4f m_position;      // 0x20
};

struct hkgpMeshBaseTriangle
{
    char pad00[0x10];
    hkgpMeshBaseVertex* m_vertices[3];  // 0x10
    hkUint64 m_links[3];                // 0x28 (pointer + 2 tag bits)
};

namespace hkgpMeshBase
{
struct Edge
{
    hkgpMeshBaseTriangle* m_triangle;
    int m_index;
    static int prev(int i) { return (0x12 >> (i * 2)) & 3; }
};
}

class hkgpMesh
{
public:
    static hkSimdFloat32 tetrahedronVolume6(hkgpMeshBase::Edge edge);
};

// Havok header helper (real: ?tetrahedronVolume6@hkGeometryProcessing@@SA?AVhkSimdFloat32@@AEBVhkVector4f@@000@Z,
// out-of-line copy at 0x14182ec10 has this exact body); inlined into the target.
class hkGeometryProcessing
{
public:
    static hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
    {
        hkMatrix3f m;
        m.getColumn(0).setSub(b, a);
        m.getColumn(1).setSub(c, a);
        m.getColumn(2).setSub(d, a);
        return m.getDeterminant();
    }
};

// src: PC_PDB_2019 0x14194eb80
hkSimdFloat32 hkgpMesh::tetrahedronVolume6(hkgpMeshBase::Edge edge)
{
    hkUint64 link = edge.m_triangle->m_links[edge.m_index];
    int otherIndex = (int)(link & 3);
    hkgpMeshBaseTriangle* other = (hkgpMeshBaseTriangle*)(link & ~(hkUint64)3);
    if (!other)
        return hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    const hkVector4f& a = edge.m_triangle->m_vertices[edge.m_index]->m_position;
    const hkVector4f& b = other->m_vertices[otherIndex]->m_position;
    const hkVector4f& c = edge.m_triangle->m_vertices[hkgpMeshBase::Edge::prev(edge.m_index)]->m_position;
    const hkVector4f& d = other->m_vertices[hkgpMeshBase::Edge::prev(otherIndex)]->m_position;
    return hkGeometryProcessing::tetrahedronVolume6(a, b, c, d);
}
}   // namespace f4m_14194eb80

// @f4 0x14194ec30
namespace f4m_14194ec30 {
struct Payload_141947e20;

struct Vec3_14194ec30 {
    float x;
    float y;
    float z;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
};

struct Node_14194ec30 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    int32_t unk50;
};

Node_14194ec30* FUN_1419658c0(void* owner);
void FUN_141947bf0(void*,Payload_141947e20*,Payload_141947e20*,Payload_141947e20*,void*,bool);

Node_14194ec30* FUN_14194ec30(void* owner, Vec3_14194ec30* a, Vec3_14194ec30* b, Vec3_14194ec30* c)
{
    Node_14194ec30* node = FUN_1419658c0((uint8_t*)owner + 0x28);
    node->unk50 = -1;

    uint64_t* zeroSlots = &node->unk28;
    zeroSlots[0] = 0;
    zeroSlots[1] = 0;
    zeroSlots[2] = 0;

    node->unk10 = a;
    node->unk18 = b;
    node->unk20 = c;
    FUN_141947bf0(owner, (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)a + 0x20)), (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)b + 0x20)),
                  (Payload_141947e20*)((Vec3_14194ec30*)((uint8_t*)c + 0x20)), (void*)&node->unk40, 1);
    return node;
}
}   // namespace f4m_14194ec30

// @f4 0x14194ecd0
namespace f4m_14194ecd0 {
struct Node_14194ecd0 {
    Node_14194ecd0* next;
    void* prev;
    uint64_t vertices[3];
};

static inline const uint64_t* slotPtr_14194ecd0(const Node_14194ecd0* node, uint64_t offset)
{
    return reinterpret_cast<const uint64_t*>(reinterpret_cast<const uint8_t*>(node) + 16 + offset);
}

struct Context_14194ecd0 {
    uint8_t pad00[0x30];
    Node_14194ecd0* head;
};

struct Result_14194ecd0 {
    Node_14194ecd0* node;
    union {
        struct {
            uint32_t index;
            uint32_t unk0c;
        } pair;
        uint64_t raw;
    } data;
};

namespace hkgpMeshBase {
struct Vertex;
struct Edge {
    void* triangle;
    uint32_t index;
    uint32_t pad;
};
}
struct hkgpMesh {
    hkgpMeshBase::Edge findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const;
};

extern "C" {
extern Result_14194ecd0 DAT_145b07e60;
extern uint32_t DAT_145b07e70;
}

// src: PC_PDB_2019 0x14194ecd0
hkgpMeshBase::Edge hkgpMesh::findEdge(const hkgpMeshBase::Vertex* s, const hkgpMeshBase::Vertex* e) const
{
    const Context_14194ecd0* context = reinterpret_cast<const Context_14194ecd0*>(this);
    const uint64_t first = reinterpret_cast<uint64_t>(s);
    const uint64_t second = reinterpret_cast<uint64_t>(e);
    hkgpMeshBase::Edge edge;
    Result_14194ecd0* result = reinterpret_cast<Result_14194ecd0*>(&edge);
    for (Node_14194ecd0* node = context->head; node; node = node->next) {
        int j = 2;
        for (int i = 0; i < 3; ++i) {
            if (node->vertices[j] == first && node->vertices[i] == second) {
                result->node = node;
                result->data.pair.index = j;
                return edge;
            }
            j = i;
        }
    }
    Result_14194ecd0* out = result;
    uint32_t guard = DAT_145b07e70;
    Node_14194ecd0* fallbackNode;
    if ((guard & 1u) == 0) {
        DAT_145b07e60.node = 0;
        DAT_145b07e60.data.pair.index = 0;
        DAT_145b07e70 = guard | 1u;
        fallbackNode = 0;
    } else {
        fallbackNode = DAT_145b07e60.node;
    }
    uint64_t cachedRaw = DAT_145b07e60.data.raw;
    out->node = fallbackNode;
    out->data.raw = cachedRaw;
    return edge;
}
}   // namespace f4m_14194ecd0

// @f4 0x14194ed90
namespace f4m_14194ed90 {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
typedef unsigned __int64 Uid;

class hkgpMeshBase
{
public:
    class Vertex;
    class Triangle;
    struct Edge;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (vertices and links after the list item)
class hkgpMeshBase::Triangle
{
public:
    hkgpMeshBase::Triangle* m_next;
    hkgpMeshBase::Triangle* m_prev;
    hkgpMeshBase::Vertex* m_vertices[3];
    Uid m_links[3];

    hkgpMeshBase::Vertex*& vertex(int i) { return m_vertices[i]; }
    Uid& link(int i) { return m_links[i]; }
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h and hkgpTopology.inl
struct hkgpMeshBase::Edge
{
public:
    Edge(hkgpMeshBase::Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
    Edge(Uid uid)
    {
        m_index = (unsigned)(uid & 3);
        m_triangle = (hkgpMeshBase::Triangle*)(uid & ~(Uid)3);
    }

    bool isValid() const { return m_triangle != 0; }

    Edge link() const { return Edge(m_triangle->link(m_index)); }
    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Edge prev() const { return Edge(m_triangle, ip2mod3(m_index)); }

    hkgpMeshBase::Vertex*& start() const { return m_triangle->vertex(m_index); }
    hkgpMeshBase::Vertex*& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
    Uid uid() const { return (Uid)m_triangle + m_index; }

    void bind(const Edge& edge) const
    {
        m_triangle->link(m_index) = edge.uid();
        if (edge.isValid())
            edge.m_triangle->link(edge.m_index) = uid();
    }

    static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
    static unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

    hkgpMeshBase::Triangle* m_triangle;
    unsigned m_index;
};

// The empty edge of Edge::null() and its initialization guard, shared with the other users of that helper,
// written out here as the compiler generates them (guard test, zero construction), because the checker
// binds only placeholders for them. The human form, with the static inside null(), does not bind to the
// shared static and guard, so it cannot be used here.
extern hkgpMeshBase::Edge DAT_145b07e60; // ?e@?6??removePartFromClassification@hkgpMesh@@QEAAXHAEBVhkTransformf@@PEBV2@_N@Z@4UEdge@hkgpMeshBase@@A
extern unsigned int DAT_145b07e70;

class hkgpConvexHull;

// src: PDB 1.10.155 (member layout of hkgpMesh)
class hkgpMesh
{
public:
    struct IConvexOverlap;

    hkgpMeshBase::Edge flipEdge(hkgpMeshBase::Edge e) const;

    uint8_t unknown000[0x40];
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x14194ed90
hkgpMeshBase::Edge hkgpMesh::flipEdge(hkgpMeshBase::Edge e) const
{
    const hkgpMeshBase::Edge lk = e.link();
    if (lk.isValid())
    {
        const hkgpMeshBase::Edge sideA = e.next().link(); // Q14: link across the next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge sideB = e.prev().link(); // link across the previous edge, read before the first rebinding changes it
        const hkgpMeshBase::Edge farA = lk.next().link(); // Q14: link across the linked edge's next edge, kept for the bytes (the PDB lists no such local); written inline at its bind the text differs (measured)
        const hkgpMeshBase::Edge farB = lk.prev().link(); // link across the linked edge's previous edge, read before the first rebinding changes it
        e.start() = lk.apex();
        lk.start() = e.apex();
        e.prev().bind(lk.prev());
        e.next().bind(sideA);
        e.bind(farB);
        lk.next().bind(farA);
        lk.bind(sideB);
        return e.prev();
    }

    if ((DAT_145b07e70 & 1) == 0)
    {
        DAT_145b07e70 |= 1;
        DAT_145b07e60.m_triangle = 0;
        DAT_145b07e60.m_index = 0;
    }
    return DAT_145b07e60;
}
}   // namespace f4m_14194ed90
