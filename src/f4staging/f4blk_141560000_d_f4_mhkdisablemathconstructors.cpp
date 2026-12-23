// src/f4staging/f4blk_141560000_d_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include <intrin.h>

// @f4 0x14156d450
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14156d450 {
// src: PC_PDB_2019 0x14156d450 (names/layouts); Havok 2014.1.0 SDK hkTransformUtil.inl, hkcdRay.inl, hkcdIntersectRayAabb.inl, hkMonitorStream.h/.inl, hkThreadLocalData.h, hkTraitIsPod.h
// hknpStaticCompoundShapeTree traversal with VisibilityWrapper<RayCast<1>>.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkIntVector DAT_143830df0;
extern const unsigned int DAT_142dbe8c0[];

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h:53-168, .inl:161-267, 326-328 (no SDK #include)
class hkMonitorStream
{
public:
    static __forceinline hkMonitorStream* getInstancePtr()
    {
        extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;
        return hkMonitorStream__m_instance.getData();
    }
    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;
    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime() { m_time0 = static_cast<TimerValue>(__rdtsc()); }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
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

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries;
namespace hkcdStaticTree {
    template<class T0> struct DynamicStorage;
    template<class T0> class Tree;
    struct Codec3Axis;
    struct Codec3Axis6;
    class DynamicStorage6;
    class DefaultTreeStorage6;
}
template<class T0> class hkLocalArray;
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, class T3> struct hkFreeListArray;
template<class T0> struct hkFreeListArrayElement;
template<class T0> struct hkSignal1;
template<class T0, class T1, int V2> class hkPtrAndInt;
template<class T0> struct hknpCompoundShapeInternals;

struct hkSlot;
class hkRefCountedProperties;
struct hkcdRayQueryFlags { enum Enum {}; };
struct hkcdTreeQueriesStacks;
class hknpBody;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
struct hknpCollisionQueryType;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
struct hknpRayCastQuery;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdRay.inl:10-36 (hkcdRay.h is data-only; free helper mirrors hkcdRay::setOriginDirection)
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

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (no SDK #include)
__forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut)
{
    hkVector4f dNearTemp; dNearTemp.setMul(aabb.m_min, rayInvDirection);
    hkVector4f dFarTemp;  dFarTemp.setMul(aabb.m_max, rayInvDirection);

    hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
    hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);

    const hkSimdFloat32 fraction = *fractionInOut;

    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin  = dFar.horizontalMin<3>();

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

// src: Havok 2014.1.0 SDK Common/Base/Math/Matrix/hkTransformUtil.inl:46-52 (no SDK #include)
template<typename FT>
struct hkTransformUtilImpl
{
    static __forceinline void _mulTransformTransform(const hkTransformf& aTb, const hkTransformf& bTc, hkTransformf* __restrict tOut)
    {
        hkVector4UtilImpl<FT>::rotatePoints(aTb.getRotation(), &bTc.getRotation().getColumn<0>(), 4, &tOut->getRotation().getColumn<0>());
        tOut->getTranslation().add(aTb.getTranslation());
    }
};

namespace hkcdStaticTree {
    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:32, size 0x3)
    struct Codec3Axis
    {
        unsigned char m_xyz[3];

        static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& nodeA, const Codec3Axis& nodeB, hkAabb& aabbA, hkAabb& aabbB)
        {
            hkVector4f extent;
            extent.setSub(parent.m_max, parent.m_min);
            extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

            hkIntVector bitsA; bitsA.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeA));
            bitsA.setSplit8To32(bitsA);
            hkIntVector bitsB; bitsB.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&nodeB));
            bitsB.setSplit8To32(bitsB);

            hkIntVector imaxA; imaxA.setAnd(bitsA, DAT_143830df0);
            hkIntVector iminA; iminA.setShiftRight32<4>(bitsA);
            hkIntVector imaxB; imaxB.setAnd(bitsB, DAT_143830df0);
            hkIntVector iminB; iminB.setShiftRight32<4>(bitsB);

            hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
            hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
            hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
            hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

            aabbA.m_min.setAddMul(parent.m_min, minA, extent);
            aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
            aabbB.m_min.setAddMul(parent.m_min, minB, extent);
            aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
        }
    };

    // src: PC_PDB_2019 (hkcdstatictreecodecs.h:247, size 0x6)
    struct Codec3Axis6 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned short m_loData;

        __forceinline hkBool32 isInternal() const { return m_hiData & 0x80; }
        __forceinline int getDelta() const { return ((m_hiData & 0x7f) << 16) | m_loData; }
        __forceinline int getData() const { return m_loData | (m_hiData << 16); }
    };

    // src: PC_PDB_2019 (hkcdstatictreestorages.h:26, size 0x10)
    template<class T0> struct DynamicStorage
    {
        typedef T0 Codec;
        hkArray<T0, hkContainerHeapAllocator> m_nodes;
        __forceinline const T0* getNode(int index, bool) const { return &m_nodes[index]; }
    };

    class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

    // src: PC_PDB_2019 (hkcdstatictree.h:39, size 0x30)
    template<class T0> class Tree : public T0
    {
    public:
        typedef typename T0::Codec Codec;
        struct Slot
        {
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h (HK_DECLARE_POD_TYPE)
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
            __forceinline const Slot& operator=(const Slot& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                return *this;
            }
        };
        struct NodeContext : public Slot
        {
            const Codec* m_node;
            __forceinline const NodeContext& operator=(const NodeContext& other)
            {
                m_aabb.m_min = other.m_aabb.m_min;
                m_aabb.m_max = other.m_aabb.m_max;
                m_index = other.m_index;
                m_node = other.m_node;
                return *this;
            }
        };
        hkAabb m_domain;

        __forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

        __forceinline void initializeRootContext(NodeContext& context, bool) const
        {
            context.m_aabb = m_domain;
            context.m_node = this->getNode(0, false);
            context.m_index = 0;
        }

        __forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool) const
        {
            const int idx = context.m_index;
            children[0].m_index = idx + 1;
            children[1].m_index = idx + context.m_node->getDelta() * 2;
            children[0].m_node = this->getNode(children[0].m_index, false);
            children[1].m_node = this->getNode(children[1].m_index, false);
            Codec::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
        }

        __forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool) const
        {
            context.m_index = slot.m_index;
            context.m_node = this->getNode(slot.m_index, false);
            context.m_aabb = slot.m_aabb;
        }

        __forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
        {
            slot = context;
        }

        template<class Query>
        __forceinline void processLeaf(Query& query, const NodeContext& context) const
        {
            query.processLeaf(context);
        }
    };

    class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};

    template<int BITS> struct Filtering
    {
        static __forceinline int get(const unsigned int* words, int index)
        {
            return (words[index / 32] >> (index % 32)) & 1;
        }
    };
}

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:27, size 0x30)
struct hknpStaticCompoundShapeTree : public hkcdStaticTree::DefaultTreeStorage6 {};

