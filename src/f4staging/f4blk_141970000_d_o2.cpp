// src/f4staging/f4blk_141970000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x14197d160
namespace f4m_14197d160 {
// hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int, const EdgeMatch&)
// src: PC_PDB_2019 0x14197d160 (function and parameter names)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl (HashTable, remove)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/IndexedMesh/hkgpIndexedMesh.h (hkgpIndexedMeshDefinitions, EdgeMatch)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h (hkgpTopology::Edge: canBind, start, end)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h, hkGeometryProcessing.inl, Topology/hkgpTopology.h,
//      AbstractMesh/hkgpAbstractMesh.h (every line used from those files reads the same; hkgpIndexedMesh.h is only in the 2013.2.0 SDK)

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE>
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

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

class hkgpTopology
{
public:
    typedef hkUlong Uid;

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}

        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }

        /// check if this edge can be bound to another
        __forceinline bool canBind(const Edge& edge) const { return ((!edge.isValid()) || ((start() == edge.end()) && (end() == edge.start()))); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpIndexedMeshDefinitions
{
    struct VertexBase
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        hkUlong m_index;
        hkInt32 m_lidx;
        hkInt32 m_numRefs;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkUlong m_index;
        hkInt32 m_set;
        hkInt32 m_material;
        hkInt32 m_flags;
        hkInt32 m_lidx;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
    };
};

struct hkGeometryProcessing
{
    /// A simple hash table providing fast value lookup
    template <typename ItemType, typename ContainerAlloc = hkContainerHeapAllocator>
    class HashTable
    {
    public:
        /// lookup a bucket given an hash
        __forceinline hkArray<ItemType, ContainerAlloc>& lookupBucket(int hash) { return (m_buckets[((unsigned)hash) % m_buckets.getSize()]); }

        /// remove an item given an hash and a value
        void remove(int hash, const ItemType& value);

    public:
        hkArray<hkArray<ItemType, ContainerAlloc>, ContainerAlloc> m_buckets;
        int m_numItems;
    };
};

class hkgpIndexedMesh
{
public:
    typedef hkgpIndexedMeshDefinitions::Edge Edge;

    // Edge matching
    struct EdgeMatch
    {
        __forceinline bool operator==(const EdgeMatch& other) const { return (m_edge.canBind(other.m_edge)); }
        Edge m_edge;
    };
};

template <>
void hkGeometryProcessing::HashTable<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>::remove(int hash, const hkgpIndexedMesh::EdgeMatch& value)
{
    --m_numItems;
    hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>& values = lookupBucket(hash);
    const int index = values.indexOf(value);
    if (index >= 0)
        values.removeAt(values.indexOf(value));
}
}   // namespace f4m_14197d160

// @f4 0x14197d3a0
namespace f4m_14197d3a0 {
namespace hkgpIndexedMeshDefinitions
{
struct Vertex;
}

namespace hkgpIndexedMeshInternals
{

struct DefaultEdgeCollapseInterface
{
    virtual void FUN_14197d3a0(hkgpIndexedMeshDefinitions::Vertex* vertex);
};

// src: PC_PDB_2019 0x14197d3a0
void DefaultEdgeCollapseInterface::FUN_14197d3a0(hkgpIndexedMeshDefinitions::Vertex* vertex)
{
}

} // namespace hkgpIndexedMeshInternals
}   // namespace f4m_14197d3a0

// @f4 0x14197d3b0
namespace f4m_14197d3b0 {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};
}

namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual void removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex);
};
}

// The default collapse interface keeps no vertex state.
// src: PC_PDB_2019 0x14197d3b0
void hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::removeVertex(hkgpIndexedMeshDefinitions::Vertex* apVertex)
{
}
}   // namespace f4m_14197d3b0

