// src/f4staging/f4blk_141980000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141980d80
namespace f4m_141980d80 {
// src: PC_PDB_2019 0x141980d80
// hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>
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

class hkgpConvexHullImpl
{
public:
	struct Vertex
	{
	};
};

template void hkAlgorithm::quickSort<hkgpConvexHullImpl::Vertex, hkAlgorithm::less<hkgpConvexHullImpl::Vertex>>(hkgpConvexHullImpl::Vertex* pArr, int iSize, hkAlgorithm::less<hkgpConvexHullImpl::Vertex> cmpLess);
}   // namespace f4m_141980d80

// @f4 0x141980da0
namespace f4m_141980da0 {
// src: PC_PDB_2019 0x141980da0

namespace hkgpConvexHullImpl {
struct HullVertexNodeBase {
    void* m_next;
    void* m_prev;
    __forceinline void operator=(const HullVertexNodeBase&) {}
};

struct HullVertex : public HullVertexNodeBase {
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;

    __forceinline int operator<(const HullVertex& o) const {
        for (int k = 0; k < 3; ++k) {
            if (m_x[k] < o.m_x[k]) return 1;
            if (m_x[k] > o.m_x[k]) return 0;
        }
        return 0;
    }
};
}

namespace hkAlgorithm {
template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}

typedef hkAlgorithm::less<hkgpConvexHullImpl::HullVertex> CmpFn_t;

template <>
void hkAlgorithm::quickSortRecursive<hkgpConvexHullImpl::HullVertex, CmpFn_t>(
    hkgpConvexHullImpl::HullVertex* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkgpConvexHullImpl::HullVertex str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkgpConvexHullImpl::HullVertex* pi = pArr + i;
                hkgpConvexHullImpl::HullVertex* pj = pArr + j;
                __declspec(align(16)) hkgpConvexHullImpl::HullVertex zal;
                zal = *pi;
                *pi = *pj;
                *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace f4m_141980da0
