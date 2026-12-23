// src/f4staging/f4blk_141520000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141523020
namespace f4m_141523020 {
extern "C" uint32_t DAT_145b02f18;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

















class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;
struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpDynamicCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpDynamicCompoundShapeData : public hkReferencedObject {
public:
    hknpDynamicCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpDynamicCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpDynamicCompoundShapeData* m_boundingVolumeData;

    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpDynamicCompoundShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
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

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.getColumn(0).m_quad = _mm_mul_ps(sx, T.getColumn(0).m_quad);
        out.getColumn(1).m_quad = _mm_mul_ps(sy, T.getColumn(1).m_quad);
        out.getColumn(2).m_quad = _mm_mul_ps(sz, T.getColumn(2).m_quad);
        out.getTranslation().m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.getTranslation().m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

struct hknpDynamicCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpDynamicCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpDynamicCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };
};

// src: PC_PDB_2019 0x141523020
void hknpDynamicCompoundShape::getClosestPointsImpl(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpDynamicCompoundShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpDynamicCompoundShape& compoundShape = *targetShape;
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_141523020

// @f4 0x141523d90
namespace f4m_141523d90 {

template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
namespace hkcdDynamicTree {
    template<class T0> struct DefaultDynamicStorage;
}
namespace hkcdDynamicTree {
    template<int V0, class T1, class T2> struct DynamicStorage;
}
namespace hkcdDynamicTree {
    template<class T0> struct Tree;
}
template<class T0> struct hkFreeListArrayElement;
class hkRefCountedProperties;
struct hkSignal;
struct hkSignal0;
struct hkSlot;
namespace hkcdDynamicTree {
    struct AnisotropicMetric;
}
namespace hkcdDynamicTree {
    struct Codec32;
}
namespace hkcdDynamicTree {
    class DefaultTree32Storage;
}
namespace hkcdDynamicTree {
    struct DynamicStorage16;
}
struct hknpCollisionDispatchType;
class hknpCompositeShape;
class hknpCompoundShape;
class hknpDynamicCompoundShape;
struct hknpDynamicCompoundShapeData;
struct hknpDynamicCompoundShapeTree;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
class hknpShapeSignals;
template<> struct hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance>
{
    hkArray<hkFreeListArrayElement<hknpShapeInstance>,hkContainerHeapAllocator> m_elements;
    int m_firstFree;
};
struct hknpCollisionDispatchType
{
    enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum {};
    hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};
struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const > m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];
};
template<> class hkPtrAndInt<hkSlot,unsigned int,3>
{
public:
    unsigned __int64 m_ptrAndInt;
};
struct hkSlot
{
    virtual ~hkSlot();
    hkPtrAndInt<hkSlot,unsigned int,3> m_next;
    void* m_object;
};
struct hkSignal
{
    hkPtrAndInt<hkSlot,unsigned int,3> m_slots;
};
struct hkSignal0 : public hkSignal
{
};
template<> struct hkSignal1<unsigned char> : public hkSignal
{
};
class hknpShapeSignals
{
public:
    struct ShapeDestroyedSignal;
    struct ShapeMutatedSignal;
    struct ShapeMutatedSignal : public hkSignal1<unsigned char>
    {
    };
    struct ShapeDestroyedSignal : public hkSignal0
    {
    };
    hknpShapeSignals::ShapeMutatedSignal m_shapeMutated;
    hknpShapeSignals::ShapeDestroyedSignal m_shapeDestroyed;
};
class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance,hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>,8,hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;
};
class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
protected:
    void removeInstancesFromBoundingVolume(hkHandle<short,32767,hknpShapeInstanceIdDiscriminant> const * instanceIds, int numIds);
public:
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};
class hkRefCountedProperties
{
public:
    struct Entry;
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short m_key;
        unsigned short m_flags;
    };
    hkArray<hkRefCountedProperties::Entry,hkContainerHeapAllocator> m_entries;
};
struct hknpShapeInstanceIdDiscriminant
{
};
namespace hkcdDynamicTree {
    struct Codec32
    {
        hkAabb m_aabb;
    };
}
namespace hkcdDynamicTree {
    struct AnisotropicMetric
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32> : public hkcdDynamicTree::AnisotropicMetric
    {
        hkArray<hkcdDynamicTree::Codec32,hkContainerHeapAllocator> m_nodes;
        unsigned short m_firstFree;
    };
}
namespace hkcdDynamicTree {
    template<> struct DefaultDynamicStorage<hkcdDynamicTree::Codec32> : public hkcdDynamicTree::DynamicStorage<0,hkcdDynamicTree::AnisotropicMetric,hkcdDynamicTree::Codec32>
    {
    };
}
namespace hkcdDynamicTree {
    struct DynamicStorage16 : public hkcdDynamicTree::DefaultDynamicStorage<hkcdDynamicTree::Codec32>
    {
    };
}
namespace hkcdDynamicTree {
    template<> struct Tree<hkcdDynamicTree::DynamicStorage16> : public hkcdDynamicTree::DynamicStorage16
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned short m_root;
    };
}
namespace hkcdDynamicTree {
    class DefaultTree32Storage : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>
    {
    public:
    };
}
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage
{
};
struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

