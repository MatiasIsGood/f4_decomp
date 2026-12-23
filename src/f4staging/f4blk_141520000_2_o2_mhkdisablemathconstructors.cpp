// src/f4staging/f4blk_141520000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141522060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141522060 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkAabbUtil {
// The half extents go through the transposed rotation (absolute products), the centre through
// _setTransformedInversePos, which transposes the rotation again; the game keeps both transposes.
// src: PC_PDB_2019 0x141522060
void transformAabbIntoLocalSpace(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut)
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
}   // namespace f4m_141522060
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141522cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141522cc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Private stand-ins for the hknp types the compound shape cast touches (layouts from the 2019 PDB).
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long DAT_145b02f18;
extern const char DAT_142dbd900[];
extern const char DAT_142c630d0[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(DAT_145b02f18); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};


// Scoped timer: begins a "Tt" block on construction and closes it with DAT_142c630d0 on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline void end()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = DAT_142c630d0;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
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
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hkcdRay
{
    __forceinline void setOriginDirection(hkVector4fParameter origin, hkVector4fParameter direction)
    {
        hkVector4f dir;
        dir.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f invDir;
        invDir.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        invDir.setInt24W(dir.greaterEqualZero().getMask(hkVector4ComparisonMask::MASK_XYZ));
        m_direction = dir;
        m_origin = origin;
        m_invDirection = invDir;
    }

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

// A transform with the query shape's scale baked into its rotation columns.
struct hknpTransformWithScale
{
    __forceinline void setTransformWithScale(const hkTransformf& t, hkVector4fParameter scale, hkVector4fParameter offset)
    {
        m_transform.getColumn(0).setMul(t.getColumn(0), scale.getComponent<0>());
        m_transform.getColumn(1).setMul(t.getColumn(1), scale.getComponent<1>());
        m_transform.getColumn(2).setMul(t.getColumn(2), scale.getComponent<2>());
        m_transform.getColumn(3).setAdd(t.getColumn(3), offset);
    }

    __forceinline operator const hkTransformf&() const { return m_transform; }

    hkTransformf m_transform;
};

// Q14: hkTransformf::_setMulInverseMul (Havok 2014.1 hkTransformf.inl) written out, with the rotation copied for the
// translation part: the copy decides the register choice of the inlined translation rotate (found by the permuter).
__forceinline void setMulInverseMul(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    int i = 3;
    do
    {
        out.getColumn(i)._setRotatedInverseDir(bTa.getRotation(), bTc.getColumn(i));
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(bTc.getTranslation(), bTa.getTranslation());
    hkRotationf rotation = bTa.getRotation();
    out.getTranslation()._setRotatedInverseDir(rotation, h);
}

struct hknpDynamicCompoundShapeTree
{
    hkUint8 m_storage[0x40];
};

struct hknpDynamicCompoundShapeData
{
    hkUint8 m_pad0[0x10];
    hknpDynamicCompoundShapeTree m_aabbTree;
};

class hknpDynamicCompoundShape : public hknpShape
{
public:
    hkUint8 m_pad0[0xb8];
    hknpDynamicCompoundShapeData* m_boundingVolumeData;
    hkUint8 m_padC8[0x8];
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

struct hknpDynamicCompoundShapeInternals
{
    typedef hknpDynamicCompoundShape CompoundShape;
    typedef hknpDynamicCompoundShapeTree Tree;

    static __forceinline const Tree& getTree(const CompoundShape& shape) { return shape.m_boundingVolumeData->m_aabbTree; }
};

namespace hkcdTreeQueriesStacks
{
struct Dynamic
{
};
}

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void aabbCastExternal(const TREE& tree, const hkcdRay& ray, const hkVector4f& halfExtents, QUERY& query);
};

template <typename INTERNALS>
struct hknpCompoundShapeInternals : INTERNALS
{
    typedef typename INTERNALS::CompoundShape CompoundShape;

    template <int USE_INSTANCE_FILTER>
    struct ShapeCast
    {
        __forceinline void initialize(const CompoundShape* compoundShape, const hknpShapeKeyMask* shapeKeyMask,
            hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery* query,
            const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
            const hknpShapeQueryInfo* targetShapeInfo, bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
        {
            m_compoundShape = compoundShape;
            m_shapeKeyMask = shapeKeyMask;
            m_queryContext = queryContext;
            m_query = query;
            m_queryShapeInfo = queryShapeInfo;
            m_targetShapeFilterData = targetShapeFilterData;
            m_targetShapeInfo = targetShapeInfo;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
            m_startCollector = startCollector;
        }

        const CompoundShape* m_compoundShape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_shapeTagCodec;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };

    template <int USE_INSTANCE_FILTER>
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};


template <typename INTERNALS>
template <int USE_INSTANCE_FILTER>
__forceinline void hknpCompoundShapeInternals<INTERNALS>::castShapeImpl(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const CompoundShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkTimeBlock timeBlock(DAT_142dbd900);

    hknpTransformWithScale queryToTargetWithScale;
    {
        hkTransformf queryToTarget;
        setMulInverseMul(queryToTarget, *targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        queryToTargetWithScale.setTransformWithScale(queryToTarget, queryShapeInfo.m_shapeScale, queryShapeInfo.m_shapeScaleOffset);
    }

    hkAabb localQueryAabb;
    query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);

    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    localQueryAabb.expandBy(aabbExpansion);

    {
        hkVector4f rayStart;
        localQueryAabb.getCenter(rayStart);
        hkcdRay localRay;
        localRay.setOriginDirection(rayStart, query.m_ray.m_direction);

        hkVector4f localQueryAabbHalfExtents;
        localQueryAabb.getHalfExtents(localQueryAabbHalfExtents);

        ShapeCast<USE_INSTANCE_FILTER> cmpQuery;
        cmpQuery.initialize(&targetShape, targetShapeInfo.m_shapeKeyMask, queryContext, &query, &queryShapeInfo,
            &targetShapeFilterData, &targetShapeInfo, queryAndTargetSwapped, collector, startCollector);

        hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::aabbCastExternal(
            getTree(targetShape), localRay, localQueryAabbHalfExtents, cmpQuery);
    }
    timeBlock.end();
}

// src: PC_PDB_2019 0x141522cc0
void hknpDynamicCompoundShape::castShapeImpl(
    hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::castShapeImpl<0>(
        queryContext, query, queryShapeInfo, *static_cast<const hknpDynamicCompoundShape*>(targetShape),
        targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace f4m_141522cc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
