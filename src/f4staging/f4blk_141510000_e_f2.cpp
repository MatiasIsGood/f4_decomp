// src/f4staging/f4blk_141510000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14151eea0
namespace f4m_14151eea0 {
// src: PC_PDB_2019 0x14151eea0

struct hknpBodyIdDiscriminant {};
struct hknpMaterialIdDiscriminant {};
typedef hkHandle<uint32_t, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<uint16_t, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpCollisionQueryType { enum Enum { kNone = 0 }; };

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<uint32_t> m_hitResult;

    __forceinline int operator<(const hknpCollisionResult& o) const {
        return m_fraction < o.m_fraction;
    }
};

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

typedef hkAlgorithm::less<hknpCollisionResult> CmpFn_t;

template <>
void hkAlgorithm::quickSortRecursive<hknpCollisionResult, CmpFn_t>(
    hknpCollisionResult* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hknpCollisionResult str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hknpCollisionResult* pi = pArr + i;
                hknpCollisionResult* pj = pArr + j;
                __declspec(align(16)) hknpCollisionResult zal;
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
}   // namespace f4m_14151eea0
