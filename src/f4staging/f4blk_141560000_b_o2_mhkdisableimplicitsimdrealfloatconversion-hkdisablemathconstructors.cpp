// src/f4staging/f4blk_141560000_b_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14156b800
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14156b800 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}
class hknpShapeKeyMask;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
class hknpShape;

typedef hkUint32 hknpShapeKey;

extern const hkUint32 DAT_142dbe8c0[];

struct hknpMaterialIdDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpShapeInstanceIdDiscriminant;
typedef hkHandle<hkInt16, 0x7fff, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

struct hknpCollisionQueryType
{
    enum Enum { UNDEFINED, RAY_CAST, SHAPE_CAST, POINT, GET_CLOSEST_POINTS, QUERY_AABB };
};

struct hknpCollisionDispatchType
{
    enum Enum { NONE, CONVEX, COMPOSITE, DISTANCE_FIELD, USER };
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId = hknpMaterialId::invalid(); }

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpShapeKeyPath
{
public:
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline hknpShapeKey getKey() const { return m_key; }

    __forceinline hknpShapeKey makeKey(hknpShapeKey subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hknpShapeKey) * 8 - (m_size + subKeySize))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    __forceinline void appendSubKey(hknpShapeKey subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    __forceinline hknpShapeQueryInfo() {}
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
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
    }

    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hknpShapeKey> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual int filterBodyPairs(void* pairs, int numPairs, void* world) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void init();
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hknpShapeKey shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hknpShapeKey m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpShapeType
{
    enum Enum { CONVEX };
};

class hkcdVertex : public hkVector4f
{
};

template <typename T>
class hkRelArray
{
public:
    __forceinline T* begin() const { return reinterpret_cast<T*>(reinterpret_cast<hkUint8*>(const_cast<hkRelArray*>(this)) + m_offset); }
    __forceinline int getSize() const { return m_size; }

    hkUint16 m_size;
    hkUint16 m_offset;
};

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum
    {
        IS_CONVEX_SHAPE = 1 << 0
    };

    enum ScaleMode
    {
        SCALE_SURFACE,
        SCALE_VERTICES
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    virtual void* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const void* getSupportVertices(void* vertexBuffer, int bufferSize) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, void* vertexBufferOut) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int numIds, void* verticesOut) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
    virtual int getFaceVertices(int faceId, hkVector4f& planeOut, void* vertexBufferOut) const;
    virtual int getSupportingFace(hkVector4fParameter direction, const void* gskCache, bool useB, hkVector4f& planeOut, int& minAngleOut, hkUint32& prevFaceId) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const void* query, void* contactsOut) const;
    virtual int getSignedDistanceContacts(const void* queryBody, float maxDistance, int vertexIdOffset, void* writer) const;
    virtual void* createShapeKeyMask() const;
    virtual int getShapeKeys(hknpShapeKey* keysOut, int capacity, hknpShapeKey previousKey, const void* config) const;
    virtual int getLeafShapes(const hknpShapeKey* keys, int numKeys, void* collector) const;
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryPointImpl(hknpCollisionQueryContext* queryContext, const void* query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, void* collector) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits,
        hkAabb* nmpInOut) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkFlags<FlagsEnum, hkUint16> m_flags;
    hkUint8 m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, hkUint8> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
};

class hknpShapeInstance
{
public:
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
    __forceinline hknpShape::ScaleMode getScaleMode() const { return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES; }
    __forceinline const hkTransformf& getTransform() const { return m_transform; }
    __forceinline const hknpShape* getShape() const { return m_shape; }
    __forceinline hkUint16 getShapeTag() const { return m_shapeTag; }
    void getFullTransformInverse(hkTransformf& transformOut) const;

    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_padding[36];
};

class hknpCompoundShape : public hknpShape
{
public:
    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_instances[id.value()]; }

    hkUint64 m_pad28;
    hkUint8 m_edgeWeldingMap[0x28];
    hkUint32 m_shapeTagCodecInfo;
    hkArray<hknpShapeInstance, hkContainerHeapAllocator> m_instances;
};

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

