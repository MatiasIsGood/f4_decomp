// src/f4staging/f4blk_1414c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x1414ca370
namespace f4m_1414ca370 {
typedef __m128 hkQuadFloat32;

// Havok's vector constants (one and epsilon).
extern const hkQuadFloat32 DAT_143828480;
extern const hkQuadFloat32 DAT_143828680;

// Storage padded for the SPU (a plain wrapper on the PC).
template <class T>
struct hkPadSpu {
    void operator=(const T& arValue) { m_storage = arValue; }
    operator T() const { return m_storage; }

    T m_storage;
};

class hkVector4f {
public:
    hkVector4f() {}
    hkVector4f(const hkVector4f& arOther) { m_quad = arOther.m_quad; }
    void operator=(const hkVector4f& arOther) { m_quad = arOther.m_quad; }

    // True when the first three components equal those of the other vector within the tolerance.
    bool allEqual3(const hkVector4f& arOther, const hkQuadFloat32& arEpsilon) const {
        const hkQuadFloat32 kDiff = _mm_sub_ps(m_quad, arOther.m_quad);
        const hkQuadFloat32 kAbs = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(kDiff), 1), 1));
        const int iMask = _mm_movemask_ps(_mm_cmple_ps(kAbs, arEpsilon));
        return (iMask & 7) == 7;
    }

    hkQuadFloat32 m_quad;
};

class hknpShape {
public:
    virtual ~hknpShape();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual int getType() const;

    uint32_t m_memSizeAndRefCount;
    uint32_t m_pad0c;
    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    const void* m_properties;
    uint64_t m_reserved;
};

class hknpScaledConvexShapeBase : public hknpShape {
public:
    const hknpShape* m_childShape;
    int m_childShapeSize;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

struct hknpQueryFilterData {
    void operator=(const hknpQueryFilterData& arOther) {
        m_materialId = arOther.m_materialId;
        m_collisionFilterInfo = arOther.m_collisionFilterInfo;
        m_userData = arOther.m_userData;
    }

    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int m_size;
};

struct hknpShapeQueryInfo {
    hknpShapeQueryInfo(const hknpShapeQueryInfo& arOther) {
        m_body = arOther.m_body;
        m_rootShape = arOther.m_rootShape;
        m_parentShape = arOther.m_parentShape;
        m_shapeKeyPath = arOther.m_shapeKeyPath;
        m_shapeToWorld = arOther.m_shapeToWorld;
        m_shapeKeyMask = NULL;
        m_shapeIsScaled = arOther.m_shapeIsScaled;
        m_shapeScaleMode = arOther.m_shapeScaleMode;
        m_shapeScale = arOther.m_shapeScale;
        m_shapeScaleOffset = arOther.m_shapeScaleOffset;
        m_shapeConvexRadius = arOther.m_shapeConvexRadius;
    }

    hkPadSpu<const void*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const void*> m_shapeToWorld;
    hkPadSpu<const void*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<int> m_shapeIsScaled;
    hkPadSpu<int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const void* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        uint32_t m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
    virtual void dummy4();
    virtual bool isCollisionEnabled(int aeQueryType, bool abTargetShapeIsB, const FilterInput& arShapeInputA, const FilterInput& arShapeInputB) const;
};

__declspec(align(16)) struct hknpClosestPointsQuery {
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t m_reserved18;
    const hknpShape* m_shape;
    uint64_t m_reserved28;
    uint64_t m_reserved30;
    uint64_t m_reserved38;
    hkQuadFloat32 m_data40;
    hkQuadFloat32 m_data50;
    hkQuadFloat32 m_data60;
    hkQuadFloat32 m_data70;
};

struct hknpCollisionQueryContext;

typedef void (*ClosestPointsFunc)(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                                  const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                                  const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                                  const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown);

struct hknpCollisionQueryDispatcher {
    int m_dispatchTypes[0x106];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcher* m_dispatcher;
};

// Closest points against a scaled convex shape: applies the scale to the target info and dispatches to the child shape.
void FUN_1414ca370(const hknpCollisionQueryContext& arQueryContext, const hknpClosestPointsQuery& arQuery,
                   const hknpShapeQueryInfo& arQueryShapeInfo, const hknpShape& arTargetShape,
                   const hknpQueryFilterData& arTargetShapeFilterData, const hknpShapeQueryInfo& arTargetShapeInfo,
                   const void* apQueryToTarget, bool abQueryAndTargetSwapped, void* apCollector, void* apUnknown) {
    const hknpScaledConvexShapeBase& kScaled = static_cast<const hknpScaledConvexShapeBase&>(arTargetShape);
    hknpClosestPointsQuery kQuery = arQuery;
    hknpShapeQueryInfo kQueryShapeInfo(arQueryShapeInfo);
    hknpShapeQueryInfo kTargetShapeInfo(arTargetShapeInfo);
    kTargetShapeInfo.m_shapeConvexRadius = arTargetShape.m_convexRadius;
    hkVector4f kOne;
    kOne.m_quad = DAT_143828480;
    if (!kScaled.m_scale.allEqual3(kOne, DAT_143828680)) {
        kTargetShapeInfo.m_shapeIsScaled = 1;
        kTargetShapeInfo.m_shapeScale = kScaled.m_scale;
        kTargetShapeInfo.m_shapeScaleOffset = kScaled.m_translation;
    }
    const hknpShape* pChildShape = kScaled.m_childShape;
    ClosestPointsFunc (*pFuncs)[11] = arQueryContext.m_dispatcher->m_closestPointsFuncs;
    if (kQuery.m_filter) {
        hknpCollisionFilter::FilterInput kShapeInputA;
        const hknpQueryFilterData& rQueryFilterData = kQuery.m_filterData;
        kShapeInputA.m_filterData = rQueryFilterData;
        kShapeInputA.m_body = kQueryShapeInfo.m_body;
        kShapeInputA.m_rootShape = kQueryShapeInfo.m_rootShape;
        kShapeInputA.m_parentShape = kQueryShapeInfo.m_parentShape;
        kShapeInputA.m_shapeKey = kQueryShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputA.m_shape = kQuery.m_shape;
        hknpCollisionFilter::FilterInput kShapeInputB;
        kShapeInputB.m_filterData = arTargetShapeFilterData;
        kShapeInputB.m_body = kTargetShapeInfo.m_body;
        kShapeInputB.m_rootShape = kTargetShapeInfo.m_rootShape;
        kShapeInputB.m_parentShape = kTargetShapeInfo.m_parentShape;
        kShapeInputB.m_shapeKey = kTargetShapeInfo.m_shapeKeyPath.m_key;
        kShapeInputB.m_shape = pChildShape;
        if (!kQuery.m_filter->isCollisionEnabled(2, !abQueryAndTargetSwapped, kShapeInputA, kShapeInputB)) {
            return;
        }
    }
    const int iTypeA = arQueryContext.m_dispatcher->m_dispatchTypes[kQuery.m_shape->getType()];
    pFuncs[iTypeA][arQueryContext.m_dispatcher->m_dispatchTypes[pChildShape->getType()]](
        arQueryContext, kQuery, kQueryShapeInfo, *pChildShape, arTargetShapeFilterData, kTargetShapeInfo, apQueryToTarget,
        abQueryAndTargetSwapped, apCollector, apUnknown);
}
}   // namespace f4m_1414ca370
