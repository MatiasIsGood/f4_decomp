// src/f4staging/f4blk_141fb0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141fbd220
namespace f4m_141fbd220 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t DAT_145b02960;

// The per-thread scrap heap: the size threshold, the bump pointer and the end of
// the current block.  src: reasoned name (ScrapHeap)
struct ScrapHeap
{
    uint8_t m_auGap00[0x10];  // 0x00
    int32_t m_iThreshold;     // 0x10
    uint8_t m_auGap14[4];     // 0x14
    char* m_pBump;            // 0x18
    char* m_pEnd;             // 0x20
};

// The 16-bit run handed back to the caller.  src: reasoned name
struct ScrapHeapRun
{
    uint16_t* m_pData;    // 0x00
    uint32_t m_uiCount;   // 0x08
};

extern "C" void* FUN_141506f20(ScrapHeap* heap, int32_t size);

// Allocates a run of 16-bit values from the thread's scrap heap, rounded up to
// 128-byte units; asks the heap to grow when the run is too large or does not
// fit.  src: reasoned name
ScrapHeapRun* ScrapHeap_AllocateRun(ScrapHeapRun* pRun, uint32_t uiCount)
{
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);

    int32_t iSize = (int32_t)(uiCount * sizeof(uint16_t) + 0x7F) & ~0x7F;

    char* pOld = heap->m_pBump;
    char* pNew = pOld + iSize;
    uint16_t* pData;
    if (iSize > heap->m_iThreshold || pNew > heap->m_pEnd)
        pData = (uint16_t*)FUN_141506f20(heap, iSize);
    else
    {
        heap->m_pBump = pNew;
        pData = (uint16_t*)pOld;
    }

    pRun->m_pData = pData;
    pRun->m_uiCount = uiCount;
    return pRun;
}
}   // namespace f4m_141fbd220

// @f4 0x141fbd2a0
namespace f4m_141fbd2a0 {
// src: PC_PDB_2019 0x141fbd2a0
struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

// src: PC_PDB_2019 0x141fbd2a0
struct IteratorAB
{
    IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB);

    unsigned int m_aIsBigger;
    const hkAabb16* m_currentPtr;
    const hkAabb16* m_potentialPtr;
    const hkAabb16* m_pa;
    const hkAabb16* m_pb;
    int m_numA;
    int m_numB;
};

// src: PC_PDB_2019 0x141fbd2a0
IteratorAB::IteratorAB(const hkAabb16* pa, int numA, const hkAabb16* pb, int numB)
{
    m_pa = pa;
    m_pb = pb;
    m_numA = numA;
    m_numB = numB;

    m_aIsBigger = pa->m_min[0] > pb->m_min[0];
    const hkAabb16* current = pa;
    if (m_aIsBigger)
    {
        current = pb;
    }
    m_currentPtr = current;
    const hkAabb16* potential = m_aIsBigger ? pa : pb;
    m_potentialPtr = potential;
    unsigned int aIsBigger = m_aIsBigger;

    do
    {
        const int maxX = current->m_max[0];
        if (potential->m_min[0] < maxX)
        {
            unsigned int currentMinYZ;
            unsigned int currentMaxYZ;
            memcpy(&currentMinYZ, &current->m_min[1], sizeof(currentMinYZ));
            memcpy(&currentMaxYZ, &current->m_max[1], sizeof(currentMaxYZ));
            do
            {
                unsigned int potentialMinYZ;
                unsigned int potentialMaxYZ;
                memcpy(&potentialMinYZ, &potential->m_min[1], sizeof(potentialMinYZ));
                memcpy(&potentialMaxYZ, &potential->m_max[1], sizeof(potentialMaxYZ));
                if (((currentMaxYZ - potentialMinYZ) | (potentialMaxYZ - currentMinYZ)) & 0x80008000u)
                {
                    ++potential;
                }
                else
                {
                    m_potentialPtr = potential;
                    m_currentPtr = current;
                    m_aIsBigger = aIsBigger;
                    return;
                }
            } while (potential->m_min[0] < maxX);
        }

        ++(aIsBigger ? m_pb : m_pa);
        --(aIsBigger ? m_numB : m_numA);
        aIsBigger = m_pa->m_min[0] > m_pb->m_min[0];
        current = aIsBigger ? m_pb : m_pa;
        potential = aIsBigger ? m_pa : m_pb;
    } while (m_numA > 0 && m_numB > 0);
}
}   // namespace f4m_141fbd2a0

// @f4 0x141fbd4a0
namespace f4m_141fbd4a0 {
// Kernel32 thread-local slot lookup (the SDK headers are not part of this build).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok stack (LIFO) allocator, the first member of the per-thread memory router.
struct hkLifoAllocator
{
    void* vtable;
    uint64_t unk08;
    int m_slabSize;            // 0x10
    char* m_cur;               // 0x18
    char* m_end;               // 0x20
    void* m_firstNonLifoEnd;   // 0x28