// src: PC_PDB_2019 (hklocalarray.h:22, size 0x20)
template<class T0> class hkLocalArray : public hkArray<T0, hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 (hkcdtreequeriesstacks.inl:14)
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
        __forceinline T1& push() { return m_stack.expandOne(); }
        __forceinline const T1& pop()
        {
            const T1& v = m_stack[m_stack.getSize() - 1];
            m_stack.popBack();
            return v;
        }
    };
};

// src: PC_PDB_2019 (hkfreelistarray.h:63)
template<class T0> struct hkFreeListArrayElement
{
    T0 m_value;
};

template<class T0, class T1, int V2, class T3> struct hkFreeListArray
{
    hkArray<hkFreeListArrayElement<T0>, hkContainerHeapAllocator> m_elements;
    int m_firstFree;

    __forceinline const T0& operator[](T1 id) const { return m_elements[id.value()].m_value; }
    __forceinline const T0& getAtWithCache(T1 id) const { return (*this)[id]; }
};

template<class T0, class T1, int V2> class hkPtrAndInt
{
public:
    unsigned __int64 m_ptrAndInt;
};

struct hkSignal
{
    hkPtrAndInt<hkSlot, unsigned int, 3> m_slots;
};
struct hkSignal0 : public hkSignal {};
template<class T0> struct hkSignal1 : public hkSignal {};

