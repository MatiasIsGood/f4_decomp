// src/f4staging/f4blk_141540000_b_o2_mhkmasktocmpfdat142dbd960.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dbd960
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x14154bf30
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_14154bf30 {
// src: PC_PDB_2019 0x14154bf30
extern "C" {
    extern const __m128 DAT_143828450[];
}
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142dbd960

// src: PC_PDB_2019 0x14154bf30
namespace hkcdDynamicTree
{
    struct DynamicStoragePtr
    {
        struct Node
        {
            hkAabb m_aabb;
            uint64_t m_parent;
            uint64_t m_children[2];
            uint64_t m_pad;
        };
    };

    template <typename Storage>
    struct Tree
    {
        typename Storage::Node* m_nodes;

        struct SAHBin
        {
            struct Sorter
            {
                int m_axis;
                const Tree* m_tree;

                __forceinline bool operator()(uint64_t a, uint64_t b) const
                {
                    hkVector4f ca, cb;
                    m_tree->m_nodes[a].m_aabb.getCenter(ca);
                    m_tree->m_nodes[b].m_aabb.getCenter(cb);
                    return ca.getComponent(m_axis).isLess(cb.getComponent(m_axis));
                }
            };
        };
    };
}

// src: PC_PDB_2019 0x14154bf30
namespace hkAlgorithm
{
    template <typename T, typename Less>
    __forceinline void _explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        if (numMem <= 1)
        {
            return;
        }

        T* lbStack[64];
        T* ubStack[64];
        lbStack[0] = base;
        ubStack[0] = base + (numMem - 1);
        int stackPos = 0;

        while (stackPos >= 0)
        {
            T* lb = lbStack[stackPos];
            T* ub = ubStack[stackPos];

            while (true)
            {
                T* i = lb;
                T* j = ub;
                T pivot = lb[(ub - lb) >> 1];

                do
                {
                    while (cmpLess(*i, pivot))
                    {
                        ++i;
                    }
                    while (cmpLess(pivot, *j))
                    {
                        --j;
                    }
                    if (j >= i)
                    {
                        if (j != i)
                        {
                            T swap = *j;
                            *j = *i;
                            *i = swap;
                        }
                        --j;
                        ++i;
                    }
                }
                while (i <= j);

                if (lb < j)
                {
                    if (i < ub)
                    {
                        if ((ub - i) > (j - lb))
                        {
                            lbStack[stackPos] = i;
                            ubStack[stackPos] = ub;
                            ++stackPos;
                            ub = j;
                        }
                        else
                        {
                            lbStack[stackPos] = lb;
                            ubStack[stackPos] = j;
                            ++stackPos;
                            lb = i;
                        }
                        continue;
                    }
                    ub = j;
                }
                else if (i < ub)
                {
                    lb = i;
                }
                else
                {
                    --stackPos;
                    break;
                }
            }
        }
    }

    template <typename T, typename Less>
    void explicitStackQuickSort(T* base, int numMem, Less cmpLess)
    {
        _explicitStackQuickSort(base, numMem, cmpLess);
    }

    template void explicitStackQuickSort<uint64_t, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::Sorter>(
        uint64_t*, int, hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::SAHBin::Sorter);
}
}   // namespace f4m_14154bf30
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
