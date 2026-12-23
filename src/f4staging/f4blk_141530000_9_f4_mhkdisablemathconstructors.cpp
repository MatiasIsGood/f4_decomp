// src/f4staging/f4blk_141530000_9_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include <intrin.h>

// @f4 0x1415392d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415392d0 {
// src: PC_PDB_2019 0x1415392d0 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkMonitorStream.h/inl, hkFreeListArray.h, hkLocalArray.h, hkTraitIsPod.h
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern const hkUint32 DAT_142dbe8c0[];

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:59-167
class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    static __forceinline hkMonitorStream* getInstancePtr()
    {
        return hkMonitorStream__m_instance.getData();
    }

    __forceinline char* getEnd() const { return m_end.val(); }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* streamPtr) : m_streamPtr(streamPtr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
};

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

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp;
    hkVector4f dFarTemp;
    hkVector4f dNear;
    hkVector4f dFar;
    dNearTemp.setMul(aabb.m_min, rayInvDirection);
    dFarTemp.setMul(aabb.m_max, rayInvDirection);
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    const hkSimdFloat32 fraction = *fractionInOut;
    hkSimdFloat32 nearMax; nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin; farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    *fractionInOut = nearMax;
    return nearMax.isLessEqual(farMin);
}

__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut)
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

        __forceinline int getSize() const { return m_stack.getSize(); }
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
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
            __forceinline const Codec32* operator->() const { return m_node; }
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h
            __forceinline hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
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
        template <class Query> __forceinline void processLeaf(Query& query, const NodeContext& context) const { query.processLeaf(context); }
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
struct hkcdRayQueryFlags { enum Enum {}; };

class hkRefCountedProperties;
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpShapeKeyMask;
class hknpShapeSignals;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpMaterialIdBaseDiscriminant {};
struct hknpShapeInstanceIdDiscriminant {};

typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };

    virtual ~hknpShape();
    virtual hknpShapeType::Enum getType() const; // slot 4 (+0x20)
    virtual void vfn_5();
    virtual void vfn_6();
    virtual void vfn_7();
    virtual void vfn_8();
    virtual void vfn_9();
    virtual void vfn_10();
    virtual void vfn_11();
    virtual void vfn_12();
    virtual void vfn_13();
    virtual void vfn_14();
    virtual void vfn_15();
    virtual void vfn_16();
    virtual void vfn_17();
    virtual void vfn_18();
    virtual void vfn_19();
    virtual void vfn_20();
    virtual void vfn_21();
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const; // slot 22 (+0xb0)

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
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
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<const hknpShape> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline hkUint32 getFlags() const { return reinterpret_cast<const hkUint32*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1) != 0; }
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

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;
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
    virtual void vfn_2();
    virtual void vfn_3();
    virtual bool hasHit() const; // slot 4 (+0x20)

    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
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

    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;

        __forceinline void init(const hkTransformf* transform, hkVector4fParameter scale, hkVector4fParameter invScale, hknpCollisionQueryCollector* childCollector)
        {
            m_transform = transform;
            m_scale = scale;
            m_invScale = invScale;
            m_childCollector = childCollector;
            m_hints = childCollector->m_hints;
            m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
        }
    };

    template <int V0>
    struct RayCast : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;

        __forceinline hkSimdFloat32 getFraction() const { return m_collector->getEarlyOutThreshold(); }

        template <class NodeContext>
        __forceinline bool processLeaf(const NodeContext& context, const hkcdRay&)
        {
            hkMonitorStream* _timerStreamPtr692 = hkMonitorStream::getInstancePtr();
            if (_timerStreamPtr692->memoryAvailable())
            {
                hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr692->getEnd());
                h->m_commandAndMonitor = "TtprocessLeaf";
                h->setTime();
                _timerStreamPtr692->setEnd(reinterpret_cast<char*>(h + 1));
            }
            hkTimeFunctionHelper _timerHelper(_timerStreamPtr692);

            const int instanceIndex = context->getLeafData();
            const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId((short)instanceIndex));
            if (instance.isEnabled())
            {
                hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);
                const hknpShape* targetChildShape = instance.m_shape.val();

                bool ok = true;
                if (m_queryContext->m_shapeTagCodec)
                {
                    m_shapeTagCodec->decode(
                        instance.m_shapeTag,
                        hknpCollisionQueryType::RAY_CAST,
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
                        shapeFilterInputA.m_body = 0;
                        shapeFilterInputA.m_rootShape = 0;
                        shapeFilterInputA.m_parentShape = 0;
                        shapeFilterInputA.m_shapeKey = 0xffffffff;
                        shapeFilterInputA.m_shape = 0;

                        hknpCollisionFilter::FilterInput shapeFilterInputB;
                        shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                        shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                        shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                        shapeFilterInputB.m_parentShape = this->m_targetShape;
                        shapeFilterInputB.m_shapeKey = targetChildShapeKeyPath.m_key;
                        shapeFilterInputB.m_shape = targetChildShape;

                        if (!m_query->m_filter.val()->isCollisionEnabled(
                                hknpCollisionQueryType::RAY_CAST,
                                true,
                                shapeFilterInputA,
                                shapeFilterInputB))
                        {
                            ok = false;
                        }
                    }
                }

                if (ok)
                {
                    // src: hkMath::quadReciprocal in hkPlanarPrelude.h
                    // Q14: Take the estimate from the instance and refine using the
                    // saved scale. The collector needs both the scale and its inverse.
                    hkVector4f scale;
                    scale = instance.m_scale;
                    hkVector4f estimate;
                    estimate.setReciprocal<HK_ACC_12_BIT, HK_DIV_IGNORE>(instance.m_scale);
                    hkVector4f two;
                    two.m_quad = _mm_load_ps(reinterpret_cast<const float*>(hkMath::hkSse_floatTwo));
                    hkVector4f product = scale;
                    product.mul(estimate);
                    hkVector4f correction;
                    correction.setSub(two, product);
                    hkVector4f invScale;
                    invScale.setMul(estimate, correction);

                    hkTransformf targetChildShapeToWorld;
                    hkTransformUtilImpl<float>::_mulTransformTransform(
                        *m_targetShapeInfo->m_shapeToWorld,
                        instance.m_transform,
                        &targetChildShapeToWorld);

                    hknpRayCastQuery targetChildShapeQuery = *m_query;
                    hkVector4f origin;
                    origin._setTransformedInversePos(instance.m_transform, m_query->m_ray.m_origin);
                    origin.setMul(origin, invScale);
                    hkVector4f direction;
                    direction._setRotatedInverseDir(instance.m_transform.getRotation(), m_query->m_ray.m_direction);
                    direction.setMul(direction, invScale);
                    hkcdRay_setOriginDirection(targetChildShapeQuery.m_ray, origin, direction, m_collector->m_earlyOutThreshold);

                    hkTransformf identity;
                    identity = hkTransformf::getIdentity();
                    hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                    targetChildShapeInfo.m_shapeToWorld = &identity;
                    targetChildShapeInfo.m_parentShape = this->m_targetShape;
                    targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                    targetChildShapeInfo.m_shapeKeyMask = 0;

                    m_scaleAndTransformCollector.init(&targetChildShapeToWorld, scale, invScale, m_collector);
                    targetChildShape->castRayImpl(
                        m_queryContext,
                        targetChildShapeQuery,
                        targetChildShapeFilterData,
                        targetChildShapeInfo,
                        &m_scaleAndTransformCollector);
                }
            }
            return m_collector->hasHit();
        }
    };
};

