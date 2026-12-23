// src/f4staging/f4blk_141520000_5_o2_mhkmasktocmpfdat142dbd6e0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dbd6e0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141525e70
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141525e70 {
#define HK_MASKTOCMP_F DAT_142dbd6e0

extern "C" const hkQuadFloat32 DAT_143828570;

namespace hkcdDynamicTree {

struct DynamicStorage16;

struct Codec32 {
    hkVector4 m_min;
    __m128i m_packedMax;

    void getAabb(hkAabb& bounds) const
    {
        // The upper lane stores node metadata rather than a bound.
        const __m128i maxXYZ = _mm_srli_si128(_mm_slli_si128(m_packedMax, 4), 4);
        bounds.m_max.m_quad = _mm_castsi128_ps(maxXYZ);
        bounds.m_min = m_min;
    }
};

template <typename Storage>
struct Tree {
    struct SAHBin {
        struct Sorter {
            int m_axis;
            const hkArrayBase<Codec32>* m_nodes;

            bool operator()(hkUint16 lhs, hkUint16 rhs) const
            {
                hkAabb lhsBounds;
                hkAabb rhsBounds;
                (*m_nodes)[lhs].getAabb(lhsBounds);
                (*m_nodes)[rhs].getAabb(rhsBounds);
                hkVector4 lhsCenter;
                hkVector4 rhsCenter;
                lhsBounds.getCenter2(lhsCenter);
                rhsBounds.getCenter2(rhsCenter);
                const hkSimdFloat32 half = hkSimdFloat32::convert(DAT_143828570);
                lhsCenter.mul(half);
                rhsCenter.mul(half);
                return lhsCenter.getComponent(m_axis).isLess(rhsCenter.getComponent(m_axis)) != 0;
            }
        };
    };
};

} // namespace hkcdDynamicTree

namespace hkAlgorithm {

template <typename T, typename Compare>
void _explicitStackQuickSort(T* values, int count, Compare less);

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::Sorter NodeSorter;

// src: PC_PDB_2019 0x141525e70
template <>
void _explicitStackQuickSort<hkUint16, NodeSorter>(hkUint16* values, int count, NodeSorter less)
{
    if (count <= 1) {
        return;
    }

    hkUint16* firstStack[64];
    hkUint16* lastStack[64];
    int depth = 0;
    firstStack[depth] = values;
    lastStack[depth] = values + (count - 1);

    do {
        hkUint16* first = firstStack[depth];
        hkUint16* last = lastStack[depth];
        for (;;) {
            hkUint16* left = first;
            hkUint16* right = last;
            const hkUint16 pivot = first[(last - first) >> 1];

            do {
                while (less(*left, pivot)) {
                    ++left;
                }
                while (less(pivot, *right)) {
                    --right;
                }
                if (right < left) {
                    break;
                }
                if (right != left) {
                    const hkUint16 saved = *right;
                    *right = *left;
                    *left = saved;
                }
                --right;
                ++left;
            } while (left <= right);

            // Defer the larger partition and sort the smaller one immediately.
            if (first < right) {
                if (left < last) {
                    const ptrdiff_t leftLength = right - first;
                    const ptrdiff_t rightLength = last - left;
                    if (rightLength > leftLength) {
                        firstStack[depth] = left;
                        lastStack[depth] = last;
                        ++depth;
                        last = right;
                        continue;
                    } else {
                        firstStack[depth] = first;
                        lastStack[depth] = right;
                        ++depth;
                        first = left;
                        continue;
                    }
                }
                last = right;
            } else if (left < last) {
                first = left;
            } else {
                break;
            }
        }
    } while (--depth >= 0);
}

} // namespace hkAlgorithm
}   // namespace f4m_141525e70
#pragma pop_macro("HK_MASKTOCMP_F")
