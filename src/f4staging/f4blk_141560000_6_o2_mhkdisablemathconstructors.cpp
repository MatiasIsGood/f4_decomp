// src/f4staging/f4blk_141560000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x1415661f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415661f0 {
// src: PC_PDB_2019 0x1415661f0 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkRelArray.h/inl, hkcdVertex.h, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkFreeListArray.h, hkLocalArray.h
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
    directionV.zeroIfTrue(directionV.equalZero());
    ray->m_direction = directionV;
    // Q14: Spell out the single Newton step used by hkMath::quadReciprocal.
    const __m128 estimate = _mm_rcp_ps(directionV.m_quad);
    const __m128 product = _mm_mul_ps(directionV.m_quad, estimate);
    const __m128 reciprocal = _mm_mul_ps(estimate, _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatTwo), product));
    const __m128 zeros = _mm_cmpeq_ps(directionV.m_quad, _mm_setzero_ps());
    const __m128i signBit = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(directionV.m_quad), 31), 31);
    const __m128 limit = _mm_xor_ps(_mm_set1_ps(3.40282e+38f), _mm_castsi128_ps(signBit));
    hkVector4f invDirection;
    invDirection.m_quad = _mm_or_ps(_mm_and_ps(zeros, limit), _mm_andnot_ps(zeros, reciprocal));
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_invDirection = invDirection;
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
    };
};

extern const hkIntVector DAT_143830df0;
namespace hkcdStaticTree
{
    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis
    {
        hkUint8 m_xyz[3];

        static void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>((const hkUint32*)&a);
                bitsA.setSplit8To32(bytes);
                bytes.load<1>((const hkUint32*)&b);
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, DAT_143830df0);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4f minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    // src: PDB 1.10.155 (class and members)
    struct Codec3Axis6 : public Codec3Axis
    {
        hkUint8 m_hiData;
        hkUint16 m_loData;

        int getDelta() const { return (((m_hiData & 0x7f) << 16) | m_loData); }

    };

    // src: PDB 1.10.155 (class and members)
    template <class T>
    struct DynamicStorage
    {
        const T* getNode(int index, bool useCache) const { return &m_nodes[index]; }

        hkArray<T, hkContainerHeapAllocator> m_nodes;
    };

    // src: PDB 1.10.155 (class and members)
    class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
    {
    };

    // src: PDB 1.10.155 (class and members)
    template <class StorageType>
    class Tree : public StorageType
    {
    public:
        // src: PDB 1.10.155 (class and members)
        struct Slot
        {
            // Havok POD trait. Popping a slot leaves the storage live for the immediate read.
            hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        // src: PDB 1.10.155 (class and members)
        struct NodeContext : public Slot
        {
            const Codec3Axis6* m_node;
        };

        bool isEmpty() const { return this->m_nodes.getSize() == 0; }

        void initializeRootContext(NodeContext& context, bool useCache = true) const
        {
            context.m_aabb = m_domain;
            context.m_index = 0;
            context.m_node = this->getNode(0, useCache);
        }

        void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache = true) const
        {
            children[0].m_index = context.m_index + 1;
            children[1].m_index = context.m_index + 2 * context.m_node->getDelta();
            children[0].m_node = this->getNode(children[0].m_index, useCache);
            children[1].m_node = this->getNode(children[1].m_index, useCache);
            Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        void setSlotFromContext(const NodeContext& context, Slot& slot) const
        {
            slot.m_aabb = context.m_aabb;
            slot.m_index = context.m_index;
        }

        hkAabb m_domain;
    };

    // src: PDB 1.10.155 (class and members)
    class DefaultTreeStorage6 : public Tree<DynamicStorage6>
    {
    };
}

// src: PDB 1.10.155 (class and members)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6
{
};

struct hknpStaticCompoundShapeData : public hkReferencedObject
{
    hknpStaticCompoundShapeTree m_aabbTree;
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

class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {};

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
        const hknpStaticCompoundShape* m_targetShape;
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
        __forceinline void processLeaf(const NodeContext& context, hkUint8 tag) const
        {
            const hkUint16 low = context.m_node->m_loData;
            const int instanceIndex = low | (tag << 16);
            const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId(static_cast<short>(instanceIndex)));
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