    // Frees a block: pops it when it is the top of the current slab, otherwise takes the slow path.
    void blockFree(void* p, int numBytesIn);
};

extern unsigned long DAT_145b02960;

void FUN_141507190(hkLifoAllocator* allocator, void* p, int numBytes);

inline void hkLifoAllocator::blockFree(void* p, int numBytesIn)
{
    int numBytes = (numBytesIn + 15) & ~15;
    if (numBytesIn <= m_slabSize && static_cast<char*>(p) + numBytes == m_cur && m_firstNonLifoEnd != p)
        m_cur = static_cast<char*>(p);
    else
        FUN_141507190(this, p, numBytes);
}

// Local array of 16-bit values whose buffer came from the thread's stack allocator.
struct LocalUInt16Array
{
    uint16_t* m_data;
    int m_size;  // 0x08

    void FUN_141fbd4a0();
};

// Returns the buffer (rounded up to 128 bytes) to the thread's stack allocator.
void LocalUInt16Array::FUN_141fbd4a0()
{
    int numBytes = (m_size * (int)sizeof(uint16_t) + 127) & ~127;
    uint16_t* data = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(data, numBytes);
}
}   // namespace f4m_141fbd4a0

// @f4 0x141fbd6c0
namespace f4m_141fbd6c0 {
__int64 FUN_141fbd6c0(__int64 a0)
{
    unsigned int v1004;
    __int64 v1003;
    
    __int64 v1006;
    unsigned int v1007;
    unsigned int v1008;
    unsigned int v1009;
    unsigned int v1010;
    unsigned int v1011;
    unsigned int v1012;
    unsigned int v1013;
    unsigned int v1014;
    unsigned int v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    unsigned int v1020;
    unsigned int v1021;
    unsigned int t2;
    *(__int64*)((char*)((__int64)(a0)) + 16) += (__int64)16;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 8));
    v1004 = (unsigned int)(*(int*)((char*)((__int64)(a0))));
    __int64 v1005;
    v1005 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1006 = (__int64)((__int64)(a0));
    do {
        v1007 = (unsigned int)(*(unsigned short*)((char*)(v1003) + 8));
        v1008 = (unsigned int)(*(unsigned short*)((char*)(v1005)));
        if ((int)(v1008) < (int)(v1007)) {
            v1009 = (unsigned int)(*(int*)((char*)(v1003) + 2));
            v1010 = (unsigned int)(*(int*)((char*)(v1003) + 10));
            do {
                v1011 = (unsigned int)(*(int*)((char*)(v1005) + 10));
                v1012 = (unsigned int)(v1010);
                v1013 = (unsigned int)(v1012 - (unsigned int)*(int*)((char*)(v1005) + 2));
                v1014 = (unsigned int)(v1011 - v1009);
                v1015 = (unsigned int)(v1013 | v1014);
                t2 = (unsigned int)(v1015 & (unsigned int)(-2147450880));
                if (t2 == (unsigned int)0) goto L141fbd783;
                v1005 = (__int64)(v1005 + (__int64)16);
                v1016 = (unsigned int)(*(unsigned short*)((char*)(v1005) + 0));
            } while ((int)(v1016) < (int)(v1007));
        }
        v1017 = (__int64)(v1006 + (__int64)32);
        if (v1004 == (unsigned int)0) {
            v1017 = (__int64)(v1006 + (__int64)24);
        }
        *(__int64*)((char*)(v1017)) += (__int64)16;
        v1018 = (__int64)(v1006 + (__int64)44);
        if (v1004 == (unsigned int)0) {
            v1018 = (__int64)(v1006 + (__int64)40);
        }
        *(int*)((char*)(v1018)) -= (int)1;
        v1019 = (__int64)(*(__int64*)((char*)(v1006) + 32));
        v1005 = (__int64)(*(__int64*)((char*)(v1006) + 24));
        v1020 = (unsigned int)(*(unsigned short*)((char*)(v1019)));
        v1021 = (unsigned int)((unsigned int)0);
        v1004 = (unsigned char)((unsigned short)*(unsigned short*)((char*)(v1005)) > (unsigned short)(v1020));
        if (v1004 != (unsigned int)0) {
            v1003 = (__int64)(v1019);
        } else {
            v1003 = (__int64)(v1005);
            v1005 = (__int64)(v1019);
        }
        if ((int)*(int*)((char*)(v1006) + 40) <= (int)0) goto L141fbd78e;
    } while ((int)*(int*)((char*)(v1006) + 44) > (int)0);
    return (__int64)(v1005);
    L141fbd783:;
    *(__int64*)((char*)(v1006) + 16) = (__int64)(v1005);
    *(__int64*)((char*)(v1006) + 8) = (__int64)(v1003);
    *(int*)((char*)(v1006)) = (int)(v1004);
    L141fbd78e:;
    return (__int64)(v1005);
}
}   // namespace f4m_141fbd6c0

// @f4 0x141fbde30
namespace f4m_141fbde30 {
struct hkAabb16 {
	hkUint16 m_min[3];
	hkUint16 m_key;
	hkUint16 m_max[3];
	hkUint16 m_key1;
};

class hclAabb16Sorter {
public:
	void setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16);