template <template <int, class> class T0, int V1, int V2>
struct hkcdTreeQueries
{
    template <class T0>
    struct BaseWrapper
    {
        T0& m_query;
    };

    template <class T0>
    struct RayCastWrapperExternal : public BaseWrapper<T0>
    {
        hkcdRay m_ray;
        int m_selectResult;

        template <class NodeContext>
        __forceinline unsigned int processNode(const NodeContext& context) const
        {
            hkSimdFloat32 fraction = this->m_query.getFraction();
            return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
        }

        template <class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            const hkSimdFloat32 frac = this->m_query.getFraction();
            hkSimdFloat32 f0 = frac;
            hkSimdFloat32 f1 = frac;
            const int ret = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &f0) ? 1 : 0) |
                            (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &f1) ? 2 : 0);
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

    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };
    template <class Q> struct IfGetFront {
        struct Default { template <class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); } };
        template <class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };
    template <class Q, class T> struct IfProcessChildren {
        struct Member { template <class NC> static __forceinline int call(Q& q, const NC* c) { return q.processChildren(c); } };
        template <class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Member::call(q, c)); }
    };
    template <class TQ, int V> struct UnaryTrampoline {
        template <class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c) { t.processLeaf(q, c); }
    };

    template <class T0u, class T1u, class T2u>
    static void unary(const T0u& tree, T1u& stackInstance, T2u& query)
    {
        if (!tree.isEmpty())
        {
            typename T0u::NodeContext context;
            const int stackBase = stackInstance.getSize();
            IfGetFront<T2u>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context->isInternal())
                    {
                        typename T0u::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<T2u, T0u>::call(query, children))
                        {
                        case IPC_LEFT: context = children[0]; continue;
                        case IPC_RIGHT: context = children[1]; continue;
                        case IPC_BOTH:
                            {
                                // Q14: Save the int selection before growing the stack. Widen the
                                // active child index once the deferred child has a slot.
                                const int firstChild = query.m_selectResult;
                                hkUint16& slot = stackInstance.push();
                                const hkLong first = firstChild;
                                tree.setSlotFromContext(children[1 - int(first)], slot);
                                context = children[first];
                            }
                            continue;
                        case IPC_NONE: goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
                    }
                    pop_label:
                    if (stackInstance.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context, false);
                }
            }
        }
    }
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, unsigned short> StackT;
typedef QueriesT::RayCastWrapperExternal<hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> > QueryT;
template void QueriesT::unary<hknpDynamicCompoundShapeTree, StackT, QueryT>(const hknpDynamicCompoundShapeTree&, StackT&, QueryT&);
}   // namespace f4m_1415392d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
