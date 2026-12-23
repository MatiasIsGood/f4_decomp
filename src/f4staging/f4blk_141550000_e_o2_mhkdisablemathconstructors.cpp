// src/f4staging/f4blk_141550000_e_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14155e130
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14155e130 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
    hkBool32 m_hitResult;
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

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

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

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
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

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
        {
            q.processLeaf(leaf);
        }

        hkAabb m_domain;
    };
};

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
        const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
        const hknpAabbQuery& query = *output->m_query;
        hknpCollisionResult hit;
        hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        hit.m_position.setZero();
        hit.m_normal.setZero();
        hit.m_fraction = 3.40282e38f;
        const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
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
        collector->addHit(hit);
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
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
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

class hknpStaticCompoundShapeInternals;

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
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

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& context);
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeafNmp(leaf, &m_nearMissAabb);
        }

        hkAabb m_aabb;
        hkAabb m_nearMissAabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<0, hknpCollisionQueryCollector> QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<QueryT> WrapperT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;

// UnaryTrampoline leaf entry of 0x14154f290 (tree leaf inlined one level deeper), same source as that matched tree-level
// entry by an earlier contributor (H198); the wrapper leaf and Tree::processLeaf are inlined.
// src: PC_PDB_2019 0x14155e130
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<hknpStaticCompoundShapeTree, StackT, WrapperT>(
    const hknpStaticCompoundShapeTree& tree, StackT& stack, WrapperT& query, const NodeContextT& context)
{
    tree.processLeaf(query, context);
}
}   // namespace f4m_14155e130
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14155e710
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14155e710 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpBody;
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
        const hknpShapeQueryInfo& targetShapeInfo, void* collector, hkAabb* nmpInOut) const;

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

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

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    hkQuadFloat32& col2 = c2.m_quad;
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), col2, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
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

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
        {
            q.processLeaf(leaf);
        }

        hkAabb m_domain;
    };
};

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
        collector->pushBack(keyPath.getKey());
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
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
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

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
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
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& context);
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hkArray<unsigned int, hkContainerHeapAllocator> > QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT> WrapperT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;

// UnaryTrampoline leaf entry of 0x14154f870 (tree leaf inlined one level deeper), same source as that matched tree-level
// entry by an earlier contributor (H198); the wrapper leaf and Tree::processLeaf are inlined.
// src: PC_PDB_2019 0x14155e710
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<hknpStaticCompoundShapeTree, StackT, WrapperT>(
    const hknpStaticCompoundShapeTree& tree, StackT& stack, WrapperT& query, const NodeContextT& context)
{
    tree.processLeaf(query, context);
}
}   // namespace f4m_14155e710
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14155ebe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14155ebe0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
    hkBool32 m_hitResult;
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

    __forceinline int getNumShapeKeyBits() const { return m_numShapeKeyBits; }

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

class hknpStaticCompoundShape : public hknpCompoundShape
{
};

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, const hkSimdFloat32& extraRadius, hkAabb& aabbOut);
}

// Private copies of the prelude's hkMatrix3f::_setTranspose and hkVector4f::_setTransformedInversePos bodies.
__forceinline void hkTransposeStandIn(hkRotationf& out, const hkMatrix3f& s)
{
    hkVector4f c0 = s.getColumn<0>();
    hkVector4f c1 = s.getColumn<1>();
    hkVector4f c2 = s.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    out.setColumn<0>(c0);
    out.setColumn<1>(c1);
    out.setColumn<2>(c2);
}

__forceinline void hkTransformedInversePosStandIn(hkVector4f& out, const hkTransformf& a, const hkVector4f& b)
{
    hkRotationf rotation = a.getRotation();
    hkVector4f c0 = rotation.getColumn<0>();
    hkVector4f c1 = rotation.getColumn<1>();
    hkVector4f c2 = rotation.getColumn<2>();
    const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
    c2.m_quad = ctmp;
    hkVector4f t0; t0.setSub(b, a.getTranslation());
    const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
    const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
    const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
    const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
    out.m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
}

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
{
    hkVector4f halfExtents; aabb.getHalfExtents(halfExtents);
    hkVector4f center; aabb.getCenter(center);
    hkRotationf worldToLocalRotation; hkTransposeStandIn(worldToLocalRotation, localToWorld.getRotation());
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

class hkcdStaticTree
{
public:
    class Codec3Axis6
    {
    public:
        __forceinline int getData() const { return (m_hiData << 16) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint16 m_loData;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
        hkArray<Codec3Axis6> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        template <typename QUERY>
        __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
        {
            q.processLeaf(leaf);
        }

        hkAabb m_domain;
    };
};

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
        const hknpBody* targetBody = output->m_targetShapeInfo->m_body;
        const hknpAabbQuery& query = *output->m_query;
        hknpCollisionResult hit;
        hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        hit.m_position.setZero();
        hit.m_normal.setZero();
        hit.m_fraction = 3.40282e38f;
        const hknpBody* queryBody = output->m_queryShapeInfo->m_body;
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
        collector->addHit(hit);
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
            hkTransformAabbIntoLocalSpaceStandIn(instanceValue.getTransform(), output->m_aabb, localQuery.m_aabb);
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

class hknpStaticCompoundShapeInternals;

// Private stand-in for the compound shape key mask: one child mask per instance at +0x10.
struct hknpCompoundShapeKeyMaskStandIn
{
    void* m_vtable;
    const hknpShape* m_shape;
    hkArray<const hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals
{
    template <int SPU>
    struct Accessor
    {
        __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const { return m_shape->getInstance(id); }

        const hknpStaticCompoundShape* m_shape;
        const hknpCompoundShapeKeyMaskStandIn* m_shapeKeyMask;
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
                const hknpShape* shape = instance.getShape();
                const hknpShapeKeyMask* mask = m_shapeKeyMask ? m_shapeKeyMask->m_instanceMasks[instanceIndex] : 0;
                hkAabb nmpDummy;
                hknpCompoundShapeAabbOverlapsProcessInstance(m_shape, shape, instanceIndex, instance, mask, &m_data, &nmpDummy,
                    m_collector);
            }
        }

        COLLECTOR* m_collector;
        hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& context);
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
        hkUint8 m_pad08[8];
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::AabbOverlaps<1, hknpCollisionQueryCollector> QueryT;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContextT;

typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<QueryT> WrapperT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;

// UnaryTrampoline leaf entry of 0x14154fd40 (tree leaf inlined one level deeper), same source as that matched tree-level
// entry by an earlier contributor (H198); the wrapper leaf and Tree::processLeaf are inlined.
// src: PC_PDB_2019 0x14155ebe0
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<hknpStaticCompoundShapeTree, StackT, WrapperT>(
    const hknpStaticCompoundShapeTree& tree, StackT& stack, WrapperT& query, const NodeContextT& context)
{
    tree.processLeaf(query, context);
}
}   // namespace f4m_14155ebe0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
