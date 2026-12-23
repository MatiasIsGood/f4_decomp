// src/f4staging/f4blk_141530000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1415364c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415364c0 {
// src: PC_PDB_2019 0x1415364c0 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkRelArray.h/inl, hkcdVertex.h, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkFreeListArray.h, hkLocalArray.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkUint32 DAT_142dbe8c0[];

// src: Havok 2014.1.0 SDK Common/Base/Math/Matrix/hkTransformUtil.inl:46-52
template <typename FT>
class hkTransformUtilImpl
{
public:
    static __forceinline void __cdecl _mulTransformTransform(
        const typename hkRealTypes<FT>::Transform& aTb,
        const typename hkRealTypes<FT>::Transform& bTc,
        typename hkRealTypes<FT>::Transform* __restrict tOut)
    {
        hkVector4UtilImpl<FT>::rotatePoints(
            aTb.getRotation(),
            &bTc.getRotation().template getColumn<0>(),
            4,
            &tOut->getRotation().template getColumn<0>());
        tOut->getTranslation().add(aTb.getTranslation());
    }
};

// src: Havok 2014.1.0 SDK Common/Base/Container/RelArray/hkRelArray.h and .inl:26-29,53-56
template <typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const { return m_size; }
    __forceinline const T* begin() const
    {
        return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset);
    }

    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
public:
    __forceinline int getId() const { return getInt16W(); }
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    // src: hkPlanarPrelude.h, HK_ACC_23_BIT and HK_DIV_SET_MAX.
    // Q14: Clear signed zero before computing the mask and the reciprocal.
    directionV.m_quad = _mm_andnot_ps(_mm_cmpeq_ps(_mm_setzero_ps(), directionV.m_quad), directionV.m_quad);
    const __m128 zeros = _mm_cmpeq_ps(directionV.m_quad, _mm_setzero_ps());
    const __m128 reciprocal = hkMath::quadReciprocal(directionV.m_quad);
    const __m128i signBit = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(directionV.m_quad), 31), 31);
    const __m128 limit = _mm_xor_ps(_mm_set1_ps(3.40282e+38f), _mm_castsi128_ps(signBit));
    hkVector4f invDirection;
    invDirection.m_quad = _mm_or_ps(_mm_and_ps(zeros, limit), _mm_andnot_ps(zeros, reciprocal));
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_invDirection = invDirection;
    ray->m_direction = directionV;
}

static __forceinline void hkcdRay_setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkcdRay_setDirection(direction, fraction, ray);
    ray->m_origin = origin;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);
    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// src: Havok 2014.1.0 SDK Common/Base/Container/FreeListArray/hkFreeListArray.h
template <class T0>
struct hkFreeListArrayElement
{
    T0 m_pod;
};

template <class T0, class T1, int V2, class T3>
struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;

    __forceinline const T0& operator[](T1 id) const { return (const T0&)m_elements[id.value()]; }
    __forceinline const T0& getAtWithCache(T1 id) const { return (*this)[id]; }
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
        __forceinline void getAabb(hkAabb& aabb) const
        {
            aabb.m_max.setXYZ_0(m_aabb.m_max);
            aabb.m_min = m_aabb.m_min;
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

// src: PC_PDB_2019 (hknp types/layouts)
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::DefaultTree32Storage {};

struct hknpDynamicCompoundShapeData : public hkReferencedObject
{
    hknpDynamicCompoundShapeTree m_aabbTree;
};

struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpShapeCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpConvexShape;
struct hknpMaterialIdBaseDiscriminant {};
struct hknpShapeInstanceIdDiscriminant {};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
    enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const;

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

class hknpConvexShape : public hknpShape
{
public:
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];

    __forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
};

template <class T0>
class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

struct hknpShapeInstance
{
    enum Flags
    {
        HAS_SCALE = 0x8,
        SCALE_SURFACE = 0x20,
        IS_ENABLED = 0x40
    };

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline hkUint32 getFlags() const { return reinterpret_cast<const hkUint32*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1) != 0; }
    __forceinline hknpShape::ScaleMode getScaleMode() const
    {
        return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
    }
};

