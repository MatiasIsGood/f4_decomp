// src/f4staging/f4blk_141560000_a_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14156aed0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14156aed0 {
// src: PC_PDB_2019 0x14156aed0 (layouts & TPI methods incl. NodeContext::operator->, Dynamic::getSize, Slot/NodeContext::operator=)
// hknpStaticCompoundShapeTree traversal with ClosestFromAabbWrapper<ClosestPointsToConvexQuery<1>>.
// Layouts and inline member shapes from PC_PDB_2019; transform helpers from Havok 2014.1.0 SDK hkTransformUtil.inl.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkIntVector DAT_143830df0;
extern const unsigned int DAT_142dbe8c0[];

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
struct hkcdTreeQueriesStacks;
class hknpBody;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
struct hknpCollisionQueryType;
class hknpCompositeShape;
class hknpCompoundShape;
struct hknpCompoundShapeInternalsKeyMask;
struct hknpCompoundShapeKeyMask;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeInstance;
struct hknpShapeInstanceIdDiscriminant;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeSignals;
class hknpShapeTagCodec;
struct hknpShapeType;
class hknpShapeUtil;
class hknpStaticCompoundShape;
struct hknpStaticCompoundShapeData;
class hknpStaticCompoundShapeInternals;
struct hknpStaticCompoundShapeTree;
class hknpTriangleShape;

// src: Havok 2014.1.0 SDK Common/Base/Container/RelArray/hkRelArray.h and .inl
template<typename T>
class hkRelArray
{
public:
    __forceinline hkUint16 getSize() const { return m_size; }
    __forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
    hkUint16 m_size;
    hkUint16 m_offset;
};

// src: Havok 2014.1.0 SDK Geometry/Internal/Types/hkcdVertex.h
class hkcdVertex : public hkVector4f {};

