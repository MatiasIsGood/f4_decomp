// src/f4staging/f4blk_141820000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>
#include "havok_base.h"

// @f4 0x1418213f0
namespace f4m_1418213f0 {
// hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
// src: PC_PDB_2019 0x1418213f0 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its m_mesh and m_centroids, Vertex with m_source, PositionAsSource::get; their
//      members and layouts)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions,
//      hkgpAbstractMesh)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (PoolAllocator)

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }
        __forceinline int getSize() const { return (m_numUsed); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

    private:
        VERTEX m_vertices[3];
        hkUlong m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct PositionAsSource
    {
        static const hkVector4f& get(const hkgpConvexHullImpl*, const Vertex* v) { return v->m_source; }
    };

    template <typename Source>
    const hkVector4f& getCentroid() const;

    hkUint8 m_gap00[0x18];
    hkgpAbstractMesh<Edge, Vertex, Triangle> m_mesh;
    hkUint8 m_gap58[0x38];
    mutable hkVector4f m_centroids[2];
};

template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsSource>() const
{
    hkVector4f& c = m_centroids[0];
    if (c.getComponent<3>().isEqual(hkSimdReal::getConstant<HK_QUADREAL_MAX>()))
    {
        c.setZero();
        for (const Vertex* v = m_mesh.m_vertices.getFirst(); v; v = v->next())
        {
            c.add(PositionAsSource::get(this, v));
        }
        const int n = m_mesh.m_vertices.getSize();
        if (n)
        {
            hkSimdReal inv;
            inv.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(n));
            c.mul(inv);
        }
        c.zeroComponent<3>();
    }
    return c;
}
}   // namespace f4m_1418213f0

// @f4 0x141821470
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141821470 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHullImpl {
public:
    struct HullVertex {
        HullVertex* m_next;
        uint8_t pad08[0x18];
        int m_x;
        int m_y;
        int m_z;
    };

    struct PositionAsTransform {
        static const int INDEX = 1;
    };

    uint8_t pad00[0x30];
    HullVertex* m_vertices;
    int m_numVertices;
    uint8_t pad3c[0x54];
    mutable hkVector4f m_centroids[2];
    uint8_t padb0[0x60];
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;

    template <typename Source>
    const hkVector4f& getCentroid() const;
};

// src: PC_PDB_2019 0x141821470
template <>
const hkVector4f& hkgpConvexHullImpl::getCentroid<hkgpConvexHullImpl::PositionAsTransform>() const {
    hkVector4f& centroid = m_centroids[PositionAsTransform::INDEX];
    if (centroid.getComponent<3>().isEqual(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>())) {
        centroid.setZero();
        for (const HullVertex* v = m_vertices; v != 0; v = v->m_next) {
            hkIntVector iv;
            iv.set(v->m_x, v->m_y, v->m_z, 0);
            hkVector4f p;
            iv.convertS32ToF32(p);
            p.zeroComponent<3>();
            p.setAddMul(m_origin, p, m_scaleInv);
            centroid.add(p);
        }
        if (m_numVertices) {
            hkSimdFloat32 invCount;
            invCount.setFromInt32(m_numVertices);
            invCount.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(invCount);
            centroid.mul(invCount);
        }
        centroid.zeroComponent<3>();
    }
    return centroid;
}
}   // namespace f4m_141821470
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141821520
namespace f4m_141821520 {
extern __m128 DAT_1438285b0;

__m128* FUN_141821520(__m128* result)
{
    *result = DAT_1438285b0;
    return result;
}
}   // namespace f4m_141821520

// @f4 0x141821530
namespace f4m_141821530 {
struct Node_141821530
{
    Node_141821530* next;          
    uint64_t unk08;
    __declspec(align(16)) float position[4];  
};

struct List_141821530
{
    uint8_t unk00[0x30];
    Node_141821530* head;          
};

void FUN_141821530(List_141821530* list, const float* target, float* out)
{
    __m128 targetVec = _mm_load_ps(target);
    _mm_store_ps(out, targetVec);

    __m128 best = _mm_setzero_ps();
    Node_141821530* node = list->head;
    while (node != 0)
    {
        __m128 nodePos = _mm_load_ps(node->position);
        __m128 diff = _mm_sub_ps(_mm_load_ps(target), nodePos);
        __m128 sq = _mm_mul_ps(diff, diff);
        __m128 sumYX = _mm_add_ps(_mm_shuffle_ps(sq, sq, 0x55), _mm_shuffle_ps(sq, sq, 0));
        __m128 total = _mm_add_ps(sumYX, _mm_shuffle_ps(sq, sq, 0xaa));
        if (_mm_ucomigt_ss(total, best))
        {
            best = total;
            _mm_store_ps(out, nodePos);
        }
        node = node->next;
    }
}
}   // namespace f4m_141821530

