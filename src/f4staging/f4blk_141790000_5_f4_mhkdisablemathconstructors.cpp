// src/f4staging/f4blk_141790000_5_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141795150
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141795150 {
// src: PC_PDB_2019 0x141795150; Havok 2014.1.0 SDK (hkcdIntersectRayAabb.inl, hkIntSpaceUtil.inl, hkcdRay.inl, hkMonitorStream.h, hkMonitorStream.inl, hkAabb16.inl, hkTransformf.inl)
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02f18; // hkMonitorStream__m_instance

struct hknpMaterialIdBaseDiscriminant {};
typedef hkHandle<hkUint16, 65535, hknpMaterialIdBaseDiscriminant> hknpMaterialId; // src: PC_PDB_2019

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.inl:98-148
class hkIntSpaceUtil
{
public:
    static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16& aabbI, hkAabb& aabbOut) // hkIntSpaceUtil.inl:98
    {
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const hkUint32*)&aabbI);

        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);

        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);

        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }
};

// Havok 2014.1.0 SDK: Common/Base/Types/Geometry/Aabb16/hkAabb16.inl:28-31
static __forceinline void hkAabb16_getKey(const hkAabb16& aabb, hkUint32& key) // hkAabb16.inl:28
{
    key = (aabb.m_key1 << 16) | aabb.m_key;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Types/hkcdRay.h:47, hkcdRay.inl:10-36
static __forceinline hkSimdFloat32 hkcdRay_getFraction(const hkcdRay& ray) // hkcdRay.h:47
{
    return ray.m_direction.getComponent<3>();
}

static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray) // hkcdRay.inl:10
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());

    hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction) // hkcdRay.inl:32
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// Havok 2014.1.0 SDK: Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-76,179-207
static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(hkVector4fParameter rayInvDirection, const hkAabb& aabb, hkSimdFloat32* __restrict fractionInOut) // hkcdIntersectRayAabb.inl:14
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

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32* fractionInOut) // hkcdIntersectRayAabb.inl:59
{
    hkAabb relAabb;
    relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
    relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
    return hkcdRayDirectionAabbIntersect(ray.m_invDirection, relAabb, fractionInOut);
}

// Havok 2014.1.0 SDK: Common/Base/Monitor/hkMonitorStream.h + hkMonitorStream.inl
class hkMonitorStream
{
public:
    static inline hkMonitorStream* getInstancePtr() // hkMonitorStream.h:59
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    }

    __forceinline char* getEnd() { return m_end.val(); } // hkMonitorStream.h:89
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); } // hkMonitorStream.h:92
    __forceinline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); } // hkMonitorStream.h:98
    __forceinline void setEnd(char* ptr) { m_end = ptr; } // hkMonitorStream.h:112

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
        __forceinline void setTime() // hkMonitorStream.inl:36,88
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };
};

class hkTimeFunctionHelper
{
public:
    __forceinline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {} // hkMonitorStream.inl:259
    __forceinline ~hkTimeFunctionHelper() // hkMonitorStream.inl:265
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


// src: PC_PDB_2019 types for hknpPhysics
struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST = 1,
        SHAPE_CAST = 2
    };
};

class hknpWorld;
class hknpShape;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hkRefCountedProperties;
struct hknpBodyIdBaseDiscriminant {};
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> hknpBodyId; // src: PC_PDB_2019
struct hknpBodyIdPair;
struct hknpCollisionResult;

struct hknpShapeKeyPath // src: PC_PDB_2019 (0x8)
{
    hkUint32 m_key;
    int m_size;

    // @f4-second-body 0x140069650
    inline void reset() // physics/hknptypes.inl:14
    {
        m_key = 0xffffffff;
        m_size = 0;
    }

    // @f4-second-body 0x1400650c0
    inline hknpShapeKeyPath() // physics/hknptypes.inl:20
    {
        reset();
    }
};

struct hknpQueryFilterData // src: PC_PDB_2019 (0x10)
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;

    // @f4-second-body 0x14001fa30
    inline hknpQueryFilterData() // query/hknpcollisionquery.inl:41
    {
        m_materialId = hknpMaterialId::invalid();
        m_collisionFilterInfo = 0;
        m_userData = 0;
    }

    inline void setFromBody(const class hknpBody& body); // query/hknpcollisionquery.inl:53
};

