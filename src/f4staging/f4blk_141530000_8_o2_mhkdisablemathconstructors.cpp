// src/f4staging/f4blk_141530000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141538ba0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141538ba0 {
// src: PC_PDB_2019 0x141538ba0 (names/layouts)
#define HK_DISABLE_MATH_CONSTRUCTORS
// Havok SDK helpers below are __forceinline: the SDK declares them HK_FORCE_INLINE.

// Closest-points query of a dynamic compound shape: walks the instance tree from the query's box and runs the
// collision dispatcher against every enabled instance that can still be closer than the best distance so far.

typedef hkUint32 hknpShapeKey;
typedef hkUint16 hknpShapeTag;

// Masks of hknpShapeKeyPath: entry n keeps the n leading bits of a shape key.
extern const hkUint32 DAT_142dbe8c0[33];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeType
{
    enum Enum
    {
        CONVEX
    };
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        SHAPE_CAST,
        AABB,
        GET_CLOSEST_POINTS_LEGACY,
        GET_CLOSEST_POINTS
    };
};

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
    __forceinline int getSize() const { return m_size; }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpBody;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_POLYTOPE_SHAPE = 1 << 0
    };

    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };

    virtual hknpShapeType::Enum getType() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
    const void* m_massConfig;
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
};

struct hknpShapeInstance
{
    enum Flags
    {
        HAS_TRANSLATION = 1 << 1,
        HAS_ROTATION = 1 << 2,
        HAS_SCALE = 1 << 3,
        FLIP_ORIENTATION = 1 << 4,
        SCALE_SURFACE = 1 << 5,
        IS_ENABLED = 1 << 6
    };

    __forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
    __forceinline bool isEnabled() const { return (getFlags() & IS_ENABLED) != 0; }
    __forceinline hknpShape::ScaleMode getScaleMode() const
    {
        return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
    }

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hknpShapeTag m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint32 m_padding5c;
    hkUint64 m_userData;
    hkUint64 m_padding68;
    hkUint64 m_padding70;
    hkUint64 m_padding78;
};

class hknpCompoundShape : public hknpShape
{
public:
    hkUint64 m_mutationSignals;
    hkUint64 m_boundingRadius;
    hkUint64 m_instanceHint;
    hkUint64 m_isMutable;
    hkUint64 m_mutationListener;
    hkUint64 m_numInstances;
    hknpShapeInstance* m_instances;
};

class hknpShapeKeyMask;
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo() {}
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }
    void setFromInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeKeyMask = 0;
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual hknpShapeTag encode(hkUint32 collisionFilterInfo, hkUint16 materialId) const;
    virtual void decode(hknpShapeTag shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
                        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey,
                        const hknpShape* shape, hknpQueryFilterData* filterDataInOut) const;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpClosestPointsQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    const hknpShape* m_shape;
};

class hknpCollisionQueryCollector : public hkReferencedObject
{
public:
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                          const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                          const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
                          const hkTransformf& queryToTarget, bool queryShapeIsBody,
                          hknpCollisionQueryCollector* collector) const;
};

class hknpShapeUtil
{
public:
    static void __cdecl calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices,
                                              int numVertices, hknpShape::ScaleMode scaleMode,
                                              hkVector4f* __restrict scaleInOut, hkReal* __restrict radiusInOut,
                                              hkVector4f* __restrict offsetOut);
};

// worldFromShape = a * b
__forceinline void setTransformMul(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    hkVector4UtilImpl<hkFloat32>::rotatePoints(a.getRotation(), &b.getColumn(0), 4, &out.getColumn(0));
    out.getTranslation().add(a.getTranslation());
}