	hkAabb m_clothAabb;
	int m_majorAxis;
	int m_pad24;
	int m_pad28;
	int m_pad2c;
	hkVector4f m_factor;
};

// src: PC_PDB_2019 0x141fbde30
void hclAabb16Sorter::setAabb16(const hkAabb& aabb_item, unsigned short key, hkAabb16& aabb16)
{
	const int axis0 = m_majorAxis;
	const int axis1 = (m_majorAxis + 1) % 3;
	const int axis2 = (m_majorAxis + 2) % 3;
	{
		hkVector4f v;
		v.setMax(aabb_item.m_min, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_min[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()));
		aabb16.m_min[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()));
		aabb16.m_min[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()));
	}
	{
		hkVector4f v;
		v.setMax(aabb_item.m_max, m_clothAabb.m_min);
		v.setMin(v, m_clothAabb.m_max);
		v.setSub(v, m_clothAabb.m_min);
		v.setMul(v, m_factor);
		aabb16.m_max[axis0] = hkUint16(hkUint32(v.getComponent<0>().getReal()) + 1);
		aabb16.m_max[axis1] = hkUint16(hkUint32(v.getComponent<1>().getReal()) + 1);
		aabb16.m_max[axis2] = hkUint16(hkUint32(v.getComponent<2>().getReal()) + 1);
	}
	aabb16.m_key = key;
}
}   // namespace f4m_141fbde30

// @f4 0x141fbdfe0
namespace f4m_141fbdfe0 {
extern const __m128 DAT_142db9ea0;   // 3.0f in every lane
extern const __m128 DAT_142db9eb0;   // 0.5f in every lane

struct Triangle_141fbdfe0
{
    __m128 vertices[3];
};

// Edge directions, normal, their lengths and the in-plane edge perpendiculars of a triangle.
struct TriangleFrame_141fbdfe0
{
    __m128 edges[3];        // 0x00: b-a, c-a, c-b (normalized at the end)
    __m128 normal;          // 0x30
    __m128 lengths;         // 0x40: |b-a|, |c-a|, |c-b|, |normal|
    __m128 perpendiculars[3];   // 0x50
};

static inline __m128 Cross_141fbdfe0(__m128 a, __m128 b)
{
    const __m128 cross0 = _mm_mul_ps(a, _mm_shuffle_ps(b, b, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 cross1 = _mm_mul_ps(b, _mm_shuffle_ps(a, a, _MM_SHUFFLE(3, 0, 2, 1)));
    const __m128 difference = _mm_sub_ps(cross0, cross1);
    return _mm_shuffle_ps(difference, difference, _MM_SHUFFLE(3, 0, 2, 1));
}

static inline __m128 Dot3x4_141fbdfe0(__m128 a, __m128 b, __m128 c, __m128 d)
{
    __m128 m0 = _mm_mul_ps(a, a);
    __m128 m1 = _mm_mul_ps(b, b);
    __m128 m2 = _mm_mul_ps(c, c);
    __m128 m3 = _mm_mul_ps(d, d);
    _MM_TRANSPOSE4_PS(m0, m1, m2, m3);
    return _mm_add_ps(_mm_add_ps(m0, m1), m2);
}

static inline __m128 InvSqrt_141fbdfe0(__m128 r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(DAT_142db9eb0, e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(DAT_142db9ea0, ree));
}

void FUN_141fbdfe0(const Triangle_141fbdfe0* triangle, TriangleFrame_141fbdfe0* frame)
{
    const __m128 e0 = _mm_sub_ps(triangle->vertices[1], triangle->vertices[0]);
    const __m128 e2 = _mm_sub_ps(triangle->vertices[2], triangle->vertices[1]);
    const __m128 e1 = _mm_sub_ps(triangle->vertices[2], triangle->vertices[0]);
    frame->edges[0] = e0;
    frame->edges[1] = e1;
    frame->edges[2] = e2;
    const __m128 normal = Cross_141fbdfe0(e0, e2);
    frame->normal = normal;

    const __m128 lengthsSquared = Dot3x4_141fbdfe0(e0, e1, e2, normal);
    const __m128 inverse = InvSqrt_141fbdfe0(lengthsSquared);
    frame->lengths = _mm_mul_ps(inverse, lengthsSquared);

    const __m128 n0 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(0, 0, 0, 0)), e0);
    const __m128 n1 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(1, 1, 1, 1)), e1);
    const __m128 n2 = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(2, 2, 2, 2)), e2);
    const __m128 nn = _mm_mul_ps(_mm_shuffle_ps(inverse, inverse, _MM_SHUFFLE(3, 3, 3, 3)), normal);
    frame->edges[0] = n0;
    frame->edges[1] = n1;
    frame->edges[2] = n2;
    frame->normal = nn;

    frame->perpendiculars[0] = Cross_141fbdfe0(n0, nn);
    frame->perpendiculars[1] = Cross_141fbdfe0(nn, n1);
    frame->perpendiculars[2] = Cross_141fbdfe0(n2, nn);
}
}   // namespace f4m_141fbdfe0
