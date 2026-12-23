// src/f4staging/f4blk_141530000_7_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141537de0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141537de0 {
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
};

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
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

    __forceinline hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

    hkUint16 m_flags;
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

class hknpDynamicCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);

__forceinline void transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; worldToLocalRotation._setTranspose(localToWorld.getRotation());
    hkVector4f xExtent, yExtent, zExtent;
    xExtent.setMul(worldToLocalRotation.getColumn<0>(), halfExtents.getComponent<0>());
    yExtent.setMul(worldToLocalRotation.getColumn<1>(), halfExtents.getComponent<1>());
    zExtent.setMul(worldToLocalRotation.getColumn<2>(), halfExtents.getComponent<2>());
    xExtent.setAbs(xExtent);
    yExtent.setAbs(yExtent);
    zExtent.setAbs(zExtent);
    hkVector4f localHalfExtents;
    localHalfExtents.setAdd(xExtent, yExtent);
    localHalfExtents.add(zExtent);
    hkVector4f localCenter;
    localCenter._setTransformedInversePos(localToWorld, center);
    aabbOut.m_max.setAdd(localCenter, localHalfExtents);
    localHalfExtents.setNeg<4>(localHalfExtents);
    aabbOut.m_min.setAdd(localHalfExtents, localCenter);
}
}


template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdDynamicTree
{
// 32-byte node with 16-bit indices: the box, with the parent index in the min's w and the two children in the
// max's w (cleared when the box is read). A leaf has no first child and keeps its data in the second.
struct Codec32
{
    typedef hkUint16 Index;

    __forceinline Index getChild(int i) const { return reinterpret_cast<const Index*>(&m_aabb.m_max)[6 + i]; }
    __forceinline bool isLeaf() const { return getChild(0) == 0; }
    __forceinline hkUint32 getData() const { return getChild(1); }

    __forceinline void getAabb(hkAabb& aabbOut) const
    {
        aabbOut.m_max.setXYZ_0(m_aabb.m_max);
        aabbOut.m_min = m_aabb.m_min;
    }

    hkAabb m_aabb;
};

template <typename CODEC>
struct DynamicStorage
{
    typedef CODEC Node;
    typedef typename CODEC::Index Index;

    hkArray<CODEC> m_nodes;
    Index m_firstFree;
};

struct DynamicStorage16 : public DynamicStorage<Codec32>
{
};

template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Node Node;
    typedef typename STORAGE::Index Index;
    typedef Index Slot;

    struct NodeContext
    {
        hkAabb m_aabb;
        const Node* m_node;
        Index m_index;
    };

    __forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

    __forceinline bool isEmpty() const { return m_root == 0; }

    __forceinline void getRootContext(NodeContext& context) const
    {
        context.m_index = m_root;
        context.m_node = &getNode(m_root);
        context.m_node->getAabb(context.m_aabb);
    }

    __forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

    __forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
    {
        children[0].m_index = context.m_node->getChild(0);
        children[0].m_node = &getNode(children[0].m_index);
        children[0].m_node->getAabb(children[0].m_aabb);
        children[1].m_index = context.m_node->getChild(1);
        children[1].m_node = &getNode(children[1].m_index);
        children[1].m_node->getAabb(children[1].m_aabb);
    }

    // A slot is the node index, copied as one aligned POD element.
    __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
    {
        hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
    }

    __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
    {
        context.m_index = slot;
        context.m_node = &getNode(slot);
        context.m_node->getAabb(context.m_aabb);
    }

    hkUint32 m_numLeaves;
    hkUint32 m_path;
    Index m_root;
};

class DefaultTree32Storage : public Tree<DynamicStorage16>
{
};
}

struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage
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

struct hknpCompoundShapeAabbOverlapsProcessInstanceData
{
    hkAabb m_aabb;
    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

// Adds one hit to the query's output: a shape-key array keeps only the key.
__forceinline void hknpCompoundShapeAddHit(hkArray<hknpShapeKey, hkContainerHeapAllocator>* hits, const hknpCollisionResult& hit)
{
    hits->pushBack(hit.m_hitBodyInfo.m_shapeKey);
}

__forceinline void hknpCompoundShapeAddHit(hknpCollisionQueryCollector* collector, const hknpCollisionResult& hit)
{
    collector->addHit(hit);
}

// Leaf hit: an AABB-overlap result (an overlap has no hit fraction, so m_fraction is left unset).
template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsAddHit(COLLECTOR* collector,
    const hknpCompoundShapeAabbOverlapsProcessInstanceData* output, const hknpShapeKeyPath& keyPath,
    const hknpQueryFilterData& targetShapeFilterData)
{
    const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
    const hknpAabbQuery& query = *output->m_query;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_hitResult = 0;
    hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
    hit.m_hitBodyInfo.m_shapeKey = keyPath.getKey();
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;
    hknpCompoundShapeAddHit(collector, hit);
}
template <typename COLLECTOR>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(const hknpCompoundShape* compound,
    const hknpShape* model, int instanceIndex, const hknpShapeInstance& instanceValue, const hknpShapeKeyMask* mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData* output, hkAabb* __restrict nmpAabbInOut, COLLECTOR* collector)
{
    hknpQueryFilterData targetShapeFilterData = *output->m_targetShapeFilterData;
    hknpShapeKeyPath keyPath = output->m_targetShapeInfo->m_shapeKeyPath;
    keyPath.appendSubKey(instanceIndex, compound->getNumShapeKeyBits());

    if (output->m_queryContext->m_shapeTagCodec)
    {
        output->m_shapeTagCodec->decode(instanceValue.getShapeTag(), hknpCollisionQueryType::QUERY_AABB, output->m_targetShapeInfo->m_body,
            output->m_targetShapeInfo->m_rootShape, compound, keyPath.getKey(), instanceValue.getShape(), &targetShapeFilterData);

        if (output->m_query->m_filter)
        {
            hknpCollisionFilter::FilterInput queryInput;
            queryInput.m_filterData = output->m_query->m_filterData;
            queryInput.m_body = output->m_queryShapeInfo->m_body;
            queryInput.m_rootShape = output->m_queryShapeInfo->m_rootShape;
            queryInput.m_parentShape = output->m_queryShapeInfo->m_parentShape;
            queryInput.m_shapeKey = output->m_queryShapeInfo->m_shapeKeyPath.getKey();
            queryInput.m_shape = 0;

            hknpCollisionFilter::FilterInput targetInput;
            targetInput.m_filterData = targetShapeFilterData;
            targetInput.m_body = output->m_targetShapeInfo->m_body;
            targetInput.m_rootShape = output->m_targetShapeInfo->m_rootShape;
            targetInput.m_parentShape = compound;
            targetInput.m_shapeKey = keyPath.getKey();
            targetInput.m_shape = instanceValue.getShape();

            hkPadSpu<const hknpCollisionFilter*> filter = output->m_query->m_filter;
            if (!filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, queryInput, targetInput))
            {
                return;
            }
        }
    }

