// src/f4staging/f4blk_141560000_c_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x14156c010
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14156c010 {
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

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    hkPadSpu<hkUint32> m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hkcdRayQueryFlags
{
    enum Enum { NO_FLAGS = 0, ENABLE_INSIDE_HITS = 1, DISABLE_BACK_FACING_TRIANGLE_HITS = 2, DISABLE_FRONT_FACING_TRIANGLE_HITS = 4 };
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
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
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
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

// Private copy of the prelude's hkMatrix3f::_setTranspose body, used by hkAabbUtil::transformAabbIntoLocalSpace below.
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

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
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
    __forceinline hkUint32 getData() const { return hkUint32(m_hiData << 16) | m_loData; }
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
        const int index0 = context.m_index + 1;
        const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
        children[0].m_index = index0;
        children[1].m_index = index1;
        children[0].m_node = &this->m_nodes[index0];
        children[1].m_node = &this->m_nodes[index1];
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


extern "C" unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    static __forceinline hkMonitorStream& __cdecl getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    __forceinline void timerBegin(const char* nameAndCommand)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = nameAndCommand;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    __forceinline void timerEnd() { timerBegin("Et"); }

public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// hkcdRay::setOriginDirection: direction.w holds the fraction; invDirection.w the direction sign mask.
__forceinline void hkcdRaySetOriginDirection(hkcdRay& ray, hkVector4Parameter origin, hkVector4Parameter direction, hkSimdRealParameter fraction)
{
    hkVector4 dir; dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4 invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = dir;
    ray.m_invDirection = invDir;
    ray.m_origin = origin;
}

// Private copy of hkTransformf::setMul (out of line at 0x141507a10).
__forceinline void hkTransformSetMulStandIn(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const hkRotationf rot = aTb.getRotation();
    for (int i = 3; i >= 0; i--)
    {
        out.getColumn(i)._setRotatedDir(rot, bTc.getColumn(i));
    }
    out.getColumn(3).add(aTb.getTranslation());
}

class hknpStaticCompoundShapeInternals;

// The static compound shape's key mask: one sub-mask per instance and one enabled bit per tree node.
class hknpStaticCompoundShapeKeyMask : public hkReferencedObject
{
public:
    __forceinline const hknpShapeKeyMask* getInstanceMask(int instanceIndex) const { return m_instanceMasks[instanceIndex]; }
    __forceinline bool isNodeEnabled(int nodeIndex) const
    {
        const int word = nodeIndex / 32;
        const int bit = nodeIndex % 32;
        return ((m_nodeBits[word] >> bit) & 1) != 0;
    }

    const hknpShapeKeyMask** m_instanceMasks;
    int m_numInstanceMasks;
    int m_instanceMasksCapacity;
    const hkUint32* m_nodeBits;
};

// Ray cast hits from an instance's shape: forwarded to the query's collector in the compound's space.
class hknpCompoundShapeRayCastCollector : public hknpCollisionQueryCollector
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;

    __forceinline void init(hknpCollisionQueryCollector* parentCollector, hkVector4Parameter scale, hkVector4Parameter invScale,
        const hkTransform* instanceToWorld)
    {
        m_parentCollector = parentCollector;
        m_scale = scale;
        m_invScale = invScale;
        m_instanceToWorld = instanceToWorld;
        m_hints = parentCollector->m_hints;
        m_earlyOutHitFraction = parentCollector->m_earlyOutHitFraction;
    }

    hkVector4 m_scale;
    hkVector4 m_invScale;
    const hkTransform* m_instanceToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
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
    struct RayCast : public Accessor<0>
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
        __forceinline bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray)
        {
            hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
            monitorStream.timerBegin("TtprocessLeaf");

            if (isNodeEnabled(leaf))
            {
                const int instanceIndex = leaf.m_node->getData();
                const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
                if (instance.isEnabled())
                {
                    processInstance(instanceIndex, instance);
                }
            }

            const bool continueQuery = !m_collector->hasHit();
            monitorStream.timerEnd();
            return continueQuery;
        }

        __forceinline void processInstance(int instanceIndex, const hknpShapeInstance& instance)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            const hknpShapeQueryInfo& targetInfo = *m_targetShapeInfo;
            hknpShapeKeyPath keyPath = targetInfo.m_shapeKeyPath;
            keyPath.appendSubKey(instanceIndex, m_shape->getNumShapeKeyBits());
            const hknpShape* shape = instance.getShape();

            if (m_queryContext->m_shapeTagCodec)
            {
                m_shapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                    m_targetShapeInfo->m_rootShape, m_shape, keyPath.getKey(), shape, &targetShapeFilterData);

                if (m_query->m_filter)
                {
                    hknpCollisionFilter::FilterInput queryInput;
                    queryInput.m_filterData = m_query->m_filterData;
                    queryInput.m_body = 0;
                    queryInput.m_rootShape = 0;
                    queryInput.m_parentShape = 0;
                    queryInput.m_shapeKey = 0xffffffff;
                    queryInput.m_shape = 0;

                    hknpCollisionFilter::FilterInput targetInput;
                    targetInput.m_filterData = targetShapeFilterData;
                    targetInput.m_body = m_targetShapeInfo->m_body;
                    targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
                    targetInput.m_parentShape = m_shape;
                    targetInput.m_shapeKey = keyPath.getKey();
                    targetInput.m_shape = shape;

                    hkPadSpu<const hknpCollisionFilter*> filter = m_query->m_filter;
                    if (!filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, queryInput, targetInput))
                    {
                        return;
                    }
                }
            }

            {
                const hkVector4 scale = instance.m_scale;
                hkVector4 invScale; invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);

                hkTransform instanceToWorld;
                hkTransformSetMulStandIn(instanceToWorld, *m_targetShapeInfo->m_shapeToWorld, instance.getTransform());

                hknpRayCastQuery localQuery = *m_query;
                {
                    hkVector4 origin; origin._setTransformedInversePos(instance.getTransform(), m_query->m_ray.m_origin);
                    origin.mul(invScale);
                    hkVector4 direction; direction._setRotatedInverseDir(instance.getTransform().getRotation(), m_query->m_ray.m_direction);
                    direction.mul(invScale);
                    hkcdRaySetOriginDirection(localQuery.m_ray, origin, direction, m_collector->m_earlyOutHitFraction);
                }

                hkTransform identity; identity = hkTransform::getIdentity();

                hknpShapeQueryInfo childInfo(*m_targetShapeInfo);
                childInfo.m_shapeToWorld = &identity;
                childInfo.m_parentShape = m_shape;
                childInfo.m_shapeKeyPath = keyPath;
                childInfo.m_shapeKeyMask = getInstanceMask(instanceIndex);

                m_childCollector.init(m_collector, scale, invScale, &instanceToWorld);

                shape->castRayImpl(m_queryContext, localQuery, targetShapeFilterData, childInfo, &m_childCollector);
            }
        }

        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastCollector m_childCollector;
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hknpStaticCompoundInternals;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkcdStaticTree6;

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
    hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
    const hkSimdReal fraction = *hitFractionInOut;
    hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
    hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
    *hitFractionInOut = tNear;
    return tNear.isLessEqual(tFar);
}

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

    template <typename QUERY>
    struct BaseWrapper
    {
        hkPadSpu<QUERY*> m_query;
    };

    // Ray cast whose early-out fraction lives in the query's collector.
    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
        {
            if (!this->m_query->isNodeEnabled(context))
            {
                return 0;
            }
            hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
            return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
        }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
            {
                return 0;
            }
            const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal t0 = fraction;
            hkSimdReal t1 = fraction;
            const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
            if (mask == 3)
            {
                m_selectResult = t1.isLess(t0) ? 1 : 0;
            }
            return mask;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf) const
        {
            this->m_query->processLeaf(leaf, m_ray);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    // Visibility test: stops visiting the tree as soon as the query reports a hit.
    template <typename QUERY>
    struct VisibilityWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
        {
            if (m_isVisible && this->m_query->isNodeEnabled(context))
            {
                hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
                return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
            }
            return 0;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            if (m_isVisible)
            {
                m_isVisible = this->m_query->processLeaf(leaf, m_ray) ? true : false;
            }
        }

        hkcdRay m_ray;
        hkBool m_isVisible;
    };

    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        typedef typename TREE::NodeContext NodeContext;

        // Children test for queries without a processChildren member: each child through processNode.
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
            {
                const NODE_CONTEXT& c0 = children[0];
                const NODE_CONTEXT& c1 = children[1];
                return (query.processNode(c0) ? 1 : 0) | (query.processNode(c1) ? 2 : 0);
            }
        };

        // Children test through the query's own processChildren.
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
            {
                return query.template processChildren<TREE>(children);
            }
        };

        template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
        template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
        template <typename Q> static hkTrait::No hasProcessChildren(...);

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
        {
            typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
            return (IfProcessChildrenResult)Test::call(query, children);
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

    NodeContext context;
    tree.getRootContext(context);
    const int stackBase = stackInstance.getSize();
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

// src: PC_PDB_2019 0x14156c010
template void hkcdDynamicQueries64::unary<hknpStaticCompoundShapeTree, hkcdDynamicStack6, hkcdDynamicQueries64::RayCastWrapperExternal<hknpStaticCompoundInternals::RayCast<1> > >(
    const hknpStaticCompoundShapeTree& tree, hkcdDynamicStack6& stackInstance,
    hkcdDynamicQueries64::RayCastWrapperExternal<hknpStaticCompoundInternals::RayCast<1> >& query);
}   // namespace f4m_14156c010
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14156ca90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14156ca90 {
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

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }

    hkPadSpu<hkUint32> m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hkcdRayQueryFlags
{
    enum Enum { NO_FLAGS = 0, ENABLE_INSIDE_HITS = 1, DISABLE_BACK_FACING_TRIANGLE_HITS = 2, DISABLE_FRONT_FACING_TRIANGLE_HITS = 4 };
};

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, hkUint32> m_flags;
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
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;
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