// src: PC_PDB_2019 (hknpshapesignals.h:17, size 0x10)
class hknpShapeSignals
{
public:
    struct ShapeMutatedSignal : public hkSignal1<unsigned char> {};
    struct ShapeDestroyedSignal : public hkSignal0 {};
    ShapeMutatedSignal m_shapeMutated;
    ShapeDestroyedSignal m_shapeDestroyed;
};

// src: PC_PDB_2019 (hknpshapetype.h)
struct hknpCollisionDispatchType { enum Enum {}; };
struct hknpShapeType { enum Enum {}; };
struct hknpCollisionQueryType { enum Enum { CAST_RAY = 1 }; };

// src: PC_PDB_2019 (hknpshape.h:45, size 0x30)
class hknpShape : public hkReferencedObject
{
public:
    enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
    enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

    virtual ~hknpShape();
    virtual void vslot_4();
    virtual void vslot_5();
    virtual void vslot_6();
    virtual void vslot_7();
    virtual void vslot_8();
    virtual void vslot_9();
    virtual void vslot_10();
    virtual void vslot_11();
    virtual void vslot_12();
    virtual void vslot_13();
    virtual void vslot_14();
    virtual void vslot_15();
    virtual void vslot_16();
    virtual void vslot_17();
    virtual void vslot_18();
    virtual void vslot_19();
    virtual void vslot_20();
    virtual void vslot_21();
    virtual void castRay(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) const;

    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    hkRefCountedProperties* m_properties;
    unsigned char pad_0028[0x8];
};

// src: PC_PDB_2019 (hknpsparsecompactmap.h:32, size 0x28)
template<class T0> class hknpSparseCompactMap
{
public:
    unsigned int m_secondaryKeyMask;
    unsigned int m_sencondaryKeyBits;
    hkArray<T0, hkContainerHeapAllocator> m_primaryKeyToIndex;
    hkArray<T0, hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};

// src: PC_PDB_2019 (hknpcompositeshape.h:20, size 0x60)
class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;
};

// src: PC_PDB_2019 (hknpshapeinstance.h:17, size 0x80)
struct hknpShapeInstance
{
    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline unsigned int getFlags() const { return reinterpret_cast<const unsigned int*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1u) != 0; }
};

struct hknpShapeInstanceIdDiscriminant {};
typedef hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> hknpShapeInstanceId;

// src: PC_PDB_2019 (hknpcompoundshape.h:65, size 0xc0)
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

// src: PC_PDB_2019 (hknpstaticcompoundshape.h:22, size 0xd0)
class hknpStaticCompoundShape : public hknpCompoundShape
{
public:
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

// src: PC_PDB_2019 (hknpstaticcompoundshapeinternals.h:18, size 0xd0)
class hknpStaticCompoundShapeInternals : public hknpStaticCompoundShape {};

// src: PC_PDB_2019 (hknpshapekeymask.h:16, size 0x8)
struct hknpShapeKeyMask : public hkBaseObject {};
struct hknpCompoundShapeKeyMask : public hknpShapeKeyMask {};

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:218, size 0x30)
struct hknpCompoundShapeInternalsKeyMask : public hknpCompoundShapeKeyMask
{
    const hknpCompoundShape* m_shape;
    hkArray<hknpShapeKeyMask*, hkContainerHeapAllocator> m_instanceMasks;
    hkArray<unsigned int, hkContainerHeapAllocator> m_filter;

