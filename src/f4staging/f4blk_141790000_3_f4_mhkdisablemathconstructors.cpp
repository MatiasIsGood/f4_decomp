// src/f4staging/f4blk_141790000_3_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <intrin.h>

// @f4 0x141793b40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141793b40 {
// src: PC_PDB_2019 0x141793b40 in hknpHybridBroadPhase.cpp
// Shared Havok type declarations and inline math follow the sibling 0x1415392d0 ray query.
// Local reconstruction of the hybrid tree and visitor fields is based on their observed offsets.
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141793b40 and 0x1415392d0 (shape query types).
class hknpWorld;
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
class __declspec(align(16)) hknpShape : public hkReferencedObject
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

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        // Q14: use literal scale components, matching the packed ones constant.
        m_shapeScale.set(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }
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
    virtual ~hknpCollisionFilter();
    virtual void vfn_4();
    virtual void vfn_5();
    virtual void vfn_6();
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        const hknpQueryFilterData& filterData,
        const hknpBody& body) const; // slot 7 (+0x38)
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

// src: PDB 1.10.155
struct __declspec(align(16)) hknpInplaceTriangleShape
{
    unsigned char m_buffer[240];
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 0x0
    unsigned int m_flags;   // 0x40
    unsigned int m_collisionFilterInfo;   // 0x44
    const hknpShape* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    unsigned int m_id;   // 0x60
    unsigned int m_nextAttachedBodyId;   // 0x64
    unsigned int m_motionId;   // 0x68
    unsigned int m_broadPhaseId;   // 0x6c
    hknpMaterialId m_materialId;   // 0x70
    unsigned char m_qualityId;   // 0x72
    unsigned char m_timAngle;   // 0x73
    unsigned short m_maxTimDistance;   // 0x74
    unsigned short m_maxContactDistance;   // 0x76
    unsigned int m_indexIntoActiveList;   // 0x78
    unsigned short m_radiusOfComCenteredBoundingSphere;   // 0x7c
    unsigned char m_spuFlags;   // 0x7e
    unsigned char m_shapeSizeDiv16;   // 0x7f
    unsigned long long m_motionToBodyRotation;   // 0x80
    unsigned long long m_userData;   // 0x88
};

namespace {
// src: PDB 1.10.155
struct __declspec(align(16)) RayCastVisitor
{
    hkVector4f m_rayStartPoint;   // 0x0
    hkVector4f m_rayDirection;   // 0x10
    hkSimdFloat32 m_hitFraction;   // 0x20
    unsigned int m_stopAtFirstHit;   // 0x30
    hknpInplaceTriangleShape m_targetTriangle;   // 0x40
    hknpCollisionQueryContext m_queryContext;   // 0x130
    hknpRayCastQuery m_targetQuery;   // 0x160
    const hkcdRay* m_rayInTreeSpace;   // 0x1c0
    const hknpBody* m_bodies;   // 0x1c8
    hknpCollisionQueryCollector* m_collector;   // 0x1d0
};
}

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };
        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        __declspec(align(16)) AabbType m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;

        bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
        unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        __declspec(align(16)) AabbType m_aabbs[31];
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    static void castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
        const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
        hknpCollisionQueryCollector* collector);

    // One vector per spatial component, with one AABB in each SIMD lane.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void traverse(const Tree* tree, unsigned int rootIdx,
        const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);

    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
    }

    // Q14: nearest enters as a cutoff and returns the entry fraction for ordering the children.
    static __forceinline hkBool32 intersectAabb(const hkcdRay& rayInTreeSpace,
        const hkAabb& bounds, hkSimdFloat32& nearest)
    {
        const hkSimdFloat32 limit = nearest;
        hkAabb relative;
        relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
        relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
        hkVector4f ta; ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
        hkVector4f tb; tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
        hkVector4f low; low.setMin(ta, tb);
        hkVector4f high; high.setMax(ta, tb);
        nearest = low.horizontalMax<3>();
        hkSimdFloat32 farthest = high.horizontalMin<3>();
        nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        farthest.setMin(farthest, limit);
        return nearest.isLessEqual(farthest);
    }
};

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

static __forceinline void monitorEvent(hkMonitorStream* stream, const char* name)
{
    if (stream->memoryAvailable())
    {
        hkMonitorStream::TimerCommand* __restrict event =
            reinterpret_cast<hkMonitorStream::TimerCommand*>(stream->getEnd());
        event->m_commandAndMonitor = name;
        event->setTime();
        stream->setEnd(reinterpret_cast<char*>(event + 1));
    }
}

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