// src: Havok 2014.1.0 SDK Common/Base/Math/Matrix/hkTransformUtil.inl:46-52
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
                m_aabb = other.m_aabb;
                m_index = other.m_index;
                return *this;
            }
        };
        struct NodeContext : public Slot
        {
            // src: Havok 2014.1.0 SDK Common/Base/Types/Traits/hkTraitIsPod.h (HK_DECLARE_POD_TYPE)
            hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
            const Codec* m_node;
            // src: PC_PDB_2019 TPI (hkcdStaticTree::Tree<...>::NodeContext::operator->)
            __forceinline const Codec* operator->() const { return m_node; }
            __forceinline const NodeContext& operator=(const NodeContext& other)
            {
                m_aabb = other.m_aabb;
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
            children[1].m_index = idx + context->getDelta() * 2;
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
        // src: PC_PDB_2019 TPI (hkcdTreeQueriesStacks::Dynamic::getSize, 0x1415730a0)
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
struct hknpCollisionQueryType { enum Enum { CLOSEST_POINTS = 4 }; };

// src: PC_PDB_2019 (hknpshape.h:45, size 0x30)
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

// src: PC_PDB_2019 (hknpconvexshape.h, size 0x40)
class hknpConvexShape : public hknpShape
{
public:
    __forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }
    hkRelArray<hkcdVertex> m_vertices;
    unsigned char pad_0034[0xc];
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
    enum Flags { HAS_SCALE = 0x8, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

    hkTransformf m_transform;
    hkVector4f m_scale;
    hkRefPtr<hknpShape const> m_shape;
    unsigned short m_shapeTag;
    unsigned short m_destructionTag;
    unsigned char m_padding[30];

    __forceinline unsigned int getFlags() const { return reinterpret_cast<const unsigned int*>(&m_transform.getColumn<0>())[3]; }
    __forceinline bool isEnabled() const { return ((getFlags() >> 6) & 1u) != 0; }
    // @f4-second-body 0x140068fe0
    __forceinline hknpShape::ScaleMode getScaleMode() const
    {
        return (hknpShape::ScaleMode)((~(getFlags() >> 5)) & 1);
    }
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

// src: PC_PDB_2019 (hknpcollisionquery.h:160, 292)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<hknpShape const*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<hknpBody const*> m_body;
};

// src: PC_PDB_2019 (hknpcollisionquerycollector.h:17, size 0x20)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
    // @f4-second-body 0x140068e80
    __forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

// src: PC_PDB_2019 (hknpshapeutil.h:20)
class hknpShapeUtil
{
public:
    static void calcScalingParameters(hknpShapeType::Enum shapeType, hkcdVertex const* __restrict vertices, int numVertices, hknpShape::ScaleMode mode, hkVector4f* __restrict scaleInOut, float* __restrict radiusInOut, hkVector4f* __restrict offsetOut);

    // @f4-second-body 0x14153c4d0
    static __forceinline void calcScalingParameters(const hknpConvexShape& shape, hknpShape::ScaleMode mode, hkVector4f* scaleInOut, float* radiusInOut, hkVector4f* offsetOut)
    {
        const hkRelArray<hkcdVertex>& vertices = shape.getVertices();
        calcScalingParameters(shape.getType(), vertices.begin(), vertices.getSize(), mode, scaleInOut, radiusInOut, offsetOut);
    }
};

// src: PC_PDB_2019 (hknpcollisionquerydispatcher.h:21)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* queryContext, hknpClosestPointsQuery const& query, hknpShapeQueryInfo const& queryShapeInfo, hknpShape const* targetShape, hknpQueryFilterData const& targetShapeFilterData, hknpShapeQueryInfo const& targetShapeInfo, hkTransformf const& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 (hknpcompoundshapeinternals.h:338)
template<class T0> struct hknpCompoundShapeInternals : public T0
{
    typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext NodeContext;

    template<int V0> struct Accessor
    {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpCompoundShapeInternalsKeyMask* m_mask;

        // @f4-second-body 0x141572cf0
        __forceinline hkBool32 filterNode(const NodeContext& context) const
        {
            return !m_mask || m_mask->getNode(context);
        }

        __forceinline const hknpShapeInstance& getInstance(int index, signed char*) const
        {
            return m_targetShape->getInstance(hknpShapeInstanceId(index));
        }

        // @f4-second-body 0x141572f10
        __forceinline const hknpShapeKeyMask* getInstanceMask(int index) const
        {
            return m_mask ? m_mask->getInstanceMask(index) : 0;
        }
    };

    template<int V0> struct ClosestPointsToConvexQuery : public Accessor<V0>
    {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void processLeaf(const NodeContext& context, const hkAabb&, hkSimdFloat32& maxDistanceSquared)
        {
                    if (this->filterNode(context)) {
                    const int instanceIndex = context->getData();
                    const hknpShapeInstance& instance = this->getInstance(instanceIndex, 0);
                    if (instance.isEnabled()) {
            hkTransformf targetChildShapeToWorld;
            hkTransformf queryToTargetChild;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            hknpShapeKeyPath targetChildShapeKeyPath = m_targetShapeInfo->m_shapeKeyPath;
            const hknpShape* targetChildShape = instance.m_shape.val();
            targetChildShapeKeyPath.appendSubKey(instanceIndex, this->m_targetShape->m_numShapeKeyBits);

            if (m_queryContext->m_shapeTagCodec)
            {
                m_targetShapeTagCodec->decode(
                    instance.m_shapeTag,
                    hknpCollisionQueryType::CLOSEST_POINTS,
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

                    if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS, !m_queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
                    {
                        return;
                    }
                }
            }
            hkTransformUtilImpl<float>::_mulTransformTransform(*m_targetShapeInfo->m_shapeToWorld, instance.m_transform, &targetChildShapeToWorld);

            hknpShapeQueryInfo targetChildShapeInfo(m_targetShapeInfo);
            targetChildShapeInfo.m_parentShape = this->m_targetShape;
            targetChildShapeInfo.m_shapeKeyPath = targetChildShapeKeyPath;
            targetChildShapeInfo.m_shapeToWorld = &targetChildShapeToWorld;
            targetChildShapeInfo.m_shapeKeyMask = this->getInstanceMask(instanceIndex);
            const unsigned int flags = instance.getFlags();
            targetChildShapeInfo.m_shapeConvexRadius = targetChildShape->m_convexRadius;
            if (flags & hknpShapeInstance::HAS_SCALE)
            {
                const hkVector4f scale = instance.m_scale;
                targetChildShapeInfo.m_shapeIsScaled = 1;
                targetChildShapeInfo.m_shapeScale = scale;
                const hknpShape::ScaleMode mode = instance.getScaleMode();
                targetChildShapeInfo.m_shapeScaleMode = mode;
                targetChildShapeInfo.m_shapeScaleOffset.setZero();
                if (targetChildShape->m_flags.get(hknpShape::IS_CONVEX_SHAPE))
                {
                    hknpShapeUtil::calcScalingParameters(
                        *static_cast<const hknpConvexShape*>(targetChildShape),
                        mode,
                        &targetChildShapeInfo.m_shapeScale,
                        &targetChildShapeInfo.m_shapeConvexRadius.ref(),
                        &targetChildShapeInfo.m_shapeScaleOffset);
                }
            }

            queryToTargetChild._setMulInverseMul(instance.m_transform, m_queryToTarget);
            m_queryContext->m_dispatcher->getClosestPoints(
                m_queryContext,
                *m_query,
                *m_queryShapeInfo,
                targetChildShape,
                targetChildShapeFilterData,
                targetChildShapeInfo,
                queryToTargetChild,
                m_queryAndTargetSwapped,
                m_collector);

            hkSimdFloat32 newMaxDistance;
            newMaxDistance.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->getEarlyOutThreshold());
            hkSimdFloat32 newMaxDistanceSquared = hkMath::square(newMaxDistance);
            maxDistanceSquared = newMaxDistanceSquared;
            } }
        }
    };
};

// src: PC_PDB_2019 (hkcdtreequeries.h:68, hkcdtreequeriesinternals.inl)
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
        struct Member
        {
            template<class NC> static __forceinline int call(Q& q, const NC* c) { return q.template processChildren<T>(c); }
        };
        template<class NC> static __forceinline IfProcessChildrenResult call(Q& q, const NC* c) { return static_cast<IfProcessChildrenResult>(Member::call(q, c)); }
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

    template<class Q> struct ClosestFromAabbWrapper : public BaseWrapper<Q>
    {
        hkAabb m_aabb;
        hkVector4f m_center;
        hkVector4f m_extents;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;

        // @f4-second-body 0x1415710a0
        __forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& box) const
        {
            hkVector4f mi; mi.setSub(box.m_min, m_extents);
            hkVector4f mx; mx.setAdd(box.m_max, m_extents);
            hkVector4f a; a.setMax(mi, m_center);
            hkVector4f b; b.setMin(mx, a);
            return m_center.distanceToSquared(b);
        }

        template<class NodeContext>
        __forceinline hkBool32 processNode(const NodeContext& context) const
        {
            return this->filterNode(context) ? AabbAabbDistanceSquared(context.m_aabb).isLessEqual(m_distanceSquared) : 0;
        }

        template<class TreeT, class NodeContext>
        __forceinline int processChildren(const NodeContext* children)
        {
            hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
            hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
            int rt = (d0.isLessEqual(m_distanceSquared) ? (this->filterNode(children[0]) ? 1 : 0) : 0)
                   | (d1.isLessEqual(m_distanceSquared) ? (this->filterNode(children[1]) ? 2 : 0) : 0);
            if (rt == 3)
            {
                m_selectResult = (d1 < d0) ? 1 : 0;
            }
            return rt;
        }

        template<class NodeContext>
        __forceinline void processLeaf(const NodeContext& context)
        {
            this->m_query.processLeaf(context, context.m_aabb, m_distanceSquared);
        }
    };

    template<class TreeT, class StackT, class QueryT>
    static void unary(TreeT const& tree, StackT& stackInstance, QueryT& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> QueriesT;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot> StackT;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> InnerQueryT;
typedef QueriesT::ClosestFromAabbWrapper<InnerQueryT> QueryT;

template<template<int, class> class T0, int V1, int V2>
template<class TreeT, class StackT, class QueryT>
void hkcdTreeQueries<T0, V1, V2>::unary(
    const TreeT& tree, StackT& stackInstance, QueryT& query)
{
    if (!tree.isEmpty())
    {
        typename TreeT::NodeContext context;
        const int stackBase = stackInstance.getSize();
        IfGetFront<QueryT>::call(query, 0, tree, context);
        if (query.processNode(context))
        {
            for (;;)
            {
                if (context->isInternal())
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
                        {
                            const int first = query.m_selectResult;
                            tree.setSlotFromContext(children[1 - first], stackInstance.push());
                            context = children[first];
                        }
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
                if (stackInstance.getSize() <= stackBase)
                {
                    return;
                }
                tree.setContextFromSlot(stackInstance.pop(), context, false);
            }
        }
    }
}

template void QueriesT::unary<hknpStaticCompoundShapeTree, StackT, QueryT>(
    const hknpStaticCompoundShapeTree&, StackT&, QueryT&);
}   // namespace f4m_14156aed0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
