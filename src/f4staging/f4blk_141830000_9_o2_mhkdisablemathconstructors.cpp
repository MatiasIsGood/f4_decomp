// src/f4staging/f4blk_141830000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141839460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141839460 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const unsigned char __ImageBase[];
// Q14: The two lookup tables share a single image-relative base.
const unsigned int firstIndexRva = 0x2dcab80;
const unsigned int comparisonMaskRva = 0x2dcb6d0;

__forceinline int FirstSetComponent(const __m128& comparison)
{
    const unsigned char* firstIndex = __ImageBase + firstIndexRva;
    // Q14: Load the comparison separately from the empty-child test.
    return firstIndex[_mm_movemask_ps(_mm_load_ps(comparison.m128_f32))];
}

template <int Coordinate>
__forceinline void SetChildBound(hkVector4f& bound, const hkVector4f& value, hkLong maskOffset)
{
    const hkInt32* masks = reinterpret_cast<const hkInt32*>(__ImageBase + comparisonMaskRva);
    const __m128 blend = _mm_load_ps(reinterpret_cast<const float*>(masks + maskOffset));
    const __m128 lane = _mm_shuffle_ps(value.m_quad, value.m_quad, Coordinate * 0x55);
    bound.m_quad = _mm_or_ps(_mm_and_ps(lane, blend), _mm_andnot_ps(blend, bound.m_quad));
}

// src: PDB 1.10.155
struct hkcdFourAabb
{
    hkVector4f m_lx, m_hx;
    hkVector4f m_ly, m_hy;
    hkVector4f m_lz, m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];

        __forceinline void copyChildBounds(int child, const Node& source, int sourceChild)
        {
            m_lx.m_quad.m128_i32[child] = source.m_lx.m_quad.m128_i32[sourceChild];
            m_hx.m_quad.m128_i32[child] = source.m_hx.m_quad.m128_i32[sourceChild];
            m_ly.m_quad.m128_i32[child] = source.m_ly.m_quad.m128_i32[sourceChild];
            m_hy.m_quad.m128_i32[child] = source.m_hy.m_quad.m128_i32[sourceChild];
            m_lz.m_quad.m128_i32[child] = source.m_lz.m_quad.m128_i32[sourceChild];
            m_hz.m_quad.m128_i32[child] = source.m_hz.m_quad.m128_i32[sourceChild];
        }
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hkcdDynamicSimdTree : hkcdSimdTree
{
    struct ThreadContext : hkInplaceArray<int, 64, hkContainerHeapAllocator> {};

    struct Location
    {
        unsigned int m_node : 30;
        unsigned int m_child : 2;

        Location(int node, int child)
        {
            m_node = static_cast<unsigned int>(node);
            m_child = static_cast<unsigned int>(child);
        }
    };

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;

    int allocateNode(bool threaded);
    int insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext);

    __forceinline int allocateNodeAndSetParent(Location parent, ThreadContext* threadContext)
    {
        int nodeIndex;
        if (threadContext && threadContext->getSize())
        {
            nodeIndex = threadContext->back();
            threadContext->popBack();
        }
        else
        {
            nodeIndex = allocateNode(threadContext != 0);
        }
        m_nodesParents[nodeIndex] = parent;
        if (parent.m_node)
        {
            // Q14: Preserve the distinct widths of the node and lane indices.
            const int parentIndex = parent.m_node;
            const hkUlong parentChild = parent.m_child;
            m_nodes[parentIndex].m_data[parentChild] = 2 * nodeIndex;
        }
        return nodeIndex;
    }
};