// Private copy of the prelude's hkMatrix3f::_setTranspose body, used by hkAabbUtil::transformAabbIntoLocalSpace below.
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

__forceinline void hkTransformAabbIntoLocalSpaceStandIn(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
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
        const int index0 = context.m_index + 1;
        const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
        children[0].m_index = index0;
        children[1].m_index = index1;
        children[0].m_node = &this->m_nodes[index0];
        children[1].m_node = &this->m_nodes[index1];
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


extern "C" unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        unsigned int m_time0;
        unsigned int m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<unsigned int>(__rdtsc());
        }
    };

    static __forceinline hkMonitorStream& __cdecl getInstance()
    {
        return *static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    __forceinline hkBool memoryAvailable() const
    {
        return m_end.val() < m_capacityMinus16.val();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline void setEnd(char* p) { m_end = p; }

    __forceinline void timerBegin(const char* nameAndCommand)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(getEnd());
            h->m_commandAndMonitor = nameAndCommand;
            h->setTime();
            setEnd(reinterpret_cast<char*>(h + 1));
        }
    }

    __forceinline void timerEnd() { timerBegin("Et"); }

public:
    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// hkcdRay::setOriginDirection: direction.w holds the fraction; invDirection.w the direction sign mask.
__forceinline void hkcdRaySetOriginDirection(hkcdRay& ray, hkVector4Parameter origin, hkVector4Parameter direction, hkSimdRealParameter fraction)
{
    hkVector4 dir; dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4 invDir; invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    invDir.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = dir;
    ray.m_invDirection = invDir;
    ray.m_origin = origin;
}

