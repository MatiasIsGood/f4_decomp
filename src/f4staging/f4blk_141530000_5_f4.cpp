// src/f4staging/f4blk_141530000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x141535840
namespace f4m_141535840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" const __m128 DAT_143828570;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return DAT_14382a4d0;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), DAT_143828570);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), DAT_143828570);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    struct Tree {
        struct Slot {
            hkVector4f m_vecs[3];
        };
    };
}

struct hknpDynamicCompoundShapeTree {
    typedef uint16_t NodeHandle;
    uint64_t m_treeWords[5];
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
    typedef Slot NodeHandle;
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static void aabbOverlapsNearMiss(const TREE& tree, const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb);

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query)
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> masterQuery(aabb, query);
        unary(tree, masterQuery);
    }
};

struct hknpDynamicCompoundShapeInternals {
    typedef hknpDynamicCompoundShape ShapeType;
};
class hknpStaticCompoundShapeInternals {
public:
    typedef hknpStaticCompoundShape ShapeType;
};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    typedef typename INTERNALS::ShapeType ShapeType;

    template <int FILTER>
    struct Accessor {
        const ShapeType* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const ShapeType& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER, class COLLECTOR>
    struct AabbOverlaps : public Accessor<FILTER> {
        COLLECTOR* m_collector;
        hkAabb m_aabb;
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpAabbQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const ShapeType& targetShape,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hknpQueryFilterData& targetShapeFilterData,
            COLLECTOR* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_aabb = query.m_aabb;
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_collector = collector;
        }
    };

    template <int FILTER, class COLLECTOR>
    static __forceinline void queryAabbImplInline(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb)
    {
        AabbOverlaps<FILTER, COLLECTOR> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        if (nearMissAabb) {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
        } else {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery);
        }
    }

    template <int FILTER, class COLLECTOR>
    static void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb);
};

// src: PC_PDB_2019 0x141535840
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImpl<0, hkArray<unsigned int, hkContainerHeapAllocator> >(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape& targetShape,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    hkArray<unsigned int, hkContainerHeapAllocator>* collector,
    hkAabb* nearMissAabb)
{
    queryAabbImplInline<0, hkArray<unsigned int, hkContainerHeapAllocator> >(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector, nearMissAabb);
}
}   // namespace f4m_141535840

// @f4 0x141535a20
namespace f4m_141535a20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t DAT_145b02960;
extern "C" const __m128 DAT_143828570;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator DAT_14382a4d0;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return DAT_14382a4d0;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), DAT_143828570);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), DAT_143828570);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
class hkTransformf;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

namespace hkcdStaticTree {
    class DynamicStorage6 {};
    template <class STORAGE>
    struct Tree {
        struct Slot {
            hkVector4f m_vecs[3];
        };
    };
}

