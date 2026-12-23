// src/f4staging/f4blk_141990000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141996b60
namespace f4m_141996b60 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dbdb18;

void FUN_141996b60(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbdb18;
    }
}
}   // namespace f4m_141996b60

// @f4 0x141996b80
namespace f4m_141996b80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141996b80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141996b80

// @f4 0x141996b90
namespace f4m_141996b90 {
extern unsigned char DAT_142dbdb18[];

void* FUN_141996b90()
{
    return DAT_142dbdb18;
}
}   // namespace f4m_141996b90

// @f4 0x141996ba0
namespace f4m_141996ba0 {
extern uint8_t DAT_142dbd7e8;

void FUN_141996ba0(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbd7e8;
    }
}
}   // namespace f4m_141996ba0

// @f4 0x141996bc0
namespace f4m_141996bc0 {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void FUN_141996bc0(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141996bc0

// @f4 0x141996bd0
namespace f4m_141996bd0 {
extern unsigned char DAT_142dbd7e8[];

void* FUN_141996bd0()
{
    return DAT_142dbd7e8;
}
}   // namespace f4m_141996bd0

// @f4 0x141996be0
namespace f4m_141996be0 {
// A minimal reflection helper for the compound-shape tree. The finish hook is a virtual
// override: it has no work to do once the object's vtable is set up.
class hknpDynamicCompoundShapeTreeReflection {
public:
    virtual void finishLoadedObjecthknpDynamicCompoundShapeTree();
};

// src: PC_PDB_2019 0x141996be0
void hknpDynamicCompoundShapeTreeReflection::finishLoadedObjecthknpDynamicCompoundShapeTree() {}
}   // namespace f4m_141996be0

// @f4 0x141996bf0
namespace f4m_141996bf0 {
// src: PC_PDB_2019 0x140060630 (twin 0x141996bf0)

struct hkMemoryAllocator_141996bf0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_141996bf0 {
    uint64_t f[4];
};

template <typename T>
struct hkArray_141996bf0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_141996bf0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_141996bf0<Elem_141996bf0>;
}   // namespace f4m_141996bf0

// @f4 0x141996c60
namespace f4m_141996c60 {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t DAT_142dbdae8;

void FUN_141996c60(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &DAT_142dbdae8;
    }
}
}   // namespace f4m_141996c60

// @f4 0x141996c80
namespace f4m_141996c80 {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void FUN_141996c80(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace f4m_141996c80

// @f4 0x141996c90
namespace f4m_141996c90 {
extern unsigned char DAT_142dbdae8[];

void* FUN_141996c90()
{
    return DAT_142dbdae8;
}
}   // namespace f4m_141996c90

// @f4 0x141996ca0
namespace f4m_141996ca0 {
// Nothing to finish for a static compound shape tree.
// src: PC_PDB_2019 0x141996ca0
void finishLoadedObjecthknpStaticCompoundShapeTree()
{
}
}   // namespace f4m_141996ca0

// @f4 0x141996cb0
namespace f4m_141996cb0 {
// src: PC_PDB_2019 0x141996cb0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct Elem_141996cb0
{
	char m_pad[6];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141996cb0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = DAT_14382a4d0;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template hkArray<Elem_141996cb0, hkContainerHeapAllocator>::~hkArray();
}   // namespace f4m_141996cb0

// @f4 0x141996d10
namespace f4m_141996d10 {
// src: PC_PDB_2019 0x141996d10

class hkVector4f_141996d10 {
public:
    __m128 m_quad;
    hkVector4f_141996d10() {}
    hkVector4f_141996d10(const hkVector4f_141996d10& o) : m_quad(o.m_quad) {}
    hkVector4f_141996d10& operator=(const hkVector4f_141996d10& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_141996d10 {
public:
    __m128 m_real;
    hkSimdFloat32_141996d10() {}
    hkSimdFloat32_141996d10(const hkSimdFloat32_141996d10& o) : m_real(o.m_real) {}
    hkSimdFloat32_141996d10& operator=(const hkSimdFloat32_141996d10& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_141996d10 {
public:
    hkVector4f_141996d10 m_col0;
    hkVector4f_141996d10 m_col1;
    hkVector4f_141996d10 m_col2;
};

class hkTransformf_141996d10 {
public:
    hkMatrix3f_141996d10 m_rotation;
    hkVector4f_141996d10 m_translation;

    void setInverse(const hkTransformf_141996d10& t) {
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

struct hknpQueryFilterData_141996d10 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_141996d10 {
    void* m_filter;
    hknpQueryFilterData_141996d10 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_141996d10;
class hknpBody_141996d10;
class hknpTriangleShape_141996d10;

struct hknpClosestPointsQuery_141996d10 : public hknpCollisionQuery_141996d10 {
    const hknpShape_141996d10* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_141996d10* m_body;
};

struct hknpShapeQueryInfo_141996d10 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_141996d10 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_141996d10* m_queryTriangle;
    hknpTriangleShape_141996d10* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_141996d10 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_141996d10 m_earlyOutThreshold;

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

extern "C" void FUN_141995b90(
    hknpCollisionQueryContext_141996d10* queryContext,
    const hknpClosestPointsQuery_141996d10& query,
    const hknpShapeQueryInfo_141996d10& queryShapeInfo,
    const hknpShape_141996d10* targetShape,
    const hknpQueryFilterData_141996d10& targetShapeFilterData,
    const hknpShapeQueryInfo_141996d10& targetShapeInfo,
    const hkTransformf_141996d10& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_141996d10(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_141996d10(
    hknpCollisionQueryContext_141996d10* queryContext,
    const hknpClosestPointsQuery_141996d10& query,
    const hknpShapeQueryInfo_141996d10& queryShapeInfo,
    const hknpShape_141996d10* targetShape,
    const hknpQueryFilterData_141996d10& targetShapeFilterData,
    const hknpShapeQueryInfo_141996d10& targetShapeInfo,
    const hkTransformf_141996d10& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_141996d10 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_141996d10 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_141996d10* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_141995b90(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_141996d10(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_141996d10