template <class T0, class T1, int V2>
class hkPtrAndInt
{
public:
    unsigned __int64 m_ptrAndInt;
};

struct hkSlot;
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hkSignal0 : public hkSignal {};
template <class T0> struct hkSignal1 : public hkSignal {};

class hknpShapeSignals
{
public:
    struct ShapeMutatedSignal : public hkSignal1<unsigned char> {};
    struct ShapeDestroyedSignal : public hkSignal0 {};
    ShapeMutatedSignal m_shapeMutated;
    ShapeDestroyedSignal m_shapeDestroyed;
};

class hknpCompoundShape : public hknpCompositeShape
{
public:
    hkFreeListArray<hknpShapeInstance, hknpShapeInstanceId, 8, hknpShapeInstance> m_instances;
    hkAabb m_aabb;
    hkBool m_isMutable;
    hknpShapeSignals m_mutationSignals;

    __forceinline const hknpShapeInstance& getInstance(hknpShapeInstanceId id) const
    {
        return m_instances.getAtWithCache(id);
    }
};

class hknpDynamicCompoundShape : public hknpCompoundShape
{
public:
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals : public hknpDynamicCompoundShape {};

struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    hknpMaterialId() {}
    explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
    hknpMaterialId(const hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>& handle) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(handle) {}
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    __forceinline hknpShapeKeyPath() { reset(); }

    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1;
        unsigned int maskedOldKey = m_key & DAT_142dbe8c0[m_size];
        return maskedOldKey | shiftedSubkey;
    }

    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        const int size = m_size + numBits;
        m_key = makeKey(subKey, numBits);
        m_size = size;
    }
};

struct hknpShapeQueryInfo
{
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