    __forceinline hkBool32 getNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext& context) const
    {
        return hkcdStaticTree::Filtering<1>::get(m_filter.begin(), context.m_index);
    }
    // @f4-second-body 0x14153d050
    __forceinline const hknpShapeKeyMask* getInstanceMask(int index) const
    {
        return m_instanceMasks[index];
    }
};

// src: PC_PDB_2019 (hknpmaterialid.h:18, size 0x2)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    // @f4-second-body 0x14001fa20
    __forceinline hknpMaterialId() {}
    // @f4-second-body 0x140237970
    __forceinline explicit hknpMaterialId(int value) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(value) {}
};

// src: PC_PDB_2019 (hknptypes.h:397, size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    // @f4-second-body 0x14001fa30
    __forceinline hknpQueryFilterData()
    {
        m_materialId = hknpMaterialId(0xffff);
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }
};

// src: PC_PDB_2019 (hknptypes.h:138, size 0x8)
struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline void reset()
    {
        m_key = 0xffffffff;
        m_size = 0;
    }
    // @f4-second-body 0x1400650c0
    __forceinline hknpShapeKeyPath() { reset(); }

    // @f4-second-body 0x140069570
    __forceinline unsigned int makeKey(unsigned int subKey, int numBits) const
    {
        const int size = m_size + numBits;
        unsigned int shiftedSubkey = ((subKey + 1u) << (sizeof(unsigned int) * 8 - (unsigned int)size)) - 1u;
        unsigned int maskedOldKey = m_key & DAT_142dbe8c0[m_size];
        return maskedOldKey | shiftedSubkey;
    }
    // @f4-second-body 0x140067bf0
    __forceinline void appendSubKey(unsigned int subKey, int numBits)
    {
        m_key = makeKey(subKey, numBits);
        m_size += numBits;
    }
};

// src: PC_PDB_2019 (hknpcollisionquery.h:111, size 0x60)
struct hknpShapeQueryInfo
{
    hkPadSpu<hknpBody const*> m_body;
    hkPadSpu<hknpShape const*> m_rootShape;
    hkPadSpu<hknpShape const*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<hkTransformf const*> m_shapeToWorld;
    hkPadSpu<hknpShapeKeyMask const*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    // @f4-second-body 0x140069810
    __forceinline void setFromInfo(const hknpShapeQueryInfo& info)
    {
        m_body = info.m_body;
        m_rootShape = info.m_rootShape;
        m_parentShape = info.m_parentShape;
        m_shapeKeyPath = info.m_shapeKeyPath;
        m_shapeToWorld = info.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = info.m_shapeIsScaled;
        m_shapeScaleMode = info.m_shapeScaleMode;
        m_shapeScale = info.m_shapeScale;
        m_shapeScaleOffset = info.m_shapeScaleOffset;
        m_shapeConvexRadius = info.m_shapeConvexRadius;
    }

    // @f4-second-body 0x1400650e0
    __forceinline hknpShapeQueryInfo(const hknpShapeQueryInfo* info)
    {
        setFromInfo(*info);
    }
};

// src: PC_PDB_2019 (hknpcollisionquery.h:65, size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PC_PDB_2019 (hknpcollisionfilter.h)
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
    virtual void vslot_4();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool queryAndTargetInOrder, const FilterInput& inputA, const FilterInput& inputB) const;
};

// src: PC_PDB_2019 (hknpshapetagcodec.h:24, size 0x18)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    enum Type {};
    virtual ~hknpShapeTagCodec();
    virtual void vslot_4();
    virtual void decode(unsigned short shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* rootShape, const hknpShape* parentShape, unsigned int shapeKey, const hknpShape* shape, hknpQueryFilterData* filterDataOut) const;
    hkEnum<Type, unsigned char> m_type;
};

// src: PC_PDB_2019 (hknpcollisionquery.h:160, 235)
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