__declspec(align(16)) class hknpBody // src: PC_PDB_2019 (0x90)
{
public:
    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hknpBodyId m_id;                                         // 0x60
    hknpBodyId m_nextAttachedBodyId;                         // 0x64
    hkUint32 m_motionId;                                     // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hknpMaterialId m_materialId;                             // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;              // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkUint64 m_motionToBodyRotation;                         // 0x80
    hkUint64 m_userData;                                     // 0x88
};

// @f4-second-body 0x140644730
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

__declspec(align(16)) struct hknpShapeQueryInfo // src: PC_PDB_2019 (0x60)
{
    hkPadSpu<const hknpBody*> m_body;                 // 0x00
    hkPadSpu<const hknpShape*> m_rootShape;           // 0x08
    hkPadSpu<const hknpShape*> m_parentShape;         // 0x10
    hknpShapeKeyPath m_shapeKeyPath;                  // 0x18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;     // 0x20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask; // 0x28
    hkPadSpu<float> m_shapeConvexRadius;              // 0x30
    hkPadSpu<hkBool32> m_shapeIsScaled;               // 0x34
    hkPadSpu<hkUint32> m_shapeScaleMode;              // 0x38
    hkVector4f m_shapeScale;                          // 0x40
    hkVector4f m_shapeScaleOffset;                    // 0x50

    // @f4-second-body 0x140237b10
    inline hknpShapeQueryInfo() // query/hknpcollisionquery.inl:64-74
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    // @f4-second-body 0x1400650e0
    inline hknpShapeQueryInfo(const hknpShapeQueryInfo* other) // query/hknpcollisionquery.inl:79
    {
        setFromInfo(*other);
    }

    // @f4-second-body 0x140069810
    inline void setFromInfo(const hknpShapeQueryInfo& other) // query/hknpcollisionquery.inl:85-95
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
};

class hknpCollisionFilter : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};
    struct FilterInput;

    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0; // slot 4
    // MSVC places overloaded virtuals in reverse declaration order:
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hkUint8) const = 0; // slot 8
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const = 0; // slot 7
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const = 0; // slot 6
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0; // slot 5

    hkEnum<Type, hkUint8> m_type;
};

class hknpShapeTagCodec : public hkReferencedObject // src: PC_PDB_2019 (0x18)
{
public:
    enum Type {};

    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const; // slot 4

    hkEnum<Type, hkUint8> m_type;
};

struct hknpCollisionQuery // src: PC_PDB_2019 (0x20)
{
    hkPadSpu<hknpCollisionFilter*> m_filter; // 0x00
    hknpQueryFilterData m_filterData;        // 0x08
    hkUint8 m_levelOfDetail;                 // 0x18
};

__declspec(align(16)) struct hknpShapeCastQuery : public hknpCollisionQuery // src: PC_PDB_2019 (0x80 in the game)
{
    hkPadSpu<const hknpShape*> m_shape;      // 0x20
    hkcdRay m_ray;                           // 0x30
    hkPadSpu<float> m_accuracy;              // 0x60
    hkPadSpu<float> m_startTolerance;        // 0x64
    hkUint8 m_unknown68[8];                  // 0x68: the game's layout has m_body at 0x70 (this listing and 0x14179b0b0 copy 0x80 bytes; PC_PDB_2019 says 0x68)
    hkPadSpu<const hknpBody*> m_body;        // 0x70
};

struct hknpCollisionQueryContext // src: PC_PDB_2019 (0x28)
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    hkBool32 m_externallyAllocatedTriangles;
};

__declspec(align(16)) class hknpCollisionQueryCollector : public hkBaseObject // src: PC_PDB_2019 (0x20)
{
public:
    virtual void reset() = 0;                                        // slot 2
    virtual void addHit(const hknpCollisionResult&) = 0;             // slot 3
    virtual bool hasHit() const = 0;                                 // slot 4
    virtual int getNumHits() const = 0;                              // slot 5
    virtual const hknpCollisionResult* getHits() const = 0;          // slot 6

    int m_hints;                       // 0x08
    hkSimdFloat32 m_earlyOutThreshold; // 0x10
};

