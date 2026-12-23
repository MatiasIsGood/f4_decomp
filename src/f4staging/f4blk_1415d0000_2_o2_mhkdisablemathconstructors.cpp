// src/f4staging/f4blk_1415d0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415d2020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d2020 {
// src: PC_PDB_2019 0x1415d2020
extern "C" { extern __declspec(align(16)) const unsigned int DAT_143830df0[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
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
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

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
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};



namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToConvexQueryScaled : public GetClosestPointsToConvexQueryBase
	{
		hkTransformf m_targetToWorldWithScale;
		hkAabb m_queryAabb;
		int m_selectResult;
		static __forceinline hkSimdFloat32 aabbAabbDistanceSquared(const hkAabb& aabbA, const hkAabb& aabbB)
		{
			hkVector4f centerA; aabbA.getCenter(centerA);
			hkVector4f halfExtentsA; aabbA.getHalfExtents(halfExtentsA);
			hkAabb enlargedB;
			enlargedB.m_min.setSub(aabbB.m_min, halfExtentsA);
			enlargedB.m_max.setAdd(aabbB.m_max, halfExtentsA);
			hkVector4f cp;
			cp.setMax(enlargedB.m_min, centerA);
			cp.setMin(enlargedB.m_max, cp);
			hkVector4f d; d.setSub(centerA, cp);
			return d.lengthSquared<3>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			return aabbAabbDistanceSquared(m_queryAabb, transformedAabb) <= maxDistSq;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled&
);
}   // namespace f4m_1415d2020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d2600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d2600 {
// src: PC_PDB_2019 0x1415d2600
extern "C" { extern __declspec(align(16)) const unsigned int DAT_143830df0[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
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
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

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
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};



namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

	struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		hkTransformf m_targetToWorldWithScale;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0&
);
}   // namespace f4m_1415d2600
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d2bf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d2bf0 {
// src: PC_PDB_2019 0x1415d2bf0
extern "C" { extern __declspec(align(16)) const unsigned int DAT_143830df0[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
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
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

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
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		hkUint8 m_numPackedVertices;
		hkUint8 m_numSharedIndices;
		hkUint16 m_leafIndex;
		hkUint8 m_page;
		hkUint8 m_flags;
		hkUint8 m_layerData;
		hkUint8 m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	hkUint32 m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};



namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

	struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		hkTransformf m_targetToWorldWithScale;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

}


namespace hknpCompressedMeshShapeInternals
{
	struct GetClosestPointsToHeightFieldQueryScaled1 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_targetToQueryWithScale;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}


template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1&
);
}   // namespace f4m_1415d2bf0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
