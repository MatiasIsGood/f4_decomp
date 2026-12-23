// src/f4staging/f4blk_141900000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141901850
namespace f4m_141901850 {
// src: PC_PDB_2019 0x141901850
// hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>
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

class hknpWeldingUtil
{
public:
	struct ManifoldData
	{
	};
};

template void hkAlgorithm::quickSort<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData* pArr, int iSize, hkAlgorithm::less<hknpWeldingUtil::ManifoldData> cmpLess);
}   // namespace f4m_141901850

// @f4 0x141901870
namespace f4m_141901870 {
// src: PC_PDB_2019 0x141901870

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

struct hknpManifold;
namespace hknpWeldingUtil {
struct ManifoldData {
    hkVector4f m_triangleNormal;
    hkVector4f m_normal;
    hkVector4f m_gskPosition;
    union { float m_value; uint32_t m_intValue; } m_distance;
    uint8_t m_dimB;
    hkBool m_isTriangleOrQuad;
    hknpManifold* m_manifold;
    uint16_t m_weldedBy;
    __forceinline bool operator<(const ManifoldData& o) const { return m_distance.m_intValue < o.m_distance.m_intValue; }
};
}

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef hkAlgorithm::less<hknpWeldingUtil::ManifoldData> CmpFn_t;
template <>
void hkAlgorithm::quickSortRecursive<hknpWeldingUtil::ManifoldData, hkAlgorithm::less<hknpWeldingUtil::ManifoldData>>(hknpWeldingUtil::ManifoldData* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hknpWeldingUtil::ManifoldData str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hknpWeldingUtil::ManifoldData* pi = pArr + i;
                hknpWeldingUtil::ManifoldData* pj = pArr + j;
                __declspec(align(16)) hknpWeldingUtil::ManifoldData zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141901870

// @f4 0x141901b30
namespace f4m_141901b30 {
// src: PDB 1.10.155
// Unpack a packed collision cache for two shape interfaces.

struct hknpCacheHeader
{
    unsigned int  unk00;
    unsigned char flags;
};

struct hknpShape
{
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
    virtual void unpack(const void* cache, int flags, void* extra) = 0;
};

void FUN_141901b30(void*,
                   const hknpCacheHeader* cache,
                   hknpShape* shapeA,
                   hknpShape* shapeB,
                   int* flagsA,
                   void* extraA,
                   int* flagsB,
                   void* extraB)
{
    *flagsA = cache->flags >> 6;
    *flagsB = cache->flags & 3;
    shapeA->unpack(cache, *flagsA, extraA);
    shapeB->unpack((const unsigned char*)cache + (cache->flags >> 6), *flagsB, extraB);
}
}   // namespace f4m_141901b30
