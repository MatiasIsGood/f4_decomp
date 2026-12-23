// src/f4staging/f4blk_141540000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14154b090
namespace f4m_14154b090 {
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

namespace hkcdStaticTree { class DynamicStorage6 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> { typedef Slot NodeHandle; };
class hknpStaticCompoundShapeInternals {};
template <class I> struct hknpCompoundShapeInternals { template <int F> struct ClosestPointsToConvexQuery {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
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
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x14154b090
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpStaticCompoundShapeTree,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> >(
    const hknpStaticCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace f4m_14154b090

// @f4 0x14154b230
namespace f4m_14154b230 {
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

namespace hkcdStaticTree { class DynamicStorage6 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; }
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> { typedef Slot NodeHandle; };
class hknpStaticCompoundShapeInternals {};
template <class I> struct hknpCompoundShapeInternals { template <int F> struct ClosestPointsToConvexQuery {}; };

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_halfExtents;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromAabbWrapper(const hkAabb& aabb, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            aabb.getCenter(m_center);
            aabb.getHalfExtents(m_halfExtents);
            m_aabb = aabb;
            m_bestDistanceSquared = initDistSq;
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
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkAabb& aabb,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x14154b230
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hknpStaticCompoundShapeTree,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> >(
    const hknpStaticCompoundShapeTree& tree,
    const hkAabb& aabb,
    hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> > masterQuery(aabb, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace f4m_14154b230

// @f4 0x14154b800
namespace f4m_14154b800 {
extern const hkVector4 DAT_143828660; // Maximum finite float in each lane.

namespace hkcdDynamicTree
{
struct DynamicStoragePtr
{
    struct Node
    {
        hkAabb m_aabb;
        hkUlong m_parent;
        hkUlong m_left;
        hkUlong m_right;
    };

    void clear()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }

    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
};

template <typename Storage>
struct Tree : Storage
{
    Tree() { clear(); }

    void clear()
    {
        Storage::clear();
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    template <typename OtherTree>
    void copyTo(OtherTree& destination) const;

    int m_numLeaves;
    unsigned int m_path;
    hkUlong m_root;
};
}

namespace hkcdStaticTree
{
struct Codec3Axis
{
    static void pack(const hkAabb& parentBounds, const hkAabb& bounds, Codec3Axis& output);
    static void unpack(const hkAabb& parentBounds, const Codec3Axis& input, hkAabb& bounds);

    hkUint8 m_xyz[3];
};

struct Codec3Axis6 : Codec3Axis
{
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6
{
protected:
    hkArray<Codec3Axis6> m_nodes;
    hkAabb m_domain;
};

template <typename Storage>
struct Tree : Storage
{
    template <typename DynamicTree>
    void convertFromDynamicTree(const DynamicTree& source);
};
}

static_assert(sizeof(hkcdDynamicTree::DynamicStoragePtr::Node) == 64, "Dynamic tree node layout");
static_assert(sizeof(hkcdStaticTree::Codec3Axis6) == 6, "Packed tree node layout");

// src: PC_PDB_2019 0x14154b800
template <>
template <>
void hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::convertFromDynamicTree(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& source)
{
    m_nodes.clear();
    m_domain.m_min = DAT_143828660;
    m_domain.m_max.setNeg<4>(m_domain.m_min);
    if (source.m_numLeaves != 0) {
        hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> ordered;
        source.copyTo(ordered);

        const int numNodes = 2 * ordered.m_numLeaves - 1;
        hkArray<hkAabb> decodedBounds(numNodes + 1);
        decodedBounds[0] = ordered.m_nodes[1].m_aabb;
        m_nodes.setSize(numNodes);
        m_domain = decodedBounds[0];

        // Each child is encoded against its parent's reconstructed bounds.
        hkAabb* const decoded = decodedBounds.begin();
        Codec3Axis6* const nodes = m_nodes.begin();
        const hkcdDynamicTree::DynamicStoragePtr::Node* const orderedNodes = ordered.m_nodes.begin();
        for (int index = 0; index < numNodes; ++index) {
            const hkcdDynamicTree::DynamicStoragePtr::Node& node = orderedNodes[index + 1];
            const hkAabb bounds = node.m_aabb;
            const hkAabb& parentBounds = decoded[static_cast<int>(node.m_parent)];
            const hkUlong right = node.m_right;
            Codec3Axis6& packed = nodes[index];
            Codec3Axis::pack(parentBounds, bounds, packed);
            const int nextIndex = index + 1;
            Codec3Axis::unpack(parentBounds, packed, decoded[nextIndex]);

            int data = static_cast<int>(right);
            Codec3Axis6& payload = nodes[index];
            hkUint8 highData;
            if (static_cast<int>(node.m_left) != 0) {
                data = (data - index - 1) >> 1;
                highData = static_cast<hkUint8>((data >> 16) | 0x80);
                payload.m_loData = static_cast<hkUint16>(data);
            } else {
                highData = static_cast<hkUint8>((data >> 16) & 0x7f);
                payload.m_loData = static_cast<hkUint16>(data);
            }
            payload.m_hiData = highData;
        }
    }
}
}   // namespace f4m_14154b800

// @f4 0x14154bad0
namespace f4m_14154bad0 {
namespace hkcdDynamicTree
{
struct AnisotropicMetric;

template <typename Index>
struct CodecRaw
{
    typedef Index NodeIndex;

    hkAabb m_aabb;
    Index m_parent;
    Index m_children[2];

    // A free node stores its successor in the first word of its bounds.
    Index getNextFree() const { return m_aabb.m_min.getQuad().m128_u64[0]; }
    hkUint32 isInternal() const { return static_cast<hkUint32>(m_children[0]); }
};

struct CodecRawUlong : CodecRaw<hkUlong>
{};

template <int, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::NodeIndex NodeIndex;
    typedef Codec Node;

    hkArray<Codec> m_nodes;
    NodeIndex m_firstFree;
    int m_numLeaves;
    unsigned int m_path;
    NodeIndex m_root;

    hkResult reserveNodes(int numNodes);

    void clear()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
        m_root = 0;
        m_numLeaves = 0;
        m_path = 0;
    }

    NodeIndex allocateNode()
    {
        if (!m_firstFree)
            reserveNodes(1);
        const NodeIndex index = m_firstFree;
        m_firstFree = m_nodes[static_cast<int>(index)].getNextFree();
        return index;
    }
};

struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{};

template <typename Storage>
struct Tree : Storage
{
    template <typename Destination>
    void copyTo(Destination& destination) const;
};

// src: shared decorated symbol
template <>
template <>
void Tree<DynamicStoragePtr>::copyTo(Tree<DynamicStoragePtr>& destination) const
{
    typedef DynamicStoragePtr Storage;
    typedef Tree<Storage> Destination;
    typedef Storage::NodeIndex SourceIndex;
    typedef Destination::NodeIndex DestinationIndex;

    destination.clear();
    destination.reserveNodes(2 * this->m_numLeaves);
    if (this->m_root)
    {
        hkArray<DestinationIndex> parents;
        parents.setSize(this->m_nodes.getSize(), 0);
        hkInplaceArray<SourceIndex, 64> pending;
        // A null pending node ends the depth-first traversal.
        pending.pushBackUnchecked(0);
        hkUlong childSlot = 0;
        SourceIndex current = this->m_root;
        do
        {
            const Storage::Node& source = this->m_nodes.begin()[current];
            const DestinationIndex parent = parents[static_cast<int>(current)];
            const hkAabb bounds = source.m_aabb;

            const DestinationIndex index = destination.allocateNode();
            Destination::Node& node = destination.m_nodes.begin()[index];
            node.m_parent = parent;
            node.m_aabb = bounds;
            if (parent)
                destination.m_nodes.begin()[parent].m_children[childSlot] = index;
            else
                destination.m_root = index;

            const SourceIndex left = source.m_children[0];
            const SourceIndex right = source.m_children[1];
            if (source.isInternal())
            {
                parents[static_cast<int>(left)] = index;
                parents[static_cast<int>(right)] = index;
                pending.pushBack(right);
                current = left;
                childSlot = 0;
            }
            else
            {
                node.m_children[1] = right;
                node.m_children[0] = left;
                current = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (current);
    }
    destination.m_numLeaves = this->m_numLeaves;
    destination.m_path = this->m_path;
}

} // namespace hkcdDynamicTree
}   // namespace f4m_14154bad0
