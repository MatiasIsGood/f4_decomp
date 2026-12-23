// src/f4staging/f4blk_141520000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x141521040
namespace f4m_141521040 {
struct DispatchField
{
    uint8_t unknown000[0x12];
    uint8_t unknown012;
};

struct DispatchSource
{
    uint8_t unknown000[0x20];
    DispatchField* unknown020;
};

void FUN_141521c70(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);
void FUN_141520d00(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data);

void FUN_141521040(void* object, DispatchSource* source, void* count, DispatchField* context, uint64_t value, uint64_t index, uint64_t flags, uint8_t mode, uint64_t data)
{
    if (source->unknown020->unknown012 > context->unknown012)
        FUN_141521c70(object, source, count, context, value, index, flags, mode, data);
    else
        FUN_141520d00(object, source, count, context, value, index, flags, mode, data);
}
}   // namespace f4m_141521040

// @f4 0x141521c70
namespace f4m_141521c70 {
// src: PC_PDB_2019 0x141521c70

class hkVector4f_141521c70 {
public:
    __m128 m_quad;
    hkVector4f_141521c70() {}
    hkVector4f_141521c70(const hkVector4f_141521c70& o) : m_quad(o.m_quad) {}
    hkVector4f_141521c70& operator=(const hkVector4f_141521c70& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_141521c70 {
public:
    __m128 m_real;
    hkSimdFloat32_141521c70() {}
    hkSimdFloat32_141521c70(const hkSimdFloat32_141521c70& o) : m_real(o.m_real) {}
    hkSimdFloat32_141521c70& operator=(const hkSimdFloat32_141521c70& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_141521c70 {
public:
    hkVector4f_141521c70 m_col0;
    hkVector4f_141521c70 m_col1;
    hkVector4f_141521c70 m_col2;
};

class hkTransformf_141521c70 {
public:
    hkMatrix3f_141521c70 m_rotation;
    hkVector4f_141521c70 m_translation;

    void setInverse(const hkTransformf_141521c70& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_141521c70 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_141521c70 {
    void* m_filter;
    hknpQueryFilterData_141521c70 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_141521c70;
class hknpBody_141521c70;
class hknpTriangleShape_141521c70;

struct hknpClosestPointsQuery_141521c70 : public hknpCollisionQuery_141521c70 {
    const hknpShape_141521c70* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_141521c70* m_body;
};

struct hknpShapeQueryInfo_141521c70 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_141521c70 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_141521c70* m_queryTriangle;
    hknpTriangleShape_141521c70* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_141521c70 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_141521c70 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void FUN_141520d00(
    hknpCollisionQueryContext_141521c70* queryContext,
    const hknpClosestPointsQuery_141521c70& query,
    const hknpShapeQueryInfo_141521c70& queryShapeInfo,
    const hknpShape_141521c70* targetShape,
    const hknpQueryFilterData_141521c70& targetShapeFilterData,
    const hknpShapeQueryInfo_141521c70& targetShapeInfo,
    const hkTransformf_141521c70& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_141521c70(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_141521c70(
    hknpCollisionQueryContext_141521c70* queryContext,
    const hknpClosestPointsQuery_141521c70& query,
    const hknpShapeQueryInfo_141521c70& queryShapeInfo,
    const hknpShape_141521c70* targetShape,
    const hknpQueryFilterData_141521c70& targetShapeFilterData,
    const hknpShapeQueryInfo_141521c70& targetShapeInfo,
    const hkTransformf_141521c70& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_141521c70 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_141521c70 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_141521c70* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141520d00(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_141521c70(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_141521c70

// @f4 0x141521ec0
namespace f4m_141521ec0 {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator DAT_14382a4d0;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void FUN_141521ec0(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &DAT_14382a4d0;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_141521ec0

// @f4 0x141521f30
namespace f4m_141521f30 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142dbd660[];  // "TtQueryAabb"
extern unsigned DAT_145b02f18;

struct hknpCollisionQueryContext;
struct hknpAabbQuery;
struct hknpQueryFilterData;
class hknpCollisionQueryCollector;
struct hkAabb;

// src: PDB 1.10.155, Havok vector layout
struct hkVector4f
{
    hkVector4f() {}
    hkVector4f(const hkVector4f& other) { m_quad = other.m_quad; }
    __m128 m_quad;
};

extern "C" const hkVector4f DAT_142c5b760;

// src: PDB 1.10.155
struct hknpShapeKeyPath
{
    unsigned int m_key;
    unsigned int m_size;
};

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
    const void* m_body;
    const void* m_rootShape;
    const void* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const void* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    unsigned int m_shapeIsScaled;
    unsigned int m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

// src: PDB 1.10.155 (hknpShape's virtual table)
class hknpShape
{
public:
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void v14() = 0;
    virtual void v15() = 0;
    virtual void v16() = 0;
    virtual void v17() = 0;
    virtual void v18() = 0;
    virtual void v19() = 0;
    virtual void v20() = 0;
    virtual void v21() = 0;
    virtual void v22() = 0;
    virtual void v23() = 0;
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& filterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector,
        const hkAabb* aabb) const = 0;
};

struct hknpShapeQueryInterface
{
    static void queryAabb(hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query,
        const hknpShape& targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector);
};

void hknpShapeQueryInterface::queryAabb(hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query,
    const hknpShape& targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector)  // src: PC_PDB_2019 0x141521f30
{
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(DAT_145b02f18);
    unsigned __int64 cursor = pValue[1];
    hknpShapeQueryInfo queryShapeInfo;

    // Mark the start of the query on the thread's monitor stream.
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142dbd660;
        uint32_t timeLow = (uint32_t)__rdtsc();
        *(uint32_t*)(cursor + 8) = timeLow;
        pValue[1] = cursor + 16;
    }

    queryShapeInfo.m_shapeKeyPath.m_size = 0;
    queryShapeInfo.m_parentShape = nullptr;
    queryShapeInfo.m_body = nullptr;
    queryShapeInfo.m_rootShape = nullptr;
    queryShapeInfo.m_shapeToWorld = nullptr;
    queryShapeInfo.m_shapeKeyMask = nullptr;

    _mm_store_ps((float*)&queryShapeInfo.m_shapeScale.m_quad, DAT_142c5b760.m_quad);
    queryShapeInfo.m_shapeIsScaled = 0;
    queryShapeInfo.m_shapeScaleOffset.m_quad = _mm_setzero_ps();
    queryShapeInfo.m_shapeScaleMode = 0;
    queryShapeInfo.m_shapeConvexRadius = 0.0f;
    queryShapeInfo.m_shapeKeyPath.m_key = 0xFFFFFFFF;

    targetShape.queryAabbImpl(queryContext, query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector, nullptr);

    // Mark the end of the query.
    unsigned __int64 cursorEnd = pValue[1];
    if (cursorEnd < pValue[3])
    {
        *(unsigned __int64*)cursorEnd = (unsigned __int64)DAT_142c630d0;
        *(unsigned int*)(cursorEnd + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursorEnd + 16;
    }
}
}   // namespace f4m_141521f30
