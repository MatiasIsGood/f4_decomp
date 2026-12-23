// src/f4staging/f4blk_141830000_9_o2_mhkmasktocmpfdat142dcb6d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dcb6d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142dcb6d0[16*4]; }

// @f4 0x141839340
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141839340 {
// This unit's copy of the comparison mask table.
#define HK_MASKTOCMP_F DAT_142dcb6d0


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
		hkUint32 m_data[4];

		__forceinline void getAabb(int i, hkAabb* __restrict aabb) const
		{
			aabb->m_min.set(m_lx.getComponent(i), m_ly.getComponent(i), m_lz.getComponent(i), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
			aabb->m_max.set(m_hx.getComponent(i), m_hy.getComponent(i), m_hz.getComponent(i), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		}
	};

	hkUint8 m_pad00[0x08];
	Node* m_nodes;
	hkUint8 m_pad10[0x08];
};

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
	struct Location
	{
		hkUint32 m_node : 30;
		hkUint32 m_slot : 2;
	};

	hkUint8 m_pad18[0x248 - 0x18];
	Location* m_leavesLocations;

	void getLeafAabb(int leaf, hkAabb* __restrict aabb) const;
};

// src: PC_PDB_2019 0x141839340
void hkcdDynamicSimdTree::getLeafAabb(int leaf, hkAabb* __restrict aabb) const
{
	const Location& location = m_leavesLocations[leaf];
	m_nodes[location.m_node].getAabb(location.m_slot, aabb);
}
}   // namespace f4m_141839340
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141839a20
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141839a20 {
#define HK_MASKTOCMP_F DAT_142dcb6d0

struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    __forceinline void setAabb(int lane, const hkAabb &box) {
        m_lx.setComponent(lane, box.m_min.getComponent<0>());
        m_hx.setComponent(lane, box.m_max.getComponent<0>());
        m_ly.setComponent(lane, box.m_min.getComponent<1>());
        m_hy.setComponent(lane, box.m_max.getComponent<1>());
        m_lz.setComponent(lane, box.m_min.getComponent<2>());
        m_hz.setComponent(lane, box.m_max.getComponent<2>());
    }
};

class hkcdSimdTree : public hkBaseObject {
public:
    struct TransposedAabb : hkcdFourAabb {};
    struct Node : hkcdFourAabb {
        hkUint32 m_data[4];
    };
    hkArray<Node> m_nodes;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
public:
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;

        bool isValid() const { return m_node != 0; }
    };

    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leavesLocations;

    int refitLeaf(int leaf, const hkAabb &aabb);

    __forceinline int refitBranch(int nodeIndex) {

        Location parentLocation = m_nodesParents[nodeIndex];
        if (parentLocation.isValid()) {

            Node *parent = &m_nodes.begin()[int(parentLocation.m_node)];
            do {
                const hkcdFourAabb current = *parent;
                const unsigned &childData = parent->m_data[parentLocation.m_child];
                const Node &child = m_nodes.begin()[int(childData >> 1)];

                TransposedAabb childCompoundT;
                hkcdFourAabb updatedParent;
                childCompoundT.m_lx.setAll(child.m_lx.horizontalMin<4>());
                hkVector4fComparison childMask;
                childMask.set(static_cast<hkVector4ComparisonMask::Mask>(1 << parentLocation.m_child));
                childCompoundT.m_hx.setAll(child.m_hx.horizontalMax<4>());
                childCompoundT.m_ly.setAll(child.m_ly.horizontalMin<4>());
                childCompoundT.m_hy.setAll(child.m_hy.horizontalMax<4>());
                childCompoundT.m_lz.setAll(child.m_lz.horizontalMin<4>());
                childCompoundT.m_hz.setAll(child.m_hz.horizontalMax<4>());
                updatedParent.m_lx.setSelect(childMask, childCompoundT.m_lx, current.m_lx);
                updatedParent.m_hx.setSelect(childMask, childCompoundT.m_hx, current.m_hx);
                updatedParent.m_ly.setSelect(childMask, childCompoundT.m_ly, current.m_ly);
                updatedParent.m_hy.setSelect(childMask, childCompoundT.m_hy, current.m_hy);
                updatedParent.m_lz.setSelect(childMask, childCompoundT.m_lz, current.m_lz);
                updatedParent.m_hz.setSelect(childMask, childCompoundT.m_hz, current.m_hz);

                hkVector4fComparison cx, cy, cz, cxy, cxyz;
                cx.setAnd(updatedParent.m_hx.equal(current.m_hx), updatedParent.m_lx.equal(current.m_lx));
                cy.setAnd(updatedParent.m_hy.equal(current.m_hy), updatedParent.m_ly.equal(current.m_ly));
                cz.setAnd(updatedParent.m_hz.equal(current.m_hz), updatedParent.m_lz.equal(current.m_lz));
                cxy.setAnd(cy, cx);
                cxyz.setAnd(cxy, cz);
                if (cxyz.allAreSet())
                    return parentLocation.m_node;

                parentLocation = m_nodesParents[int(parentLocation.m_node)];
                static_cast<hkcdFourAabb &>(*parent) = updatedParent;
                parent = &m_nodes.begin()[int(parentLocation.m_node)];
            } while (parentLocation.isValid());
        }
        return nodeIndex;
    }
};

