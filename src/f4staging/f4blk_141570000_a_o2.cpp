// src/f4staging/f4blk_141570000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14157a7e0
namespace f4m_14157a7e0 {
// FUN_14157a7e0: sends a pair of messages to the sender's target through its virtual at +0x28 (kind 2): one built from
// the sender's own key and extra value with the given data, the other from the given key, data and extra value; the
// flag goes over inverted. True when there is no target or the target accepts. The sender, the target and the message
// parts are private stand-ins; fields that are only copied are named by their offsets.

struct MessageKey
{
    uint16_t unknown00;
    uint32_t unknown04;
    uint64_t unknown08;
};

struct MessageData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint32_t unknown18;
};

struct Message
{
    Message(const MessageKey& key, const MessageData& data, void* extra)
        : key00(key.unknown00), key04(key.unknown04), key08(key.unknown08),
          data00(data.unknown00), data08(data.unknown08), data10(data.unknown10), data18(data.unknown18), extra(extra)
    {
    }

    uint16_t key00;
    uint32_t key04;
    uint64_t key08;
    uint64_t data00;
    uint64_t data08;
    uint64_t data10;
    uint32_t data18;
    void* extra;
};

class Target
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual bool unknown028(int kind, bool flag, Message* first, Message* second);
};

struct Sender
{
    bool FUN_14157a7e0(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag);

    Target* target;
    MessageKey key;
    uint8_t unknown018[0x8];
    void* extra;
};

bool Sender::FUN_14157a7e0(const MessageData& data, void* otherExtra, const MessageKey& otherKey, const MessageData& otherData, bool flag)
{
    if (target)
    {
        Message first(key, data, extra);
        Message second(otherKey, otherData, otherExtra);
        if (!target->unknown028(2, !flag, &first, &second))
            return false;
    }
    return true;
}
}   // namespace f4m_14157a7e0

// @f4 0x14157a8c0
namespace f4m_14157a8c0 {
class hknpBody;
class hknpShape;

// src: PC_PDB_2019
struct hknpQueryFilterData
{
    uint16_t m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

// src: PC_PDB_2019
struct hknpCollisionQueryType
{
    enum Enum
    {
        // src: reasoned name
        QUERY_AABB = 4
    };
};

// src: PC_PDB_2019
class hknpCollisionFilter
{
public:
    // src: PC_PDB_2019
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        uint32_t m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

// The body and shape-key path of one side of a query.  src: reasoned name
struct ShapeQueryPath
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    uint32_t m_shapeKey;
};

struct Unk14157a8c0
{
    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint64_t unk18;
    const hknpShape* m_shape;