extern const hkIntVector DAT_143830df0;

namespace hkcdCompressedAabbCodecs
{
struct Aabb6BytesCodec
{
    __forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }
    __forceinline hkUint32 getData() const { return (hkUint32(m_hiData) << 16) | m_loData; }
    __forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

    __forceinline void loadBytes(hkIntVector& data) const
    {
        hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
        data.setSplit8To32(bytes);
    }

    static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
    {
        hkIntVector minBits; minBits.setShiftRight32<4>(data);
        hkIntVector maxBits; maxBits.setAnd(data, DAT_143830df0);
        minBits.convertS32ToF32(minOffset);
        maxBits.convertS32ToF32(maxOffset);
        minOffset.mul(minOffset);
        maxOffset.mul(maxOffset);
        minOffset.mul(scale);
        maxOffset.mul(scale);
    }

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};
}

namespace hkcdStaticTree
{
struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
{
};

template <typename CODEC>
struct DynamicStorage
{
    typedef CODEC Node;

    hkArray<CODEC> m_nodes;
    hkAabb m_domain;
};

class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
{
};

template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Node Node;

    struct Index
    {
        __forceinline operator int() const { return m_value; }
        __forceinline Index& operator=(int value) { m_value = value; return *this; }

        int m_value;
    };

    struct Slot
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkAabb m_aabb;
        Index m_index;
    };

    struct NodeContext : public Slot
    {
        const Node* m_node;
    };

    __forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

    __forceinline void getRootContext(NodeContext& context) const
    {
        context.m_node = this->m_nodes.begin();
        context.m_index = 0;
        context.m_aabb = this->m_domain;
    }

    __forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

    __forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
    {
        children[0].m_index = context.m_index + 1;
        children[1].m_index = context.m_index + context.m_node->getChildOffset() * 2;
        children[0].m_node = &this->m_nodes[children[0].m_index];
        children[1].m_node = &this->m_nodes[children[1].m_index];
        hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
        scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
        hkIntVector data0; children[0].m_node->loadBytes(data0);
        hkIntVector data1; children[1].m_node->loadBytes(data1);
        hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
        hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
        children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
        children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
        children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
        children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
    }

    __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
    {
        slot.m_aabb = context.m_aabb;
        slot.m_index = context.m_index;
    }

    __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
    {
        context.m_index = slot.m_index;
        context.m_node = &this->m_nodes[slot.m_index];
        context.m_aabb = slot.m_aabb;
    }
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};

namespace hkcdTreeQueriesStacks
{
template <int N, typename T>
struct Dynamic
{
    __forceinline int getSize() const { return m_stack.getSize(); }
    __forceinline T& push() { return m_stack.expandOne(); }
    __forceinline const T& pop()
    {
        const T& value = m_stack.back();
        m_stack.popBack();
        return value;
    }

    hkLocalArray<T> m_stack;
};
}

class hknpConvexShape : public hknpShape
{
public:
    __forceinline const hkcdVertex* getVertices() const { return m_vertices.begin(); }
    __forceinline int getNumberOfVertices() const { return m_vertices.getSize(); }

    hkUint64 m_reserved28;
    hkRelArray<hkcdVertex> m_vertices;
};

class hknpShapeUtil
{
public:
    static void calcScalingParameters(hknpShapeType::Enum shapeType, const hkcdVertex* __restrict vertices, int numVertices,
        hknpShape::ScaleMode scaleMode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
};

class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;
};

// Q14: hkTransformf::_setMul is not in the kit. Same column loop as the kit's _setMulInverseMul; the rotation is read
// once before the loop (the game loads aTb's three columns ahead of the loop and its translation after it).
__forceinline void hkTransformSetMulStandIn(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const hkRotationf aRb = aTb.getRotation();
    int i = 3;
    do
    {
        out.getColumn(i)._setRotatedDir(aRb, bTc.getColumn(i));
    } while (--i >= 0);
    out.getTranslation().add(aTb.getTranslation());
}

class hknpStaticCompoundShapeInternals;

