// src/f4staging/f4blk_1417b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <cstdint>
#include <stdint.h>
#include <intrin.h>

// @f4 0x1417be4a0
namespace f4m_1417be4a0 {
// src: PC_PDB_2019 0x1417be4a0

class hkVector4f_1417be4a0 {
public:
    __m128 m_quad;
    hkVector4f_1417be4a0() {}
    hkVector4f_1417be4a0(const hkVector4f_1417be4a0& o) : m_quad(o.m_quad) {}
    hkVector4f_1417be4a0& operator=(const hkVector4f_1417be4a0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1417be4a0 {
public:
    __m128 m_real;
    hkSimdFloat32_1417be4a0() {}
    hkSimdFloat32_1417be4a0(const hkSimdFloat32_1417be4a0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1417be4a0& operator=(const hkSimdFloat32_1417be4a0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1417be4a0 {
public:
    hkVector4f_1417be4a0 m_col0;
    hkVector4f_1417be4a0 m_col1;
    hkVector4f_1417be4a0 m_col2;
};

class hkTransformf_1417be4a0 {
public:
    hkMatrix3f_1417be4a0 m_rotation;
    hkVector4f_1417be4a0 m_translation;

    void setInverse(const hkTransformf_1417be4a0& t) {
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

struct hknpQueryFilterData_1417be4a0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1417be4a0 {
    void* m_filter;
    hknpQueryFilterData_1417be4a0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1417be4a0;
class hknpBody_1417be4a0;
class hknpTriangleShape_1417be4a0;

struct hknpClosestPointsQuery_1417be4a0 : public hknpCollisionQuery_1417be4a0 {
    const hknpShape_1417be4a0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1417be4a0* m_body;
};

struct hknpShapeQueryInfo_1417be4a0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1417be4a0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1417be4a0* m_queryTriangle;
    hknpTriangleShape_1417be4a0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1417be4a0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1417be4a0 m_earlyOutThreshold;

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

extern "C" void FUN_1417bcdb0(
    hknpCollisionQueryContext_1417be4a0* queryContext,
    const hknpClosestPointsQuery_1417be4a0& query,
    const hknpShapeQueryInfo_1417be4a0& queryShapeInfo,
    const hknpShape_1417be4a0* targetShape,
    const hknpQueryFilterData_1417be4a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417be4a0& targetShapeInfo,
    const hkTransformf_1417be4a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1417be4a0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_1417be4a0(
    hknpCollisionQueryContext_1417be4a0* queryContext,
    const hknpClosestPointsQuery_1417be4a0& query,
    const hknpShapeQueryInfo_1417be4a0& queryShapeInfo,
    const hknpShape_1417be4a0* targetShape,
    const hknpQueryFilterData_1417be4a0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417be4a0& targetShapeInfo,
    const hkTransformf_1417be4a0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1417be4a0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1417be4a0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1417be4a0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_1417bcdb0(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1417be4a0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1417be4a0

// @f4 0x1417be6c0
namespace f4m_1417be6c0 {
class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* bufAlloc(int& reqNumBytesInOut);
};

extern hkMemoryAllocator DAT_14382a4c8;  // hkContainerTempAllocator::s_alloc

inline hkMemoryAllocator& getAllocator_1417be6c0()
{
    return DAT_14382a4c8;
}

struct Element_1417be6c0 {
    char bytes[0x10];
};

struct Array_1417be6c0 {
    Element_1417be6c0* m_data;   // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0c
};

// src: PC_PDB_2019 0x1417be6c0 (hkArray<hkVector4f,hkContainerTempAllocator>::hkArray<hkVector4f,hkContainerTempAllocator>)
// An array of n elements: a buffer from the container allocator (its capacity is what the allocator gave), or empty for 0.
Array_1417be6c0* FUN_1417be6c0(Array_1417be6c0* array, int n)
{
    array->m_data = 0;
    array->m_size = 0;
    array->m_capacityAndFlags = 0x80000000;
    int size = n;
    Element_1417be6c0* data = 0;
    if (n) {
        int numBytes = n * (int)sizeof(Element_1417be6c0);
        data = (Element_1417be6c0*)getAllocator_1417be6c0().bufAlloc(numBytes);
        n = numBytes / (int)sizeof(Element_1417be6c0);
    }
    array->m_size = size;
    array->m_data = data;
    array->m_capacityAndFlags = n ? n : 0x80000000;
    return array;
}
}   // namespace f4m_1417be6c0

// @f4 0x1417be780
namespace f4m_1417be780 {
class hkVector4f
{
public:
	float v[4];
};

class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator DAT_14382a4c8;  // container temp allocator

struct hkContainerTempAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
	void clear() { m_size = 0; }
	void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, getCapacity() * sizeof(T));
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}
	~hkArray();

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1417be780
template <>
hkArray<hkVector4f, hkContainerTempAllocator>::~hkArray()
{
	clear();
	releaseMemory();
}
}   // namespace f4m_1417be780

// @f4 0x1417be7e0
namespace f4m_1417be7e0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417be7e0)

struct hkMemoryAllocator_1417be7e0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417be7e0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417be7e0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417be7e0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417be7e0<Elem_1417be7e0>;
}   // namespace f4m_1417be7e0

// @f4 0x1417be850
namespace f4m_1417be850 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417be850(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be850

// @f4 0x1417be880
namespace f4m_1417be880 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417be880(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be880

// @f4 0x1417be8b0
namespace f4m_1417be8b0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417be8b0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be8b0

// @f4 0x1417be8e0
namespace f4m_1417be8e0 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417be8e0(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be8e0

// @f4 0x1417be910
namespace f4m_1417be910 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t DAT_145b02960;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void FUN_1417be910(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(DAT_145b02960));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_1417be910

// @f4 0x1417be9a0
namespace f4m_1417be9a0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hkDisplayGeometry;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417be9a0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkDisplayGeometry*>::_pushBack(hkMemoryAllocator& alloc, hkDisplayGeometry* const& t);
}   // namespace f4m_1417be9a0

// @f4 0x1417be9f0
namespace f4m_1417be9f0 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

class hknpConvexShape;

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417be9f0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<const hknpConvexShape*>::_pushBack(hkMemoryAllocator& alloc, const hknpConvexShape* const& t);
}   // namespace f4m_1417be9f0

// @f4 0x1417bea40
namespace f4m_1417bea40 {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f  m_translation;
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x1417bea40
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        m_data[m_size] = t;
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkTransformf>::_pushBack(hkMemoryAllocator& alloc, const hkTransformf& t);
}   // namespace f4m_1417bea40

// @f4 0x1417beab0
namespace f4m_1417beab0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417beab0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417beab0
template <>
hkResult hkArrayBase<Elem_1417beab0>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417beab0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417beab0

// @f4 0x1417beb10
namespace f4m_1417beb10 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1417beb10 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1417beb10
template <>
void hkArrayBase<Elem_1417beb10>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1417beb10)));
    }
    m_size = n;
}
}   // namespace f4m_1417beb10

// @f4 0x1417beba0
namespace f4m_1417beba0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417beba0)

struct hkMemoryAllocator_1417beba0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417beba0 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417beba0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417beba0*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417beba0<Elem_1417beba0>;
}   // namespace f4m_1417beba0

