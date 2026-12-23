// src/f4staging/f4blk_141960000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1419638e0
namespace f4m_1419638e0 {
extern void* (__stdcall *DAT_142c175d0)(unsigned long index);   // TlsGetValue import slot
extern unsigned long DAT_145b02960;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);     // 0x10
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)DAT_142c175d0(DAT_145b02960); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* p, size_t nbytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, object->m_memSizeAndFlags == 0xFFFF ? (int)nbytes : object->m_memSizeAndFlags);
    }

    uint16_t m_referenceCount;          // 0x08
    uint16_t m_memSizeAndFlags;         // 0x0A
};

struct hkContainerHeapAllocator {};

struct hkgpMeshBase
{
    struct Edge;
    struct Vertex;
    struct Triangle;
    struct BaseVertex;
};

namespace hkGeometryProcessing
{
    template <class T, int N, class A>
    struct PoolAllocator
    {
        ~PoolAllocator();
        char m_data[16];
    };
}

namespace hkgpAbstractMeshDefinitions
{
    template <class T, class Base, class Alloc>
    struct List : public Alloc
    {
        struct Item {};
        ~List() { reset(); }
        void reset();
        void* m_first;
    };
}

typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Vertex, 32, hkContainerHeapAllocator> VertexPool;
typedef hkGeometryProcessing::PoolAllocator<hkgpMeshBase::Triangle, 32, hkContainerHeapAllocator> TrianglePool;
typedef hkgpAbstractMeshDefinitions::List<hkgpMeshBase::Vertex, hkgpMeshBase::BaseVertex, VertexPool> VertexBaseList;

template <class E, class V, class T, class A>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    virtual ~hkgpAbstractMesh() {}
    void* FUN_1419638e0(uint32_t flags);

    hkgpAbstractMeshDefinitions::List<V, typename VertexBaseList::Item, VertexPool> m_vertices;   // 0x10
    hkgpAbstractMeshDefinitions::List<T, typename VertexBaseList::Item, TrianglePool> m_triangles; // 0x28
};

template <class E, class V, class T, class A>
void* hkgpAbstractMesh<E, V, T, A>::FUN_1419638e0(uint32_t flags)
{
    this->hkgpAbstractMesh::~hkgpAbstractMesh();
    if (flags & 1)
        operator delete(this, sizeof(*this));
    return this;
}

template class hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkContainerHeapAllocator>;
}   // namespace f4m_1419638e0