// src: PC_PDB_2019 0x141839460
int hkcdDynamicSimdTree::insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext)
{
    const __m128 twiceCenter = _mm_add_ps(aabb.m_min.m_quad, aabb.m_max.m_quad);
    int childIndex = -1;
    const __m128 cx = _mm_shuffle_ps(twiceCenter, twiceCenter, 0x00);
    const __m128 cy = _mm_shuffle_ps(twiceCenter, twiceCenter, 0x55);
    const __m128 cz = _mm_shuffle_ps(twiceCenter, twiceCenter, 0xaa);
    int nodeIndex = root;
    do
    {
        const hkLong parentIndex = nodeIndex;
        Node* node = m_nodes.begin() + parentIndex;
        hkVector4fComparison empty;
        empty.m_mask = _mm_castsi128_ps(_mm_cmpeq_epi32(
            _mm_load_si128(reinterpret_cast<const __m128i*>(node->m_data)), _mm_setzero_si128()));
        if (static_cast<bool>(_mm_movemask_ps(empty.m_mask)))
        {
            childIndex = FirstSetComponent(empty.m_mask);
            continue;
        }

        // Choose the closest child by the largest squared axis distance.
        const __m128 dx = _mm_sub_ps(_mm_add_ps(node->m_hx.m_quad, node->m_lx.m_quad), cx);
        const __m128 dy = _mm_sub_ps(_mm_add_ps(node->m_hy.m_quad, node->m_ly.m_quad), cy);
        const __m128 dz = _mm_sub_ps(_mm_add_ps(node->m_hz.m_quad, node->m_lz.m_quad), cz);
        const __m128 maxXY = _mm_max_ps(_mm_mul_ps(dx, dx), _mm_mul_ps(dy, dy));
        const __m128 maxXYZ = _mm_max_ps(maxXY, _mm_mul_ps(dz, dz));
        const __m128 pairMin = _mm_min_ps(_mm_shuffle_ps(maxXYZ, maxXYZ, 0x4e), maxXYZ);
        const __m128 laneMin = _mm_min_ps(pairMin, _mm_shuffle_ps(pairMin, pairMin, 0xb1));
        hkVector4fComparison nearest;
        nearest.m_mask = _mm_cmple_ps(maxXYZ, _mm_shuffle_ps(laneMin, laneMin, 0x00));
        const int bestChild = FirstSetComponent(nearest.m_mask);
        const unsigned int currentChildData = node->m_data[bestChild];
        if (currentChildData & 1)
        {
            // Split the occupied lane into a node holding the old and new leaves.
            const hkLong existingLeaf = static_cast<int>(currentChildData >> 1);
            Location* const leafLocations = m_leavesLocations.begin();
            nodeIndex = allocateNodeAndSetParent(Location(nodeIndex, bestChild), threadContext);
            Node& newNode = m_nodes[nodeIndex];
            node = m_nodes.begin() + parentIndex;
            newNode.copyChildBounds(0, *node, bestChild);
            // Q14: Prepare the location before publishing the old leaf in the new node.
            const Location movedLeaf(nodeIndex, 0);
            newNode.m_data[0] = currentChildData;
            leafLocations[existingLeaf] = movedLeaf;
            childIndex = 1;
        }
        else
        {
            nodeIndex = currentChildData >> 1;
        }

        // Q14: Keep the X bounds as separate scalar inputs to preserve their spill order.
        const float incomingMinX = aabb.m_min(0);
        const float previousMinX = node->m_lx(bestChild);
        const __m128 previousMin = _mm_load_ss(&previousMinX);
        const __m128 incomingMin = _mm_load_ss(&incomingMinX);
        node->m_lx(bestChild) = _mm_cvtss_f32(_mm_min_ss(previousMin, incomingMin));
        const float incomingMaxX = aabb.m_max(0);
        node->m_hx(bestChild) = hkMath::max2(node->m_hx(bestChild), incomingMaxX);
        node->m_ly(bestChild) = hkMath::min2(node->m_ly(bestChild), aabb.m_min(1));
        node->m_hy(bestChild) = hkMath::max2(node->m_hy(bestChild), aabb.m_max(1));
        node->m_lz(bestChild) = hkMath::min2(node->m_lz(bestChild), aabb.m_min(2));
        node->m_hz(bestChild) = hkMath::max2(node->m_hz(bestChild), aabb.m_max(2));
    }
    while (childIndex == -1);

    Node& node = m_nodes[nodeIndex];
    const int maskOffset = (1 << childIndex) << 2;
    SetChildBound<0>(node.m_lx, aabb.m_min, maskOffset);
    SetChildBound<0>(node.m_hx, aabb.m_max, maskOffset);
    SetChildBound<1>(node.m_ly, aabb.m_min, maskOffset);
    SetChildBound<1>(node.m_hy, aabb.m_max, maskOffset);
    SetChildBound<2>(node.m_lz, aabb.m_min, maskOffset);
    SetChildBound<2>(node.m_hz, aabb.m_max, maskOffset);
    node.m_data[childIndex] = (2 * static_cast<unsigned int>(leaf)) | 1;
    const Location location(nodeIndex, childIndex);
    m_leavesLocations[leaf] = location;
    return nodeIndex;
}
}   // namespace f4m_141839460
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418398a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418398a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155
struct hkcdFourAabb
{
    hkVector4f m_lx, m_hx;
    hkVector4f m_ly, m_hy;
    hkVector4f m_lz, m_hz;
};

