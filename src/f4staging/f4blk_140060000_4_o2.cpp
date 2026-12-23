// src/f4staging/f4blk_140060000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x140064000
namespace f4m_140064000 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_140063ce0(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void FUN_140066fa0();  // grows the table
    void FUN_140064000(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140064000(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_140063ce0(entries, hash, key, value, flag))
        FUN_140066fa0();
}
}   // namespace f4m_140064000

// @f4 0x140064090
namespace f4m_140064090 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds; the caller's out flag is passed on to each attempt.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

class TableValue;  // the value type, passed through by reference only

// A BSTScatterTable keyed by 64-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry;

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag.
    bool FUN_140063eb0(Entry* table, uint32_t hash, const uint64_t& key, const TableValue& value, bool& flag);
    void FUN_1400670b0();  // grows the table
    void FUN_140064090(const uint64_t& key, const TableValue& value, bool& flag);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::FUN_140064090(const uint64_t& key, const TableValue& value, bool& flag)
{
    uint32_t hash = HashKey(key);
    while (!FUN_140063eb0(entries, hash, key, value, flag))
        FUN_1400670b0();
}
}   // namespace f4m_140064090

// @f4 0x140064210
namespace f4m_140064210 {
// src: PC_PDB_2019 0x140064210

class hkVector4f_140064210 {
public:
    __m128 m_quad;
    hkVector4f_140064210() {}
    hkVector4f_140064210(const hkVector4f_140064210& o) : m_quad(o.m_quad) {}
    hkVector4f_140064210& operator=(const hkVector4f_140064210& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_140064210 {
public:
    __m128 m_real;
    hkSimdFloat32_140064210() {}
    hkSimdFloat32_140064210(const hkSimdFloat32_140064210& o) : m_real(o.m_real) {}
    hkSimdFloat32_140064210& operator=(const hkSimdFloat32_140064210& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_140064210 {
public:
    hkVector4f_140064210 m_col0;
    hkVector4f_140064210 m_col1;
    hkVector4f_140064210 m_col2;
};

class hkTransformf_140064210 {
public:
    hkMatrix3f_140064210 m_rotation;
    hkVector4f_140064210 m_translation;

    void setInverse(const hkTransformf_140064210& t) {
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

struct hknpQueryFilterData_140064210 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_140064210 {
    void* m_filter;
    hknpQueryFilterData_140064210 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_140064210;
class hknpBody_140064210;
class hknpTriangleShape_140064210;

struct hknpClosestPointsQuery_140064210 : public hknpCollisionQuery_140064210 {
    const hknpShape_140064210* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_140064210* m_body;
};

struct hknpShapeQueryInfo_140064210 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_140064210 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_140064210* m_queryTriangle;
    hknpTriangleShape_140064210* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_140064210 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_140064210 m_earlyOutThreshold;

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

extern "C" void FUN_140061c00(
    hknpCollisionQueryContext_140064210* queryContext,
    const hknpClosestPointsQuery_140064210& query,
    const hknpShapeQueryInfo_140064210& queryShapeInfo,
    const hknpShape_140064210* targetShape,
    const hknpQueryFilterData_140064210& targetShapeFilterData,
    const hknpShapeQueryInfo_140064210& targetShapeInfo,
    const hkTransformf_140064210& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_140064210(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_140064210(
    hknpCollisionQueryContext_140064210* queryContext,
    const hknpClosestPointsQuery_140064210& query,
    const hknpShapeQueryInfo_140064210& queryShapeInfo,
    const hknpShape_140064210* targetShape,
    const hknpQueryFilterData_140064210& targetShapeFilterData,
    const hknpShapeQueryInfo_140064210& targetShapeInfo,
    const hkTransformf_140064210& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_140064210 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_140064210 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_140064210* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_140061c00(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_140064210(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_140064210

// @f4 0x140064450
namespace f4m_140064450 {
// src: PC_PDB_2019 0x140064450

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
T* hkAllocateStack(int n, const char* what);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_cur;                     // 0x18
	char* m_end;                     // 0x20

protected:
	void* allocateFromNewSlab(int numBytes);

	friend hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int DAT_145b02960;

template <typename T>
T* hkAllocateStack(int n, const char* what)
{
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
	int size = (n * sizeof(T) + 127) & ~127;
	char* p = allocator->m_cur;
	char* end = p + size;
	if (size <= allocator->m_slabSize && end <= allocator->m_end)
	{
		allocator->m_cur = end;
		return (T*)p;
	}
	return (T*)allocator->allocateFromNewSlab(size);
}

template hkcdVertex* hkAllocateStack<hkcdVertex>(int n, const char* what);
}   // namespace f4m_140064450

// @f4 0x1400644a0
namespace f4m_1400644a0 {
// src: PC_PDB_2019 0x1400644a0

class hkMemoryAllocator
{
public:
	virtual void* blockAlloc(int numBytes) = 0;
	virtual void blockFree(void* p, int numBytes) = 0;
};

class hkcdVertex;

template <typename T>
void hkDeallocateStack(T* ptr, int n);

class hkLifoAllocator : public hkMemoryAllocator
{
public:
	hkMemoryAllocator* m_allocator;  // 0x08
	int m_slabSize;                  // 0x10
	int m_unknown14;                 // 0x14
	char* m_top;                     // 0x18
	char* m_end;                     // 0x20
	char* m_first;                   // 0x28

protected:
	void slowBlockFree(void* p, int numBytes);

	friend void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
};

class hkVector4f
{
public:
	float m_quad[4];
};

class hkcdVertex : public hkVector4f
{
};

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" int DAT_145b02960;

template <typename T>
void hkDeallocateStack(T* ptr, int n)
{
	int size = (n * sizeof(T) + 127) & ~127;
	hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(DAT_145b02960);
	int alignedSize = (size + 15) & ~15;
	if (size <= allocator->m_slabSize)
	{
		if ((char*)ptr + alignedSize == allocator->m_top && allocator->m_first != (char*)ptr)
		{
			allocator->m_top = (char*)ptr;
			return;
		}
	}
	allocator->slowBlockFree(ptr, alignedSize);
}

template void hkDeallocateStack<hkcdVertex>(hkcdVertex* ptr, int n);
}   // namespace f4m_1400644a0

// @f4 0x140064760
namespace f4m_140064760 {
extern void FUN_141b13830(void);
extern uint64_t FUN_141b138a0(uint64_t, uint64_t);

int64_t FUN_140064760(int64_t argument1)
{
  int64_t value1;

  FUN_141b13830();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = FUN_141b138a0((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064760

// @f4 0x1400647b0
namespace f4m_1400647b0 {
extern void FUN_141b13830(void);
extern uint64_t FUN_141b138a0(uint64_t, uint64_t);

int64_t FUN_1400647b0(int64_t argument1)
{
  int64_t value1;

  FUN_141b13830();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = FUN_141b138a0((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_1400647b0

// @f4 0x140064800
namespace f4m_140064800 {
extern void FUN_141b13830(void);
extern uint64_t FUN_141b138a0(uint64_t, uint64_t);

int64_t FUN_140064800(int64_t argument1)
{
  int64_t value1;

  FUN_141b13830();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = FUN_141b138a0((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064800

// @f4 0x140064940
namespace f4m_140064940 {
extern void FUN_141b13830(void);
extern uint64_t FUN_141b138a0(uint64_t, uint64_t);

int64_t FUN_140064940(int64_t argument1)
{
  int64_t value1;

  FUN_141b13830();
  *(uint32_t *)(argument1 + 0xc) = 6;
  *(uint32_t *)(argument1 + 8) = 0;
  *(uint64_t *)(argument1 + 0x10) = 0;
  *(uint64_t *)(argument1 + 0x18) = 0;
  value1 = FUN_141b138a0((uint64_t)(argument1), (uint64_t)(0x80));
  *(uint32_t *)(value1 + 0x68) = 0;
  *(uint64_t *)(value1 + 0x30) = 0;
  *(int64_t *)(argument1 + 0x10) = value1;
  return argument1;
}
}   // namespace f4m_140064940

// @f4 0x140064d40
namespace f4m_140064d40 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x60];
    void* m60; // +0x60
};

extern __declspec(thread) unsigned char DAT_146a8d539;
void FUN_141d6d890(void*, Object2*, int);
void FUN_141d6d8d0(void*, Object2*, int);

Object* FUN_140064d40(Object* apArg1, Object2* apArg2, int apArg3)
{
    apArg1->m8 = apArg3;
    if (DAT_146a8d539 == 0)
    {
        void* value;
        if (apArg2 != 0)
        {
            value = apArg2->m60;
        }
        else
        {
            value = 0;
        }
        apArg1->m0 = value;
        if (value == 0)
        {
            return apArg1;
        }
        if (apArg3 == 0)
        {
            FUN_141d6d8d0(value, apArg2, apArg3);
            return apArg1;
        }
        FUN_141d6d890(value, apArg2, apArg3);
        return apArg1;
    }
    apArg1->m8 = 2;
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_140064d40
