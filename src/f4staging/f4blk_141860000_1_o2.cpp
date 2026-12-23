// src/f4staging/f4blk_141860000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141861010
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861010 {
// src: PC_PDB_2019 0x141861010
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
}

// src: PC_PDB_2019 0x141861010
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861010
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, DAT_142dcb7d0[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861010
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 1, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861010
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861280
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861280 {
// src: PC_PDB_2019 0x141861280
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
}

// src: PC_PDB_2019 0x141861280
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861280
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, DAT_142dcb7d0[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861280
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 2, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861280
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1418614f0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1418614f0 {
// src: PC_PDB_2019 0x1418614f0
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
}

// src: PC_PDB_2019 0x1418614f0
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x1418614f0
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, DAT_142dcb7d0[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x1418614f0
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 3, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_1418614f0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141861760
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141861760 {
// src: PC_PDB_2019 0x141861760
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
}

// src: PC_PDB_2019 0x141861760
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkIntVector m_data;
    };
};

// src: PC_PDB_2019 0x141861760
namespace hkcdSimdTreeUtils
{
    struct Collector
    {
        virtual ~Collector();
        virtual void process(const hkUint32* a, const hkUint32* b, int count) = 0;
    };

    struct BufferedQuery
    {
        hkUint32 m_a[256];
        hkUint32 m_b[256];
        Collector* m_collector;
        int m_count;

        __forceinline void addLeaves(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
            if (m_count >= 192)
            {
                m_collector->process(m_a, m_b, m_count);
                m_count = 0;
            }
        }
    };

    struct CompactAndCount_SSE42
    {
        static __forceinline int compact(hkIntVectorParameter data, hkVector4ComparisonMask::Mask mask, hkIntVector& out)
        {
            out.m_quad = _mm_shuffle_epi8(data.m_quad, DAT_142dcb7d0[mask]);
            return static_cast<int>(_mm_popcnt_u32(mask));
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4ComparisonMask::Mask mask = cmp.getMask();
            return compact(data, mask, out);
        }
    };

    // src: PC_PDB_2019 0x141861760
    template <typename CompactAndCount, int I, typename Query>
    void processBxAs(hkUint32* __restrict stackBase, Query& query, int overlapMask, const hkcdSimdTree::Node* nodesA, const hkIntVector& childrenA, const hkcdSimdTree::Node& nodeB, const hkIntVector& leafIdsB)
    {
        hkVector4ComparisonMask::Mask mask = static_cast<hkVector4ComparisonMask::Mask>((overlapMask >> (I * 4)) & 0xf);
        if (!mask)
        {
            return;
        }

        hkUint32 leafIdB = leafIdsB.getU32<I>();
        hkIntVector leafIdB4;
        leafIdB4.setAll(static_cast<int>(leafIdB));

        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeB.m_lx);
        maxX.setBroadcast<I>(nodeB.m_hx);
        minY.setBroadcast<I>(nodeB.m_ly);
        maxY.setBroadcast<I>(nodeB.m_hy);
        minZ.setBroadcast<I>(nodeB.m_lz);
        maxZ.setBroadcast<I>(nodeB.m_hz);

        hkUint32* stackPtr = stackBase;
        {
            hkIntVector initChildren;
            int count = CompactAndCount::compact(childrenA, mask, initChildren);
            initChildren.storeNotAligned<4>(stackPtr);
            stackPtr += count;
        }

        for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
        {
            const hkcdSimdTree::Node& nodeA = nodesA[*(--stackPtr)];

            hkIntVector children; children.setShiftRight32<1>(nodeA.m_data);
            hkIntVector shifted; shifted.setShiftLeft32<31>(nodeA.m_data);
            hkVector4fComparison isNode;
            isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

            hkVector4fComparison cx0 = minX.lessEqual(nodeA.m_hx);
            hkVector4fComparison cx1 = nodeA.m_lx.lessEqual(maxX);
            hkVector4fComparison cy0 = minY.lessEqual(nodeA.m_hy);
            hkVector4fComparison cy1 = nodeA.m_ly.lessEqual(maxY);
            hkVector4fComparison cz0 = minZ.lessEqual(nodeA.m_hz);
            hkVector4fComparison cz1 = nodeA.m_lz.lessEqual(maxZ);

            hkVector4fComparison cx; cx.setAnd(cx0, cx1);
            hkVector4fComparison cy; cy.setAnd(cy0, cy1);
            hkVector4fComparison cz; cz.setAnd(cz0, cz1);
            hkVector4fComparison cxy; cxy.setAnd(cy, cx);
            hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

            hkVector4fComparison leafOverlap; leafOverlap.setAndNot(overlap, isNode);
            hkVector4fComparison nodeOverlap; nodeOverlap.setAnd(overlap, isNode);

            hkIntVector nodeChildren;
            int numNodes = CompactAndCount::compact(children, nodeOverlap, nodeChildren);
            nodeChildren.storeNotAligned<4>(stackPtr);
            stackPtr += numNodes;
            remaining = stackPtr - stackBase;

            hkIntVector leafChildren;
            int numLeaves = CompactAndCount::compact(children, leafOverlap, leafChildren);
            query.addLeaves(leafChildren, leafIdB4, numLeaves);
        }
    }

    template void processBxAs<CompactAndCount_SSE42, 0, BufferedQuery>(
        hkUint32* __restrict, BufferedQuery&, int, const hkcdSimdTree::Node*,
        const hkIntVector&, const hkcdSimdTree::Node&, const hkIntVector&);
}
}   // namespace f4m_141861760
#pragma pop_macro("HK_MASKTOCMP_F")