// @f4 0x141821590
namespace f4m_141821590 {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821590
template <>
void hkgpConvexHullImpl::getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance;
    bestDistance.setZero();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance > bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace f4m_141821590

// @f4 0x141821750
namespace f4m_141821750 {
class hkFourTransposedPointsf;

// src: PC_PDB_2019 for the hull and config types. Config members describe the build options.
class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        float m_minCosFaceAngle;
        float m_minCosEdgeAngle;
        float m_scale;
        bool m_allowLowerDimensions;
        bool m_buildIndices;
        bool m_buildMassProperties;
    };
};

// src: PC_PDB_2019 for the hull layout and nested types. Vertex and mesh members are inferred from their use.
class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x;
        int m_y;
        int m_z;
        int m_index;
    };

    struct Triangle;

    class Mesh
    {
    public:
        virtual ~Mesh();

        void* m_vertexPool;
        void* m_trianglePool;
        Vertex* m_firstVertex;
        Vertex* m_lastVertex;
        Triangle* m_firstTriangle;
        Triangle* m_lastTriangle;
        int m_numVertices;
        int m_numTriangles;
    };

    struct PositionAsTransform
    {
        static __forceinline hkVector4f get(
            const hkIntVector& coordinates, const hkVector4f& scale, const hkVector4f& origin)
        {
            hkVector4f position;
            coordinates.convertS32ToF32(position);
            position.zeroComponent<3>();
            position.setAddMul(origin, position, scale);
            return position;
        }
    };

    template <class Position>
    void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut) const;

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    hkArray<Vertex, hkContainerHeapAllocator> m_pendings;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis;
    hkVector4f m_projectionPlane;
    hkVector4f m_origin;
    hkVector4f m_scale;
    hkVector4f m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume;
    hkSimdFloat32 m_surface;
    int m_dimensions;
    int m_pid;
    unsigned int m_uid;
    bool m_hasMassProperties;
    bool m_degeneratedMassProperties;
    bool m_hasIndexing;
};

// src: PC_PDB_2019 0x141821750
template <>
void hkgpConvexHullImpl::getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(
    const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 bestDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    vertexOut = point;
    for (const Vertex* vertex = m_mesh.m_firstVertex; vertex; vertex = vertex->m_next)
    {
        hkIntVector coordinates;
        coordinates.set(vertex->m_x, vertex->m_y, vertex->m_z, 0);
        const hkVector4f scale = m_scaleInv;
        const hkVector4f origin = m_origin;
        const hkVector4f position = PositionAsTransform::get(coordinates, scale, origin);
        const hkSimdFloat32 distance = point.distanceToSquared(position);
        if (distance < bestDistance)
        {
            bestDistance = distance;
            hkUint32 packedCoordinates[4];
            coordinates.storeNotAligned<4>(packedCoordinates);
            hkIntVector nearestCoordinates;
            nearestCoordinates.loadNotAligned<4>(packedCoordinates);
            vertexOut = PositionAsTransform::get(nearestCoordinates, scale, origin);
        }
    }
}
}   // namespace f4m_141821750

// @f4 0x141821860
namespace f4m_141821860 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class Storage>
    class Tree
    {
    public:
        struct Slot;
    };
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;

StackSlot* FUN_141821860(int count, char const* name);

struct hkLifoAllocator
{
    uint8_t unknown000[0x10];
    int32_t unknown010;
    uint8_t unknown014[4];
    uint64_t unknown018;
    uint64_t unknown020;

protected:
    void* allocateFromNewSlab(int size);

    friend StackSlot* FUN_141821860(int count, char const* name);
};

extern uint32_t DAT_145b02960;

StackSlot* FUN_141821860(int count, char const* name)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
    int size = (count * 3) * 16;
    size = (size + 0x7f) & 0xffffff80;
    uint64_t oldPointer = allocator->unknown018;
    uint64_t newPointer = oldPointer + size;
    if ((size > allocator->unknown010) || (newPointer > allocator->unknown020))
        return (StackSlot*)allocator->allocateFromNewSlab(size);
    allocator->unknown018 = newPointer;
    return (StackSlot*)oldPointer;
}
}   // namespace f4m_141821860

// @f4 0x1418218b0
namespace f4m_1418218b0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1418218b0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1418218b0(int count)
{
    hkLifoAllocator_1418218b0* stack = (hkLifoAllocator_1418218b0*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 64);
}
}   // namespace f4m_1418218b0

// @f4 0x141821900
namespace f4m_141821900 {
struct hkLifoAllocator_141821900;
void FUN_141507190(hkLifoAllocator_141821900* self, void* p, int numBytes);

struct hkLifoAllocator_141821900 {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;


    void fastBlockFree(char* p, int numBytes) {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize && p + rounded == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
            return;
        }
        FUN_141507190(this, p, rounded);
    }
};

struct hkLifoAllocator_141821900;
void FUN_141507190(hkLifoAllocator_141821900* self, void* p, int numBytes);  // src: reasoned

extern DWORD DAT_145b02960;  // src: reasoned

struct hkbGeneratorOutput_141821900 { char d[48]; };