// @f4 0x1417bec00
namespace f4m_1417bec00 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417bec00)

struct hkMemoryAllocator_1417bec00 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4c8;

struct Elem_1417bec00 {
    uint64_t f[2];
};

template <typename T>
struct hkArray_1417bec00 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417bec00*>(&DAT_14382a4c8)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417bec00<Elem_1417bec00>;
}   // namespace f4m_1417bec00

// @f4 0x1417becc0
namespace f4m_1417becc0 {
// hkArray<hkVector4f, hkContainerTempAllocator>::expandBy  (PDB 1.10.155)
// src: PDB 1.10.155

class hkMemoryAllocator
{
public:
    int m_dummy;
};

struct hkResult
{
    hkResult() : m_result(0) {}
    hkResult(const hkResult& other) : m_result(other.m_result) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int numElems, int elementSize);
};

// hkContainerTempAllocator::Allocator
extern hkMemoryAllocator DAT_14382a4c8;

class hkVector4f
{
public:
    float x;
    float y;
    float z;
    float w;
};

class hkArray
{
public:
    hkVector4f* m_data;          // +0x00
    int m_size;                  // +0x08
    int m_capacityAndFlags;      // +0x0c
};

enum { CAPACITY_MASK = 0x3fffffff };

struct hkMath
{
    template <typename T>
    static T max2(T lhs, T rhs) { return lhs < rhs ? rhs : lhs; }
};

