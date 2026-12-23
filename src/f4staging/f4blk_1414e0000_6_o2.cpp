// src/f4staging/f4blk_1414e0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1414e6090
namespace f4m_1414e6090 {
// Havok height-field shape: AABB overlap queries, with the integer AABB
// conversion used by the height-field midphase.  Types and field names
// follow the shipped symbol data.

typedef int hkBool32;

struct hkVector4Comparison {
    __m128 m_mask;

    void setAnd(const hkVector4Comparison& a, const hkVector4Comparison& b) {
        m_mask = _mm_and_ps(a.m_mask, b.m_mask);
    }
    bool anySetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) != 0;
    }
    hkBool32 allSetXYZ() const {
        return (_mm_movemask_ps(m_mask) & 0x7) == 0x7;
    }
};

struct Vec4f_1414e6090 {
    __m128 m_quad;

    void setMin(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_min_ps(a.m_quad, b.m_quad);
    }
    void setMax(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_max_ps(a.m_quad, b.m_quad);
    }
    void setMul(const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_mul_ps(a.m_quad, b.m_quad);
    }
    hkVector4Comparison less(const Vec4f_1414e6090& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmplt_ps(m_quad, a.m_quad);
        return cmp;
    }
    hkVector4Comparison lessEqual(const Vec4f_1414e6090& a) const {
        hkVector4Comparison cmp;
        cmp.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return cmp;
    }
    void setSelect(const hkVector4Comparison& cmp, const Vec4f_1414e6090& a, const Vec4f_1414e6090& b) {
        m_quad = _mm_or_ps(_mm_and_ps(cmp.m_mask, a.m_quad), _mm_andnot_ps(cmp.m_mask, b.m_quad));
    }
};

struct Aabb_1414e6090 {
    Vec4f_1414e6090 m_min;
    Vec4f_1414e6090 m_max;

    void setIntersection(const Aabb_1414e6090& aabb0, const Aabb_1414e6090& aabb1) {
        m_min.setMax(aabb0.m_min, aabb1.m_min);
        m_max.setMin(aabb0.m_max, aabb1.m_max);
    }
    bool isEmpty() const {
        hkVector4Comparison cmp = m_max.less(m_min);
        return cmp.anySetXYZ();
    }
    hkBool32 overlapsUpdateSmallestNonExtraHitAabb(const Aabb_1414e6090& other, Aabb_1414e6090& smallestNonHitAabbInOut) const {
        hkVector4Comparison mincomp = m_min.lessEqual(other.m_max);
        hkVector4Comparison maxcomp = other.m_min.lessEqual(m_max);

        Vec4f_1414e6090 newMax;
        newMax.setMin(smallestNonHitAabbInOut.m_max, other.m_min);
        Vec4f_1414e6090 newMin;
        newMin.setMax(smallestNonHitAabbInOut.m_min, other.m_max);

        smallestNonHitAabbInOut.m_min.setSelect(mincomp, smallestNonHitAabbInOut.m_min, newMin);
        smallestNonHitAabbInOut.m_max.setSelect(maxcomp, smallestNonHitAabbInOut.m_max, newMax);
        return 1;
    }
};

struct HeapAlloc_1414e6090 {
};

template <typename T, typename Allocator>
struct Array_1414e6090 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hknpCollisionQueryContext {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpCollisionQuery {
    const void* m_filter;
    unsigned char m_filterData[16];
    unsigned char m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery {
    Aabb_1414e6090 m_aabb;
};

struct hknpShapeQueryInfo {
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    unsigned int m_shapeKeyPathKey;
    int m_shapeKeyPathSize;
    const void* m_shapeToWorld;
};

struct hknpQueryFilterData {
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned __int64 m_userData;
};

struct Shape_1414e6090 {
    unsigned char m_compositeShape[0x60];
    Aabb_1414e6090 m_aabb;                   // +0x60
    Vec4f_1414e6090 m_floatToIntScale;    // +0x80
    Vec4f_1414e6090 m_intToFloatScale;    // +0x90

    void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                       const hknpShapeQueryInfo* queryShapeInfo, const hknpQueryFilterData* targetShapeFilterData,
                       const hknpShapeQueryInfo* targetShapeInfo,
                       Array_1414e6090<unsigned int, HeapAlloc_1414e6090>* hits, Aabb_1414e6090* nmpInOut) const;
};

typedef Array_1414e6090<unsigned int, HeapAlloc_1414e6090> hknpShapeKeyArray;

// Ascends the height-field quad tree for one integer AABB; the templated
// variant that maintains a smallest-non-hit AABB takes it as the last argument.
void FUN_1414f3c00(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e6090* intAabb,
                   const Shape_1414e6090* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e6090* smallestNonHitAabb);
void FUN_1414f46c0(hknpCollisionQueryContext* queryContext, const hknpAabbQuery* query,
                   const hknpShapeQueryInfo* queryShapeInfo, const Aabb_1414e6090* intAabb,
                   const Shape_1414e6090* heightField, const hknpShapeQueryInfo* targetShapeInfo,
                   const hknpQueryFilterData* targetShapeFilterData, hknpShapeKeyArray* hits,
                   Aabb_1414e6090* smallestNonHitAabb);

// Height-field AABB query: rejects a query box that misses the shape, otherwise
// converts the overlap box to the shape's integer grid and descends the tree.
// Real name: Shape_1414e6090::queryAabbImpl  // src: PC_PDB_2019 0x1414e6090
void FUN_1414e6090(Shape_1414e6090* heightFieldThis,hknpCollisionQueryContext* queryContext,
                                         const hknpAabbQuery* query, const hknpShapeQueryInfo* queryShapeInfo,
                                         const hknpQueryFilterData* targetShapeFilterData,
                                         const hknpShapeQueryInfo* targetShapeInfo,
                                         hknpShapeKeyArray* hits, Aabb_1414e6090* nmpInOut) {
    const Shape_1414e6090* heightField = heightFieldThis;
    Aabb_1414e6090 intersectAabb;
    intersectAabb.setIntersection(heightField->m_aabb, query->m_aabb);
    if (intersectAabb.isEmpty()) {
        if (nmpInOut != nullptr) {
            // No overlap: shrink the caller's search box so that a repeat
            // query of it cannot hit the shape either.
            query->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(heightField->m_aabb, *nmpInOut);
        }
        return;
    }

    Aabb_1414e6090 intAabb;
    intAabb.m_min.setMul(heightField->m_floatToIntScale, intersectAabb.m_min);
    intAabb.m_max.setMul(heightField->m_floatToIntScale, intersectAabb.m_max);
    if (nmpInOut != nullptr) {
        Aabb_1414e6090 nmp;
        nmp.m_min.setMul(heightField->m_floatToIntScale, nmpInOut->m_min);
        nmp.m_max.setMul(heightField->m_floatToIntScale, nmpInOut->m_max);
        FUN_1414f3c00(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, &nmp);
        nmpInOut->m_min.setMul(heightField->m_intToFloatScale, nmp.m_min);
        nmpInOut->m_max.setMul(heightField->m_intToFloatScale, nmp.m_max);
    } else {
        FUN_1414f46c0(queryContext, query, queryShapeInfo, &intAabb, heightField, targetShapeInfo,
                      targetShapeFilterData, hits, nullptr);
    }
}
}   // namespace f4m_1414e6090