// The static compound shape's key mask: one sub-mask per instance and one enabled bit per tree node.
class hknpStaticCompoundShapeKeyMask : public hkReferencedObject
{
public:
    __forceinline const hknpShapeKeyMask* getInstanceMask(int instanceIndex) const { return m_instanceMasks[instanceIndex]; }
    __forceinline bool isNodeEnabled(int nodeIndex) const { return ((m_nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0; }

    const hknpShapeKeyMask** m_instanceMasks;
    int m_numInstanceMasks;
    int m_instanceMasksCapacity;
    const hkUint32* m_nodeBits;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpStaticCompoundShapeKeyMask* m_mask;
    };

    template <int USE_MASK>
    struct ClosestPointsToConvexQuery : public Accessor<0>
    {
        enum { USE_SHAPE_KEY_MASK = USE_MASK };

        template <typename NODE_CONTEXT>
        __forceinline bool isNodeEnabled(const NODE_CONTEXT& node) const
        {
            if (!USE_SHAPE_KEY_MASK)
            {
                return true;
            }
            return !m_mask || m_mask->isNodeEnabled(node.m_index);
        }

        __forceinline const hknpShapeKeyMask* getInstanceMask(int instanceIndex) const
        {
            return (USE_SHAPE_KEY_MASK && m_mask) ? m_mask->getInstanceMask(instanceIndex) : 0;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdReal& distanceSquared)
        {
            if (!isNodeEnabled(leaf))
            {
                return;
            }

            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            hknpShapeKeyPath keyPath = m_targetShapeInfo->m_shapeKeyPath;
            keyPath.appendSubKey(instanceIndex, m_shape->getNumShapeKeyBits());
            const hknpShape* shape = instance.getShape();

            if (m_queryContext->m_shapeTagCodec)
            {
                m_shapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::GET_CLOSEST_POINTS, m_targetShapeInfo->m_body,
                    m_targetShapeInfo->m_rootShape, m_shape, keyPath.getKey(), shape, &targetShapeFilterData);

                if (m_query->m_filter)
                {
                    hknpCollisionFilter::FilterInput queryInput;
                    queryInput.m_filterData = m_query->m_filterData;
                    queryInput.m_body = m_queryShapeInfo->m_body;
                    queryInput.m_rootShape = m_queryShapeInfo->m_rootShape;
                    queryInput.m_parentShape = m_queryShapeInfo->m_parentShape;
                    queryInput.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                    queryInput.m_shape = m_query->m_shape;

                    hknpCollisionFilter::FilterInput targetInput;
                    targetInput.m_filterData = targetShapeFilterData;
                    targetInput.m_body = m_targetShapeInfo->m_body;
                    targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
                    targetInput.m_parentShape = m_shape;
                    targetInput.m_shapeKey = keyPath.getKey();
                    targetInput.m_shape = shape;

                    if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, !m_queryAndTargetSwapped,
                            queryInput, targetInput))
                    {
                        return;
                    }
                }
            }

            hkTransformf childToWorld;
            hkTransformSetMulStandIn(childToWorld, *m_targetShapeInfo->m_shapeToWorld, instance.getTransform());

            hknpShapeQueryInfo childInfo(*m_targetShapeInfo);
            childInfo.m_parentShape = m_shape;
            childInfo.m_shapeKeyPath = keyPath;
            childInfo.m_shapeToWorld = &childToWorld;
            childInfo.m_shapeKeyMask = getInstanceMask(instanceIndex);
            childInfo.m_shapeConvexRadius = shape->m_convexRadius;
            if (instance.getFlags() & hknpShapeInstance::HAS_SCALE)
            {
                const hknpShape::ScaleMode scaleMode = instance.getScaleMode();
                childInfo.m_shapeScale = instance.m_scale;
                childInfo.m_shapeIsScaled = 1;
                childInfo.m_shapeScaleMode = scaleMode;
                childInfo.m_shapeScaleOffset.setZero();
                if (shape->m_flags.get() & hknpShape::IS_CONVEX_SHAPE)
                {
                    const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(shape);
                    hknpShapeUtil::calcScalingParameters(shape->getType(), convex->getVertices(), convex->getNumberOfVertices(),
                        scaleMode, &childInfo.m_shapeScale, &childInfo.m_shapeConvexRadius.ref(),
                        &childInfo.m_shapeScaleOffset);
                }
            }