// src: PC_PDB_2019 (hknpcollisionquerycollector.h:17, size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vslot_1();
    virtual void vslot_2();
    virtual bool hasHit() const;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:338, 381, 670)
template<class T0> struct hknpCompoundShapeInternals : public T0
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

    class ScaleAndTransformCollector : public hknpCollisionQueryCollector
    {
    public:
        hkVector4f m_scale;
        hkVector4f m_invScale;
        const hkTransformf* m_transform;
        hknpCollisionQueryCollector* m_childCollector;

        __forceinline void init(const hkTransformf* transform, const hkVector4f& scale, const hkVector4f& invScale, hknpCollisionQueryCollector* childCollector)
        {
            m_scale = scale;
            m_invScale = invScale;
            m_transform = transform;
            m_childCollector = childCollector;
            m_hints = childCollector->m_hints;
            m_earlyOutThreshold = childCollector->m_earlyOutThreshold;
        }
    };

    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;

        // @f4-second-body 0x141572cf0
        __forceinline hkBool32 filterNode(const NodeContext& context) const
        {
            return !m_mask || m_mask->getNode(context);
        }

        // @f4-second-body 0x141572f10
        __forceinline const hknpShapeKeyMask* getInstanceMask(int index) const
        {
            return m_mask ? m_mask->getInstanceMask(index) : 0;
        }
    };

    template<int V0> struct RayCast : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        ScaleAndTransformCollector m_scaleAndTransformCollector;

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
            hkTimeFunctionHelper _timerHelper692(_timerStreamPtr692);

            if (this->filterNode(context))
            {
                const int instanceIndex = context.m_node->getData();
                const hknpShapeInstance& instance = this->m_targetShape->getInstance(hknpShapeInstanceId(instanceIndex));
                if (instance.isEnabled())
                {
                    hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
                    hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
                    const hknpShape* targetChildShape = instance.m_shape.val();
                    targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);

                    bool passed = true;
                    if (m_queryContext->m_shapeTagCodec)
                    {
                        m_shapeTagCodec->decode(
                            instance.m_shapeTag,
                            hknpCollisionQueryType::CAST_RAY,
                            m_targetShapeInfo->m_body,
                            m_targetShapeInfo->m_rootShape,
                            this->m_targetShape,
                            targetChildShapeKeyPath.m_key,
                            targetChildShape,
                            &targetChildShapeFilterData);

                        if (m_query->m_filter)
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

                            passed = m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_RAY, true, shapeFilterInputA, shapeFilterInputB);
                        }
                    }

                    if (passed)
                    {
                        hkVector4f scale; scale = instance.m_scale;
                        hkVector4f invScale;
                        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);

                        hkTransformf targetChildShapeToWorld;
                        hkTransformUtilImpl<float>::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.m_transform, &targetChildShapeToWorld);

                        hknpRayCastQuery targetChildShapeQuery = *m_query;
                        hkVector4f origin;
                        origin._setTransformedInversePos(instance.m_transform, m_query->m_ray.m_origin);
                        origin.mul(invScale);
                        hkVector4f direction;
                        direction._setRotatedInverseDir(instance.m_transform.getRotation(), m_query->m_ray.m_direction);
                        direction.mul(invScale);
                        hkcdRay_setOriginDirection(targetChildShapeQuery.m_ray, origin, direction, m_collector->m_earlyOutThreshold);

                        hkTransformf identity;
                        identity = hkTransformf::getIdentity();

                        hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
                        targetChildShapeInfo.m_shapeToWorld = &identity;
                        targetChildShapeInfo.m_parentShape = this->m_targetShape;
                        targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
                        targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);

                        m_scaleAndTransformCollector.init(&targetChildShapeToWorld, scale, invScale, m_collector);
                        targetChildShape->castRay(m_queryContext, targetChildShapeQuery, targetChildShapeFilterData, targetChildShapeInfo, &m_scaleAndTransformCollector);
                    }
                }
            }
            return !m_collector->hasHit();
        }
    };
};