// Private copy of hkTransformf::setMul (out of line at 0x141507a10).
__forceinline void hkTransformSetMulStandIn(hkTransformf& out, const hkTransformf& aTb, const hkTransformf& bTc)
{
    const hkRotationf rot = aTb.getRotation();
    for (int i = 3; i >= 0; i--)
    {
        out.getColumn(i)._setRotatedDir(rot, bTc.getColumn(i));
    }
    out.getColumn(3).add(aTb.getTranslation());
}

class hknpStaticCompoundShapeInternals;

// The static compound shape's key mask: one sub-mask per instance and one enabled bit per tree node.
class hknpStaticCompoundShapeKeyMask : public hkReferencedObject
{
public:
    __forceinline const hknpShapeKeyMask* getInstanceMask(int instanceIndex) const { return m_instanceMasks[instanceIndex]; }
    __forceinline bool isNodeEnabled(int nodeIndex) const
    {
        const int word = nodeIndex / 32;
        const int bit = nodeIndex % 32;
        return ((m_nodeBits[word] >> bit) & 1) != 0;
    }

    const hknpShapeKeyMask** m_instanceMasks;
    int m_numInstanceMasks;
    int m_instanceMasksCapacity;
    const hkUint32* m_nodeBits;
};

// Ray cast hits from an instance's shape: forwarded to the query's collector in the compound's space.
class hknpCompoundShapeRayCastCollector : public hknpCollisionQueryCollector
{
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;