            hkTransformf queryToChild;
            queryToChild._setMulInverseMul(instance.getTransform(), m_queryToTarget);

            m_queryContext->m_dispatcher->getClosestPoints(m_queryContext, *m_query, *m_queryShapeInfo, shape, targetShapeFilterData,
                childInfo, queryToChild, m_queryAndTargetSwapped, m_collector);

            hkSimdReal distance; distance.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), m_collector->getEarlyOutHitFraction());
            distanceSquared.setMul(distance, distance);
            }
        }

        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0,
        PROCESS_FIRST = 1,
        PROCESS_SECOND = 2,
        PROCESS_BOTH = 3
    };

    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
    };

    template <typename BASE, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK_INSTANCE, typename QUERY>
        static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query,
            const typename TREE::NodeContext& leaf)
        {
            tree.processLeaf(query, leaf);
        }
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
        {
            hkVector4 emin; emin.setSub(context.m_aabb.m_min, m_extents);
            hkVector4 emax; emax.setAdd(context.m_aabb.m_max, m_extents);
            hkVector4 cp; cp.setMax(emin, m_center);
            cp.setMin(emax, cp);
            return m_center.distanceToSquared(cp);
        }

        template <typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
        {
            if (!this->m_query->isNodeEnabled(context))
            {
                return 0;
            }
            return distanceSquared(context).isLessEqual(m_distanceSquared);
        }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            const hkSimdReal d0 = distanceSquared(children[0]);
            const hkSimdReal d1 = distanceSquared(children[1]);
            const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) |
                ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
            if (mask == 3)
            {
                m_selectResult = d1.isLess(d0) ? 1 : 0;
            }
            return mask;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf, m_aabb, m_distanceSquared);
        }

        hkAabb m_aabb;
        hkVector4 m_center;
        hkVector4 m_extents;
        hkSimdReal m_distanceSquared;
        int m_selectResult;
    };

    template <typename TREE, typename STACK_INSTANCE, typename QUERY>
    static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, FLAGS>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
    typedef typename TREE::NodeContext NodeContext;

    if (tree.isEmpty())
    {
        return;
    }

    const int stackBase = stackInstance.getSize();
    NodeContext context;
    tree.getRootContext(context);
    if (!query.processNode(context))
    {
        return;
    }

    for (;;)
    {
        if (tree.isInternal(context))
        {
            NodeContext children[2];
            tree.fetchChildren(context, children);
            switch (IfProcessChildren<QUERY, TREE>::call(query, children))
            {
                case PROCESS_NONE:
                    goto popNext;
                case PROCESS_FIRST:
                    context = children[0];
                    continue;
                case PROCESS_SECOND:
                    context = children[1];
                    continue;
                case PROCESS_BOTH:
                {
                    const int first = query.m_selectResult;
                    tree.setSlotFromContext(children[1 - first], stackInstance.push());
                    context = children[first];
                }
                    continue;
            }
        }
        else
        {
            UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
        }

    popNext:
        if (stackInstance.getSize() > stackBase)
        {
            tree.setContextFromSlot(stackInstance.pop(), context);
        }
        else
        {
            break;
        }
    }
}

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> hkcdDynamicStack6;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hknpStaticCompoundInternals;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext hkcdStaticNodeContext6;

// src: PC_PDB_2019 0x14156b800
template void hkcdDynamicQueries64::unary<hknpStaticCompoundShapeTree, hkcdDynamicStack6,
    hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpStaticCompoundInternals::ClosestPointsToConvexQuery<0> > >(
    const hknpStaticCompoundShapeTree& tree, hkcdDynamicStack6& stackInstance,
    hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpStaticCompoundInternals::ClosestPointsToConvexQuery<0> >& query);
}   // namespace f4m_14156b800
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