struct hknpDynamicCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SCALED>
    struct ClosestPointsToConvexQuery
    {
        __forceinline void processLeaf(int instanceIndex, hkSimdFloat32& distanceSquaredInOut)
        {
            const hknpShapeInstance& instance = m_compoundShape->m_instances[(hkInt16)instanceIndex];
            if (instance.isEnabled())
            {
                processInstance(instance, instanceIndex, distanceSquaredInOut);
            }
        }

        __forceinline void processInstance(const hknpShapeInstance& instance, int instanceIndex,
                                           hkSimdFloat32& distanceSquaredInOut)
        {
            const hknpCompoundShape* compound = m_compoundShape;
            hknpQueryFilterData targetFilterData = *m_targetShapeFilterData;
            hknpShapeKeyPath path = m_targetShapeInfo->m_shapeKeyPath;
            path.appendSubKey(instanceIndex, compound->m_numShapeKeyBits);
            const hknpShape* shape = instance.m_shape;

            if (m_queryContext->m_shapeTagCodec)
            {
                m_shapeTagCodec->decode(instance.m_shapeTag, hknpCollisionQueryType::GET_CLOSEST_POINTS,
                                        m_targetShapeInfo->m_body, m_targetShapeInfo->m_rootShape, compound,
                                        path.m_key, shape, &targetFilterData);

                if (m_query->m_filter)
                {
                    hknpCollisionFilter::FilterInput queryInput;
                    queryInput.m_filterData = m_query->m_filterData;
                    queryInput.m_body = m_queryShapeInfo->m_body;
                    queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
                    queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
                    queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
                    queryInput.m_shape = m_query->m_shape;

                    // Q14: Bind the target info here and set its shape key before the shape.
                    const hknpShapeQueryInfo& target = *m_targetShapeInfo;
                    hknpCollisionFilter::FilterInput targetInput;
                    targetInput.m_filterData = targetFilterData;
                    targetInput.m_body = target.m_body;
                    targetInput.m_rootShape = target.m_rootShape;
                    targetInput.m_parentShape = m_compoundShape;
                    targetInput.m_shapeKey = path.m_key;
                    targetInput.m_shape = shape;

                    if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryIsBody,
                                                    queryInput, targetInput))
                    {
                        return;
                    }
                }
            }

            hkTransformf instanceToWorld;
            setTransformMul(instanceToWorld, *m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

            hknpShapeQueryInfo targetInfo(*m_targetShapeInfo);
            targetInfo.m_parentShape = m_compoundShape;
            targetInfo.m_shapeKeyPath = path;
            targetInfo.m_shapeToWorld = &instanceToWorld;
            targetInfo.m_shapeConvexRadius = shape->m_convexRadius;

            const int flags = instance.getFlags();
            if (flags & hknpShapeInstance::HAS_SCALE)
            {
                targetInfo.m_shapeIsScaled = true;
                targetInfo.m_shapeScale = instance.m_scale;
                const hknpShape::ScaleMode scaleMode = instance.getScaleMode();
                targetInfo.m_shapeScaleMode = scaleMode;
                targetInfo.m_shapeScaleOffset.setZero();
                if (shape->m_flags & hknpShape::IS_CONVEX_POLYTOPE_SHAPE)
                {
                    const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
                    hknpShapeUtil::calcScalingParameters(shape->getType(), convex->m_vertices.begin(),
                                                         convex->m_vertices.getSize(), scaleMode,
                                                         &targetInfo.m_shapeScale, &targetInfo.m_shapeConvexRadius.ref(),
                                                         &targetInfo.m_shapeScaleOffset);
                }
            }

            hkTransformf queryToTarget;
            queryToTarget._setMulInverseMul(instance.m_transform, m_queryToTarget);

            m_queryContext->m_dispatcher->getClosestPoints(m_queryContext, *m_query, *m_queryShapeInfo, shape,
                                                           targetFilterData, targetInfo, queryToTarget, m_queryIsBody,
                                                           m_collector);

            hkSimdFloat32 distance;
            distance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutHitFraction);
            distanceSquaredInOut = distance * distance;
        }

        const hknpCompoundShape* m_compoundShape;
        const hknpShape* m_queryShape;
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryIsBody;
        hknpCollisionQueryCollector* m_collector;
    };
};

template <class T0>
class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
    template <int V0, class T1>
    struct Dynamic
    {
        hkLocalArray<T1> m_stack;

        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack.back();
            m_stack.popBack();
            return v;
        }
    };
};

// src: PC_PDB_2019 (hkcdDynamicTree)
namespace hkcdDynamicTree
{
    struct Codec32
    {
        hkAabb m_aabb;

        __forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
        __forceinline unsigned short getChild(int i) const
        {
            return reinterpret_cast<const unsigned short*>(&m_aabb.m_max)[6 + i];
        }
        __forceinline unsigned short getLeafData() const { return getChild(1); }
        // The two child indices live in the w lane of the stored max corner: clear it as an integer lane.
        __forceinline void getAabb(hkAabb& aabb) const
        {
            hkIntVector maxBits;
            maxBits.load<4>(reinterpret_cast<const hkUint32*>(&m_aabb.m_max));
            maxBits.zeroComponent32<3>();
            aabb.m_min = m_aabb.m_min;
            maxBits.storeAsFloat32BitRepresentation(aabb.m_max);
        }
    };

    struct AnisotropicMetric {};

    template <int V0, class T1, class T2>
    struct DynamicStorage : public T1
    {
        typedef T2 Codec;
        hkArray<T2, hkContainerHeapAllocator> m_nodes;
        unsigned short m_firstFree;
    };

    template <class T0>
    struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, T0> {};

    struct DynamicStorage16 : public DefaultDynamicStorage<Codec32> {};

    template <class T0>
    struct Tree : public T0
    {
        typedef unsigned short Slot;
        struct NodeContext
        {
            hkAabb m_aabb;
            const Codec32* m_node;
            unsigned short m_index;
        };

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned short m_root;