struct hkcdSimdTree : hkBaseObject
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

struct hkcdDynamicSimdTree : hkcdSimdTree
{
    struct ThreadContext : hkInplaceArray<int, 64, hkContainerHeapAllocator> {};

    struct Location
    {
        unsigned int m_node : 30;
        unsigned int m_child : 2;
    };

    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeLeaves;
    hkInplaceArray<int, 64, hkContainerHeapAllocator> m_freeNodes;
    hkArray<Location, hkContainerHeapAllocator> m_nodesParents;
    hkArray<Location, hkContainerHeapAllocator> m_leavesLocations;

    int insertLeaf(int leaf, const hkAabb& aabb, int root, ThreadContext* threadContext);
    int removeLeaf(int leaf, ThreadContext* threadContext);
    bool updateLeaf(int leaf, const hkAabb& aabb, bool reinsertFromTheRoot, ThreadContext* threadContext);
};

// src: PC_PDB_2019 0x1418398a0
bool hkcdDynamicSimdTree::updateLeaf(int leaf, const hkAabb& aabb, bool reinsertFromTheRoot, ThreadContext* threadContext)
{
    const int oldNode = m_leavesLocations[leaf].m_node;

    int newNode;
    if (reinsertFromTheRoot)
    {
        removeLeaf(leaf, threadContext);
        newNode = 1;
    }
    else
    {
        const int insNode = removeLeaf(leaf, threadContext);

        const __m128 min = aabb.m_min.m_quad;
        const __m128 max = aabb.m_max.m_quad;
        const __m128 minX = _mm_shuffle_ps(min, min, 0x00);
        const __m128 minY = _mm_shuffle_ps(min, min, 0x55);
        const __m128 maxX = _mm_shuffle_ps(max, max, 0x00);
        const __m128 maxY = _mm_shuffle_ps(max, max, 0x55);
        const __m128 minZ = _mm_shuffle_ps(min, min, 0xaa);
        const __m128 maxZ = _mm_shuffle_ps(max, max, 0xaa);

        const Location* const parents = m_nodesParents.begin();
        Location location = parents[insNode];
        newNode = insNode;
        while (location.m_node)
        {
            const Node& node = m_nodes[location.m_node];
            const __m128 mask = _mm_and_ps(
                _mm_and_ps(
                    _mm_and_ps(_mm_cmple_ps(maxY, node.m_hy.m_quad), _mm_cmple_ps(node.m_ly.m_quad, minY)),
                    _mm_and_ps(_mm_cmple_ps(maxX, node.m_hx.m_quad), _mm_cmple_ps(node.m_lx.m_quad, minX))),
                _mm_and_ps(_mm_cmple_ps(maxZ, node.m_hz.m_quad), _mm_cmple_ps(node.m_lz.m_quad, minZ)));
            const unsigned int bits = static_cast<unsigned int>(_mm_movemask_ps(mask));
            if (bits & (1u << location.m_child))
                break;
            newNode = location.m_node;
            location = parents[newNode];
        }
    }

    return insertLeaf(leaf, aabb, newNode, threadContext) == oldNode;
}
}   // namespace f4m_1418398a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
