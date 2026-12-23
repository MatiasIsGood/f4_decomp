// src/f4staging/f4blk_1414e0000_6_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"
#include "havok_base.h"

// @f4 0x1414e6ac0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_1414e6ac0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

struct hknpCollisionQueryContext;
struct hknpQueryFilterData;
namespace hknpShapeType {
enum Enum : int;
}

class hknpShape : public hkReferencedObject {
  public:
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void *m_properties;
};

struct hknpShapeCastQuery {
    char m_filterData[0x20];
    const hknpShape *m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
};

struct hknpShapeQueryInfo {
    const void *m_body;
    const hknpShape *m_rootShape;
    const hknpShape *m_parentShape;
    hkUint32 m_shapeKey, m_numShapeKeyBits;
    const hkTransformf *m_shapeToWorld;
    const void *m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};

class hknpCollisionQueryCollector {
  public:
    void *m_vtable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpHeightFieldShape : public hknpShape {
  public:
    char m_compositeData[0x60 - sizeof(hknpShape)];
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;

    static void castShapeImpl(hknpCollisionQueryContext *, const hknpShapeCastQuery &,
                              const hknpShapeQueryInfo &, const hknpShape *, const hknpQueryFilterData &,
                              const hknpShapeQueryInfo &, bool, hknpCollisionQueryCollector *,
                              hknpCollisionQueryCollector *);
};

static inline void scaledTransform(hkTransformf &result, const hkTransformf &base,
                                   const hknpShapeQueryInfo &info) {
    result.getColumn(0).setMul(info.m_shapeScale.getComponent<0>(), base.getColumn(0));
    result.getColumn(1).setMul(info.m_shapeScale.getComponent<1>(), base.getColumn(1));
    result.getColumn(2).setMul(info.m_shapeScale.getComponent<2>(), base.getColumn(2));
    result.getColumn(3).setAdd(base.getColumn(3), info.m_shapeScaleOffset);
}

static __forceinline void setCastRay(hkcdRay &ray, hkVector4f &halfExtents, const hkAabb &bounds,
                                     const hkVector4f &origin, const hkVector4f &direction,
                                     const hkSimdFloat32 &fraction) {
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    dir.zeroIfTrue(dir.equalZero());
    hkVector4f &inverse = halfExtents;
    inverse.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
    inverse.setInt24W(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_direction = dir;
    ray.m_origin = origin;
    ray.m_invDirection = inverse;
    bounds.getHalfExtents(halfExtents);
}

extern void
FUN_1414f7840(struct hknpCollisionQueryContext *queryContext, struct hknpShapeCastQuery const *query,
              struct hknpShapeQueryInfo const *queryShapeInfo, struct hkcdRay const &rayInTargetSpace,
              class hkVector4f const &rayHalfExtentsInTargetSpace, struct hkcdRay const &ray,
              class hkVector4f const &rayHalfExtents, class hknpHeightFieldShape const *targetShape,
              struct hknpQueryFilterData const *targetShapeFilterData,
              struct hknpShapeQueryInfo const *targetShapeInfo, class hkTransformf const &queryToTarget,
              class hkTransformf const &targetToWorld, bool queryAndTargetSwapped,
              class hknpCollisionQueryCollector *collector,
              class hknpCollisionQueryCollector *startCollector);
extern void
FUN_1414f6b50(struct hknpCollisionQueryContext *queryContext, struct hknpShapeCastQuery const *query,
              struct hknpShapeQueryInfo const *queryShapeInfo, struct hkcdRay const &rayInTargetSpace,
              class hkVector4f const &rayHalfExtentsInTargetSpace, struct hkcdRay const &ray,
              class hkVector4f const &rayHalfExtents, class hknpHeightFieldShape const *targetShape,
              struct hknpQueryFilterData const *targetShapeFilterData,
              struct hknpShapeQueryInfo const *targetShapeInfo, class hkTransformf const &queryToTarget,
              class hkTransformf const &targetToWorld, bool queryAndTargetSwapped,
              class hknpCollisionQueryCollector *collector,
              class hknpCollisionQueryCollector *startCollector);

// src: PC_PDB_2019 0x1414e6ac0
void hknpHeightFieldShape::castShapeImpl(
    hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
    const hknpShapeQueryInfo &queryShapeInfo, const hknpShape *targetShape,
    const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
    bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector,
    hknpCollisionQueryCollector *startCollector) {
    const hknpHeightFieldShape *heightField = static_cast<const hknpHeightFieldShape *>(targetShape);
    hkcdRay rayInTargetSpace;
    hkVector4f rayHalfExtentsInTargetSpace;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
                         hkSimdFloat32::fromFloat(query.m_startTolerance));
    hkAabb intAabb;
    {
        hkTransformf queryToTargetWithScale;
        scaledTransform(queryToTargetWithScale, queryToTarget, queryShapeInfo);
        hkAabb localQueryAabb;
        query.m_shape->calcAabb(queryToTargetWithScale, localQueryAabb);
        localQueryAabb.expandBy(aabbExpansion);
        intAabb.m_min.setMul(localQueryAabb.m_min, heightField->m_floatToIntScale);
        intAabb.m_max.setMul(localQueryAabb.m_max, heightField->m_floatToIntScale);
    }
    hkVector4f origin, direction;
    intAabb.getCenter(origin);
    direction.setMul(query.m_ray.m_direction, heightField->m_floatToIntScale);
    setCastRay(rayInTargetSpace, rayHalfExtentsInTargetSpace, intAabb, origin, direction,
               collector->m_earlyOutThreshold);

    hkVector4f gridOrigin = rayInTargetSpace.m_origin;
    hkVector4f gridHalfExtents = rayHalfExtentsInTargetSpace;
    hkVector4f gridDirection = rayInTargetSpace.m_direction;
    if (!targetShapeInfo.m_shapeIsScaled) {
        FUN_1414f7840(queryContext, &query, &queryShapeInfo, rayInTargetSpace,
                      rayHalfExtentsInTargetSpace, rayInTargetSpace, rayHalfExtentsInTargetSpace,
                      heightField, &targetShapeFilterData, &targetShapeInfo, queryToTarget,
                      *targetShapeInfo.m_shapeToWorld, queryAndTargetSwapped, collector, startCollector);
    } else {
        hkVector4f invScale;
        hkTransformf queryToWorldWithScale, targetToWorldWithScale;
        scaledTransform(queryToWorldWithScale, *queryShapeInfo.m_shapeToWorld, queryShapeInfo);
        scaledTransform(targetToWorldWithScale, *targetShapeInfo.m_shapeToWorld, targetShapeInfo);
        hkVector4f queryAabbHalfExtentsWs;
        hkcdRay rayInWorldSpace;
        hkAabb queryAabbWs;
        query.m_shape->calcAabb(queryToWorldWithScale, queryAabbWs);
        queryAabbWs.expandBy(aabbExpansion);
        hkVector4f rayStartWs, rayDirectionWs;
        queryAabbWs.getCenter(rayStartWs);
        rayDirectionWs._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(),
                                      query.m_ray.m_direction);
        setCastRay(rayInWorldSpace, queryAabbHalfExtentsWs, queryAabbWs, rayStartWs, rayDirectionWs,
                   collector->m_earlyOutThreshold);

        hkVector4f scale;
        scale.m_quad = targetShapeInfo.m_shapeScale.m_quad;
        gridOrigin.sub(targetShapeInfo.m_shapeScaleOffset);
        invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
        rayInTargetSpace.m_direction.m_quad = _mm_mul_ps(invScale.m_quad, gridDirection.m_quad);
        hkVector4f scaledOrigin = gridOrigin;
        scaledOrigin.mul(invScale);
        hkVector4f scaledHalfExtents = gridHalfExtents;
        scaledHalfExtents.mul(invScale);
        rayInTargetSpace.m_origin = scaledOrigin;
        rayHalfExtentsInTargetSpace = scaledHalfExtents;
        FUN_1414f6b50(queryContext, &query, &queryShapeInfo, rayInTargetSpace,
                      rayHalfExtentsInTargetSpace, rayInWorldSpace, queryAabbHalfExtentsWs, heightField,
                      &targetShapeFilterData, &targetShapeInfo, queryToTarget, targetToWorldWithScale,
                      queryAndTargetSwapped, collector, startCollector);
    }
}
}   // namespace f4m_1414e6ac0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")