// src: PC_PDB_2019 0x141839a20
int hkcdDynamicSimdTree::refitLeaf(int leaf, const hkAabb &aabb) {
    const Location location = m_leavesLocations[leaf];
    Node &node = m_nodes[location.m_node];
    node.setAabb(location.m_child, aabb);
    return refitBranch(location.m_node);
}
}   // namespace f4m_141839a20
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x141839da0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141839da0 {
#define g_vectorfConstants DAT_143828450
#define HK_MASKTOCMP_F DAT_142dcb6d0

extern const int DAT_142dcb9d0[16];

static __forceinline int compactAndCount(const hkVector4fComparison &comp, const hkIntVector &values,
                                         hkIntVector &leaves) {
    hkIntVector compactedValues = values;
    hkVector4f sortKeys;
    sortKeys.load<4>(&hkVector4f::getConstant<HK_QUADREAL_8421>().m_quad.m128_f32[0]);
    sortKeys.zeroIfFalse(comp);
    {
        hkVector4f low, high, otherValues;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XXZZ>(sortKeys);
        high.setPermutation<hkVectorPermutation::YYWW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::YXWZ>(compactedValues);
        otherValues.setPermutation<hkVectorPermutation::YXWZ>(sortKeys);
        sortKeys.setSelect(swap, otherValues, sortKeys);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    {
        hkVector4f low, high, otherValues;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XYXY>(sortKeys);
        high.setPermutation<hkVectorPermutation::ZWZW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::ZWXY>(compactedValues);
        otherValues.setPermutation<hkVectorPermutation::ZWXY>(sortKeys);
        sortKeys.setSelect(swap, otherValues, sortKeys);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    {
        hkVector4f low, high;
        hkIntVector otherIndices;
        low.setPermutation<hkVectorPermutation::XYYW>(sortKeys);
        high.setPermutation<hkVectorPermutation::XZZW>(sortKeys);
        const hkVector4fComparison swap = low.less(high);
        otherIndices.setPermutation<hkVectorPermutation::XZYW>(compactedValues);
        compactedValues.setSelect(swap, otherIndices, compactedValues);
    }
    leaves = compactedValues;
    return DAT_142dcb9d0[comp.getMask()];
}
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    __forceinline void setAabb(int lane, const hkAabb &box) {
        m_lx.setComponent(lane, box.m_min.getComponent<0>());
        m_hx.setComponent(lane, box.m_max.getComponent<0>());
        m_ly.setComponent(lane, box.m_min.getComponent<1>());
        m_hy.setComponent(lane, box.m_max.getComponent<1>());
        m_lz.setComponent(lane, box.m_min.getComponent<2>());
        m_hz.setComponent(lane, box.m_max.getComponent<2>());
    }
};

class hkcdSimdTree : public hkBaseObject {
  public:
    struct TransposedAabb : hkcdFourAabb {};
    struct Node : hkcdFourAabb {
        hkUint32 m_data[4];
    };
    hkArray<Node> m_nodes;
};

class hkcdDynamicSimdTree : public hkcdSimdTree {
  public:
    struct AabbProvider {
        virtual ~AabbProvider();
        virtual void getAabbs(const int *leaves, int count, hkAabb *boxes) const = 0;
    };
    struct Location {
        unsigned m_node : 30;
        unsigned m_child : 2;

        bool isValid() const { return m_node != 0; }
    };

    hkInplaceArray<int, 64> m_freeLeaves, m_freeNodes;
    hkArray<Location> m_nodesParents, m_leavesLocations;

    int refitAllLeaves(int nodeIndex, const AabbProvider *aabbProvider, int *refitNodeOut);

    __forceinline int refitBranch(int nodeIndex) {

        Location parentLocation = m_nodesParents[nodeIndex];
        if (parentLocation.isValid()) {

            Node *parent = &m_nodes.begin()[int(parentLocation.m_node)];
            do {
                const hkcdFourAabb current = *parent;
                const unsigned &childData = parent->m_data[parentLocation.m_child];
                const Node &child = m_nodes.begin()[int(childData >> 1)];

                TransposedAabb childCompoundT;
                hkcdFourAabb updatedParent;
                const hkSimdFloat32 xMin = child.m_lx.horizontalMin<4>();
                hkVector4fComparison childMask;
                childMask.set(static_cast<hkVector4ComparisonMask::Mask>(1 << parentLocation.m_child));
                childCompoundT.m_lx.setAll(xMin);
                childCompoundT.m_hx.setAll(child.m_hx.horizontalMax<4>());
                childCompoundT.m_ly.setAll(child.m_ly.horizontalMin<4>());
                childCompoundT.m_hy.setAll(child.m_hy.horizontalMax<4>());
                childCompoundT.m_lz.setAll(child.m_lz.horizontalMin<4>());
                childCompoundT.m_hz.setAll(child.m_hz.horizontalMax<4>());
                updatedParent.m_lx.setSelect(childMask, childCompoundT.m_lx, current.m_lx);
                updatedParent.m_hx.setSelect(childMask, childCompoundT.m_hx, current.m_hx);
                updatedParent.m_ly.setSelect(childMask, childCompoundT.m_ly, current.m_ly);
                updatedParent.m_hy.setSelect(childMask, childCompoundT.m_hy, current.m_hy);
                updatedParent.m_lz.setSelect(childMask, childCompoundT.m_lz, current.m_lz);
                updatedParent.m_hz.setSelect(childMask, childCompoundT.m_hz, current.m_hz);

                hkVector4fComparison cx, cy, cz, cxy, cxyz;
                cx.setAnd(updatedParent.m_hx.equal(current.m_hx),
                          updatedParent.m_lx.equal(current.m_lx));
                cy.setAnd(updatedParent.m_hy.equal(current.m_hy),
                          updatedParent.m_ly.equal(current.m_ly));
                cz.setAnd(updatedParent.m_hz.equal(current.m_hz),
                          updatedParent.m_lz.equal(current.m_lz));
                cxy.setAnd(cy, cx);
                cxyz.setAnd(cxy, cz);
                if (cxyz.allAreSet())
                    return parentLocation.m_node;

                parentLocation = m_nodesParents[int(parentLocation.m_node)];
                static_cast<hkcdFourAabb &>(*parent) = updatedParent;
                parent = &m_nodes.begin()[int(parentLocation.m_node)];
            } while (parentLocation.isValid());
        }
        return nodeIndex;
    }
};
// src: PC_PDB_2019 0x141839da0
int hkcdDynamicSimdTree::refitAllLeaves(int nodeIndex, const AabbProvider *aabbProvider,
                                        int *refitNodeOut) {
    int refitRootBase;
    int &refitOut = refitNodeOut ? *refitNodeOut : refitRootBase;
    refitOut = 0;
    if (nodeIndex < 1)
        return 0;
    Node &node = m_nodes[nodeIndex];
    hkIntVector values, masks, leavesValues, leaves;
    values.load<4>(node.m_data);
    masks.setShiftLeft32<31>(values);
    leavesValues.setShiftRight32<1>(values);
    const hkVector4fComparison valid = masks.lessZeroS32();
    if (masks.equalZeroS32().allAreSet())
        return 0;
    int numLeaves = compactAndCount(valid, leavesValues, leaves);
    hkAabb aabbs[4];
    aabbProvider->getAabbs(leaves.m_quad.m128i_i32, numLeaves, aabbs);
    for (int i = 0; i < numLeaves; ++i)
        node.setAabb(m_leavesLocations[leaves.m_quad.m128i_i32[i]].m_child, aabbs[i]);
    refitOut = refitBranch(nodeIndex);
    return numLeaves;
}
}   // namespace f4m_141839da0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
