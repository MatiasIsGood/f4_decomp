// src/f4staging/f4blk_141820000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141824240
namespace f4m_141824240 {
// Havok's global counter of convex hull ids.
extern volatile long DAT_145b070e4;

// src: Havok (hkReferencedObject, reduced)
class hkReferencedObject
{
public:
    hkReferencedObject() : m_memSizeAndRefCount(0xffff0001) {}
    virtual ~hkReferencedObject() {}

    unsigned int m_memSizeAndRefCount;   // 08
};

// src: Havok (hkArray)
template <class T>
class hkArray
{
public:
    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

struct hkContainerHeapAllocator;

// src: Havok (hkgpAbstractMesh item list: used and free chains plus the used count)
template <class T>
struct hkgpAbstractMeshList
{
    hkgpAbstractMeshList() : m_used(0), m_free(0), m_numUsed(0) {}

    T* m_used;       // 00
    T* m_free;       // 08
    int m_numUsed;   // 10
};

// src: symbol map (??_7?$hkgpAbstractMesh@UEdge@hkgpConvexHullImpl@@UVertex@2@UTriangle@2@UhkContainerHeapAllocator@@@@6B@)
template <class EDGE, class VERTEX, class TRIANGLE, class ALLOCATOR>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    hkgpAbstractMesh() {}
    virtual ~hkgpAbstractMesh() {}

    hkgpAbstractMeshList<VERTEX> m_vertices;     // 10
    hkgpAbstractMeshList<TRIANGLE> m_triangles;  // 28
    hkArray<void*> m_vertexPages;                // 40
    hkArray<void*> m_trianglePages;              // 50
    hkArray<void*> m_freeEdges;                  // 60
};

class hkgpConvexHull
{
public:
    struct BuildConfig
    {
        BuildConfig();

        char m_data[0x10];
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Vertex;
    struct Triangle;

    hkgpConvexHullImpl();
    void reset(bool keepConfig);

    hkgpConvexHull::BuildConfig m_config;                                              // 000
    void* m_hull;                                                                      // 010
    hkgpAbstractMesh<Edge, Vertex, Triangle, hkContainerHeapAllocator> m_mesh;         // 018
    char unk88[0x1e8 - 0x88];
    int m_uid;                                                                         // 1e8
};

// src: symbol map (hkgpConvexHullImpl, ctor reasoned from its callees BuildConfig::BuildConfig and reset)
hkgpConvexHullImpl::hkgpConvexHullImpl()
{
    m_uid = _InterlockedExchangeAdd(&DAT_145b070e4, 1);
    reset(false);
}
}   // namespace f4m_141824240
