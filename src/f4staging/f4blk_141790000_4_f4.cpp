// src/f4staging/f4blk_141790000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141794c40
namespace f4m_141794c40 {
// Quantized 16-bit AABB.  // src: PDB 1.10.155
struct __declspec(align(16)) hkAabb16
{
	union
	{
		struct
		{
			hkUint16 m_min[3];
			hkUint16 m_key;
			hkUint16 m_max[3];
			hkUint16 m_key1;
		};
		__m128i m_quad;
	};

	void setEmpty()
	{
		m_min[0] = m_min[1] = m_min[2] = 0xffff;
		m_max[0] = m_max[1] = m_max[2] = 0;
		m_key = 0;
		m_key1 = 0;
	}
};

// src: PDB 1.10.155
template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
	enum { INVALID_IDX = 0x7fffffff };

	struct Node
	{
		struct NodeDataType
		{
			unsigned int m_childIdx[2];
		};
		struct NodeLeafType
		{
			unsigned int m_leafArrayIdx;
			unsigned int m_leafFlg;
		};

		AabbType m_volume;
		union
		{
			NodeDataType m_nodeData;
			NodeLeafType m_leafData;
		};
		int m_totalNumberOfLeafs;

		bool isLeaf() const { return m_nodeData.m_childIdx[1] == INVALID_IDX; }
		unsigned int getChildIdx(int i) const { return m_nodeData.m_childIdx[i]; }
		void setChild(int i, unsigned int idx) { m_nodeData.m_childIdx[i] = idx; }
	};

	struct LeafData
	{
		int m_numAabbs;
		unsigned int m_age;
		AabbType m_aabbs[31];
	};

	struct NodeManager
	{
		hkArray<Node, hkContainerHeapAllocator> m_nodes;
		hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;

		void removeAt(unsigned int idx);
	};

	Node* getNode(int idx) { return &m_nodeManager.m_nodes[idx]; }
	Node* getRootNode() { return m_rootNodeIdx == INVALID_IDX ? 0 : getNode(m_rootNodeIdx); }
	Node* getChild(const Node* node, int i) { return getNode(node->getChildIdx(i)); }

	void deallocateLeafDataIdx(unsigned int idx)
	{
		m_freeLeafDataIdx.pushBack(idx);
		m_numLeaves--;
	}

	NodeManager m_nodeManager;
	unsigned int m_rootNodeIdx;
	int m_numLeaves;
	int m_numObjects;
	hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
	hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
	int m_numObjPerLeaf;
};

// src: PDB 1.10.155
class hknpHybridBroadPhaseUtils
{
	typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
	static void cleanupLeaf(Tree* tree, unsigned int leafIndex);
};

// Removes a leaf from the hybrid tree: frees its leaf data, then collapses its parent into the remaining child.
// src: PC_PDB_2019 0x141794c40
void hknpHybridBroadPhaseUtils::cleanupLeaf(Tree* tree, unsigned int leafIndex)
{
	Tree::Node* targetNode = tree->getNode(leafIndex);
	Tree::LeafData* leafData = &tree->m_leafDatas[targetNode->m_leafData.m_leafArrayIdx];

	hkAabb16 removeAabb = targetNode->m_volume;
	unsigned int centerX = (removeAabb.m_max[0] >> 1) + (removeAabb.m_min[0] >> 1);
	unsigned int centerY = (removeAabb.m_max[1] >> 1) + (removeAabb.m_min[1] >> 1);
	unsigned int centerZ = (removeAabb.m_max[2] >> 1) + (removeAabb.m_min[2] >> 1);

	// Walk down to the leaf, recording the path.
	hkInplaceArray<Tree::Node*, 32> traversalStack;
	Tree::Node* traverseNode = tree->getRootNode();
	traversalStack.pushBack(traverseNode);
	Tree::Node* previousNode = 0;
	while (traverseNode != targetNode)
	{
		if (traverseNode->isLeaf())
		{
			traversalStack.popBack();
		}
		else
		{
			Tree::Node* child0 = tree->getChild(traverseNode, 0);
			Tree::Node* child1 = tree->getChild(traverseNode, 1);
			if (previousNode != child0 && previousNode != child1)
			{
				if (child1 && centerX >= child1->m_volume.m_min[0] && centerY >= child1->m_volume.m_min[1] &&
					centerZ >= child1->m_volume.m_min[2])
				{
					traversalStack.pushBack(child1);
				}
				if (child0 && centerX <= child0->m_volume.m_max[0] && centerY <= child0->m_volume.m_max[1] &&
					centerZ <= child0->m_volume.m_max[2])
				{
					traversalStack.pushBack(child0);
				}
			}
			if (traverseNode == traversalStack.back())
			{
				traversalStack.popBack();
			}
		}
		previousNode = traverseNode;
		traverseNode = traversalStack.back();
	}

	leafData->m_numAabbs = 0;
	tree->deallocateLeafDataIdx(targetNode->m_leafData.m_leafArrayIdx);

	// Find the leaf's parent and grandparent on the path.
	Tree::Node* leafParent = traverseNode;
	int i = 2;
	for (; i < 4; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == traverseNode || tree->getChild(candidate, 1) == traverseNode))
		{
			leafParent = candidate;
			break;
		}
	}
	Tree::Node* leafGrandParent = leafParent;
	for (; i < 6; i++)
	{
		if (traversalStack.getSize() < i)
		{
			break;
		}
		Tree::Node* candidate = traversalStack[traversalStack.getSize() - i];
		if (!candidate->isLeaf() && (tree->getChild(candidate, 0) == leafParent || tree->getChild(candidate, 1) == leafParent))
		{
			leafGrandParent = candidate;
			break;
		}
	}

	if (traverseNode == tree->getRootNode())
	{
		tree->getNode(leafIndex)->m_volume.setEmpty();
		tree->m_nodeManager.removeAt(leafIndex);
		tree->m_rootNodeIdx = Tree::INVALID_IDX;
	}
	else
	{
		unsigned int remainingChildIndex = leafParent->getChildIdx(0);
		if (remainingChildIndex == leafIndex)
		{
			remainingChildIndex = leafParent->getChildIdx(1);
		}
		if (leafGrandParent == leafParent)
		{
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(tree->m_rootNodeIdx)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(tree->m_rootNodeIdx);
			tree->m_rootNodeIdx = remainingChildIndex;
		}
		else
		{
			int replaceBranch = tree->getChild(leafGrandParent, 0) != leafParent;
			unsigned int parentIndex = leafGrandParent->getChildIdx(replaceBranch);
			leafGrandParent->setChild(replaceBranch, remainingChildIndex);
			tree->getNode(leafIndex)->m_volume.setEmpty();
			tree->getNode(parentIndex)->m_volume.setEmpty();
			tree->m_nodeManager.removeAt(leafIndex);
			tree->m_nodeManager.removeAt(parentIndex);
		}
	}
}
}   // namespace f4m_141794c40