    __forceinline void init(hknpCollisionQueryCollector* parentCollector, hkVector4Parameter scale, hkVector4Parameter invScale,
        const hkTransform* instanceToWorld)
    {
        m_parentCollector = parentCollector;
        m_scale = scale;
        m_invScale = invScale;
        m_instanceToWorld = instanceToWorld;
        m_hints = parentCollector->m_hints;
        m_earlyOutHitFraction = parentCollector->m_earlyOutHitFraction;
    }

    hkVector4 m_scale;
    hkVector4 m_invScale;
    const hkTransform* m_instanceToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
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
    struct RayCast : public Accessor<0>
    {
        enum { USE_SHAPE_KEY_MASK = USE_MASK };

        template <typename NODE_CONTEXT>
        __forceinline bool isNodeEnabled(const NODE_CONTEXT& node) const
        {
            if (USE_SHAPE_KEY_MASK && m_mask)
            {
                return m_mask->isNodeEnabled(node.m_index);
            }
            return true;
        }

        __forceinline const hknpShapeKeyMask* getInstanceMask(int instanceIndex) const
        {
            return (USE_SHAPE_KEY_MASK && m_mask) ? m_mask->getInstanceMask(instanceIndex) : 0;
        }

        template <typename NODE_CONTEXT>
        __forceinline bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray)
        {
            hkMonitorStream& monitorStream = hkMonitorStream::getInstance();
            monitorStream.timerBegin("TtprocessLeaf");

            if (isNodeEnabled(leaf))
            {
                const int instanceIndex = leaf.m_node->getData();
                const hknpShapeInstance& instance = getInstance(hknpShapeInstanceId(instanceIndex));
                if (instance.isEnabled())
                {
                    const hknpShape* shape = instance.getShape();
                    const hknpShapeKeyMask* mask = getInstanceMask(instanceIndex);
                    processInstance(shape, instanceIndex, instance, mask);
                }
            }

            const bool continueQuery = !m_collector->hasHit();
            monitorStream.timerEnd();
            return continueQuery;
        }

        __forceinline void processInstance(const hknpShape* shape, int instanceIndex, const hknpShapeInstance& instance,
            const hknpShapeKeyMask* mask)
        {
            hknpQueryFilterData targetShapeFilterData = *m_targetShapeFilterData;
            hknpShapeKeyPath keyPath = m_targetShapeInfo->m_shapeKeyPath;
            keyPath.appendSubKey(instanceIndex, m_shape->getNumShapeKeyBits());

            if (m_queryContext->m_shapeTagCodec)
            {
                m_shapeTagCodec->decode(instance.getShapeTag(), hknpCollisionQueryType::RAY_CAST, m_targetShapeInfo->m_body,
                    m_targetShapeInfo->m_rootShape, m_shape, keyPath.getKey(), shape, &targetShapeFilterData);

                if (m_query->m_filter)
                {
                    hknpCollisionFilter::FilterInput queryInput;
                    queryInput.m_filterData = m_query->m_filterData;
                    queryInput.m_body = 0;
                    queryInput.m_rootShape = 0;
                    queryInput.m_parentShape = 0;
                    queryInput.m_shapeKey = 0xffffffff;
                    queryInput.m_shape = 0;

                    hknpCollisionFilter::FilterInput targetInput;
                    targetInput.m_filterData = targetShapeFilterData;
                    targetInput.m_body = m_targetShapeInfo->m_body;
                    targetInput.m_rootShape = m_targetShapeInfo->m_rootShape;
                    targetInput.m_parentShape = m_shape;
                    targetInput.m_shapeKey = keyPath.getKey();
                    targetInput.m_shape = shape;

                    hkPadSpu<const hknpCollisionFilter*> filter = m_query->m_filter;
                    if (!filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, queryInput, targetInput))
                    {
                        return;
                    }
                }
            }