typedef hknpSparseCompactMap<unsigned short> hkl_t7;
typedef hkSignal1<unsigned char> hkl_t13;
typedef hkPtrAndInt<hkSlot,unsigned int,3> hkl_t16;
template<class V> struct hkFreeListArrayElement { V m_pod; };   // src: Havok 2014 SDK Common/Base/Container/FreeListArray/hkFreeListArray.h (hkFreeListArrayElement)

namespace hkcdDynamicTree {
typedef Tree<DynamicStorage16> Tree16;
typedef Codec32 Node;

static inline Node* getNode(Tree16& t, unsigned short i) { return t.m_nodes.begin() + i; }
static inline unsigned short getIndex(Tree16& t, const Node* n) { return (unsigned short)(n - t.m_nodes.begin()); }
static inline unsigned short getParent(const Node* n) { return (unsigned short)n->m_aabb.m_min.getInt24W(); }
static inline void setParent(Node* n, unsigned short p) { n->m_aabb.m_min.setInt24W(p); }
static inline unsigned short getChild(const Node* n, int i) { return ((const unsigned short*)&n->m_aabb.m_max)[6 + i]; }
static inline void setChild(Node* n, int i, unsigned short c) { ((unsigned short*)&n->m_aabb.m_max)[6 + i] = c; }
static inline void getAabb(const Node* n, hkAabb& out) { out.m_max.setXYZ_0(n->m_aabb.m_max); out.m_min = n->m_aabb.m_min; }
static inline void releaseNode(Tree16& t, unsigned short i) {
    *reinterpret_cast<unsigned short*>(&t.m_nodes[(int)i]) = t.m_firstFree;
    t.m_firstFree = i;
}
static inline int internalIndex(Tree16& t, unsigned short parent, unsigned short child) {
    return getChild(getNode(t, parent), 1) == child;
}
static inline void replaceChild(Tree16& t, unsigned short parent, unsigned short oldChild, unsigned short newChild) {
    setChild(getNode(t, parent), internalIndex(t, parent, oldChild), newChild);
}
static inline hkBool32 updateContain(Tree16& t, unsigned short index, const hkAabb& aabb) {
    Node* n = getNode(t, index);
    hkAabb u;
    getAabb(getNode(t, getChild(n, 0)), u);
    hkAabb c1;
    getAabb(getNode(t, getChild(n, 1)), c1);
    u.m_min.setMin(u.m_min, c1.m_min);
    u.m_max.setMax(u.m_max, c1.m_max);
    n->m_aabb.m_min.setXYZ(u.m_min);
    n->m_aabb.m_max.setXYZ(u.m_max);
    return u.contains(aabb);
}
static inline void remove(Tree16& t, unsigned short leaf) {
    hkAabb aabb;
    getAabb(getNode(t, leaf), aabb);
    if (leaf != t.m_root) {
        Node* lf = getNode(t, leaf);
        Node* parent = getNode(t, getParent(lf));
        Node* sibling = getNode(t, getChild(parent, 1 - internalIndex(t, getParent(lf), leaf)));
        if (getParent(parent)) {
            setParent(sibling, getParent(parent));
            replaceChild(t, getParent(parent), getParent(lf), getIndex(t, sibling));
            releaseNode(t, getParent(lf));
            parent = getNode(t, getParent(sibling));
            do {
                unsigned short newParent = getParent(parent);
                unsigned short index = getIndex(t, parent);
                if (updateContain(t, index, aabb))
                    break;
                parent = newParent ? getNode(t, newParent) : 0;
            } while (parent);
        } else {
            releaseNode(t, t.m_root);
            t.m_root = getIndex(t, sibling);
            setParent(sibling, 0);
        }
    } else {
        t.m_root = 0;
    }
    releaseNode(t, leaf);
    --t.m_numLeaves;
}
}

// src: rebuilt from the listing and PDB layouts (hkcddynamictree.h:307 and .inl:1119 internalRemove, inlined)
void hknpDynamicCompoundShape::removeInstancesFromBoundingVolume(const hkHandle<short,32767,hknpShapeInstanceIdDiscriminant>* instanceIds, int numIds)
{
    for (int i = 0; i < numIds; i++) {
        hknpShapeInstance& instance = m_instances.m_elements[instanceIds[i].value()].m_pod;
        hkcdDynamicTree::remove(m_boundingVolumeData->m_aabbTree, (unsigned short)instance.m_transform.getTranslation().getInt24W());
        instance.m_transform.getTranslation().setInt24W(0xffffff);
    }
}


}   // namespace f4m_141523d90