                // Q14: Expand hkTransformf::_setMulInverseMul, retaining its descending
                // column order and final translation relative to the target child.
                hkTransformf queryToTargetChild;
                const hkTransformf& queryToWorld = *m_queryShapeInfo->m_shapeToWorld;
                int column = 3;
                do
                {
                    queryToTargetChild.getColumn(column)._setRotatedInverseDir(targetChildShapeToWorld.getRotation(), queryToWorld.getColumn(column));
                } while (--column >= 0);
                hkVector4f offset;
                offset.m_quad = _mm_sub_ps(queryToWorld.getTranslation().m_quad, targetChildShapeToWorld.getTranslation().m_quad);
                queryToTargetChild.getTranslation()._setRotatedInverseDir(targetChildShapeToWorld.getRotation(), offset);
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
            const hkcdRay& ray = m_ray;
            hkVector4f invDirection;
            invDirection = ray.m_invDirection;
            const hkVector4f halfExtent = m_halfExtent;
            hkSimdFloat32 fraction = this->m_query.getFraction();
            hkAabb expanded;
            expanded.m_min.setSub(context.m_aabb.m_min, halfExtent);
            expanded.m_max.setAdd(context.m_aabb.m_max, halfExtent);
            hkAabb relative;
            relative.m_max.setSub(expanded.m_max, ray.m_origin);
            relative.m_min.setSub(expanded.m_min, ray.m_origin);
            return hkcdRayDirectionAabbIntersect(invDirection, relative, &fraction);
        }

        template <class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            // Expand both bounds before moving them into ray-relative space.
            hkAabb expanded[2];
            hkSimdFloat32 fraction0 = this->m_query.getFraction();
            hkSimdFloat32 fraction1 = fraction0;
            const hkVector4f halfExtent = m_halfExtent;
            expanded[0] = children[0].m_aabb;
            expanded[1] = children[1].m_aabb;
            expanded[0].m_min.sub(halfExtent);
            expanded[0].m_max.add(halfExtent);
            expanded[1].m_min.sub(halfExtent);
            expanded[1].m_max.add(halfExtent);
            expanded[0].m_min.sub(m_ray.m_origin);
            expanded[0].m_max.sub(m_ray.m_origin);
            int hitMask = hkcdRayDirectionAabbIntersect(m_ray.m_invDirection, expanded[0], &fraction0) ? 1 : 0;
            expanded[1].m_min.sub(m_ray.m_origin);
            expanded[1].m_max.sub(m_ray.m_origin);
            int secondHit = 0;
            if (hkcdRayDirectionAabbIntersect(m_ray.m_invDirection, expanded[1], &fraction1))
                secondHit |= 2;
            hitMask |= secondHit;
            if (hitMask == 3)
                m_selectResult = (fraction1 < fraction0) ? 1 : 0;
            return hitMask;
        }

        template <class NodeContext>
        __forceinline void processLeaf(const NodeContext& context, hkUint8 tag)
        {
            this->m_query.processLeaf(context, tag);
        }
    };

    template <class T0, class T1, class T2>
    static void unary(const T0& tree, T1& stackInstance, T2& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;
typedef QueriesT::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0> > QueryT;

template <>
void QueriesT::unary<hknpStaticCompoundShapeTree, StackT, QueryT>(
    const hknpStaticCompoundShapeTree& tree,
    StackT& stackInstance,
    QueryT& query)
{
    if (!tree.isEmpty())
    {
        hknpStaticCompoundShapeTree::NodeContext context;
        const int stackBase = stackInstance.m_stack.getSize();
        tree.initializeRootContext(context, false);
        if (query.processNode(context) > 0)
        {
            for (;;)
            {
                // The top bit marks an internal node. For leaves, the same byte
                // supplies the upper eight bits of the packed instance index.
                const hkUint8 tag = context.m_node->m_hiData;
                if (hkInt8(tag) < 0)
                {
                    hknpStaticCompoundShapeTree::NodeContext children[2];
                    tree.fetchChildren(context, children, false);
                    switch (query.processChildren(children))
                    {
                    case 0: goto pop_label;
                    case 1: context = children[0]; continue;
                    case 2: context = children[1]; continue;
                    case 3:
                        {
                            // Select the nearer child, preserving the farther one on the stack.
                            const int first = query.m_selectResult;
                            tree.setSlotFromContext(children[1 - first], stackInstance.push());
                            context = children[first];
                        }
                        continue;
                    }
                }
                else
                {
                    query.processLeaf(context, tag);
                }
                pop_label:
                if (stackInstance.m_stack.getSize() <= stackBase)
                    return;
                const auto& slot = stackInstance.m_stack.back();
                stackInstance.m_stack.popBack();
                context.m_node = tree.getNode(slot.m_index, false);
                context.m_aabb = slot.m_aabb;
                context.m_index = slot.m_index;
            }
        }
    }
}
}   // namespace f4m_1415661f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