// src: PC_PDB_2019 0x141821900
void FUN_141821900(hkbGeneratorOutput_141821900* ptr, int n) {
    int bytes = (n * 48 + 127) & ~127;
    hkLifoAllocator_141821900* stack = (hkLifoAllocator_141821900*)TlsGetValue(DAT_145b02960);
    stack->fastBlockFree((char*)ptr, bytes);
}
}   // namespace f4m_141821900

// @f4 0x141821970
namespace f4m_141821970 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141821970 {
    char bytes[0x40];
};

// src: PC_PDB_2019 0x141821970 (hkDeallocateStack<hkMxVector<4> >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_141821970(Element_141821970* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141821970) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141821970

// @f4 0x141821c80
namespace f4m_141821c80 {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct Vertex {
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  hkVector4f planeFromTriangle(const Triangle* triangle, bool normalize) const;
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
      Vertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<Vertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  hkVector4f worldPosition(const Vertex &v) const {
    hkIntVector i;
    i.load<3>((const unsigned *)v.m_x);
    hkVector4f point;
    i.convertS32ToF32(point);
    point.zeroComponent<3>();
    hkVector4f pos;
    pos.setAddMul(m_origin, point, m_scaleInv);
    return pos;
  }
};

// src: PC_PDB_2019 0x141821c80
template <>
hkVector4f hkgpConvexHullImpl::planeFromTriangle<hkgpConvexHullImpl::PositionAsTransform>(
    const Triangle* triangle, bool normalize) const {
    hkVector4f c = worldPosition(*triangle->m_vertices[2]);
    hkVector4f b = worldPosition(*triangle->m_vertices[1]);
    hkVector4f a = worldPosition(*triangle->m_vertices[0]);
    hkVector4f ab, ac, plane;
    ab.setSub(b, a);
    ac.setSub(c, a);
    plane.setCross(ab, ac);
    if (normalize)
        plane.normalizeIfNotZero<3>();
    plane.setPlaneConstant(a);
    return plane;
}
}   // namespace f4m_141821c80

// @f4 0x141821e30
namespace f4m_141821e30 {
// src: PC_PDB_2019 0x141821e30

// The element the sort orders.
struct SortData;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void FUN_141821ed0(SortData* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void FUN_141821e30(SortData* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        FUN_141821ed0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_141821e30

// @f4 0x141821e70
namespace f4m_141821e70 {
// src: PC_PDB_2019 0x141821e70

namespace hkgpConvexHullImpl
{

struct SortedEdge
{
};

}   // namespace hkgpConvexHullImpl

namespace hkAlgorithm
{

template<class T>
class less
{
};

template<class T, class Cmp>
void quickSortRecursive(T *pArr, int iLow, int iHigh, Cmp cmpLess);

template<class T, class Cmp>
void quickSort(T *pArr, int iSize, Cmp cmpLess)
{
    if (iSize > 1)
        quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
}

template void quickSort<hkgpConvexHullImpl::SortedEdge, less<hkgpConvexHullImpl::SortedEdge> >(
    hkgpConvexHullImpl::SortedEdge *pArr, int iSize, less<hkgpConvexHullImpl::SortedEdge> cmpLess);

}   // namespace hkAlgorithm
}   // namespace f4m_141821e70

// @f4 0x141821eb0
namespace f4m_141821eb0 {
// src: PC_PDB_2019 0x141821eb0
// hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkgpConvexHullImpl
{
public:
	struct SortedTriangle
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::SortedTriangle, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle>>(hkgpConvexHullImpl::SortedTriangle* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::SortedTriangle> cmpLess);
}   // namespace f4m_141821eb0

// @f4 0x141821ed0
namespace f4m_141821ed0 {
// src: PDB 1.10.155

struct Triangle_141821ed0 {
    uint8_t unk00[0x58];
    int32_t planeId;
};

struct SortByPlaneId_141821ed0 {
    __forceinline bool operator()(const Triangle_141821ed0* a, const Triangle_141821ed0* b) const {
        return a->planeId < b->planeId;
    }
};

void quickSortRecursive_141821ed0(
    Triangle_141821ed0** pArr,
    int d,
    int h,
    SortByPlaneId_141821ed0 cmpLess)
{
    int i, j;
    Triangle_141821ed0* str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Triangle_141821ed0* zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141821ed0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141821ed0

// @f4 0x141821fb0
namespace f4m_141821fb0 {
// src: PDB 1.10.155

struct SortedEdge_141821fb0 {
    uint64_t a;
    uint64_t b;
    float score;
    uint32_t pad;
};
struct LessSE_141821fb0 {
    __forceinline bool operator()(const SortedEdge_141821fb0& a, const SortedEdge_141821fb0& b) const {
        return ((a.score - b.score) * -1.0f) > 0.0f;
    }
};

void quickSortRecursive_141821fb0(
    SortedEdge_141821fb0* pArr,
    int d,
    int h,
    LessSE_141821fb0 cmpLess)
{
    int i, j;
    __declspec(align(16)) SortedEdge_141821fb0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                SortedEdge_141821fb0& a = pArr[i];
                SortedEdge_141821fb0& b = pArr[j];
                __declspec(align(16)) SortedEdge_141821fb0 t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_141821fb0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_141821fb0