            {
                const hkVector4 scale = instance.m_scale;
                hkVector4 invScale; invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);

                hkTransform instanceToWorld;
                hkTransformSetMulStandIn(instanceToWorld, *m_targetShapeInfo->m_shapeToWorld, instance.getTransform());

                hknpRayCastQuery localQuery = *m_query;
                {
                    hkVector4 origin; origin._setTransformedInversePos(instance.getTransform(), m_query->m_ray.m_origin);
                    origin.mul(invScale);
                    hkVector4 direction; direction._setRotatedInverseDir(instance.getTransform().getRotation(), m_query->m_ray.m_direction);
                    direction.mul(invScale);
                    hkcdRaySetOriginDirection(localQuery.m_ray, origin, direction, m_collector->m_earlyOutHitFraction);
                }

                hkTransform identity; identity = hkTransform::getIdentity();

                hknpShapeQueryInfo childInfo(*m_targetShapeInfo);
                childInfo.m_shapeToWorld = &identity;
                childInfo.m_parentShape = m_shape;
                childInfo.m_shapeKeyPath = keyPath;
                childInfo.m_shapeKeyMask = mask;

                m_childCollector.init(m_collector, scale, invScale, &instanceToWorld);

                shape->castRayImpl(m_queryContext, localQuery, targetShapeFilterData, childInfo, &m_childCollector);
            }
        }

        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastCollector m_childCollector;
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals> hknpStaticCompoundInternals;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> hkcdStaticTree6;

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
    const hkSimdReal fraction = *hitFractionInOut;
    hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
    hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
    *hitFractionInOut = tNear;
    return tNear.isLessEqual(tFar);
}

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

    template <typename QUERY>
    struct BaseWrapper
    {
        hkPadSpu<QUERY*> m_query;
    };

    // Ray cast whose early-out fraction lives in the query's collector.
    template <typename QUERY>
    struct RayCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
        {
            if (!this->m_query->isNodeEnabled(context))
            {
                return 0;
            }
            hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
            return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
        }

        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children) const
        {
            if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
            {
                return 0;
            }
            const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
            hkSimdReal t0 = fraction;
            hkSimdReal t1 = fraction;
            const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
            if (mask == 3)
            {
                m_selectResult = t1.isLess(t0) ? 1 : 0;
            }
            return mask;
        }

        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf) const
        {
            this->m_query->processLeaf(leaf, m_ray);
        }

        hkcdRay m_ray;
        mutable int m_selectResult;
    };

    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        typedef typename TREE::NodeContext NodeContext;

        // Children test for queries without a processChildren member: each child through processNode.
        struct Default
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
            {
                return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
            }
        };

        // Children test through the query's own processChildren.
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
            {
                return query.template processChildren<TREE>(children);
            }
        };

        template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
        template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
        template <typename Q> static hkTrait::No hasProcessChildren(...);

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
        {
            typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
            return (IfProcessChildrenResult)Test::call(query, children);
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

    NodeContext context;
    tree.getRootContext(context);
    const int stackBase = stackInstance.getSize();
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

// src: PC_PDB_2019 0x14156ca90
template void hkcdDynamicQueries64::unary<hknpStaticCompoundShapeTree, hkcdDynamicStack6, hkcdDynamicQueries64::RayCastWrapperExternal<hknpStaticCompoundInternals::RayCast<0> > >(
    const hknpStaticCompoundShapeTree& tree, hkcdDynamicStack6& stackInstance,
    hkcdDynamicQueries64::RayCastWrapperExternal<hknpStaticCompoundInternals::RayCast<0> >& query);
}   // namespace f4m_14156ca90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