// @f4 0x14197d3c0
namespace f4m_14197d3c0 {
struct HashSlot_14197bf10;
struct HashTable_14197bf10;
struct HashSlot_1414b1e40;
struct HashTable_1414b1e40;

struct HashSlot_14197d3c0
{
    uint32_t value;
};

struct HashTable_14197d3c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7140(HashSlot_14197bf10*, void*, HashTable_14197bf10*, int, int);

HashSlot_14197d3c0* FUN_14197d3c0(HashTable_14197d3c0* table, HashSlot_14197d3c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        FUN_1414d7140(reinterpret_cast<HashSlot_14197bf10*>((HashSlot_1414b1e40*)slot), reinterpret_cast<char*>(&DAT_14382a4d0), reinterpret_cast<HashTable_14197bf10*>((HashTable_1414b1e40*)table), capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_14197d3c0

// @f4 0x14197d440
namespace f4m_14197d440 {
enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };

struct hkResult
{
    hkResult(hkResultEnum e) throw() : m_enum(e) {}
    hkResultEnum m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkgpIndexedMeshDefinitions { struct Triangle; };

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult reserveExactly(int size);
};

// src: PC_PDB_2019 0x14197d440
template <>
hkResult hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>::reserveExactly(int size)
{
    if (this->getCapacity() < size)
        return hkArrayUtil::_reserve(DAT_14382a4d0, this, size, sizeof(void*));
    return hkResult(HK_SUCCESS);
}
}   // namespace f4m_14197d440

// @f4 0x14197d4a0
namespace f4m_14197d4a0 {
struct Elem16 {
    hkUint64 a;
    hkUint64 b;
};

struct BucketTable {
    hkArray<hkArray<Elem16>> m_buckets;
    int m_count;

    void FUN_14197d4a0(int numBuckets);
};

void BucketTable::FUN_14197d4a0(int numBuckets) {
    m_buckets.clear();
    m_count = 0;
    m_buckets.setSize(numBuckets);
    for (int i = 0; i < numBuckets; ++i) {
        m_buckets[i].clear();
    }
}
}   // namespace f4m_14197d4a0

// @f4 0x14197d640
namespace f4m_14197d640 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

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

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return DAT_14382a4d0;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14197d640
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};

class hkgpIndexedMesh
{
public:
    // A 16-byte edge match record.
    struct EdgeMatch
    {
        uint64_t unk00;
        uint64_t unk08;
    };
};

template void hkArray<hkArray<hkgpIndexedMesh::EdgeMatch, hkContainerHeapAllocator>, hkContainerHeapAllocator>::setSize(int n);
}   // namespace f4m_14197d640

// @f4 0x14197d810
namespace f4m_14197d810 {
namespace hkgpIndexedMeshDefinitions {
// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Vertex), 32 bytes
struct Vertex {
    uint8_t m_data[32];
};

// src: PC_PDB_2019 (hkgpIndexedMeshDefinitions::Triangle)
struct Triangle {
    uint8_t m_data[16];
};
}

// src: PC_PDB_2019 (hkArrayBase<T>)
template <class T>
class hkArrayBase {
public:
    uint8_t m_data[16];
};

namespace hkgpIndexedMeshInternals {
// src: PC_PDB_2019 (DefaultEdgeCollapseInterface), 8 bytes
class DefaultEdgeCollapseInterface {
public:
    virtual bool validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                  const hkgpIndexedMeshDefinitions::Vertex* apVertexB);
};
}

// Any triangle set is acceptable to the default interface.
// src: PC_PDB_2019 0x14197d810
bool hkgpIndexedMeshInternals::DefaultEdgeCollapseInterface::validTriangleSet(const hkArrayBase<hkgpIndexedMeshDefinitions::Triangle*>& triangles,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexA,
                                                                              const hkgpIndexedMeshDefinitions::Vertex* apVertexB)
{
    return true;
}
}   // namespace f4m_14197d810

