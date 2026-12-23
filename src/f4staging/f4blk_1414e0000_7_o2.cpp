// src/f4staging/f4blk_1414e0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1414e7050
namespace f4m_1414e7050 {
extern const hkSimdFloat32 DAT_143828570;

struct hknpBody;
struct hknpCollisionQueryContext;
struct hknpShapeType { enum Enum : int; };
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsImpl(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpHeightFieldShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
};

void FUN_1414eb6c0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1414ee1f0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7050
void hknpHeightFieldShape::getClosestPointsImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkTransformf queryToTargetWithScale;
        queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        hkVector4f localQueryAabbHalfExtents;
        hkVector4f localQueryAabbCenter;
        localQueryAabbCenter.setAdd(localQueryAabb.m_min, localQueryAabb.m_max);
        localQueryAabbCenter.mul(DAT_143828570);
        localQueryAabbHalfExtents.setSub(localQueryAabb.m_max, localQueryAabb.m_min);
        localQueryAabbHalfExtents.mul(DAT_143828570);
        FUN_1414eb6c0(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
    else
    {
        hkTransformf queryToWorldWithScale;
        queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        hkVector4f queryAabbCenterWs;
        queryAabbCenterWs.setAdd(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbCenterWs.mul(DAT_143828570);
        hkVector4f queryAabbHalfExtentsWs;
        queryAabbHalfExtentsWs.setSub(queryAabbWs.m_max, queryAabbWs.m_min);
        queryAabbHalfExtentsWs.mul(DAT_143828570);
        FUN_1414ee1f0(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
            targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
    }
}
}   // namespace f4m_1414e7050

// @f4 0x1414e7230
namespace f4m_1414e7230 {
struct hknpBody;
struct hknpCollisionQueryContext;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
class hknpShapeKeyMask;

class hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& bounds) const;
};

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpCollisionQuery
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<hkReal> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<hkReal> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void setTransformWithScale(const hkTransformf& transform, hkTransformf& scaledTransform) const
    {
        scaledTransform.getRotation().getColumn<0>().setMul(m_shapeScale.getComponent<0>(), transform.getColumn<0>());
        scaledTransform.getRotation().getColumn<1>().setMul(m_shapeScale.getComponent<1>(), transform.getColumn<1>());
        scaledTransform.getRotation().getColumn<2>().setMul(m_shapeScale.getComponent<2>(), transform.getColumn<2>());
        scaledTransform.getTranslation().setAdd(transform.getTranslation(), m_shapeScaleOffset);
    }
};

