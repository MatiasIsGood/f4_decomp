// src/f4staging/f4blk_141790000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <windows.h>
#include <cstdint>

// @f4 0x1417973e0
namespace f4m_1417973e0 {
// src: PC_PDB_2019 0x1417973e0

class hkVector4f_1417973e0 {
public:
    __m128 m_quad;
    hkVector4f_1417973e0() {}
    hkVector4f_1417973e0(const hkVector4f_1417973e0& o) : m_quad(o.m_quad) {}
    hkVector4f_1417973e0& operator=(const hkVector4f_1417973e0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_1417973e0 {
public:
    __m128 m_real;
    hkSimdFloat32_1417973e0() {}
    hkSimdFloat32_1417973e0(const hkSimdFloat32_1417973e0& o) : m_real(o.m_real) {}
    hkSimdFloat32_1417973e0& operator=(const hkSimdFloat32_1417973e0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_1417973e0 {
public:
    hkVector4f_1417973e0 m_col0;
    hkVector4f_1417973e0 m_col1;
    hkVector4f_1417973e0 m_col2;
};

class hkTransformf_1417973e0 {
public:
    hkMatrix3f_1417973e0 m_rotation;
    hkVector4f_1417973e0 m_translation;

    void setInverse(const hkTransformf_1417973e0& t) {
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

struct hknpQueryFilterData_1417973e0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_1417973e0 {
    void* m_filter;
    hknpQueryFilterData_1417973e0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_1417973e0;
class hknpBody_1417973e0;
class hknpTriangleShape_1417973e0;

struct hknpClosestPointsQuery_1417973e0 : public hknpCollisionQuery_1417973e0 {
    const hknpShape_1417973e0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_1417973e0* m_body;
};

struct hknpShapeQueryInfo_1417973e0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_1417973e0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_1417973e0* m_queryTriangle;
    hknpTriangleShape_1417973e0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_1417973e0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_1417973e0 m_earlyOutThreshold;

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

extern "C" void FUN_14178f540(
    hknpCollisionQueryContext_1417973e0* queryContext,
    const hknpClosestPointsQuery_1417973e0& query,
    const hknpShapeQueryInfo_1417973e0& queryShapeInfo,
    const hknpShape_1417973e0* targetShape,
    const hknpQueryFilterData_1417973e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417973e0& targetShapeInfo,
    const hkTransformf_1417973e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_1417973e0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_1417973e0(
    hknpCollisionQueryContext_1417973e0* queryContext,
    const hknpClosestPointsQuery_1417973e0& query,
    const hknpShapeQueryInfo_1417973e0& queryShapeInfo,
    const hknpShape_1417973e0* targetShape,
    const hknpQueryFilterData_1417973e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1417973e0& targetShapeInfo,
    const hkTransformf_1417973e0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_1417973e0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_1417973e0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_1417973e0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_14178f540(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_1417973e0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_1417973e0

// @f4 0x141797580
namespace f4m_141797580 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern int DAT_145b02960;

class hkLifoAllocator
{
public:
    void* fastBlockAlloc(int numBytes);

protected:
    void* allocateFromNewSlab(int numBytes);

private:
    char m_pad0[0x10];
    int m_slabSize;
    char m_pad1[4];
    char* m_cur;
    char* m_end;
};

template <typename T>
T* hkAllocateStack(int n, char const* what);

class hkThreadMemory
{
public:
    static hkThreadMemory& getInstance();

    hkLifoAllocator* getStack()
    {
        return &m_stack;
    }

private:
    hkLifoAllocator m_stack;
};

// src: PC_PDB_2019 0x141797580
template <>
unsigned char* hkAllocateStack<unsigned char>(int n, char const* what)
{
    hkLifoAllocator* allocator = hkThreadMemory::getInstance().getStack();
    return (unsigned char*)allocator->fastBlockAlloc(n * (int)sizeof(unsigned char));
}

hkThreadMemory& hkThreadMemory::getInstance()
{
    return *(hkThreadMemory*)TlsGetValue(DAT_145b02960);
}

void* hkLifoAllocator::fastBlockAlloc(int numBytes)
{
    int rounded = (numBytes + 127) & ~127;
    char* cur = m_cur;
    char* next = cur + rounded;
    if (rounded <= m_slabSize && next <= m_end)
    {
        m_cur = next;
        return cur;
    }
    return allocateFromNewSlab(rounded);
}
}   // namespace f4m_141797580

// @f4 0x1417975d0
namespace f4m_1417975d0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417975d0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1417975d0(int count)
{
    hkLifoAllocator_1417975d0* stack = (hkLifoAllocator_1417975d0*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_1417975d0

// @f4 0x141797620
namespace f4m_141797620 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797620)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141797620 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141797620* self, int size);

void* FUN_141797620(int n, const char*) {
    StackAlloc_141797620* s = reinterpret_cast<StackAlloc_141797620*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141797620

// @f4 0x141797670
namespace f4m_141797670 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x141797670)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_141797670 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_141797670* self, int size);

void* FUN_141797670(int n, const char*) {
    StackAlloc_141797670* s = reinterpret_cast<StackAlloc_141797670*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_141797670

// @f4 0x1417976c0
namespace f4m_1417976c0 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_1417976c0 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_1417976c0(int count)
{
    hkLifoAllocator_1417976c0* stack = (hkLifoAllocator_1417976c0*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_1417976c0

// @f4 0x141797710
namespace f4m_141797710 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long DAT_145b02960;

struct hkLifoAllocatorState {
    void* vtable;
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

void FUN_141507190(hkLifoAllocatorState* allocator, void* p, int numBytes);

// src: PC_PDB_2019 0x141797710
void hkDeallocateStack(unsigned char* ptr, int n)
{
    int numBytes = (n + 127) & ~127;
    hkLifoAllocatorState* lifo = static_cast<hkLifoAllocatorState*>(TlsGetValue(DAT_145b02960));
    int alignedBytes = (numBytes + 15) & ~15;
    if (numBytes <= lifo->m_slabSize && ptr + alignedBytes == lifo->m_cur && lifo->m_firstNonLifoEnd != ptr) {
        lifo->m_cur = ptr;
    } else {
        FUN_141507190(lifo, ptr, alignedBytes);
    }
}
}   // namespace f4m_141797710

// @f4 0x141797780
namespace f4m_141797780 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_141797780 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x141797780 (hkDeallocateStack<KeyCenter2>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_141797780(Element_141797780* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_141797780) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_141797780

// @f4 0x1417977f0
namespace f4m_1417977f0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1417977f0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1417977f0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1417977f0* self, void* ptr, int size);

void FUN_1417977f0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_1417977f0* s = reinterpret_cast<StackAlloc_1417977f0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1417977f0

// @f4 0x141797860
namespace f4m_141797860 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long DAT_145b02960;

class hkLifoAllocator
{
public:
	void blockFree(void* p, int numBytes)
	{
		const int nbytes = (numBytes + 15) & ~15;
		if (numBytes <= m_slabSize && static_cast<char*>(p) + nbytes == m_cur && m_firstNonLifoEnd != p)
			m_cur = p;
		else
			slowBlockFree(p, nbytes);
	}

	uint64_t unk00;           // 00
	uint64_t unk08;           // 08
	int m_slabSize;           // 10
	int pad14;                // 14
	void* m_cur;              // 18
	void* m_end;              // 20
	void* m_firstNonLifoEnd;  // 28

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct hkMemoryRouter
{
	static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
	hkLifoAllocator& stack() { return m_stack; }

	hkLifoAllocator m_stack;  // 00
};

struct TreeSortData { uint64_t raw; };

template <class T> void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x141797860
template <>
void hkDeallocateStack<TreeSortData>(TreeSortData* ptr, int n)
{
	const int bytes = (n * static_cast<int>(sizeof(TreeSortData)) + 127) & ~127;
	hkMemoryRouter::getInstance().stack().blockFree(ptr, bytes);
}
}   // namespace f4m_141797860

// @f4 0x1417978d0
namespace f4m_1417978d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_1417978d0 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x1417978d0 (hkDeallocateStack<hkAabb16>)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_1417978d0(Element_1417978d0* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_1417978d0) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_1417978d0

// @f4 0x141797940
namespace f4m_141797940 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts with hkAlgorithm::less (the comparator overload, inlined).
    // src: PC_PDB_2019 0x141797940
    template<typename T>
    void insertionSort(T* pArr, int size)
    {
        less<T> cmpLess;
        for (int i = 0; i < size; i++)
        {
            const T temp = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(temp, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = temp;
        }
    }

    template void insertionSort<hkAabb16>(hkAabb16* pArr, int size);
}
}   // namespace f4m_141797940

// @f4 0x1417979b0
namespace f4m_1417979b0 {
typedef unsigned short hkUint16;

struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // src: PC_PDB_2019 0x1417979b0
    template<typename T, typename L>
    void insertionSort(T* pArr, int size, L cmpLess)
    {
        for (int i = 0; i < size; i++)
        {
            const T temp = pArr[i];
            int j = i;
            while (j > 0 && cmpLess(temp, pArr[j - 1]))
            {
                pArr[j] = pArr[j - 1];
                j--;
            }
            pArr[j] = temp;
        }
    }

    template void insertionSort<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int size, less<hkAabb16> cmpLess);
}
}   // namespace f4m_1417979b0

// @f4 0x141797a20
namespace f4m_141797a20 {
// src: PC_PDB_2019 0x141797a20

struct TreeSortData;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void FUN_141797ac0(TreeSortData* pArr, int lo, int hi, hkAlgorithm::less<TreeSortData> cmpLess);

void FUN_141797a20(TreeSortData* pArr, int iSize, hkAlgorithm::less<TreeSortData> cmpLess)
{
    if (iSize > 1)
    {
        FUN_141797ac0(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace f4m_141797a20

// @f4 0x141797a60
namespace f4m_141797a60 {
// The one-byte ordering predicate the range sort is given.
struct BSSortLess
{
    unsigned char m_value;   // 0x00
};

// The recursive worker of the range sort (a template instantiation).
void FUN_141797b90(void* apData, int start, int end, BSSortLess less);

// src: PC_PDB_2019 0x141797a60
void FUN_141797a60(void* apData, int count, BSSortLess less)
{
    if (count > 1)
        FUN_141797b90(apData, 0, count - 1, less);
}
}   // namespace f4m_141797a60

// @f4 0x141797aa0
namespace f4m_141797aa0 {
// src: PC_PDB_2019 0x141797aa0
// hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

struct hkAabb16
{
};

template void hkAlgorithm::quickSort<hkAabb16, hkAlgorithm::less<hkAabb16>>(hkAabb16* pArr, int iSize, hkAlgorithm::less<hkAabb16> cmpLess);
}   // namespace f4m_141797aa0

// @f4 0x141797ac0
namespace f4m_141797ac0 {
class hkRadixSort
{
public:
    struct SortData32
    {
        union
        {
            unsigned int  m_key;
            unsigned char m_keys[4];
        };
        unsigned int m_userData;
    };
};

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) { return a.m_key < b.m_key; }
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797ac0
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkRadixSort::SortData32, Less>(hkRadixSort::SortData32* pArr, int d, int h, Less cmpLess);
}
}   // namespace f4m_141797ac0

// @f4 0x141797b90
namespace f4m_141797b90 {
struct TreeSortData
{
    bool operator<(const TreeSortData& other) const { return m_key < other.m_key; }

    unsigned int m_key;
    unsigned int m_userData;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797b90
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        j = h;
        i = d;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<TreeSortData, less<TreeSortData> >(TreeSortData* pArr, int d, int h, less<TreeSortData> cmpLess);
}
}   // namespace f4m_141797b90

// @f4 0x141797c60
namespace f4m_141797c60 {
struct __declspec(align(16)) hkAabb16
{
    bool operator<(const hkAabb16& other) const { return m_min[0] < other.m_min[0]; }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(y);
        y = x;
        x = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141797c60
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[i], pArr[j]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    template void quickSortRecursive<hkAabb16, less<hkAabb16> >(hkAabb16* pArr, int d, int h, less<hkAabb16> cmpLess);
}
}   // namespace f4m_141797c60

// @f4 0x141797db0
namespace f4m_141797db0 {
class hkMemoryAllocator { public: virtual void v0(); };
extern hkMemoryAllocator DAT_14382a4c8;   // hkContainerTempAllocator::s_alloc

struct hkResult { int r; hkResult() : r(0) {} ~hkResult() throw() {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator& a, void* arr, int n, int sz); };

struct hkAabb16 { uint16_t m[12]; };

template <class A, class B, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node { char data[0x20]; };
};

template <class T, int N>
struct hkInplaceArrayT
{
    hkInplaceArrayT() throw() : m_data(m_storage), m_size(0), m_capacityAndFlags(0x80000000 | N) {}

    void setSize(int newSize)
    {
        int cap = m_capacityAndFlags & 0x3fffffff;
        if (cap < newSize)
        {
            int c2 = cap * 2;
            hkArrayUtil::_reserve(DAT_14382a4c8, this, newSize < c2 ? c2 : newSize, sizeof(T));
        }
        m_size = newSize;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    T m_storage[N];
};

template <class A, class B, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<A, B, Aabb> Tree;
    struct LevelData { char data[0x14]; };

    TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree);
    int fillAndReturn(typename Tree::Node* node, int& dataLocation, int level);

    hkInplaceArrayT<LevelData, 32> m_treeStructure;
    hkInplaceArrayT<const typename Tree::Node*, 128> m_leaves;
    const Tree* m_tree;
};

// src: PC_PDB_2019 0x141797db0
template <class A, class B, class Aabb>
TraverseHelper<A, B, Aabb>::TraverseHelper(int numLeaves, typename Tree::Node* root, const Tree* tree)
{
    m_treeStructure.setSize(numLeaves * 2 - 1);
    m_leaves.setSize(numLeaves);
    m_tree = tree;
    int dataLocation = 0;
    fillAndReturn(root, dataLocation, 0);
}

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> TreeU;
template TraverseHelper<unsigned int, unsigned int, hkAabb16>::TraverseHelper(int, TreeU::Node*, const TreeU*);
}   // namespace f4m_141797db0