// @f4 0x14197d820
namespace f4m_14197d820 {
// src: PC_PDB_2019 0x14197d820

struct VertexBase
{
    int unk00;
    int unk04;
};

struct Vertex : VertexBase
{
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle
{
    __int64 unk00;
    __int64 unk08;
    Vertex* m_vertices[1];
};

Vertex* FUN_14197d820(const Triangle* p, int i)
{
    return p->m_vertices[i];
}
}   // namespace f4m_14197d820

// @f4 0x14197d8d0
namespace f4m_14197d8d0 {
// src: PC_PDB_2019 0x14197d8d0
// hkMatrix4f::set(hkQsTransformf const&)

extern const __m128 DAT_143828480;

class hkVector4f { public: __m128 m_quad; };
class hkQuaternionf { public: __m128 m_quad; };
class hkRotationf {
public:
    hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2;
    void set(const hkQuaternionf& q);
};
class hkQsTransformf {
public:
    hkVector4f m_translation; hkQuaternionf m_rotation; hkVector4f m_scale;
};
class hkMatrix4f {
public:
    hkVector4f m_col0; hkVector4f m_col1; hkVector4f m_col2; hkVector4f m_col3;
    void set(const hkQsTransformf& qst);
};

static inline __m128 clearW(__m128 v) {
    return _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(v), 4), 4));
}

void hkMatrix4f::set(const hkQsTransformf& qst)
{
    hkRotationf rotMatrix; rotMatrix.set(qst.m_rotation);

    __m128 sx = _mm_shuffle_ps(_mm_load_ps((const float*)&qst.m_scale), _mm_load_ps((const float*)&qst.m_scale), 0);
    __m128 sy = _mm_shuffle_ps(qst.m_scale.m_quad, qst.m_scale.m_quad, 0x55);
    __m128 sz = _mm_shuffle_ps(qst.m_scale.m_quad, qst.m_scale.m_quad, 0xaa);

    __m128 c0 = _mm_mul_ps(sx, rotMatrix.m_col0.m_quad);
    __m128 v0 = clearW(c0); m_col0.m_quad = v0;
    m_col1.m_quad = clearW(_mm_mul_ps(rotMatrix.m_col1.m_quad, sy));
    m_col2.m_quad = clearW(_mm_mul_ps(rotMatrix.m_col2.m_quad, sz));
    __m128 t = qst.m_translation.m_quad;
    __m128 hi = _mm_unpackhi_ps(t, DAT_143828480);
    m_col3.m_quad = _mm_shuffle_ps(t, hi, 0xc4);
}
}   // namespace f4m_14197d8d0

// @f4 0x14197da10
namespace f4m_14197da10 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 value;
};

struct hkMatrix4f
{
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

void FUN_14197da10(hkMatrix4f *object, const float *source)
{
    object->m_col0.value = _mm_load_ps(source);
    object->m_col1.value = _mm_load_ps(source + 4);
    object->m_col2.value = _mm_load_ps(source + 8);
    object->m_col3.value = _mm_load_ps(source + 12);
}
}   // namespace f4m_14197da10

// @f4 0x14197da40
namespace f4m_14197da40 {
class hkVector4f {
public:
    void load4(const double* p) { m_quad = _mm_movelh_ps(_mm_cvtpd_ps(_mm_load_pd(p)), _mm_cvtpd_ps(_mm_load_pd(p + 2))); }
    __m128 m_quad;
};
class hkMatrix4f {
public:
    void set4x4ColumnMajor(const double* p);
    hkVector4f m_col0, m_col1, m_col2, m_col3;
};

// src: PC_PDB_2019 0x14197da40
void hkMatrix4f::set4x4ColumnMajor(const double* p) {
    m_col0.load4(p);
    m_col1.load4(p + 4);
    m_col2.load4(p + 8);
    m_col3.load4(p + 12);
}
}   // namespace f4m_14197da40

// @f4 0x14197da90
namespace f4m_14197da90 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h, Common/Base/Types/hkBaseTypes.h

typedef float hkFloat32;
typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(hkVector4fParameter v) { m_quad = v.m_quad; }

    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    void setRows(hkVector4fParameter r0, hkVector4fParameter r1, hkVector4fParameter r2, hkVector4fParameter r3);
    void setTranspose(const hkMatrix4f& s);

    // src: PC_PDB_2019 0x14197da90
    void get4x4RowMajor(hkFloat32* d) const;

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

inline void hkMatrix4f::setRows(hkVector4fParameter r0, hkVector4fParameter r1, hkVector4fParameter r2,
                                hkVector4fParameter r3)
{
    hkVector4f c0 = r0;
    hkVector4f c1 = r1;
    hkVector4f c2 = r2;
    hkVector4f c3 = r3;
    _MM_TRANSPOSE4_PS(c0.m_quad, c1.m_quad, c2.m_quad, c3.m_quad);
    m_col0 = c0;
    m_col1 = c1;
    m_col2 = c2;
    m_col3 = c3;
}