    bool FUN_14157a8c0(const ShapeQueryPath& pathA, const hknpShape* shapeB, const hknpQueryFilterData& filterDataB,
                       const ShapeQueryPath& pathB, bool shapeIsA) const;
};

bool Unk14157a8c0::FUN_14157a8c0(const ShapeQueryPath& pathA, const hknpShape* shapeB,
                                 const hknpQueryFilterData& filterDataB, const ShapeQueryPath& pathB,
                                 bool shapeIsA) const
{
    if (m_filter) {
        hknpCollisionFilter::FilterInput inputA;
        inputA.m_filterData.m_materialId = m_filterData.m_materialId;
        inputA.m_filterData.m_collisionFilterInfo = m_filterData.m_collisionFilterInfo;
        inputA.m_filterData.m_userData = m_filterData.m_userData;
        inputA.m_body = pathA.m_body;
        inputA.m_rootShape = pathA.m_rootShape;
        inputA.m_parentShape = pathA.m_parentShape;
        inputA.m_shapeKey = pathA.m_shapeKey;
        inputA.m_shape = m_shape;

        hknpCollisionFilter::FilterInput inputB;
        inputB.m_filterData.m_materialId = filterDataB.m_materialId;
        inputB.m_filterData.m_collisionFilterInfo = filterDataB.m_collisionFilterInfo;
        inputB.m_filterData.m_userData = filterDataB.m_userData;
        inputB.m_body = pathB.m_body;
        inputB.m_rootShape = pathB.m_rootShape;
        inputB.m_parentShape = pathB.m_parentShape;
        inputB.m_shapeKey = pathB.m_shapeKey;
        inputB.m_shape = shapeB;

        if (!m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, !shapeIsA, inputA, inputB)) {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_14157a8c0

// @f4 0x14157a9a0
namespace f4m_14157a9a0 {
// src: PC_PDB_2019 0x14157a9a0

class hkVector4f_14157a9a0 {
public:
    __m128 m_quad;
    hkVector4f_14157a9a0() {}
    hkVector4f_14157a9a0(const hkVector4f_14157a9a0& o) : m_quad(o.m_quad) {}
    hkVector4f_14157a9a0& operator=(const hkVector4f_14157a9a0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_14157a9a0 {
public:
    __m128 m_real;
    hkSimdFloat32_14157a9a0() {}
    hkSimdFloat32_14157a9a0(const hkSimdFloat32_14157a9a0& o) : m_real(o.m_real) {}
    hkSimdFloat32_14157a9a0& operator=(const hkSimdFloat32_14157a9a0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_14157a9a0 {
public:
    hkVector4f_14157a9a0 m_col0;
    hkVector4f_14157a9a0 m_col1;
    hkVector4f_14157a9a0 m_col2;
};

class hkTransformf_14157a9a0 {
public:
    hkMatrix3f_14157a9a0 m_rotation;
    hkVector4f_14157a9a0 m_translation;

    void setInverse(const hkTransformf_14157a9a0& t) {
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

struct hknpQueryFilterData_14157a9a0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_14157a9a0 {
    void* m_filter;
    hknpQueryFilterData_14157a9a0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_14157a9a0;
class hknpBody_14157a9a0;
class hknpTriangleShape_14157a9a0;

struct hknpClosestPointsQuery_14157a9a0 : public hknpCollisionQuery_14157a9a0 {
    const hknpShape_14157a9a0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_14157a9a0* m_body;
};

struct hknpShapeQueryInfo_14157a9a0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_14157a9a0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_14157a9a0* m_queryTriangle;
    hknpTriangleShape_14157a9a0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_14157a9a0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_14157a9a0 m_earlyOutThreshold;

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

extern "C" void FUN_141579870(
    hknpCollisionQueryContext_14157a9a0* queryContext,
    const hknpClosestPointsQuery_14157a9a0& query,
    const hknpShapeQueryInfo_14157a9a0& queryShapeInfo,
    const hknpShape_14157a9a0* targetShape,
    const hknpQueryFilterData_14157a9a0& targetShapeFilterData,
    const hknpShapeQueryInfo_14157a9a0& targetShapeInfo,
    const hkTransformf_14157a9a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_14157a9a0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_14157a9a0(
    hknpCollisionQueryContext_14157a9a0* queryContext,
    const hknpClosestPointsQuery_14157a9a0& query,
    const hknpShapeQueryInfo_14157a9a0& queryShapeInfo,
    const hknpShape_14157a9a0* targetShape,
    const hknpQueryFilterData_14157a9a0& targetShapeFilterData,
    const hknpShapeQueryInfo_14157a9a0& targetShapeInfo,
    const hkTransformf_14157a9a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_14157a9a0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_14157a9a0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_14157a9a0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141579870(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_14157a9a0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_14157a9a0

// @f4 0x14157ab20
namespace f4m_14157ab20 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId(const hknpMaterialId& other) : m_value(other.m_value) {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
};

struct hknpShapeQueryInfo
{
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const void* m_shapeKeyMask;
    float m_shapeConvexRadius;
    hkUint32 m_shapeIsScaled;
    hkUint32 m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    const hknpShape* m_shape;
    float m_maxDistance;
    const hknpBody* m_body;
};

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[1];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

namespace
{
// src: PC_PDB_2019 0x14157ab20
void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_14157ab20

// @f4 0x14157acc0
namespace f4m_14157acc0 {
void FUN_14157acc0(int64_t a1,int64_t *a2,int64_t *a3,uint64_t *a4, int64_t *a5,uint16_t *a6,uint64_t *a7,uint64_t a8, char a9,uint64_t a10,uint64_t a11)
{
    int v1;
    int64_t *v2;
    char v3;
    int v4;
    uint64_t v5;
    struct { uint16_t f0 [2]; uint32_t f1; uint64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t *f7; } m_s98;
    struct { uint16_t f0 [2]; uint32_t f1; int64_t f2; uint64_t f3; uint64_t f4; uint64_t f5; uint32_t f6; int64_t f7; } m_s60;

    v2 = (int64_t *)*a3;
    if (v2 != (int64_t *)0x0) {
        m_s60.f0[0] = (uint16_t)a3[1];
        m_s60.f1 = *(uint32_t *)((int64_t)a3 + 0xc);
        m_s60.f2 = a3[2];
        m_s60.f3 = *a4;
        m_s60.f4 = a4[1];
        m_s60.f5 = a4[2];
        m_s60.f6 = *(uint32_t *)(a4 + 3);
        m_s60.f7 = a3[4];
        m_s98.f0[0] = *a6;
        m_s98.f1 = *(uint32_t *)(a6 + 2);
        m_s98.f2 = *(uint64_t *)(a6 + 4);
        m_s98.f3 = *a7;
        m_s98.f4 = a7[1];
        m_s98.f5 = a7[2];
        m_s98.f6 = *(uint32_t *)(a7 + 3);
        m_s98.f7 = a5;
        v3 = (*(char (**)(int64_t *, uint64_t, bool, uint16_t *, uint16_t *))(*v2 + 0x28))(v2,2,a9 == '\0',m_s60.f0,m_s98.f0);
        if (v3 == '\0') {
            return;
        }
    }
    v5 = (*(uint64_t (**)(int64_t *))(*(int64_t *)a3[4] + 0x20))((int64_t *)a3[4]);
    v1 = *(int *)(*a2 + (int64_t)(int)v5 * 4);
    v4 = (*(int (**)(int64_t *))(*a5 + 0x20))(a5);
    (*(void (**)(int64_t *, int64_t *, uint64_t *, int64_t *, uint16_t *, uint64_t *, uint64_t, char, uint64_t, uint64_t))(a1 + ((int64_t)*(int *)(*a2 + (int64_t)v4 * 4) + (int64_t)v1 * 0xb) * 8))(a2,a3,a4,a5,a6,a7,a8,a9,a10,a11);
    return;
}
}   // namespace f4m_14157acc0

// @f4 0x14157aee0
namespace f4m_14157aee0 {
extern "C" __declspec(align(16)) const float DAT_142db9da0[4];
extern "C" const __m128 DAT_142db9db0;
extern "C" const __m128 DAT_142db9dc0;
extern "C" __declspec(align(16)) const float DAT_142db9dd0[4];
extern "C" const __m128 DAT_142db9de0;
extern "C" const __m128 DAT_142db9df0;
extern "C" const __m128 DAT_142db9e00;
extern "C" const __m128 DAT_142db9e40;
extern "C" const __m128 DAT_142db9e50;
extern "C" const __m128 DAT_142db9e60;
extern "C" const __m128 DAT_142db9e70;
extern "C" const __m128 DAT_142db9e80;
extern "C" __declspec(align(16)) const float DAT_142db9eb0[4];
extern "C" const __m128i DAT_142db9ec0;

namespace hkMath {

// src: PC_PDB_2019 0x14157aee0
__m128 quadCos_14157aee0(const __m128& inX) {
    __m128 x = _mm_andnot_ps(DAT_142db9e00, inX);
    __m128 y = _mm_mul_ps(x, DAT_142db9e40);

    __m128i one = DAT_142db9ec0;
    __m128i two = _mm_add_epi32(one, one);
    __m128i four = _mm_add_epi32(two, two);

    __m128i emm2 = _mm_cvttps_epi32(y);
    emm2 = _mm_add_epi32(emm2, one);
    emm2 = _mm_andnot_si128(one, emm2);
    y = _mm_cvtepi32_ps(emm2);

    emm2 = _mm_sub_epi32(emm2, two);

    __m128i emm0 = _mm_andnot_si128(emm2, four);
    emm0 = _mm_slli_epi32(emm0, 29);

    emm2 = _mm_and_si128(emm2, two);
    emm2 = _mm_cmpeq_epi32(emm2, _mm_setzero_si128());

    __m128 sign_bit = _mm_castsi128_ps(emm0);
    __m128 poly_mask = _mm_castsi128_ps(emm2);

    __m128 xmm1 = _mm_mul_ps(y, DAT_142db9e50);
    __m128 xmm2 = _mm_mul_ps(y, DAT_142db9e60);
    __m128 xmm3 = _mm_mul_ps(y, DAT_142db9e70);
    x = _mm_add_ps(x, xmm1);
    x = _mm_add_ps(x, xmm2);
    x = _mm_add_ps(x, xmm3);

    __m128 z = _mm_mul_ps(x, x);
    __m128 y1 = _mm_load_ps(DAT_142db9dd0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9de0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_add_ps(y1, DAT_142db9df0);
    y1 = _mm_mul_ps(y1, z);
    y1 = _mm_mul_ps(y1, z);
    __m128 tmp = _mm_mul_ps(_mm_load_ps(DAT_142db9eb0), z);
    y1 = _mm_sub_ps(y1, tmp);
    y1 = _mm_add_ps(y1, DAT_142db9e80);

    __m128 y2 = _mm_load_ps(DAT_142db9da0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9db0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_add_ps(y2, DAT_142db9dc0);
    y2 = _mm_mul_ps(y2, z);
    y2 = _mm_mul_ps(y2, x);
    y2 = _mm_add_ps(y2, x);

    xmm3 = poly_mask;
    y2 = _mm_and_ps(xmm3, y2);
    y1 = _mm_andnot_ps(xmm3, y1);
    y1 = _mm_or_ps(y2, y1);

    y1 = _mm_min_ps(y1, DAT_142db9e80);
    y1 = _mm_xor_ps(y1, sign_bit);
    return y1;
}

}  // namespace hkMath
}   // namespace f4m_14157aee0