// src: PC_PDB_2019 (hkcdtreequeries.h:68, hkcdtreequeriesinternals.inl:710)
template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    enum IfProcessChildrenResult { IPC_NONE = 0, IPC_LEFT = 1, IPC_RIGHT = 2, IPC_BOTH = 3 };

    template<class Q> struct IfGetFront
    {
        struct Default
        {
            template<class T, class NC> static __forceinline void call(Q&, int, const T& t, NC& c) { t.initializeRootContext(c, false); }
        };
        template<class T, class NC> static __forceinline void call(Q& q, int i, const T& t, NC& c) { Default::call(q, i, t, c); }
    };

    template<class Q, class NC> struct IfFilterNode
    {
        struct Member
        {
            static __forceinline hkBool32 call(Q& q, const NC& c) { return q.filterNode(c); }
        };
        static __forceinline hkBool32 call(Q& q, const NC& c) { return Member::call(q, c); }
    };

    template<class Q, class T> struct IfProcessChildren
    {
        struct Default
        {
            template<class NC> static __forceinline int call(Q& q, const NC* c) { return (q.processNode(c[0]) ? 1 : 0) | (q.processNode(c[1]) ? 2 : 0); }
        };
        template<class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Default::call(q, c)); }
    };

    template<class TQ, int V> struct UnaryTrampoline
    {
        template<class T, class S, class Q, class NC> static __forceinline void processLeaf(const T& t, S&, Q& q, const NC& c)
        {
            t.processLeaf(q, c);
        }
    };

    template<class Q> struct BaseWrapper
    {
        Q& m_query;

        template<class NodeContext>
        __forceinline hkBool32 filterNode(const NodeContext& context) const
        {
            return IfFilterNode<Q, NodeContext>::call(m_query, context);
        }
    };

    template<class Q> struct VisibilityWrapper : public BaseWrapper<Q>
    {
        hkcdRay m_ray;
        bool m_visible;

        template<class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& context) const
        {
            if (m_visible && this->filterNode(context))
            {
                hkSimdFloat32 fraction = this->m_query.m_collector->m_earlyOutThreshold;
                return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
            }
            return 0;
        }

        template<class NodeContext>
        __forceinline void processLeaf(const NodeContext& context)
        {
            if (m_visible)
            {
                m_visible = m_visible && this->m_query.processLeaf(context, m_ray);
            }
        }
    };

    template<class TreeT, class StackT, class QueryT>
    static void unary(const TreeT& tree, StackT& stackInstance, QueryT& query)
    {
        if (!tree.isEmpty())
        {
            typename TreeT::NodeContext context;
            const int stackBase = stackInstance.m_stack.getSize();
            IfGetFront<QueryT>::call(query, 0, tree, context);
            if (query.processNode(context))
            {
                for (;;)
                {
                    if (context.m_node->isInternal())
                    {
                        typename TreeT::NodeContext children[2];
                        tree.fetchChildren(context, children, false);
                        switch (IfProcessChildren<QueryT, TreeT>::call(query, children))
                        {
                        case IPC_LEFT:
                            context = children[0];
                            continue;
                        case IPC_RIGHT:
                            context = children[1];
                            continue;
                        case IPC_BOTH:
                            tree.setSlotFromContext(children[1], stackInstance.push());
                            context = children[0];
                            continue;
                        case IPC_NONE:
                            goto pop_label;
                        }
                    }
                    else
                    {
                        UnaryTrampoline<hkcdTreeQueries, V2>::processLeaf(tree, stackInstance, query, context);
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
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> InnerQueryT;
typedef QueriesT::VisibilityWrapper<InnerQueryT> QueryT;

template void QueriesT::unary<hknpStaticCompoundShapeTree, StackT, QueryT>(
    const hknpStaticCompoundShapeTree&, StackT&, QueryT&);
}   // namespace f4m_14156d450
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