class hknpShape : public hkReferencedObject // src: PC_PDB_2019 (0x30)
{
public:
    hkUint16 m_flags;                                              // 0x10
    hkUint8 m_numShapeKeyBits;                                     // 0x12
    hkUint8 m_dispatchType;                                        // 0x13
    float m_convexRadius;                                          // 0x14
    hkUint64 m_userData;                                           // 0x18
    hkRefCountedProperties* m_properties;                          // 0x20
};

class hknpCollisionQueryDispatcherBase // src: PC_PDB_2019
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsScaled, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) const;
};

// @f4-second-body 0x140254430
static inline void hknpShapeQueryInterface_setEOT(hkSimdFloat32Parameter fraction, hkSimdFloat32* eot) // shape/hknpshapequeryinterface.inl:16
{
    eot->setMin(*eot, fraction);
}

struct hknpShapeQueryInterface
{
    // @f4-second-body 0x14179bb90
    static __forceinline void castShape(
        hknpCollisionQueryContext* queryContext,
        const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startPointCollector) // shape/hknpshapequeryinterface.inl:129-162
    {
        hkMonitorStream* _timerStreamPtr129 = hkMonitorStream::getInstancePtr();
        if (_timerStreamPtr129->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(_timerStreamPtr129->getEnd());
            h->m_commandAndMonitor = "TtCastShape";
            h->setTime();
            _timerStreamPtr129->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper _timerHelper129(_timerStreamPtr129);

        // Q14: the game copy-constructs this transform with the compiler's member-wise copy (its build has no user copy
        // constructor under HK_DISABLE_MATH_CONSTRUCTORS); the kit keeps the SDK's explicit one unless
        // HK_DISABLE_ALL_MATH_CONSTRUCTORS, which also strips hkVector4f(). Copy-assignment gives the game's member-wise copy.
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);

        hknpShapeQueryInfo queryShapeInfoWithFullTransform(&queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;

        hknpShapeQueryInterface_setEOT(hkcdRay_getFraction(query.m_ray), &collector->m_earlyOutThreshold);

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfoWithFullTransform, &targetShape, targetShapeFilterData,
            targetShapeInfo, queryToTarget, false, collector, startPointCollector);
    }
};

__declspec(align(16)) class hknpInplaceTriangleShape // src: PC_PDB_2019 (0xf0)
{
public:
    hkUint8 m_buffer[240];
};

template <typename NODE_IDX, typename LEAF_IDX, typename AABB_TYPE>
class hknpHybridAabbTree;

template <>
class hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> // src: PC_PDB_2019 (0x58)
{
public:
    enum { INVALID_NODE_IDX = 0x7fffffff };

    __declspec(align(16)) struct Node // 0x20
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

        hkAabb16 m_volume;          // 0x00
        union
        {
            NodeDataType m_nodeData; // 0x10
            NodeLeafType m_leafData; // 0x10
        };
        int m_totalNumberOfLeafs;   // 0x18

        // @f4-second-body 0x14179db00
        inline bool isLeaf() const // hybrid/hknphybridaabbtree.h:63
        {
            return m_leafData.m_leafFlg == INVALID_NODE_IDX;
        }
    };

    __declspec(align(16)) struct LeafData // 0x200
    {
        int m_numAabbs;                          // 0x00
        unsigned int m_age;                      // 0x04
        __declspec(align(16)) hkAabb16 m_aabbs[31]; // 0x10
    };

    class NodeManager // 0x20
    {
    public:
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

        // @f4-second-body 0x14179d530
        inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.inl:416
        {
            return &m_nodes[idx];
        }
    };

    // @f4-second-body 0x14179d520
    inline const Node* getNode(unsigned int idx) const // hybrid/hknphybridaabbtree.h:70
    {
        return m_nodeManager.getNode(idx);
    }

    template <typename VISITOR>
    static void aabbCast(
        const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int rootNodeIdx,
        const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace,
        VISITOR& visitor);

    NodeManager m_nodeManager;                                       // 0x00
    unsigned int m_rootNodeIdx;                                      // 0x20
    int m_numLeaves;                                                 // 0x24
    int m_numObjects;                                                // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;         // 0x30
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx; // 0x40
    int m_numObjPerLeaf;                                             // 0x50
};

