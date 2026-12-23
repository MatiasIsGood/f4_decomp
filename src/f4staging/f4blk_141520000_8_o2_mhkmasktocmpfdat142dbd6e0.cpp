// src/f4staging/f4blk_141520000_8_o2_mhkmasktocmpfdat142dbd6e0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dbd6e0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141528fc0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141528fc0 {
#define HK_MASKTOCMP_F DAT_142dbd6e0
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

namespace hkcdDynamicTree
{
struct DynamicStorage16
{
    struct Node
    {
        hkVector4 m_min;
        __m128i m_maxAndPayload;

        __forceinline void getAabb(hkAabb& aabb) const
        {
            // The fourth lane is node metadata, not part of the bounds.
            const __m128i maxAndPayload = _mm_load_si128(&m_maxAndPayload);
            aabb.m_max.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(maxAndPayload, 4), 4));
            aabb.m_min.m_quad = m_min.m_quad;
        }
    };

    hkArray<Node> m_nodes;
};

template <typename Storage>
struct Tree : Storage
{
    struct SAHBin
    {
        struct Sorter
        {
            int m_axis;
            const Tree* m_tree;

            __forceinline bool operator()(hkUint16 first, hkUint16 second) const
            {
                hkAabb firstAabb;
                hkVector4f firstCenter;
                hkAabb secondAabb;
                hkVector4f secondCenter;
                m_tree->m_nodes[first].getAabb(firstAabb);
                m_tree->m_nodes[second].getAabb(secondAabb);
                firstAabb.getCenter(firstCenter);
                secondAabb.getCenter(secondCenter);
                return firstCenter.getComponent(m_axis).isLess(secondCenter.getComponent(m_axis));
            }
        };
    };
};
}

namespace hkAlgorithm
{
template <typename T, typename Compare>
__forceinline void _explicitStackQuickSort(T* values, int count, Compare less)
{
    if (count <= 1) {
        return;
    }

    T* firstStack[64];
    T* lastStack[64];
    int depth = 0;
    firstStack[depth] = values;
    lastStack[depth] = values + (count - 1);

    do {
        T* first = firstStack[depth];
        T* last = lastStack[depth];
        for (;;) {
            T* left = first;
            T* right = last;
            const T pivot = first[(last - first) >> 1];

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
                    const T leftValue = *left;
                    const T rightValue = *right;
                    *right = leftValue;
                    *left = rightValue;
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

template <typename T, typename Compare>
void explicitStackQuickSort(T* values, int count, Compare less);

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::SAHBin::Sorter NodeSorter;

// src: reasoned name, from the decorated specialization at 0x141528fc0
template <>
void explicitStackQuickSort(hkUint16* values, int count, NodeSorter less)
{
    _explicitStackQuickSort(values, count, less);
}
}
}   // namespace f4m_141528fc0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
