// src/f4staging/f4blk_141850000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14185e220
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185e220 {
// src: PC_PDB_2019 0x14185e220
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int DAT_142dcb9d0[16];
    extern const uint16_t DAT_142dcba70[16];
}

// src: PC_PDB_2019 0x14185e220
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

// src: PC_PDB_2019 0x14185e220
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

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return DAT_142dcb9d0[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e220
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba70[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 3, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185e220
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185e860
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185e860 {
// src: PC_PDB_2019 0x14185e860
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const hkQuadFloat32 DAT_143828730;
    extern const int DAT_142dcb9d0[16];
    extern const uint16_t DAT_142dcba10[16];
}

// src: PC_PDB_2019 0x14185e860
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

// src: PC_PDB_2019 0x14185e860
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

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
        }
    };

    struct CompactAndCount_GenericSimd
    {
        static __forceinline void sortByMask(hkIntVectorParameter in, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            hkVector4f keys;
            keys.m_quad = _mm_and_ps(_mm_load_ps((const float*)&DAT_143828730), cmp.m_mask);
            hkIntVector vals;

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 2, 0, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 3, 1, 1));
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(in.m_quad, _MM_SHUFFLE(2, 3, 0, 1));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, in);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_movelh_ps(keys.m_quad, keys.m_quad);
                hkVector4f k1; k1.m_quad = _mm_movehl_ps(keys.m_quad, keys.m_quad);
                hkVector4fComparison swap = k0.less(k1);
                hkVector4f kSwapped; kSwapped.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(1, 0, 3, 2));
                keys.setSelect(swap, kSwapped, keys);
                vals.setSelect(swap, vSwapped, vals);
            }

            {
                hkVector4f k0; k0.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                hkVector4f k1; k1.m_quad = _mm_shuffle_ps(keys.m_quad, keys.m_quad, _MM_SHUFFLE(3, 2, 2, 0));
                hkVector4fComparison swap = k0.less(k1);
                hkIntVector vSwapped; vSwapped.m_quad = _mm_shuffle_epi32(vals.m_quad, _MM_SHUFFLE(3, 1, 2, 0));
                out.setSelect(swap, vSwapped, vals);
            }
        }

        static __forceinline int compact(hkIntVectorParameter data, hkVector4fComparisonParameter cmp, hkIntVector& out)
        {
            sortByMask(data, cmp, out);
            return DAT_142dcb9d0[cmp.getMask()];
        }
    };

    static __forceinline hkVector4fComparison testAabb(
        hkVector4fParameter minX, hkVector4fParameter maxX,
        hkVector4fParameter minY, hkVector4fParameter maxY,
        hkVector4fParameter minZ, hkVector4fParameter maxZ,
        const hkcdSimdTree::Node& node)
    {
        hkVector4fComparison cx0 = minX.lessEqual(node.m_hx);
        hkVector4fComparison cx1 = node.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(node.m_hy);
        hkVector4fComparison cy1 = node.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(node.m_hz);
        hkVector4fComparison cz1 = node.m_lz.lessEqual(maxZ);
        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison ov; ov.setAnd(cxy, cz);
        return ov;
    }
    // src: PC_PDB_2019 0x14185e860
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison overlap = testAabb(minX, maxX, minY, maxY, minZ, maxZ, nodeB);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(overlap, isB);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba10[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);
                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                remaining = stackPtr - stackBase;
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_GenericSimd, 0, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185e860
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x14185eea0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_14185eea0 {
// src: PC_PDB_2019 0x14185eea0
#define HK_MASKTOCMP_F DAT_142dcbe40

extern "C" {
    extern const __m128i DAT_142dcb7d0[16];
    extern const uint16_t DAT_142dcba30[16];
}

// src: PC_PDB_2019 0x14185eea0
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

// src: PC_PDB_2019 0x14185eea0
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

        __forceinline void addLeavesNoFlush(hkIntVectorParameter leavesA, hkIntVectorParameter leavesB, int count)
        {
            leavesA.storeNotAligned<4>(m_a + m_count);
            leavesB.storeNotAligned<4>(m_b + m_count);
            m_count += count;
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

    // src: PC_PDB_2019 0x14185eea0
    template <typename CompactAndCount, int I, typename Query>
    void processAxBs(
        const hkcdSimdTree::Node*& nodesB,
        Query& query,
        hkUint32* __restrict& stackA,
        const hkcdSimdTree::Node& nodeA,
        const hkIntVector& childrenA,
        hkVector4ComparisonMask::Mask isNodeMaskA,
        hkUint32* __restrict& stackB,
        const hkcdSimdTree::Node& nodeB,
        const hkIntVector& childrenB,
        const hkVector4fComparison& isNodeB,
        int& leafOverlapMask)
    {
        hkVector4f minX, maxX, minY, maxY, minZ, maxZ;
        minX.setBroadcast<I>(nodeA.m_lx);
        maxX.setBroadcast<I>(nodeA.m_hx);
        minY.setBroadcast<I>(nodeA.m_ly);
        maxY.setBroadcast<I>(nodeA.m_hy);
        minZ.setBroadcast<I>(nodeA.m_lz);
        maxZ.setBroadcast<I>(nodeA.m_hz);

        hkVector4fComparison cx0 = minX.lessEqual(nodeB.m_hx);
        hkVector4fComparison cx1 = nodeB.m_lx.lessEqual(maxX);
        hkVector4fComparison cy0 = minY.lessEqual(nodeB.m_hy);
        hkVector4fComparison cy1 = nodeB.m_ly.lessEqual(maxY);
        hkVector4fComparison cz0 = minZ.lessEqual(nodeB.m_hz);
        hkVector4fComparison cz1 = nodeB.m_lz.lessEqual(maxZ);

        hkVector4fComparison cx; cx.setAnd(cx0, cx1);
        hkVector4fComparison cy; cy.setAnd(cy0, cy1);
        hkVector4fComparison cz; cz.setAnd(cz0, cz1);
        hkVector4fComparison cxy; cxy.setAnd(cy, cx);
        hkVector4fComparison overlap; overlap.setAnd(cxy, cz);

        hkVector4fComparison isB = isNodeB;
        hkVector4fComparison nodeOverlapB; nodeOverlapB.setAnd(isB, overlap);
        hkVector4fComparison leafOverlapB; leafOverlapB.setAndNot(overlap, isB);

        hkIntVector compactedB;
        int numNodesB = CompactAndCount::compact(childrenB, nodeOverlapB, compactedB);

        if (isNodeMaskA & (1 << I))
        {
            hkIntVector childA4;
            childA4.setBroadcast<I>(childrenA);
            childA4.storeNotAligned<4>(stackA);
            compactedB.storeNotAligned<4>(stackB);
            stackA += numNodesB;
            stackB += numNodesB;
            leafOverlapMask |= DAT_142dcba30[leafOverlapB.getMask()];
        }
        else
        {
            hkUint32 leafIdA = childrenA.getU32<I>();
            hkIntVector leafIdA4;
            leafIdA4.setAll(static_cast<int>(leafIdA));

            compactedB.storeNotAligned<4>(stackB);
            hkUint32* stackBase = stackB;
            const hkcdSimdTree::Node* pNodesB = nodesB;
            hkUint32* stackPtr = stackBase + numNodesB;

            for (ptrdiff_t remaining = stackPtr - stackBase; remaining != 0; )
            {
                const hkcdSimdTree::Node& curB = pNodesB[*(--stackPtr)];

                hkIntVector children; children.setShiftRight32<1>(curB.m_data);
                hkIntVector shifted; shifted.setShiftLeft32<31>(curB.m_data);
                hkVector4fComparison isNode;
                isNode.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(shifted.m_quad, _mm_setzero_si128()));

                hkVector4fComparison bx0 = minX.lessEqual(curB.m_hx);
                hkVector4fComparison bx1 = curB.m_lx.lessEqual(maxX);
                hkVector4fComparison by0 = minY.lessEqual(curB.m_hy);
                hkVector4fComparison by1 = curB.m_ly.lessEqual(maxY);
                hkVector4fComparison bz0 = minZ.lessEqual(curB.m_hz);
                hkVector4fComparison bz1 = curB.m_lz.lessEqual(maxZ);

                hkVector4fComparison bx; bx.setAnd(bx0, bx1);
                hkVector4fComparison by; by.setAnd(by0, by1);
                hkVector4fComparison bz; bz.setAnd(bz0, bz1);
                hkVector4fComparison bxy; bxy.setAnd(by, bx);
                hkVector4fComparison bov; bov.setAnd(bxy, bz);

                hkVector4fComparison leafOv; leafOv.setAndNot(bov, isNode);
                hkVector4fComparison nodeOv; nodeOv.setAnd(bov, isNode);

                hkIntVector nodeChildren;
                int nNodes = CompactAndCount::compact(children, nodeOv, nodeChildren);
                nodeChildren.storeNotAligned<4>(stackPtr);
                stackPtr += nNodes;
                remaining = stackPtr - stackBase;

                hkIntVector leafChildren;
                int nLeaves = CompactAndCount::compact(children, leafOv, leafChildren);
                query.addLeaves(leafIdA4, leafChildren, nLeaves);
            }

            hkIntVector leafChildrenB;
            int numLeavesB = CompactAndCount::compact(childrenB, leafOverlapB, leafChildrenB);
            hkUint32 leafIdA2 = childrenA.getU32<I>();
            hkIntVector leafIdA4_2;
            leafIdA4_2.setAll(static_cast<int>(leafIdA2));
            query.addLeavesNoFlush(leafIdA4_2, leafChildrenB, numLeavesB);
        }
    }

    template void processAxBs<CompactAndCount_SSE42, 1, BufferedQuery>(
        const hkcdSimdTree::Node*&, BufferedQuery&, hkUint32* __restrict&,
        const hkcdSimdTree::Node&, const hkIntVector&, hkVector4ComparisonMask::Mask,
        hkUint32* __restrict&, const hkcdSimdTree::Node&, const hkIntVector&,
        const hkVector4fComparison&, int&);
}
}   // namespace f4m_14185eea0
#pragma pop_macro("HK_MASKTOCMP_F")