namespace {

__declspec(align(16)) struct ShapeCastVisitor // src: PC_PDB_2019 (0x350)
{
    hkVector4f m_queryStartPoint;                  // 0x000
    hkVector4f m_queryDirection;                   // 0x010
    hkVector4f m_halfExtentInTreeSpace;            // 0x020
    hkSimdFloat32 m_hitFraction;                   // 0x030
    hknpInplaceTriangleShape m_queryTriangle;      // 0x040
    hknpInplaceTriangleShape m_targetTriangle;     // 0x130
    hknpCollisionQueryContext m_queryContext;      // 0x220
    hknpShapeCastQuery m_localQuery;               // 0x250
    const hkcdRay& m_rayInTreeSpace;               // 0x2d0
    const hknpBody* m_bodies;                      // 0x2d8
    hknpCollisionQueryCollector* m_collector;      // 0x2e0
    hknpCollisionQueryCollector* m_startCollector; // 0x2e8
    hknpShapeQueryInfo m_queryShapeInfo;           // 0x2f0

    // @f4-second-body 0x1417a06e0
    __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leaf) // hybrid/hknphybridbroadphaseutils.cxx:2251
    {
        hknpShapeQueryInfo targetShapeInfo;
        hknpQueryFilterData targetShapeFilterData;

        int numAabbs = leaf.m_numAabbs;
        for (int i = 0; i < numAabbs; i++)
        {
            const hkAabb16& aabb = leaf.m_aabbs[i];
            hkAabb nodeAabbInTreeSpace;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(aabb, nodeAabbInTreeSpace);
            nodeAabbInTreeSpace.m_min.sub(m_halfExtentInTreeSpace);
            nodeAabbInTreeSpace.m_max.add(m_halfExtentInTreeSpace);

            hkSimdFloat32 fraction = m_collector->m_earlyOutThreshold;
            if (!hkcdIntersectRayAabb(m_rayInTreeSpace, nodeAabbInTreeSpace, &fraction))
            {
                continue;
            }

            unsigned int targetBodyId;
            hkAabb16_getKey(aabb, targetBodyId);
            const hknpBody* body = &m_bodies[targetBodyId];

            const hknpBody* queryBody = m_localQuery.m_body;
            if (queryBody && body->m_id == queryBody->m_id)
            {
                continue;
            }

            if (m_localQuery.m_filter)
            {
                if (queryBody && !m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body->m_id))
                {
                    continue;
                }
                if (!m_localQuery.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_localQuery.m_filterData, *body))
                {
                    continue;
                }
            }

            hkVector4f queryStartTargetSpace;
            queryStartTargetSpace._setTransformedInversePos(body->m_transform, m_queryStartPoint);
            hkVector4f queryDirTargetSpace;
            queryDirTargetSpace._setRotatedInverseDir(body->m_transform.getRotation(), m_queryDirection);
            hkcdRay_setOriginDirection(m_localQuery.m_ray, queryStartTargetSpace, queryDirTargetSpace, m_hitFraction);

            const hknpShape* targetShape = body->m_shape;
            targetShapeFilterData.setFromBody(*body);
            m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, body, targetShape, &targetShapeFilterData);

            targetShapeInfo.m_rootShape = targetShape;
            targetShapeInfo.m_body = body;
            targetShapeInfo.m_shapeToWorld = &body->m_transform;
            targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

            hknpShapeQueryInterface::castShape(&m_queryContext, m_localQuery, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector, m_startCollector);

            m_hitFraction = m_collector->m_earlyOutThreshold;
        }
    }
};

} // anonymous namespace

// src: PC_PDB_2019 0x141795150
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::aabbCast<ShapeCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx,
    const hkcdRay& rayInTreeSpace,
    const hkVector4f& halfExtentInTreeSpace,
    ShapeCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx == INVALID_NODE_IDX)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;

    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];

            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb nodeVolume0;
            hkAabb nodeVolume1;
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node0->m_volume, nodeVolume0);
            hkIntSpaceUtil::convertIntToFloatAabbIntSpace(node1->m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);

            hkSimdFloat32 fraction0 = visitor.m_hitFraction;
            hkSimdFloat32 fraction1 = visitor.m_hitFraction;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, &fraction0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, &fraction1);

            if (intersect0 & intersect1)
            {
                if (fraction0 < fraction1)
                {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                }
                else
                {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            else if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            else if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
            visitor.visit(*leaf);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}
}   // namespace f4m_141795150
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141795a90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141795a90 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x141795a90, hknpHybridBroadPhase.cpp.
// Query and body declarations follow the related casts at 0x141793b40 and 0x1415392d0.
// Only the virtual slots reached by this query are named below.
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
        // Q14: Four literal ones use the packed unit constant for the unscaled query.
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