        __forceinline bool isEmpty() const { return m_root == 0; }
        __forceinline const Codec32* getNode(unsigned short index, bool) const { return &this->m_nodes[index]; }
        __forceinline void setContextFromSlot(const unsigned short& slot, NodeContext& context, bool prefetch) const
        {
            context.m_index = slot;
            context.m_node = getNode(slot, prefetch);
            context.m_node->getAabb(context.m_aabb);
        }
        __forceinline void initializeRootContext(NodeContext& context, bool prefetch) const
        {
            setContextFromSlot(m_root, context, prefetch);
        }
        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool prefetch) const
        {
            setContextFromSlot(context.m_node->getChild(0), children[0], prefetch);
            setContextFromSlot(context.m_node->getChild(1), children[1], prefetch);
        }
        __forceinline void setSlotFromContext(const NodeContext& context, unsigned short& slot) const
        {
            slot = context.m_index;
        }
    };

    class DefaultTree32Storage : public Tree<DynamicStorage16> {};
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {};

template <template <int, typename> class STACK, int STACK_SIZE, int ROOT_ID>
struct hkcdTreeQueries;

template <>
struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY& m_query;
    };

    template <typename QUERY>
    struct ClosestFromAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline hkSimdFloat32 distanceSquared(const NODE& node) const
        {
            hkVector4f closest;
            closest.setSub(node.m_aabb.m_min, m_extents);
            closest.setMax(closest, m_center);
            hkVector4f expandedMax;
            expandedMax.setAdd(m_extents, node.m_aabb.m_max);
            closest.setMin(expandedMax, closest);
            return m_center.distanceToSquared(closest);
        }

        template <typename NODE>
        __forceinline bool processNode(const NODE& node, const hkVector4f& center, const hkVector4f& extents) const
        {
            hkVector4f closest;
            closest.setSub(node.m_aabb.m_min, extents);
            closest.setMax(closest, center);
            hkVector4f expandedMax;
            expandedMax.setAdd(extents, node.m_aabb.m_max);
            closest.setMin(expandedMax, closest);
            return center.distanceToSquared(closest).isLessEqual(m_distanceSquared) != 0;
        }

        template <typename NODE>
        __forceinline int processChildren(const NODE* children)
        {
            const hkSimdFloat32 d0 = distanceSquared(children[0]);
            const hkSimdFloat32 d1 = distanceSquared(children[1]);
            // Q14: Evaluate the left mask first and combine it with the conditional right mask.
            int left = d0.isLessEqual(m_distanceSquared) ? 1 : 0;
            int rt = 0;
            if (d1.isLessEqual(m_distanceSquared)) rt = 2;
            rt |= left;
            if (rt == 3)
            {
                m_selectResult = d1.isLess(d0) ? 1 : 0;
            }
            return rt;
        }

        template <typename NODE>
        __forceinline void processLeaf(const NODE& node)
        {
            this->m_query.processLeaf(node.m_node->getLeafData(), m_distanceSquared);
        }

        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_extents;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };

    template <class T0, class T1, class T2>
    static void unary(const T0& tree, T1& stackInstance, T2& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned short> StackT;
typedef QueriesT::ClosestFromAabbWrapper<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> > QueryT;

template <>
void QueriesT::unary<hknpDynamicCompoundShapeTree, StackT, QueryT>(
    const hknpDynamicCompoundShapeTree& tree,
    StackT& stackInstance,
    QueryT& query)
{
    // Q14: Bind both query vectors before testing the root and pass them to processNode.
    // Reading them through the wrapper inside processNode exchanges the tree and node registers.
    const hkVector4f& center = query.m_center;
    const hkVector4f& extents = query.m_extents;
    if (!tree.isEmpty())
    {
        hknpDynamicCompoundShapeTree::NodeContext context;
        const int stackBase = stackInstance.m_stack.getSize();
        tree.initializeRootContext(context, false);
        if (query.processNode(context, center, extents))
        {
            for (;;)
            {
                if (context.m_node->isInternal())
                {
                    hknpDynamicCompoundShapeTree::NodeContext children[2];
                    tree.fetchChildren(context, children, false);
                    switch (query.processChildren(children))
                    {
                    case 0: goto pop_label;
                    case 1: context = children[0]; continue;
                    case 2: context = children[1]; continue;
                    case 3:
                        {
                            // Q14: Save the selection before push can grow the stack. Widen
                            // the active child index after obtaining the deferred child slot.
                            const int firstChild = query.m_selectResult;
                            hkUint16* const slot = &stackInstance.push();
                            const hkLong first = firstChild;
                            tree.setSlotFromContext(children[1 - int(first)], *slot);
                            context = children[first];
                        }
                        continue;
                    }
                }
                else
                {
                    query.processLeaf(context);
                }
                pop_label:
                if (stackInstance.m_stack.getSize() <= stackBase)
                {
                    return;
                }
                tree.setContextFromSlot(stackInstance.pop(), context, false);
            }
        }
    }
}
}   // namespace f4m_141538ba0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
