// src/f4staging/f4blk_141670000_9_f4_mhkdisablemathconstructors-hkmasktocmpfdat142dbfcc0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dbfcc0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" { extern __declspec(align(16)) const int DAT_142dbfcc0[64]; }

// @f4 0x141679c20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141679c20 {
// src: PC_PDB_2019 0x141679c20
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" { extern __declspec(align(16)) const unsigned int DAT_143830df0[4]; }
#define HK_MASKTOCMP_F DAT_142dbfcc0

struct hkcdFourAabb
{
	hkVector4f m_lx;
	hkVector4f m_hx;
	hkVector4f m_ly;
	hkVector4f m_hy;
	hkVector4f m_lz;
	hkVector4f m_hz;

	__forceinline void setEmpty()
	{
		m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
		m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
		m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
	}

	__forceinline void setAabb(int i, const hkAabb& aabb)
	{
		m_lx.setComponent(i, aabb.m_min.getComponent<0>());
		m_hx.setComponent(i, aabb.m_max.getComponent<0>());
		m_ly.setComponent(i, aabb.m_min.getComponent<1>());
		m_hy.setComponent(i, aabb.m_max.getComponent<1>());
		m_lz.setComponent(i, aabb.m_min.getComponent<2>());
		m_hz.setComponent(i, aabb.m_max.getComponent<2>());
	}
};

struct hkcdSimdTree : hkBaseObject
{
	struct Node : hkcdFourAabb
	{
		hkUint32 m_data[4];

		__forceinline void clear()
		{
			setEmpty();
			m_data[3] = 0;
			m_data[2] = 0;
			m_data[1] = 0;
			m_data[0] = 0;
		}

		__forceinline void setChild(int i, const hkAabb& aabb, hkUint32 data)
		{
			setAabb(i, aabb);
			m_data[i] = data;
		}

		__forceinline void setChildData(int i, hkUint32 data)
		{
			m_data[i] = data;
		}
	};

	void clear();

	template <typename TREE>
	void buildFromGenericTree(const TREE& tree);

	hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];

		static __forceinline void unpack(
			const hkAabb& parent,
			const Codec3Axis& leftNode,
			const Codec3Axis& rightNode,
			hkAabb& leftOut,
			hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());
			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(DAT_143830df0);
			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);
			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);
			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0); lo0.convertS32ToF32(fLo0); hi1.convertS32ToF32(fHi1); lo1.convertS32ToF32(fLo1);
			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;

		__forceinline bool isInternal() const
		{
			return (m_hiData & 0x80) != 0;
		}

		__forceinline int getData() const
		{
			return ((int)m_hiData << 16) | m_loData;
		}

		__forceinline int getDelta() const
		{
			return (int)((((hkUint32)(m_hiData & 0x7f)) << 16) | m_loData) * 2;
		}
	};

	struct NodeContextBase
	{
		hkAabb m_aabb;
		hkPadSpu<int> m_index;
	};

	class DefaultTreeStorage6
	{
	public:
		struct NodeContext : NodeContextBase
		{
			const Codec3Axis6* m_node;

			__forceinline const NodeContext& operator=(const NodeContext& other)
			{
				m_aabb = other.m_aabb;
				m_index = other.m_index;
				m_node = other.m_node;
				return *this;
			}

			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			__forceinline const Codec3Axis6* operator->() const { return m_node; }
		};

		hkArray<Codec3Axis6, hkContainerHeapAllocator> m_nodes;
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return m_nodes.getSize() == 0; }

		__forceinline void initializeRootContext(NodeContext& ctx, bool) const
		{
			ctx.m_aabb = m_domain;
			ctx.m_index = 0;
			ctx.m_node = m_nodes.begin();
		}

		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool) const
		{
			children[0].m_index = parent.m_index + 1;
			children[1].m_index = parent.m_index + parent->getDelta();
			children[0].m_node = &m_nodes[children[0].m_index];
			children[1].m_node = &m_nodes[children[1].m_index];
			Codec3Axis::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
	};
}

template <>
void hkcdSimdTree::buildFromGenericTree<hkcdStaticTree::DefaultTreeStorage6>(
	const hkcdStaticTree::DefaultTreeStorage6& tree)
{
	typedef hkcdStaticTree::DefaultTreeStorage6 TREE;
	clear();
	if (!tree.isEmpty())
	{
		hkAabb emptyAabb;
		emptyAabb.setEmpty();
		hkInplaceArray<TREE::NodeContext, 32> contexts;
		hkInplaceArray<int, 32> parents;
		tree.initializeRootContext(contexts.expandOne(), false);
		parents.pushBack(-1);
		if (!contexts.back()->isInternal())
		{
			m_nodes[1].setChild(0, contexts.back().m_aabb, (contexts.back()->getData() << 1) | 1);
		}
		else
		{
			m_nodes.popBack();
			do
			{
				const int parentCode = parents.back();
				parents.popBack();
				TREE::NodeContext nodeCtx = contexts.back();
				contexts.popBack();
				const int nodeIdx = m_nodes.getSize();
				Node* node = &m_nodes.expandOne();
				node->clear();
				if (parentCode != -1)
				{
					m_nodes[parentCode >> 8].setChildData(parentCode & 0xff, nodeIdx << 1);
				}
				TREE::NodeContext children[4];
				tree.fetchChildren(nodeCtx, children, false);
				int numChildren = 2;
				bool expanded = true;
				while (expanded && (numChildren << 1) <= 4)
				{
					int nextCount = 0;
					expanded = false;
					TREE::NodeContext nextChildren[4];
					for (int i = 0; i < numChildren; ++i)
					{
						if (children[i]->isInternal())
						{
							tree.fetchChildren(children[i], &nextChildren[nextCount], false);
							nextCount += 2;
							expanded = true;
						}
						else
						{
							nextChildren[nextCount++] = children[i];
						}
					}
					for (int i = 0; i < nextCount; ++i)
					{
						children[i] = nextChildren[i];
					}
					numChildren = nextCount;
				}
				bool swapped = true;
				while (swapped)
				{
					swapped = false;
					for (int i = 1; i < numChildren; ++i)
					{
						if (children[i - 1]->isInternal() && !children[i]->isInternal())
						{
							hkMath::swap(children[i - 1], children[i]);
							swapped = true;
						}
					}
				}
				for (int i = 0; i < numChildren; ++i)
				{
					if (children[i]->isInternal())
					{
						node->setChild(i, children[i].m_aabb, 0);
						contexts.pushBack(children[i]);
						parents.pushBack((nodeIdx << 8) | i);
					}
					else
					{
						node->setChild(i, children[i].m_aabb, (children[i]->getData() << 1) | 1);
					}
				}
			} while (contexts.getSize() != 0);
		}
	}
}
}   // namespace f4m_141679c20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