// src: PC_PDB_2019 1.10.155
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
// src: PC_PDB_2019 1.10.155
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

// src: PC_PDB_2019 1.10.155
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

    template <typename Visitor>
    static void castRay(const hknpHybridAabbTree* tree, KeyType rootNodeIdx,
        const hkcdRay& rayInTreeSpace, Visitor& visitor);
};

// Inline helpers for the broad-phase visitor shared with 0x141793b40.
class hknpHybridBroadPhaseUtils
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    // Each vector holds one axis for four adjacent boxes.
    struct Coordinates4 { hkVector4f x, y, z; };

    static __forceinline hkBool32 visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor);
    static __forceinline void castShape(const hknpShape* shape, hknpCollisionQueryContext* context,
        const hknpRayCastQuery& query, const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetInfo, hknpCollisionQueryCollector* hitCollector);
    static __forceinline hkBool32 visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
        hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData);
    static __forceinline void fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape);

    // Q14: Load one contiguous group before transposing its packed limits.
    static __forceinline void loadFourAabbs(const hkAabb16* box,
        hkIntVector& aabb0, hkIntVector& aabb1, hkIntVector& aabb2, hkIntVector& aabb3)
    {
        aabb0.load<4>(reinterpret_cast<const hkUint32*>(&box[0]));
        aabb1.load<4>(reinterpret_cast<const hkUint32*>(&box[1]));
        aabb2.load<4>(reinterpret_cast<const hkUint32*>(&box[2]));
        aabb3.load<4>(reinterpret_cast<const hkUint32*>(&box[3]));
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
static __forceinline void hkcdRay_setDirection(hkVector4fParameter direction,
    hkSimdFloat32Parameter fraction, hkcdRay* __restrict ray)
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

static __forceinline void hkcdRay_setOriginDirection(hkcdRay& ray,
    hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkcdRay_setDirection(direction, fraction, &ray);
    ray.m_origin = origin;
}

// The fourth lane of each packed endpoint contains part of the body key.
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

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitBody(RayCastVisitor& visitor, const hkAabb16* laneBox,
    hknpShapeQueryInfo& targetInfo, hknpQueryFilterData& filterData)
{
    // The low and high halves of the body index are in the two W lanes.
    const hknpBody* body = &visitor.m_bodies[
        hkUlong(laneBox->m_key) | (unsigned(laneBox->m_key1) << 16)];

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

        const hknpShape* shape = body->m_shape;
        fillInfo(targetInfo, body, shape);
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

    return false;
}

__forceinline void hknpHybridBroadPhaseUtils::fillInfo(hknpShapeQueryInfo& targetInfo, const hknpBody* body, const hknpShape* shape)
{
    targetInfo.m_body = body;
    targetInfo.m_rootShape = shape;
    targetInfo.m_shapeToWorld = &body->m_transform;
    targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
}

__forceinline hkBool32 hknpHybridBroadPhaseUtils::visitLeaf(const Tree::LeafData* leaf, RayCastVisitor& visitor)
{
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData filterData;

    const int numAabbs = leaf->m_numAabbs;
    // Start with the final group. Then scan from zero, masking the overlap
    // on the last iteration so that each active box is visited exactly once.
    const int last = numAabbs - 4;
    int group = last > 0 ? last : 0;
    for (int scanned = 0; scanned < numAabbs; scanned += 4)
    {
        hkIntVector aabb0, aabb1, aabb2, aabb3;
        loadFourAabbs(&leaf->m_aabbs[group], aabb0, aabb1, aabb2, aabb3);

        // Transpose packed 16-bit lower and upper corners into XYZ vectors.
        hkIntVector min01;
        min01.setMergeHead16(aabb0, aabb1);
        hkIntVector min23;
        min23.setMergeHead16(aabb2, aabb3);
        hkIntVector minXY;
        minXY.setMergeHead32(min01, min23);
        hkIntVector minZK;
        minZK.setMergeTail32(min01, min23);
        hkIntVector iminX;
        iminX.setConvertHeadU16ToU32(minXY);
        Coordinates4 min;
        iminX.convertS32ToF32(min.x);
        hkIntVector iminY;
        iminY.setConvertTailU16ToU32(minXY);
        iminY.convertS32ToF32(min.y);
        hkIntVector iminZ;
        iminZ.setConvertHeadU16ToU32(minZK);
        iminZ.convertS32ToF32(min.z);

        hkIntVector max01;
        max01.setMergeTail16(aabb0, aabb1);
        hkIntVector max23;
        max23.setMergeTail16(aabb2, aabb3);
        hkIntVector maxXY;
        maxXY.setMergeHead32(max01, max23);
        hkIntVector maxZK;
        maxZK.setMergeTail32(max01, max23);
        hkIntVector imaxX;
        imaxX.setConvertHeadU16ToU32(maxXY);
        Coordinates4 max;
        imaxX.convertS32ToF32(max.x);
        hkIntVector imaxY;
        imaxY.setConvertTailU16ToU32(maxXY);
        imaxY.convertS32ToF32(max.y);
        hkIntVector imaxZ;
        imaxZ.setConvertHeadU16ToU32(maxZK);
        imaxZ.convertS32ToF32(max.z);

        const hkcdRay& treeRay = *visitor.m_rayInTreeSpace;
        Coordinates4 origin, tmin, tmax;
        origin.x.setBroadcast<0>(treeRay.m_origin);
        origin.y.setBroadcast<1>(treeRay.m_origin);
        origin.z.setBroadcast<2>(treeRay.m_origin);

        // Q14: Subtract in Y, X, Z pairs. Scale in XYZ order using the ray components.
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

        Coordinates4 lo;
        lo.x.setMin(tmin.x, tmax.x);
        lo.y.setMin(tmin.y, tmax.y);
        lo.z.setMin(tmin.z, tmax.z);
        Coordinates4 hi;
        hi.x.setMax(tmin.x, tmax.x);
        hi.y.setMax(tmin.y, tmax.y);
        hi.z.setMax(tmin.z, tmax.z);

        // Intersect all three slab intervals with [0, hitFraction].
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
                    if (visitBody(visitor, laneBox, targetInfo, filterData))
                        return true;
                }
            }
        }

        group = scanned;
    }
    return false;
}