inline void hkMatrix4f::setTranspose(const hkMatrix4f& s)
{
    setRows(s.getColumn<0>(), s.getColumn<1>(), s.getColumn<2>(), s.getColumn<3>());
}

// src: PC_PDB_2019 0x14197da90 (function name)
// src: PDB 1.10.155 (parameter names)
void hkMatrix4f::get4x4RowMajor(hkFloat32* d) const
{
    hkMatrix4f t;
    t.setTranspose(*this);
    _mm_store_ps(d, t.m_col0.m_quad);
    _mm_store_ps(d + 4, t.m_col1.m_quad);
    _mm_store_ps(d + 8, t.m_col2.m_quad);
    _mm_store_ps(d + 12, t.m_col3.m_quad);
}
}   // namespace f4m_14197da90

// @f4 0x14197dc40
namespace f4m_14197dc40 {
void FUN_1419ed500(void*, void*, void*);

void* FUN_14197dc40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1419ed500(apArg2, apArg3, apArg1);
    return apArg2;
}
}   // namespace f4m_14197dc40

// @f4 0x14197dc70
namespace f4m_14197dc70 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkMatrix4f
{
public:
    void transpose();

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: PC_PDB_2019 0x14197dc70
void hkMatrix4f::transpose()
{
    _MM_TRANSPOSE4_PS(m_col0.m_quad, m_col1.m_quad, m_col2.m_quad, m_col3.m_quad);
}
}   // namespace f4m_14197dc70

// @f4 0x14197dcc0
namespace f4m_14197dcc0 {
// src: Havok 2014.1.0 SDK, Common/Base/Math/Matrix/hkMatrix4f.h and hkMatrix4f.inl,
// Common/Base/Math/Vector/hkVector4f.h and hkVector4f.inl, Common/Base/Math/Vector/Sse/hkSseVector4.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

class hkVector4f;
typedef const hkVector4f& hkVector4fParameter;

class hkVector4f
{
public:
    void setAdd(hkVector4fParameter v0, hkVector4fParameter v1) { m_quad = _mm_add_ps(v0.m_quad, v1.m_quad); }
    void add(hkVector4fParameter a) { setAdd(*this, a); }

    hkQuadFloat32 m_quad;
};

class hkMatrix4f
{
public:
    template <int I>
    const hkVector4f& getColumn() const;