    if (model->m_dispatchType != hknpCollisionDispatchType::COMPOSITE)
    {
        hknpCompoundShapeAabbOverlapsAddHit(collector, output, keyPath, targetShapeFilterData);
    }
    else
    {
        hknpAabbQuery localQuery = *output->m_query;
        if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
        {
            hkTransformf inverse;
            instanceValue.getFullTransformInverse(inverse);
            hkAabbUtil::calcAabb(inverse, output->m_aabb, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), localQuery.m_aabb);
        }
        else if (instanceValue.getFlags() & hknpShapeInstance::HAS_ROTATION)
        {
            hkAabbUtil::transformAabbIntoLocalSpace(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
        }
        else
        {
            localQuery.m_aabb.m_min.setSub(output->m_aabb.m_min, instanceValue.getTransform().getTranslation());
            localQuery.m_aabb.m_max.setSub(output->m_aabb.m_max, instanceValue.getTransform().getTranslation());
        }

        hknpShapeQueryInfo childInfo(*output->m_targetShapeInfo);
        childInfo.m_parentShape = model;
        childInfo.m_shapeKeyPath = keyPath;
        childInfo.m_shapeKeyMask = mask;

        hkAabb childNmp;
        childNmp.m_max = hkVector4f::getConstant<HK_QUADREAL_HIGH>();
        childNmp.m_min.setNeg<4>(childNmp.m_max);

        model->queryAabbImpl(output->m_queryContext, localQuery, *output->m_queryShapeInfo, targetShapeFilterData, childInfo, collector, &childNmp);

        if (nmpAabbInOut)
        {
            hkAabb nmp;
            if (!(instanceValue.getFlags() & (hknpShapeInstance::HAS_ROTATION | hknpShapeInstance::HAS_SCALE)))
            {
                nmp.m_min.setAdd(childNmp.m_min, instanceValue.getTransform().getTranslation());
                nmp.m_max.setAdd(childNmp.m_max, instanceValue.getTransform().getTranslation());
            }
            else
            {
                hkVector4f d0; d0.setSub(localQuery.m_aabb.m_min, childNmp.m_min);
                hkVector4f d1; d1.setSub(childNmp.m_max, localQuery.m_aabb.m_max);
                hkVector4f d; d.setMin(d0, d1);
                hkSimdFloat32 dist = d.horizontalMin<3>();
                if (instanceValue.getFlags() & hknpShapeInstance::HAS_SCALE)
                {
                    dist.mul(instanceValue.m_scale.horizontalMin<3>());
                }
                nmp = output->m_aabb;
                nmp.expandBy(dist);
            }
            nmpAabbInOut->m_min.setMax(nmp.m_min, nmpAabbInOut->m_min);
            nmpAabbInOut->m_max.setMin(nmp.m_max, nmpAabbInOut->m_max);
        }
    }
}

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpDynamicCompoundShape* m_shape;
        const void* m_unk08;
    };

    template <int NMP, typename COLLECTOR>
    struct AabbOverlaps : public Accessor<0>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeafNmp(const NODE_CONTEXT& leaf, hkAabb* nmp)
        {
            const int instanceIndex = leaf.m_node->getData();
            const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
            if (instance.isEnabled())
            {
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, instance.getShape(), instanceIndex, instance, 0, &m_data, nmp,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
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

    // Children test for queries without a processChildren member: each child through processNode.
    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
            {
                return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
        {
            return (IfProcessChildrenResult)Default::call(query, children);
        }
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
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline bool processNode(const NODE_CONTEXT& context) const
        {
            return m_aabb.overlaps(context.m_aabb) != 0;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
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
                    tree.setSlotFromContext(children[1], stackInstance.push());
                    context = children[0];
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

struct hknpDynamicCompoundShapeInternals;

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals> hknpDynamicCompoundInternals;
typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<hknpDynamicCompoundInternals::AabbOverlaps<0, hkArray<hknpShapeKey, hkContainerHeapAllocator> > > QueryT;

// src: PC_PDB_2019 0x141537de0
template void hkcdDynamicQueries64::unary<hknpDynamicCompoundShapeTree, hkcdTreeQueriesStacks::Dynamic<64, hkUint16>, QueryT>(
    const hknpDynamicCompoundShapeTree& tree, hkcdTreeQueriesStacks::Dynamic<64, hkUint16>& stackInstance, QueryT& query);
}   // namespace f4m_141537de0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