// src: Havok 2014.1.0 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-75
// Q14: Pass the current limit by value and keep the entry fraction as the output.
// The two child tests share a limit until one of the leaves updates the visitor.
static __forceinline hkBool32 intersectAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// src: PC_PDB_2019 0x141795a90
// Visit the nearer child first. The explicit stack holds deferred nodes while
// the visitor tightens the ray interval or asks to stop after the first hit.
template <>
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::castRay<RayCastVisitor>(
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int rootNodeIdx, const hkcdRay& rayInTreeSpace, RayCastVisitor& visitor)
{
    if (tree->m_rootNodeIdx != INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int nodeIdx = rootNodeIdx;

        for (;;)
        {
            const Node* node = &tree->m_nodeManager.m_nodes[nodeIdx];
            if (!node->isLeaf())
            {
                const unsigned int child0 = node->getChildIdx(0);
                const unsigned int child1 = node->getChildIdx(1);
                const Node* node0 = &tree->m_nodeManager.m_nodes[child0];
                const Node* node1 = &tree->m_nodeManager.m_nodes[child1];

                hkAabb bounds0;
                unpackAabb(node0->m_volume, bounds0);
                hkAabb bounds1;
                unpackAabb(node1->m_volume, bounds1);
                hkSimdFloat32 near0;
                const hkBool32 hit0 = intersectAabb(rayInTreeSpace, bounds0, visitor.m_hitFraction, near0);
                hkSimdFloat32 near1;
                const hkBool32 hit1 = intersectAabb(rayInTreeSpace, bounds1, visitor.m_hitFraction, near1);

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
                const LeafData* leaf = &tree->m_leafDatas[node->m_leafData.m_leafArrayIdx];
                if (hknpHybridBroadPhaseUtils::visitLeaf(leaf, visitor))
                    break;
            }

            if (stack.getSize() == 0)
                break;
            nodeIdx = stack.back();
            stack.popBack();
        }
    }
}
}   // namespace f4m_141795a90
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