// The 16-bit limits are unsigned. The fourth word in each limit is a key, not a spatial coordinate.
static __forceinline void unpackAabb(const hkAabb16& volume, hkAabb& bounds)
{
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const hkUint32*>(&volume));
    lo.setConvertHeadU16ToU32(packed);
    hi.setConvertTailU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector)
{
    hkMonitorStream* stream = hkMonitorStream::getInstancePtr();
    monitorEvent(stream, "TtCastRay");
    hitCollector->m_earlyOutThreshold.setMin(hitCollector->m_earlyOutThreshold,
        query.m_ray.m_direction.getComponent<3>());

    shape->castRayImpl(context, query, filterData, targetInfo, hitCollector);

    monitorEvent(stream, "Et");
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    const int last = numAabbs - 4;

    // Start with the final four boxes, then scan full groups from the start.
    // The lane check skips boxes already visited when the count is not a multiple of four.
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        // Q14: pass the first packed box to the four-load helper before transposing the lanes.
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);
        hkIntVector min01; min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23; min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY; minXY.setMergeHead32(min01, min23);
        hkIntVector minZK; minZK.setMergeTail32(min01, min23);
        hkIntVector iminX; iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min; iminX.convertS32ToF32(min.x);
        hkIntVector iminY; iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ; iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01; max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23; max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY; maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK; maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX; imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max; imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY; imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ; imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: subtract Y, X, Z in pairs, then scale minima and maxima separately.
        min.y.setSub(min.y, origin.y);
        max.y.setSub(max.y, origin.y);
        min.x.setSub(min.x, origin.x);
        max.x.setSub(max.x, origin.x);
        min.z.setSub(min.z, origin.z);
        max.z.setSub(max.z, origin.z);
        tmin.x.setMul(min.x, treeRay.m_invDirection.getComponent<0>());
        tmin.y.setMul(min.y, treeRay.m_invDirection.getComponent<1>());
        tmin.z.setMul(min.z, treeRay.m_invDirection.getComponent<2>());
        tmax.x.setMul(max.x, treeRay.m_invDirection.getComponent<0>());
        tmax.y.setMul(max.y, treeRay.m_invDirection.getComponent<1>());
        tmax.z.setMul(max.z, treeRay.m_invDirection.getComponent<2>());

        Coordinates4 lo; lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi; hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        hkVector4f nearX, nearYZ, farX, farYZ, nearPlane, farPlane;
        nearX.setMax(lo.x, hkVector4f::getConstant<HK_QUADREAL_0>());
        nearYZ.setMax(lo.y, lo.z);
        hkVector4f limit;
        limit.setAll(visitor.m_hitFraction);
        farX.setMin(hi.x, limit);
        farYZ.setMin(hi.y, hi.z);
        nearPlane.setMax(nearX, nearYZ);
        farPlane.setMin(farX, farYZ);
        int mask = nearPlane.lessEqual(farPlane).getMask();

        if (mask != 0)
        {
            for (int lane = 0; lane < 4; mask >>= 1, ++lane)
            {
                if ((mask & 1) != 0 && lane < numAabbs - scanned)
                {
                    const hkAabb16* laneBox = &leaf->m_aabbs[group + lane];
                    const hknpBody* body = &visitor.m_bodies[
                        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

                    // Q14: the invalid broadphase ID is the unsigned value that wraps to zero.
                    if (body->m_broadPhaseId + 1u != 0 &&
                        (visitor.m_targetQuery.m_filter == 0 ||
                            visitor.m_targetQuery.m_filter->isCollisionEnabled(
                                hknpCollisionQueryType::RAY_CAST,
                                visitor.m_targetQuery.m_filterData, *body)))
                    {
                        hkVector4f origin;
                        origin._setTransformedInversePos(body->m_transform, visitor.m_rayStartPoint);
                        hkVector4f direction;
                        direction._setRotatedInverseDir(body->m_transform.getRotation(), visitor.m_rayDirection);
                        hkcdRay_setOriginDirection(visitor.m_targetQuery.m_ray, origin, direction, visitor.m_hitFraction);

                        // Q14: keep the shape and filter inputs local until the virtual codec call.
                        const hknpShape* shape = body->m_shape;
                        targetInfo.m_body = body;
                        targetInfo.m_rootShape = shape;
                        targetInfo.m_shapeToWorld = &body->m_transform;
                        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;

                        filterData.m_materialId = body->m_materialId;
                        filterData.m_collisionFilterInfo = body->m_collisionFilterInfo;
                        filterData.m_userData = body->m_userData;
                        visitor.m_queryContext.m_shapeTagCodec->overrideInitialFilterData(
                            hknpCollisionQueryType::RAY_CAST, body, shape, &filterData);

                        castShape(shape, &visitor.m_queryContext, visitor.m_targetQuery,
                            filterData, targetInfo, visitor.m_collector);

                        visitor.m_hitFraction = visitor.m_collector->m_earlyOutThreshold;
                        if (visitor.m_stopAtFirstHit != 0 && visitor.m_collector->hasHit())
                            return true;
                    }
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75 (slab test)
__forceinline void hknpHybridBroadPhaseUtils::traverse(const Tree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootIdx;

        for (;;)
        {
            const Tree::Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Tree::Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Tree::Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0; unpackAabb(node0->m_volume, bounds0);
                hkAabb bounds1; unpackAabb(node1->m_volume, bounds1);
                hkSimdFloat32 near0 = visitor.m_hitFraction;
                const hkBool32 hit0 = intersectAabb(rayInTreeSpace, bounds0, near0);
                hkSimdFloat32 near1 = visitor.m_hitFraction;
                const hkBool32 hit1 = intersectAabb(rayInTreeSpace, bounds1, near1);

                if (hit0 & hit1)
                {
                    if (near0.isLess(near1))
                    {
                        nodeIdx = child0;
                        stack.pushBack(child1);
                    }
                    else
                    {
                        nodeIdx = child1;
                        stack.pushBack(child0);
                    }
                    continue;
                }
                if (hit0)
                {
                    nodeIdx = child0;
                    continue;
                }
                if (hit1)
                {
                    nodeIdx = child1;
                    continue;
                }
            }
            else
            {
                const Tree::LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (visitLeaf(leaf, visitor))
                    return;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}

// Walks the hybrid tree from rootIdx, queues the children whose 16-bit AABBs the ray can reach,
// and for a leaf tests its AABBs four at a time before handing each candidate body to its shape.
// src: PC_PDB_2019 0x141793b40
void hknpHybridBroadPhaseUtils::castRay(const Tree* tree, unsigned int rootIdx, const hknpRayCastQuery& query,
    const hkcdRay& rayInTreeSpace, const hknpWorld& world, RayCastVisitor& visitor,
    hknpCollisionQueryCollector* collector)
{
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);

    traverse(tree, rootIdx, rayInTreeSpace, visitor);
}
}   // namespace f4m_141793b40
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