hkVector4f* FUN_1417becc0(hkArray* array, int n)
{
    const int oldSize = array->m_size;
    const int newSize = oldSize + n;
    if ((array->m_capacityAndFlags & CAPACITY_MASK) < newSize)
    {
        const int newCapacity = hkMath::max2(newSize, (array->m_capacityAndFlags & CAPACITY_MASK) * 2);
        hkArrayUtil::_reserve(DAT_14382a4c8, &array->m_data, newCapacity, sizeof(hkVector4f));
    }
    array->m_size += n;
    return array->m_data + oldSize;
}
}   // namespace f4m_1417becc0

// @f4 0x1417bedb0
namespace f4m_1417bedb0 {
// FUN_1417bedb0: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417bedb0(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417bedb0(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417bedb0(const uint64_t& t);
}   // namespace f4m_1417bedb0

// @f4 0x1417bee10
namespace f4m_1417bee10 {
// FUN_1417bee10: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator DAT_14382a4d0;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return DAT_14382a4d0;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void FUN_1417bee10(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void FUN_1414d7200(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::FUN_1417bee10(const T& t)
{
    if (m_size == getCapacity())
        FUN_1414d7200(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::FUN_1417bee10(const uint64_t& t);
}   // namespace f4m_1417bee10

// @f4 0x1417bee70
namespace f4m_1417bee70 {
struct Object_1417bee70
{
    __m128 unk00;   
    __m128 unk10;   
    __m128 unk20;   
    __m128 unk30;   
};

struct EntryArray_1417bee70
{
    Object_1417bee70* data;   
    int32_t size;            
    uint32_t capacity;       
};

extern uint8_t DAT_14382a4d0[];
void FUN_1414d7200(void*, void*, int);

void FUN_1417bee70(EntryArray_1417bee70* array, const Object_1417bee70* entry)
{
    if (array->size == (int32_t)(array->capacity & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, array, 0x40);

    Object_1417bee70* slot = array->data + array->size;
    slot->unk00 = entry->unk00;
    slot->unk10 = entry->unk10;
    slot->unk20 = entry->unk20;
    slot->unk30 = entry->unk30;

    ++array->size;
}
}   // namespace f4m_1417bee70

// @f4 0x1417beee0
namespace f4m_1417beee0 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417beee0 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417beee0 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x1417beee0
template <>
hkResult hkArray<Elem_1417beee0, Alloc_1417beee0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1417beee0::get(), this, newCap, static_cast<int>(sizeof(Elem_1417beee0)));
    }
    return hkResult(0);
}
}   // namespace f4m_1417beee0

// @f4 0x1417bef60
namespace f4m_1417bef60 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator DAT_14382a4c8;
struct Alloc_1417bef60 {
    static hkMemoryAllocator& get() { return DAT_14382a4c8; }
};
struct Elem_1417bef60 {
    uint8_t unk00[16];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1417bef60
template <>
void hkArray<Elem_1417bef60, Alloc_1417bef60>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417bef60::get(), this, newCap, static_cast<int>(sizeof(Elem_1417bef60)));
    }
    m_size = n;
}
}   // namespace f4m_1417bef60