class hknpHeightFieldShape
{
public:
    static void getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// hknpHeightFieldShape_getClosestPointsToHeightfield<0>
void FUN_1414f0d50(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// hknpHeightFieldShape_getClosestPointsToHeightfield<1>
void FUN_1414f1c60(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hkVector4f&, const hkVector4f&, const hknpHeightFieldShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x1414e7230
void hknpHeightFieldShape::getClosestPointsToHeightfieldImpl(hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpHeightFieldShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    if (!targetShapeInfo.m_shapeIsScaled)
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToTargetWithScale;
            queryShapeInfo.setTransformWithScale(queryToTarget, queryToTargetWithScale);
            hkAabb localQueryAabb;
            query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
            localQueryAabb.getCenter(centerTmp);
            localQueryAabb.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so localQueryAabbCenter shares the dead localQueryAabb stack slot
            hkVector4f localQueryAabbCenter = centerTmp;
            hkVector4f localQueryAabbHalfExtents = halfExtentsTmp;
            FUN_1414f0d50(queryContext, query, queryShapeInfo, localQueryAabbCenter, localQueryAabbHalfExtents,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
    else
    {
        hkVector4f centerTmp;
        hkVector4f halfExtentsTmp;
        { // Q14: sibling scopes allow the AABB stack slot to be reused by the center/half-extents arguments
            hkTransformf queryToWorldWithScale;
            queryShapeInfo.setTransformWithScale(*queryShapeInfo.m_shapeToWorld, queryToWorldWithScale);
            hkAabb queryAabbWs;
            query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
            queryAabbWs.getCenter(centerTmp);
            queryAabbWs.getHalfExtents(halfExtentsTmp);
        }
        { // Q14: sibling scope so queryAabbHalfExtentsWs shares the dead queryAabbWs stack slot
            hkVector4f queryAabbCenterWs = centerTmp;
            hkVector4f queryAabbHalfExtentsWs = halfExtentsTmp;
            FUN_1414f1c60(queryContext, query, queryShapeInfo, queryAabbCenterWs, queryAabbHalfExtentsWs,
                targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
        }
    }
}
}   // namespace f4m_1414e7230

// @f4 0x1414e7410
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e7410 {
#define g_vectorfConstants DAT_143828450

class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimate(const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned FUN_1414e8c50(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7410
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimate(
    const hkAabb &queryAabb,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f center, halfExtents;
    queryAabb.getHalfExtents(halfExtents);
    queryAabb.getCenter(center);

    hkSimdFloat32 y = center.getComponent<1>();
    hkSimdFloat32 lo = m_aabb.m_min.getComponent<1>();
    hkSimdFloat32 half = halfExtents.getComponent<1>();
    hkSimdFloat32 hi = m_aabb.m_max.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;

    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();

    hkVector4f queryMin, queryMax;
    queryMin.load<4>(&queryAabb.m_min(0));
    queryMax.load<4>(&queryAabb.m_max(0));
    hkAabb intersectAabb, intAabb;
    intersectAabb.m_min.setMax(m_aabb.m_min, queryMin);
    intersectAabb.m_min.setMin(m_aabb.m_max, intersectAabb.m_min);
    intersectAabb.m_max.setMax(m_aabb.m_min, queryMax);
    intersectAabb.m_max.setMin(m_aabb.m_max, intersectAabb.m_max);
    intersectAabb.expandBy(expand);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);

    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(
        hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return FUN_1414e8c50(this, hkTransformf::getIdentity(), intAabb, level,
                         center, halfExtents, maxSquaredDist, distSquaredOut);
}
}   // namespace f4m_1414e7410
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1414e7600
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1414e7600 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}
class hknpHeightFieldShape {
public:
    char compositeShape[96];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    unsigned calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf &, const hkTransformf &,
        const hkAabb &, const hkSimdFloat32 &, hkSimdFloat32 *__restrict) const;
};
extern unsigned FUN_1414e9330(const hknpHeightFieldShape *, const hkTransformf &, const hkAabb &, int,
    const hkVector4f &, const hkVector4f &, const hkSimdFloat32 &, hkSimdFloat32 *);

// src: PC_PDB_2019 0x1414e7600
unsigned hknpHeightFieldShape::calcClosestDistanceSquaredLowerEstimateWithScale(
    const hkTransformf &heightfieldToWorld, const hkTransformf &worldToHeightfield, const hkAabb &queryAabbWs,
    const hkSimdFloat32 &maxSquaredDist, hkSimdFloat32 *__restrict distSquaredOut) const {
    hkVector4f centerWs, halfExtentsWs;
    hkVector4f center, halfExtents;
    queryAabbWs.getHalfExtents(halfExtents);
    queryAabbWs.getCenter(center);
    centerWs = center;
    halfExtentsWs = halfExtents;
    hkAabb heightfieldAabbWs;
    hkAabbUtil::calcAabb(heightfieldToWorld, m_aabb, heightfieldAabbWs);
    hkSimdFloat32 y = center.getComponent<1>();
    hkSimdFloat32 lo = heightfieldAabbWs.m_min.getComponent<1>();
    hkSimdFloat32 hi = heightfieldAabbWs.m_max.getComponent<1>();
    hkSimdFloat32 half = halfExtents.getComponent<1>();
    hkSimdFloat32 proj;
    proj.setMin(hi + half, y);
    proj.setMax(lo - half, proj);
    hkSimdFloat32 dist;
    dist.setAbs(y - proj);
    hkSimdFloat32 distSq = dist * dist;
    if (distSq > maxSquaredDist)
        return 0;
    hkSimdFloat32 hfHeight = hi - lo;
    dist.add(hfHeight);
    dist.mul(dist);
    dist.sub(distSq);
    hkSimdFloat32 expand = dist.sqrt();
    hkAabb intersectAabbWs, intersectAabb, intAabb;
    intersectAabbWs.m_min.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_min);
    intersectAabbWs.m_min.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_min);
    intersectAabbWs.m_max.setMax(heightfieldAabbWs.m_min, queryAabbWs.m_max);
    intersectAabbWs.m_max.setMin(heightfieldAabbWs.m_max, intersectAabbWs.m_max);
    intersectAabbWs.expandBy(expand);
    hkAabbUtil::calcAabb(worldToHeightfield, intersectAabbWs, intersectAabb);
    intAabb.m_min.setMul(m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(m_floatToIntScale, intersectAabb.m_max);
    hkVector4f intDist;
    intDist.setSub(intAabb.m_max, intAabb.m_min);
    hkSimdFloat32 maxXZdist;
    maxXZdist.setMax(intDist.getComponent<0>(), intDist.getComponent<2>());
    const int level = 32 - hkMath::countLeadingZeros(hkUint32(_mm_cvtsi128_si32(_mm_cvttps_epi32(maxXZdist.m_real)) + 1));
    return FUN_1414e9330(this, heightfieldToWorld, intAabb, level, centerWs, halfExtentsWs, maxSquaredDist, distSquaredOut);
}
}   // namespace f4m_1414e7600
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1414e7d50
namespace f4m_1414e7d50 {
// Havok height-field shape query result assembly.
// Types and field names from the 1.10.155 PDB.

struct hkVector4f {
    __m128 m_quad;
};

struct hkRotationf {
    hkVector4f m_col[3];
};

struct hkTransformf {
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

struct hkSimdFloat32 {
    __m128 m_real;

    float getReal() const {
        return _mm_cvtss_f32(m_real);
    }
};

struct hknpBodyId {
    unsigned int m_value;

    hknpBodyId() {}
    hknpBodyId(unsigned int value) : m_value(value) {}
    hknpBodyId(const hknpBodyId& other) : m_value(other.m_value) {}
    hknpBodyId& operator=(const hknpBodyId& other) {
        m_value = other.m_value;
        return *this;
    }
};

struct hknpMaterialId {
    unsigned __int16 m_value;
};

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct hknpBody {
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const void* m_shape;
    unsigned __int64 m_aabb[2];
    hknpBodyId m_id;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const hkTransformf* m_shapeToWorld;
};

struct hknpCollisionQuery {
    const void* m_filter;
    hknpQueryFilterData m_filterData;
    unsigned __int8 m_levelOfDetail;
};

struct hknpRayCastQuery : hknpCollisionQuery {
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

// src: PDB 1.10.155
void FUN_141654140(hkVector4f* out, const hkTransformf* transform, const hkVector4f* position);  // hkVector4f::setTransformedPos
void FUN_1416540a0(hkVector4f* out, const hkRotationf* rotation, const hkVector4f* direction);  // hkVector4f::setRotatedDir

// Fills one collision query result from the shape query data.
// Real name: hknpHeightFieldShapeUtils::fillQueryResult  // src: PC_PDB_2019 0x1414e7d50
void FUN_1414e7d50(hknpCollisionResult* resultOut, int queryType, const hkVector4f* pos,
                   const hkVector4f* normal, const hknpRayCastQuery* ray,
                   const hknpShapeQueryInfo* shapeInfo, const hkSimdFloat32* hitFraction,
                   unsigned int shapeKey, int bitsPerKey, const hknpQueryFilterData* shapeFilterData,
                   unsigned int hitResult) {
    resultOut->m_queryType = queryType;
    FUN_141654140(&resultOut->m_position, shapeInfo->m_shapeToWorld, pos);
    FUN_1416540a0(&resultOut->m_normal, &shapeInfo->m_shapeToWorld->m_rotation, normal);
    resultOut->m_fraction = hitFraction->getReal();
    resultOut->m_queryBodyInfo.m_shapeMaterialId = ray->m_filterData.m_materialId;
    resultOut->m_queryBodyInfo.m_shapeCollisionFilterInfo = ray->m_filterData.m_collisionFilterInfo;
    resultOut->m_queryBodyInfo.m_shapeUserData = ray->m_filterData.m_userData;
    resultOut->m_hitBodyInfo.m_bodyId = shapeInfo->m_body ? shapeInfo->m_body->m_id : hknpBodyId(0x7FFFFFFF);
    resultOut->m_hitBodyInfo.m_shapeKey = shapeKey;
    resultOut->m_hitBodyInfo.m_shapeMaterialId = shapeFilterData->m_materialId;
    resultOut->m_hitBodyInfo.m_shapeCollisionFilterInfo = shapeFilterData->m_collisionFilterInfo;
    resultOut->m_hitBodyInfo.m_shapeUserData = shapeFilterData->m_userData;
    resultOut->m_hitResult = hitResult;
}
}   // namespace f4m_1414e7d50

// @f4 0x1414e7e20
namespace f4m_1414e7e20 {
namespace hknpHeightFieldShapeUtils
{
struct RayCastStartCell
{
    hkVector4f m_min;
    hkVector4f m_max;
    int m_level;
    int m_x;
    int m_z;
};

// src: PC_PDB_2019 0x1414e7e20
void rayCastFindStartCell(RayCastStartCell& startOut, hkVector4fParameter from,
                          hkVector4fParameter to, int sizeX, int sizeZ,
                          hkFloat32 minHeight, hkFloat32 maxHeight)
{
    const hkQuadFloat32Union& fromCoords = reinterpret_cast<const hkQuadFloat32Union&>(from.m_quad);
    const hkQuadFloat32Union& toCoords = reinterpret_cast<const hkQuadFloat32Union&>(to.m_quad);

    const int fromX = static_cast<int>(fromCoords.r[0]);
    const int maxX = sizeX - 1;
    const int x1 = hkMath::clamp(fromX, 0, maxX);
    const int fromZ = static_cast<int>(fromCoords.r[2]);
    const int maxZ = sizeZ - 1;
    const int z1 = hkMath::clamp(fromZ, 0, maxZ);
    const int x2 = hkMath::clamp(static_cast<int>(toCoords.r[0]), 0, maxX);
    const int z2 = hkMath::clamp(static_cast<int>(toCoords.r[2]), 0, maxZ);

    const hkUint32 leadingEqualBitsX = hkMath::countLeadingZeros(hkUint32(x1 ^ x2));
    const hkUint32 leadingEqualBitsZ = hkMath::countLeadingZeros(hkUint32(z1 ^ z2));
    const int level = 32 - hkMath::min2(leadingEqualBitsX, leadingEqualBitsZ);
    const int x = x1 >> level;
    const int z = z1 >> level;
    const int gridSize = 1 << level;

    startOut.m_level = level;
    startOut.m_x = x;
    startOut.m_z = z;
    startOut.m_min.set(static_cast<hkFloat32>(gridSize * x), minHeight,
                       static_cast<hkFloat32>(gridSize * z));
    startOut.m_max.set(static_cast<hkFloat32>(gridSize * (x + 1)), maxHeight,
                       static_cast<hkFloat32>(gridSize * (z + 1)));
}
}
}   // namespace f4m_1414e7e20