    // src: PC_PDB_2019 0x14197dcc0
    void add(const hkMatrix4f& a);

protected:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

template <>
inline const hkVector4f& hkMatrix4f::getColumn<0>() const
{
    return m_col0;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<1>() const
{
    return m_col1;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<2>() const
{
    return m_col2;
}

template <>
inline const hkVector4f& hkMatrix4f::getColumn<3>() const
{
    return m_col3;
}

// src: PC_PDB_2019 0x14197dcc0 (function name)
void hkMatrix4f::add(const hkMatrix4f& a)
{
    m_col0.add(a.getColumn<0>());
    m_col1.add(a.getColumn<1>());
    m_col2.add(a.getColumn<2>());
    m_col3.add(a.getColumn<3>());
}
}   // namespace f4m_14197dcc0

// @f4 0x14197dd00
namespace f4m_14197dd00 {
class hkVector4f
{
public:
    void sub(const hkVector4f& v) { m_quad = _mm_sub_ps(m_quad, v.m_quad); }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    void sub(const hkMatrix4f& a);

    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

// src: PC_PDB_2019 0x14197dd00
void hkMatrix4f::sub(const hkMatrix4f& a)
{
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
}   // namespace f4m_14197dd00

// @f4 0x14197dd40
namespace f4m_14197dd40 {
struct Float4_14197dd40 {
    float x;
    float y;
    float z;
    float w;
};

struct Matrix4_14197dd40 {
    Float4_14197dd40 rows[4];
};

static inline bool IsOrdered_14197dd40(const Float4_14197dd40& v)
{
    __m128 value = _mm_load_ps(&v.x);
    __m128 ordered = _mm_cmpord_ps(value, value);
    return _mm_movemask_ps(ordered) == 0xf;
}

bool FUN_14197dd40(const Matrix4_14197dd40* m)
{
    return IsOrdered_14197dd40(m->rows[0])
        && IsOrdered_14197dd40(m->rows[1])
        && IsOrdered_14197dd40(m->rows[2])
        && IsOrdered_14197dd40(m->rows[3]);
}
}   // namespace f4m_14197dd40

// @f4 0x14197dd90
namespace f4m_14197dd90 {
// src: PC_PDB_2019 0x14197dd90

extern __m128 DAT_143828650;
struct Vec4 { __m128 v[4]; };

uint32_t FUN_14197dd90(const Vec4* self) {
    uint32_t result = 0;
    __m128 a = _mm_shuffle_ps(self->v[2], self->v[2], 0xff);
    __m128 b = _mm_shuffle_ps(self->v[3], self->v[3], 0xff);
    __m128 c = _mm_shuffle_ps(self->v[0], self->v[0], 0xff);
    __m128 d = _mm_shuffle_ps(self->v[1], self->v[1], 0xff);
    __m128 t = _mm_unpacklo_ps(a, b);
    __m128 u = _mm_unpacklo_ps(c, d);
    __m128 r = _mm_movelh_ps(u, t);
    __m128 eq = _mm_cmpeq_ps(r, DAT_143828650);
    result = ((_mm_movemask_ps(eq) & 7) == 7) ? 1 : 0;
    return result;
}
}   // namespace f4m_14197dd90

// @f4 0x14197ddd0
namespace f4m_14197ddd0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f
{
    __m128 value;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;

    __m128 FUN_14197ddd0() const;
};

__m128 hkMatrix4f::FUN_14197ddd0() const
{
    __m128 row = m_col1.value;
    return _mm_shuffle_ps(row, row, 0xff);
}
}   // namespace f4m_14197ddd0

// @f4 0x14197dde0
namespace f4m_14197dde0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkSimdFloat32
{
    __m128 value;
};

struct hkMatrix4f
{
    uint8_t unknown000[0x20];
    __m128 unknown020;
    uint8_t unknown030[0x30];

    const hkSimdFloat32 FUN_14197dde0() const;
};

const hkSimdFloat32 hkMatrix4f::FUN_14197dde0() const
{
    __m128 value = unknown020;
    value = _mm_shuffle_ps(value, value, 0xff);
    hkSimdFloat32 result;
    result.value = value;
    return result;
}
}   // namespace f4m_14197dde0

// @f4 0x14197ddf0
namespace f4m_14197ddf0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hkVector4f {
    __m128 value;
};

struct hkSimdFloat32 {
    __m128 value;
};

class hkMatrix4f {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
    const hkSimdFloat32 FUN_14197ddf0() const;
};

const hkSimdFloat32 hkMatrix4f::FUN_14197ddf0() const
{
    __m128 column = m_col3.value;
    hkSimdFloat32 result;
    result.value = _mm_shuffle_ps(column, column, 0xff);
    return result;
}
}   // namespace f4m_14197ddf0

// @f4 0x14197de10
namespace f4m_14197de10 {
struct Matrix_14197de10
{
    __m128 row0;                  
    __m128 row1;                  
    __m128 row2;                  
    __m128 row3;                  
};

void FUN_14197de10(Matrix_14197de10* matrix, __m128* out)
{
    __m128 r0 = _mm_shuffle_ps(matrix->row0, matrix->row0, 0xff);
    __m128 r1 = _mm_shuffle_ps(matrix->row1, matrix->row1, 0xff);
    __m128 r2 = _mm_shuffle_ps(matrix->row2, matrix->row2, 0xff);
    __m128 r3 = _mm_shuffle_ps(matrix->row3, matrix->row3, 0xff);
    __m128 lo = _mm_unpacklo_ps(r0, r1);
    __m128 hi = _mm_unpacklo_ps(r2, r3);
    *out = _mm_movelh_ps(lo, hi);
}
}   // namespace f4m_14197de10