    __forceinline void setFromInfo(const hknpShapeQueryInfo& other)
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

    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) { setFromInfo(*other); }
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};

    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;
    virtual void decode(
        unsigned short shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        unsigned int shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const;

    hkEnum<Type, unsigned char> m_type;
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
        unsigned int m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool isQueryA,
        const FilterInput& inputA,
        const FilterInput& inputB) const;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpShapeUtil
{
public:
    static void calcScalingParameters(
        hknpShapeType::Enum shapeType,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode mode,
        hkVector4f* __restrict scaleInOut,
        float* __restrict radiusInOut,
        hkVector4f* __restrict offsetOut);

    static __forceinline void calcScalingParameters(
        const hknpConvexShape& convexShape,
        hknpShape::ScaleMode mode,
        hkVector4f* scaleInOut,
        float* radiusInOut,
        hkVector4f* offsetOut)
    {
        const hkRelArray<hkcdVertex>& vertices = convexShape.getVertices();
        calcScalingParameters(convexShape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
    }
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(
        hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

template <class T0>
struct hknpCompoundShapeInternals : public T0
{
    template <int V0>
    struct Accessor
    {
        const hknpDynamicCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;
    };

    template <int V0>
    struct ShapeCast : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;

        __forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

        template <class NodeContext>
        __forceinline void processLeaf(const NodeContext& context, const hkcdRay&) const
        {
            const int instanceIndex = context.m_node->getLeafData();
            const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId((short)instanceIndex));
            if (instance.isEnabled())
            {

            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
            targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);
            const hknpShape* targetChildShape = instance.m_shape.val();

            if (m_queryContext->m_shapeTagCodec)
            {
                m_targetShapeTagCodec->decode(
                    instance.m_shapeTag,
                    hknpCollisionQueryType::SHAPE_CAST,
                    m_targetShapeInfo->m_body,
                    m_targetShapeInfo->m_rootShape,
                    this->m_targetShape,
                    targetChildShapeKeyPath.m_key,
                    targetChildShape,
                    &targetChildShapeFilterData);

                if (m_query->m_filter.val())
                {
                    hknpCollisionFilter::FilterInput shapeFilterInputA;
                    shapeFilterInputA.m_filterData = m_query->m_filterData;
                    shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                    shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                    shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                    shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.m_key;
                    shapeFilterInputA.m_shape = m_query->m_shape;

                    hknpCollisionFilter::FilterInput shapeFilterInputB;
                    shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                    shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                    shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                    shapeFilterInputB.m_parentShape = this->m_targetShape;
                    shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.m_key;
                    shapeFilterInputB.m_shape = targetChildShape;

                    if (!m_query->m_filter.val()->isCollisionEnabled(
                            hknpCollisionQueryType::SHAPE_CAST,
                            !m_queryAndTargetSwapped,
                            shapeFilterInputA,
                            shapeFilterInputB))
                    {
                        return;
                    }
                }
            }

            hkTransformf targetChildShapeToWorld;
            hkTransformUtilImpl<float>::_mulTransformTransform(
                *m_targetShapeInfo->m_shapeToWorld,
                instance.m_transform,
                &targetChildShapeToWorld);
            hknpShapeCastQuery targetChildShapeQuery = *m_query;
            hkVector4f castDirectionChildSpace;
            const hkVector4f& rayDir = m_query->m_ray.m_direction;
            castDirectionChildSpace._setRotatedInverseDir(instance.m_transform.getRotation(), rayDir);
            hkcdRay_setDirection(castDirectionChildSpace, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), &targetChildShapeQuery.m_ray);
            targetChildShapeQuery.m_ray.m_origin = hkVector4f::getConstant<HK_QUADREAL_0>();

            hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
            targetChildShapeInfo.m_shapeKeyMask = 0;
            targetChildShapeInfo.m_shapeToWorld = &targetChildShapeToWorld;
            targetChildShapeInfo.m_parentShape = this->m_targetShape;
            targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
            targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;

            hkVector4f scale = instance.m_scale;
            if (!scale.allEqual<3>(hkVector4f::getConstant<HK_QUADREAL_1>(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
            {
                const hknpShape::ScaleMode scaleMode = instance.getScaleMode();
                targetChildShapeInfo.m_shapeIsScaled = 1;
                targetChildShapeInfo.m_shapeScale = scale;
                targetChildShapeInfo.m_shapeScaleOffset.setZero();
                targetChildShapeInfo.m_shapeScaleMode = scaleMode;
                if (targetChildShape->m_flags.get(hknpShape::IS_CONVEX_SHAPE))
                {
                    hknpShapeUtil::calcScalingParameters(
                        *static_cast<const hknpConvexShape*>(targetChildShape),
                        scaleMode,
                        &targetChildShapeInfo.m_shapeScale,
                        &targetChildShapeInfo.m_shapeConvexRadius.ref(),
                        &targetChildShapeInfo.m_shapeScaleOffset);
                }
            }

            hkTransformf queryToTargetChild;
            queryToTargetChild._setMulInverseMul(targetChildShapeToWorld, *m_queryShapeInfo->m_shapeToWorld);
            m_queryContext->m_dispatcher->castShape(
                m_queryContext,
                targetChildShapeQuery,
                *m_queryShapeInfo,
                targetChildShape,
                targetChildShapeFilterData,
                targetChildShapeInfo,
                queryToTargetChild,
                m_queryAndTargetSwapped,
                m_collector,
                m_startCollector);
            }
        }
    };
};

template <template <int, class> class T0, int V1, int V2>
struct hkcdTreeQueries;

template <>
struct hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>
{
    template <class T0>
    struct BaseWrapper
    {
        T0& m_query;
    };

    template <class T0>
    struct AabbCastWrapperExternal : public BaseWrapper<T0>
    {
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        int m_selectResult;

        template <class NodeContext>
        __forceinline unsigned int processNode(const NodeContext& context) const
        {
            hkAabb e;
            hkVector4f minV = context.m_aabb.m_min; e.m_min.setSub(minV, m_halfExtent);
            e.m_max.setAdd(context.m_aabb.m_max, m_halfExtent);
            hkSimdFloat32 fraction = this->m_query.getFraction();
            return hkcdIntersectRayAabb(m_ray, e, &fraction);
        }

        template <class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            hkAabb e0, e1;
            e0.m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
            e0.m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
            e1.m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
            e1.m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

            const hkSimdFloat32 frac = this->m_query.getFraction();
            hkSimdFloat32 f0 = frac;
            hkSimdFloat32 f1 = frac;
            int h0 = hkcdIntersectRayAabb(m_ray, e0, &f0) ? 1 : 0;
            int ret = 0;
            if (hkcdIntersectRayAabb(m_ray, e1, &f1)) ret = 2;
            ret |= h0;
            if (ret == 3)
            {
                m_selectResult = (f1 < f0) ? 1 : 0;
            }
            return ret;
        }

        template <class NodeContext>
        __forceinline void processLeaf(const NodeContext& context)
        {
            this->m_query.processLeaf(context, m_ray);
        }
    };

    template <class T0, class T1, class T2>
    static void unary(const T0& tree, T1& stackInstance, T2& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned short> StackT;
typedef QueriesT::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ShapeCast<0> > QueryT;

template <>
void QueriesT::unary<hknpDynamicCompoundShapeTree, StackT, QueryT>(
    const hknpDynamicCompoundShapeTree& tree,
    StackT& stackInstance,
    QueryT& query)
{
    if (!tree.isEmpty())
    {
        hknpDynamicCompoundShapeTree::NodeContext context;
        const int stackBase = stackInstance.m_stack.getSize();
        tree.initializeRootContext(context, false);
        if (query.processNode(context))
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
}   // namespace f4m_1415364c0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141536e10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141536e10 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
struct hknpShapeKeyMask;
struct hknpMaterialIdBaseDiscriminant;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>
    hknpMaterialId;
struct hknpQueryFilterData {
  hknpMaterialId m_materialId;
  hkPadSpu<unsigned> m_collisionFilterInfo;
  hkPadSpu<hkUlong> m_userData;
};
class hknpCollisionQueryCollector;
struct hknpBody;
extern const unsigned DAT_142dbe8c0[];
namespace hknpCollisionQueryType {
enum Enum { AABB = 5 };
}
struct hknpShapeKeyPath {

  void appendSubKey(uint32_t subKey, unsigned char numBits) {
    const unsigned char newSize = m_size + numBits;
    m_key = (((subKey + 1) << (sizeof(m_key) * 8 - newSize)) - 1) |
            (m_key & DAT_142dbe8c0[m_size]);
    m_size += numBits;
  }

  uint32_t m_key;
  int m_size;
  hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};

struct hknpShapeQueryInfo {
  hknpShapeQueryInfo(const hknpShapeQueryInfo &other) {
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

  hkPadSpu<const hknpBody *> m_body;
  hkPadSpu<const hknpShape *> m_rootShape;
  hkPadSpu<const hknpShape *> m_parentShape;
  hknpShapeKeyPath m_shapeKeyPath;
  hkPadSpu<const hkTransformf *> m_shapeToWorld;
  hkPadSpu<const hknpShapeKeyMask *> m_shapeKeyMask;
  hkPadSpu<float> m_shapeConvexRadius;
  hkPadSpu<unsigned> m_shapeIsScaled;
  hkPadSpu<unsigned> m_shapeScaleMode;
  hkVector4f m_shapeScale;
  hkVector4f m_shapeScaleOffset;
};

class hknpWorld;
struct hknpBodyIdPair;
struct hknpCollisionFilter : hkReferencedObject {
  struct FilterInput {
    FilterInput() {
      m_filterData.m_materialId = hknpMaterialId(0xffff);
      m_filterData.m_collisionFilterInfo = 0;
      m_filterData.m_userData = 0;
    }
    hknpQueryFilterData m_filterData;
    const hknpBody *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    unsigned m_shapeKey;
    const hknpShape *m_shape;
  };
  virtual int filterBodyPairs(const hknpWorld &world, hknpBodyIdPair *pairs,
                              int numPairs) const;
  virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum type,
                                  bool swapped, const FilterInput &a,
                                  const FilterInput &b) const;
};
struct hknpShapeTagCodec : hkReferencedObject {
  virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,
                                         const hknpBody *, const hknpShape *,
                                         hknpQueryFilterData *) const;
  virtual void decode(unsigned short tag, hknpCollisionQueryType::Enum type,
                      const hknpBody *body, const hknpShape *root,
                      const hknpShape *parent, unsigned key,
                      const hknpShape *child, hknpQueryFilterData *data) const;
};
struct hknpCollisionQueryContext {
  const void *m_dispatcher;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
struct __declspec(align(16)) hknpCollisionQuery {
  hkPadSpu<hknpCollisionFilter *> m_filter;
  hknpQueryFilterData m_filterData;
  unsigned char m_levelOfDetail;
};
struct hknpAabbQuery : public hknpCollisionQuery {
  hkAabb m_aabb;
};
struct hknpShapeCollector;
namespace hknpShapeType {
enum Enum : int;
}
class hknpShapeSignals;
class hkcdVertex;
struct hkcdGsk {
  struct Cache;
};
template <class T> class hkBlockStream {
public:
  class Writer;
};
class __declspec(align(16)) hknpShape : public hkReferencedObject {
public:
  enum ScaleMode { Surface, Vertices };
  unsigned short m_flags;
  unsigned char m_numShapeKeyBits, m_dispatchType;
  float m_convexRadius;
  hkUint64 m_userData;
  class hkRefCountedProperties *m_properties;
  hkUint8 m_padding[8];
  struct SdfQuery;
  struct SdfContactPoint;
  struct GetShapeKeysConfig;
  virtual hknpShapeType::Enum getType(void) const;
  virtual int calcSize(void) const;
  virtual void calcAabb(hkTransformf const &, hkAabb &) const;
  virtual hknpShapeSignals *getMutationSignals(void);
  virtual int getNumberOfSupportVertices(void) const;
  virtual hkcdVertex const *getSupportVertices(hkcdVertex *, int) const;
  virtual void getSupportingVertex(hkVector4f const &, hkcdVertex *) const;
  virtual void convertVertexIdsToVertices(unsigned char const *, int,
                                          hkcdVertex *) const;
  virtual int getNumberOfFaces(void) const;
  virtual void getFaceInfo(int, hkVector4f &, int &) const;
  virtual int getFaceVertices(int, hkVector4f &, hkcdVertex *const) const;
  virtual int getSupportingFace(hkVector4f const &, hkVector4f const &,
                                hkcdGsk::Cache const *, bool, unsigned int,
                                hkVector4f &, int &) const;
  virtual float calcMinAngleBetweenFaces(void) const;
  virtual void getSignedDistances(SdfQuery const &, SdfContactPoint *) const;
  virtual int
  getSignedDistanceContacts(struct hknpCdBody const &, float, int,
                            hkBlockStream<SdfContactPoint>::Writer &) const;
  virtual struct hknpShapeKeyMask *createShapeKeyMask(void) const;
  virtual int getShapeKeys(unsigned int *, int, unsigned int,
                           GetShapeKeysConfig const &) const;
  virtual int getLeafShapes(unsigned int const *, int,
                            struct hknpShapeCollector *) const;

  struct MassConfig;
  struct BuildSurfaceGeometryConfig;
  virtual void castRayImpl(struct hknpCollisionQueryContext *,
                           const class hknpRayCastQuery &,
                           const struct hknpQueryFilterData &,
                           const struct hknpShapeQueryInfo &,
                           class hknpCollisionQueryCollector *) const;
  virtual void queryPointImpl(hknpCollisionQueryContext *,
                              const class hknpPointQuery &,
                              const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &,
                              hknpCollisionQueryCollector *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *,
                             const struct hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &, hkArray<unsigned> *,
                             hkAabb *) const;
  virtual void queryAabbImpl(hknpCollisionQueryContext *, const hknpAabbQuery &,
                             const hknpShapeQueryInfo &,
                             const hknpQueryFilterData &,
                             const hknpShapeQueryInfo &,
                             hknpCollisionQueryCollector *, hkAabb *) const;
};
struct hknpShapeInstance {
  hkTransformf m_transform;
  hkVector4f m_scale;
  hkRefPtr<const hknpShape> m_shape;
  unsigned short m_shapeTag, m_destructionTag;
  unsigned char m_padding[30];
  void getFullTransformInverse(hkTransformf &) const;
  unsigned flags() const { return m_transform.getColumn(0).getInt24W(); }
};

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, const hkSimdFloat32 &,
              hkAabb &);
}
struct hknpCompoundShapeAabbOverlapsProcessInstanceData {
  hkAabb m_transformedAabb;
  hknpCollisionQueryContext *m_queryContext;
  const hknpAabbQuery *m_query;
  const hknpShapeQueryInfo *m_queryShapeInfo;
  const hknpQueryFilterData *m_targetShapeFilterData;
  const hknpShapeQueryInfo *m_targetShapeInfo;
  const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpCompoundShape : public hknpShape {
public:
  char m_edgeWeldingMap[40];
  unsigned m_shapeTagCodecInfo;
  __declspec(align(16)) hkArray<hknpShapeInstance> m_instances;
};
class hknpDynamicCompoundShape : public hknpCompoundShape {};
struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpDynamicCompoundShapeInternals;
template <class Internals> class hknpCompoundShapeInternals {
public:
  template <int Mode> struct Accessor {
    const hknpDynamicCompoundShape *m_targetShape;
    const hknpShapeKeyMask *m_mask;
  };
  template <int Mode, class Collector> struct AabbOverlaps : Accessor<Mode> {
    Collector *m_collector;
    hknpCompoundShapeAabbOverlapsProcessInstanceData m_data;
  };
};

namespace hkAabbUtil {
__forceinline void transformAabbIntoLocalSpace(const hkTransformf &transform,
                                               const hkAabb &in, hkAabb &out) {
  hkVector4f center, half;
  in.getCenter(center);
  in.getHalfExtents(half);
  hkRotationf inverse;
  const hkVector4f columnX = transform.getColumn<0>();
  const hkVector4f columnY = transform.getColumn<1>();
  const hkVector4f columnZ = transform.getColumn<2>();
  inverse.setRows(columnX, columnY, columnZ);
  hkVector4f extentX;
  extentX.setMul(half.getComponent<0>(), inverse.getColumn<0>());
  hkVector4f extentY;
  extentY.setMul(half.getComponent<1>(), inverse.getColumn<1>());
  hkVector4f extentZ;
  extentZ.setMul(half.getComponent<2>(), inverse.getColumn<2>());
  extentX.setAbs(extentX);
  extentY.setAbs(extentY);
  extentZ.setAbs(extentZ);
  hkVector4f radius;
  radius.setAdd(extentX, extentY);
  radius.add(extentZ);
  hkVector4f negative;
  negative.setNeg<4>(radius);
  hkVector4f localCenter;
  localCenter._setTransformedInversePos(transform, center);
  negative.add(localCenter);
  radius.add(localCenter);
  out.m_max = radius;
  out.m_min = negative;
}
} // namespace hkAabbUtil
template <class Collector>
__forceinline void hknpCompoundShapeAabbOverlapsProcessInstance(
    const hknpCompoundShape *compound, const hknpShape *model,
    int instanceIndex, const hknpShapeInstance &instanceValue,
    const hknpShapeKeyMask *mask,
    hknpCompoundShapeAabbOverlapsProcessInstanceData *output,
    hkAabb *nmpAabbInOut, Collector *collector) {
  hknpQueryFilterData targetChildShapeFilterData =
      *output->m_targetShapeFilterData;
  hknpShapeKeyPath targetChildShapeKeyPath =
      output->m_targetShapeInfo->m_shapeKeyPath;
  const int bits = compound->m_numShapeKeyBits;
  targetChildShapeKeyPath.appendSubKey(instanceIndex, bits);
  if (output->m_queryContext->m_shapeTagCodec) {
    output->m_shapeTagCodec->decode(
        instanceValue.m_shapeTag, hknpCollisionQueryType::AABB,
        output->m_targetShapeInfo->m_body,
        output->m_targetShapeInfo->m_rootShape, compound,
        targetChildShapeKeyPath.m_key, instanceValue.m_shape.val(),
        &targetChildShapeFilterData);
    const hknpCollisionFilter *filter = output->m_query->m_filter;
    if (filter) {
      hknpCollisionFilter::FilterInput shapeFilterInputA;
      shapeFilterInputA.m_filterData.m_materialId =
          output->m_query->m_filterData.m_materialId;
      shapeFilterInputA.m_filterData.m_collisionFilterInfo =
          output->m_query->m_filterData.m_collisionFilterInfo;
      shapeFilterInputA.m_filterData.m_userData =
          output->m_query->m_filterData.m_userData;
      shapeFilterInputA.m_body = output->m_queryShapeInfo->m_body;
      shapeFilterInputA.m_rootShape = output->m_queryShapeInfo->m_rootShape;
      shapeFilterInputA.m_parentShape = output->m_queryShapeInfo->m_parentShape;
      shapeFilterInputA.m_shapeKey =
          output->m_queryShapeInfo->m_shapeKeyPath.m_key;
      shapeFilterInputA.m_shape = 0;
      hknpCollisionFilter::FilterInput shapeFilterInputB;
      shapeFilterInputB.m_filterData.m_materialId =
          targetChildShapeFilterData.m_materialId;
      shapeFilterInputB.m_filterData.m_collisionFilterInfo =
          targetChildShapeFilterData.m_collisionFilterInfo;
      shapeFilterInputB.m_filterData.m_userData =
          targetChildShapeFilterData.m_userData;
      shapeFilterInputB.m_body = output->m_targetShapeInfo->m_body;
      shapeFilterInputB.m_rootShape = output->m_targetShapeInfo->m_rootShape;
      shapeFilterInputB.m_parentShape = compound;
      shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.m_key;
      shapeFilterInputB.m_shape = instanceValue.m_shape.val();
      if (!output->m_query->m_filter->isCollisionEnabled(
              hknpCollisionQueryType::AABB, true, shapeFilterInputA,
              shapeFilterInputB))
        return;
    }
  }
  if (model->m_dispatchType != 2) {
    collector->pushBack(targetChildShapeKeyPath.m_key);
  } else {
    hknpAabbQuery subQuery = *output->m_query;
    if (instanceValue.flags() & 8) {
      hkTransformf invTransform;
      instanceValue.getFullTransformInverse(invTransform);
      hkSimdFloat32 radius = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
      hkAabbUtil::calcAabb(invTransform, output->m_transformedAabb, radius,
                           subQuery.m_aabb);
    } else if (instanceValue.flags() & 4) {
      hkAabbUtil::transformAabbIntoLocalSpace(instanceValue.m_transform,
                                              hkAabb(output->m_transformedAabb),
                                              subQuery.m_aabb);
    } else {
      subQuery.m_aabb.m_min.setSub(output->m_transformedAabb.m_min,
                                   instanceValue.m_transform.getTranslation());
      subQuery.m_aabb.m_max.setSub(output->m_transformedAabb.m_max,
                                   instanceValue.m_transform.getTranslation());
    }
    hknpShapeQueryInfo targetChildShapeInfo(*output->m_targetShapeInfo);
    targetChildShapeInfo.m_parentShape = model;
    targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
    targetChildShapeInfo.m_shapeKeyMask = mask;
    hkAabb nmpAabb;
    nmpAabb.m_max.setConstant<HK_QUADREAL_HIGH>();
    nmpAabb.m_min.setNeg<4>(nmpAabb.m_max);
    model->queryAabbImpl(output->m_queryContext, subQuery,
                         *output->m_queryShapeInfo, targetChildShapeFilterData,
                         targetChildShapeInfo, collector, &nmpAabb);
    if (!(instanceValue.flags() & 12)) {
      nmpAabb.m_min.add(instanceValue.m_transform.getTranslation());
      nmpAabb.m_max.add(instanceValue.m_transform.getTranslation());
    } else {
      hkVector4f lower, upper;
      lower.setSub(subQuery.m_aabb.m_min, nmpAabb.m_min);
      upper.setSub(nmpAabb.m_max, subQuery.m_aabb.m_max);
      lower.setMin(lower, upper);
      hkSimdFloat32 nmpRadius = lower.horizontalMin<3>();
      if (instanceValue.flags() & 8) {
        hkVector4f scale = instanceValue.m_scale;
        hkSimdFloat32 maxScale = scale.horizontalMin<3>();
        nmpRadius.mul(maxScale);
      }
      nmpAabb = output->m_transformedAabb;
      nmpAabb.expandBy(nmpRadius);
    }
    nmpAabbInOut->setIntersection(nmpAabb, *nmpAabbInOut);
  }
}
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::
    AabbOverlaps<0, hkArray<unsigned> >
        CompoundQuery;

namespace hkcdDynamicTree {
struct Codec32 {
  hkAabb m_aabb;
  hkUint16 child(int side) const {
    return m_aabb.m_max.m_quad.m128_u16[6 + side];
  }
  void getBounds(hkAabb &box) const {
    box.m_max.setXYZ_0(m_aabb.m_max);
    box.m_min = m_aabb.m_min;
  }
};
} // namespace hkcdDynamicTree
struct hknpDynamicCompoundShapeTree {
  hkArray<hkcdDynamicTree::Codec32> m_nodes;
  hkUint16 m_firstFree;
  __declspec(align(8)) unsigned m_numLeaves;
  unsigned m_path;
  hkUint16 m_root;

  struct NodeContext {
    hkAabb m_aabb;
    const hkcdDynamicTree::Codec32 *m_node;
    hkUint16 m_index;
  };
  __forceinline void setContextFromSlot(NodeContext &context,
                                        hkUint16 index) const {
    context.m_index = index;
    context.m_node = &m_nodes[index];
    context.m_node->getBounds(context.m_aabb);
  }
  __forceinline void fetchChildren(const NodeContext &context,
                                   NodeContext (&children)[2]) const {
    setContextFromSlot(children[0], context.m_node->child(0));
    setContextFromSlot(children[1], context.m_node->child(1));
  }
};
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;
};
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
  template <class Q> struct AabbOverlapsNearMissAabbWrapper {
    Q &m_query;
    hkAabb m_aabb, m_nearMissAabb;
    __forceinline void processLeaf(unsigned index) {
      const hknpDynamicCompoundShape *target = m_query.m_targetShape;
      const hknpShapeInstance &instance =
          target->m_instances[static_cast<hkInt16>(index)];
      if (static_cast<hkUint8>(instance.flags() >> 6) & 1)
        hknpCompoundShapeAabbOverlapsProcessInstance(
            target, instance.m_shape.val(), index, instance, 0, &m_query.m_data,
            &m_nearMissAabb, m_query.m_collector);
    }
  };
  template <class Tree, class Stack, class Query>
  static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> TreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkUint16> QueryStack;
typedef TreeQueries::AabbOverlapsNearMissAabbWrapper<CompoundQuery>
    NearMissQuery;

// src: PC_PDB_2019 0x141536e10
template <>
template <>
void TreeQueries::unary<hknpDynamicCompoundShapeTree, QueryStack,
                        NearMissQuery>(const hknpDynamicCompoundShapeTree &tree,
                                       QueryStack &stackInstance,
                                       NearMissQuery &query) {
  if (!tree.m_root)
    return;
  const int stackBase = stackInstance.m_stack.getSize();
  hknpDynamicCompoundShapeTree::NodeContext context;
  const hkAabb testBounds = query.m_aabb;
  tree.setContextFromSlot(context, tree.m_root);
  if (!testBounds.overlapsUpdateSmallestNonExtraHitAabb(
          context.m_aabb, query.m_nearMissAabb))
    return;
  for (;;) {
    if (context.m_node->child(0)) {
      hknpDynamicCompoundShapeTree::NodeContext children[2];
      tree.fetchChildren(context, children);
      unsigned childMask = query.m_aabb.overlapsUpdateSmallestNonExtraHitAabb(
          children[0].m_aabb, query.m_nearMissAabb) ? 1 : 0;
      childMask |= query.m_aabb.overlapsUpdateSmallestNonExtraHitAabb(
          children[1].m_aabb, query.m_nearMissAabb) ? 2 : 0;
      switch (childMask) {
      case 0:
        // The empty pair and the completed leaf share one stack pop.
        goto popNode;
      case 1:
        context = children[0];
        continue;
      case 2:
        context = children[1];
        continue;
      case 3:
        stackInstance.m_stack.expandOne() = children[1].m_index;
        context = children[0];
        continue;
      }
    } else {
      query.processLeaf(context.m_node->child(1));
    }
  popNode:
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    const hkUint16 &next = stackInstance.m_stack.back();
    stackInstance.m_stack.popBack();
    tree.setContextFromSlot(context, next);
  }
}
}   // namespace f4m_141536e10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