struct hknpDynamicCompoundShapeTree {
    typedef uint16_t NodeHandle;
    uint64_t m_treeWords[5];
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {
    typedef Slot NodeHandle;
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShape : public hknpShape {
public:
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hkArray<unsigned int, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(
        struct hknpCollisionQueryContext* queryContext,
        const struct hknpAabbQuery& query,
        const struct hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const struct hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hkAabb* nmpInOut) const;

    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpAabbQuery : public hknpCollisionQuery {
    hkAabb m_aabb;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
        hkAabb m_aabb;

        __forceinline AabbOverlapsNoEarlyExitWrapper(const hkAabb& aabb, QUERY& query)
            : m_query(&query)
        {
            m_aabb = aabb;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static void aabbOverlapsNearMiss(const TREE& tree, const hkAabb& aabb, QUERY& query, hkAabb& nearMissAabb);

    template <class TREE, class QUERY>
    static __forceinline void aabbOverlapsNoEarlyExit(const TREE& tree, const hkAabb& aabb, QUERY& query)
    {
        AabbOverlapsNoEarlyExitWrapper<QUERY> masterQuery(aabb, query);
        unary(tree, masterQuery);
    }
};

struct hknpDynamicCompoundShapeInternals {
    typedef hknpDynamicCompoundShape ShapeType;
};
class hknpStaticCompoundShapeInternals {
public:
    typedef hknpStaticCompoundShape ShapeType;
};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    typedef typename INTERNALS::ShapeType ShapeType;

    template <int FILTER>
    struct Accessor {
        const ShapeType* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const ShapeType& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER, class COLLECTOR>
    struct AabbOverlaps : public Accessor<FILTER> {
        COLLECTOR* m_collector;
        hkAabb m_aabb;
        hknpCollisionQueryContext* m_queryContext;
        const hknpAabbQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpAabbQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const ShapeType& targetShape,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hknpQueryFilterData& targetShapeFilterData,
            COLLECTOR* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_aabb = query.m_aabb;
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_collector = collector;
        }
    };

    template <int FILTER, class COLLECTOR>
    static __forceinline void queryAabbImplInline(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb)
    {
        AabbOverlaps<FILTER, COLLECTOR> cmpQuery;
        cmpQuery.initialize(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector);
        if (nearMissAabb) {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNearMiss(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery, *nearMissAabb);
        } else {
            hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbOverlapsNoEarlyExit(
                targetShape.m_boundingVolumeData->m_tree, cmpQuery.m_aabb, cmpQuery);
        }
    }

    template <int FILTER, class COLLECTOR>
    static void queryAabbImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const ShapeType& targetShape,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        COLLECTOR* collector,
        hkAabb* nearMissAabb);
};

// src: PC_PDB_2019 0x141535a20
template <>
template <>
void hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::queryAabbImpl<0, hknpCollisionQueryCollector >(
    hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape& targetShape,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    hknpCollisionQueryCollector* collector,
    hkAabb* nearMissAabb)
{
    queryAabbImplInline<0, hknpCollisionQueryCollector >(queryContext, query, queryShapeInfo, targetShape, targetShapeInfo, targetShapeFilterData, collector, nearMissAabb);
}
}   // namespace f4m_141535a20

// @f4 0x141535da0
namespace f4m_141535da0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_1415364c0(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141535da0(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_1415364c0(object, &array, argument);
}
}   // namespace f4m_141535da0

// @f4 0x141535ed0
namespace f4m_141535ed0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

// Heap allocator interface used to release array storage.
struct HeapAllocator {
    virtual void slot_0();
    virtual void slot_1();
    virtual void slot_2();
    virtual void slot_3();
    virtual void Free(void* memory, int bytes);
};

struct ContainerAllocator : HeapAllocator {
};

extern ContainerAllocator DAT_14382a4d0;

inline HeapAllocator& containerAllocator()
{
    return DAT_14382a4d0;
}

struct StackAllocator;
void* FUN_141506f20(StackAllocator* stack, int bytes);
void FUN_141507190(StackAllocator* stack, void* block, int bytes);

struct StackAllocator {
    void* field_00;
    void* field_08;
    int slabSize;
    char* current;
    char* limit;
    char* lastBlock;

    __forceinline void* fastBlockAlloc(int numBytes)
    {
        int bytes = (numBytes + 15) & ~15;
        char* next = current + bytes;
        if (bytes <= slabSize && next <= limit) {
            void* result = current;
            current = next;
            return result;
        }
        return FUN_141506f20(this, bytes);
    }

    __forceinline void fastBlockFree(void* block, int numBytes)
    {
        int rounded = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + rounded == current && lastBlock != block) {
            current = static_cast<char*>(block);
        } else {
            FUN_141507190(this, block, rounded);
        }
    }
};

__forceinline uint16_t* allocateStack(int count)
{
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    int bytes = (count * 2 + 127) & ~127;
    return static_cast<uint16_t*>(stack->fastBlockAlloc(bytes));
}

__forceinline void deallocateStack(uint16_t* block, int count)
{
    int bytes = (count * 2 + 127) & ~127;
    StackAllocator* stack = static_cast<StackAllocator*>(TlsGetValue(DAT_145b02960));
    stack->fastBlockFree(block, bytes);
}

// Array whose storage is taken from the per-thread stack allocator.
struct LocalArray {
    uint16_t* data;
    int size;
    int capacityAndFlags;
    uint16_t* localMemory;
    int initialCapacity;

    __forceinline LocalArray(int capacity)
        : data(0), size(0), capacityAndFlags(0x80000000), initialCapacity(capacity)
    {
        data = capacity != 0 ? allocateStack(capacity) : 0;
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    __forceinline ~LocalArray()
    {
        if (localMemory == data) {
            size = 0;
        }
        deallocateStack(localMemory, initialCapacity);
        size = 0;
        if (capacityAndFlags >= 0) {
            containerAllocator().Free(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

void FUN_141536e10(void* object, LocalArray* array, void* argument);

// Fills a temporary local array through a helper call and releases it.
void FUN_141535ed0(void* object, void* argument)
{
    LocalArray array(0x40);
    FUN_141536e10(object, &array, argument);
}
}   // namespace f4m_141535ed0
