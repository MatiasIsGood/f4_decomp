// src/f4staging/f4blk_141f30000_a_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x141f3a150
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3a150 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			const Index index1 = context.m_node->m_children[1];
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &getNode(index0);
			children[1].m_node = &getNode(index1);
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		// A slot is the node index, copied as one aligned POD element.
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

	class RaycastCollector
	{
		public:

			virtual ~RaycastCollector() {}

			virtual hkBool32 processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& fractionInOut) = 0;
	};

};

template <typename TREE>
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkBool32 m_hit;
};

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct RayCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141f3a150
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query);
}   // namespace f4m_141f3a150
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f3a570
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f3a570 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/DynamicTree (hkcdDynamicTree, hkcdTreeQueries) as used by
// hkcdDynamicAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

namespace hkcdDynamicTree
{
	// Node of the 48-byte dynamic tree: the box, the parent and two children (32-bit node indices, 0 = none).
	// A leaf has no first child and keeps its data in the second.
	struct Codec32
	{
		typedef hkUint32 Index;

		__forceinline bool isLeaf() const { return m_children[0] == 0; }

		__forceinline hkUint32 getLeafData() const { return m_children[1]; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;
		typedef typename CODEC::Index Index;

		hkArray<CODEC> m_nodes;
		Index m_firstFree;
	};

	struct DynamicStorage32 : public DynamicStorage<Codec32>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;
		typedef typename STORAGE::Index Index;
		typedef Index Slot;

		struct NodeContext
		{
			hkAabb m_aabb;
			const Node* m_node;
			Index m_index;
		};

		__forceinline const Node& getNode(Index index) const { return this->m_nodes.begin()[index]; }

		__forceinline bool isEmpty() const { return m_root == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_index = m_root;
			context.m_node = &getNode(m_root);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const Index index0 = context.m_node->m_children[0];
			const Index index1 = context.m_node->m_children[1];
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &getNode(index0);
			children[1].m_node = &getNode(index1);
			children[0].m_aabb = children[0].m_node->m_aabb;
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

		// A slot is the node index, copied as one aligned POD element.
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			hkMemUtil::memCpyOneAligned<sizeof(Slot), __alignof(Slot)>(&slot, &context.m_index);
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot;
			context.m_node = &getNode(slot);
			context.m_aabb.m_min = context.m_node->m_aabb.m_min;
			context.m_aabb.m_max = context.m_node->m_aabb.m_max;
		}

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Index m_root;
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

namespace hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline int getSize() const { return m_stack.getSize(); }

		__forceinline T& push() { return m_stack.expandOne(); }

		__forceinline const T& pop()
		{
			const T& value = m_stack.back();
			m_stack.popBack();
			return value;
		}

		hkLocalArray<T> m_stack;
	};
}

struct hkcdAabbTreeQueries
{
	class ClosestPointCollector
	{
		public:

			virtual ~ClosestPointCollector() {}

			virtual hkSimdReal processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkVector4Parameter point, hkVector4& closestPointOut, hkSimdRealParameter maxDistanceSquared) = 0;
	};

	class RaycastCollector
	{
		public:

			virtual ~RaycastCollector() {}

			virtual hkBool32 processLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& fractionInOut) = 0;
	};

};

template <typename TREE>
struct WrappedRaycastQuery
{
	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	__forceinline void processLeaf(const typename TREE::NodeContext& leaf, hkcdRay& ray, hkSimdReal& radius)
	{
		hkSimdReal fraction = ray.m_direction.getComponent<3>();
		m_hit |= m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, fraction);
		ray.m_direction.setComponent<3>(fraction);
	}

	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkBool32 m_hit;
};

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	const hkSimdReal fraction = *hitFractionInOut;
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), fraction);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
struct hkcdTreeQueries
{
	enum IfProcessChildrenResult
	{
		PROCESS_NONE = 0,
		PROCESS_FIRST = 1,
		PROCESS_SECOND = 2,
		PROCESS_BOTH = 3
	};

	template <typename QUERY, typename TREE>
	struct IfProcessChildren
	{
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children) { return query.template processChildren<TREE>(children); }
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Member::call(query, children); }
	};

	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY* m_query;
	};

	template <typename QUERY>
	struct RayCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		int m_selectResult;
	};
	template <typename QUERY>
	struct SphereCastWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, m_radius);
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			hkAabb expanded0; expanded0.setExpandBy(children[0].m_aabb, m_radius);
			hkAabb expanded1; expanded1.setExpandBy(children[1].m_aabb, m_radius);
			hkSimdReal t0 = fraction;
			hkSimdReal t1 = fraction;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_ray, m_radius);
		}

		hkcdRay m_ray;
		hkSimdReal m_radius;
		int m_selectResult;
	};

	template <typename TREE, typename STACK_INSTANCE, typename QUERY>
	static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK, int STACK_SIZE, int ROTATE>
template <typename TREE, typename STACK_INSTANCE, typename QUERY>
void hkcdTreeQueries<STACK, STACK_SIZE, ROTATE>::unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
{
	typedef typename TREE::NodeContext NodeContext;

	if (tree.isEmpty())
	{
		return;
	}

	const int stackBase = stackInstance.getSize();
	NodeContext context;
	tree.getRootContext(context);
	if (!query.processNode(context))
	{
		return;
	}

	for (;;)
	{
		if (tree.isInternal(context))
		{
			NodeContext children[2];
			tree.fetchChildren(context, children);
			switch (IfProcessChildren<QUERY, TREE>::call(query, children))
			{
				case PROCESS_NONE:
					goto popNode;
				case PROCESS_FIRST:
					context = children[0];
					continue;
				case PROCESS_SECOND:
					context = children[1];
					continue;
				case PROCESS_BOTH:
				{
					const int first = query.m_selectResult;
					tree.setSlotFromContext(children[1 - first], stackInstance.push());
					context = children[first];
				}
				continue;
			}
		}
		else
		{
			UnaryTrampoline<hkcdTreeQueries, 0>::processLeaf(tree, stackInstance, query, context);
		}
popNode:

		if (stackInstance.getSize() > stackBase)
		{
			tree.setContextFromSlot(stackInstance.pop(), context);
		}
		else
		{
			break;
		}
	}
}

// src: PC_PDB_2019 0x141f3a570
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::DefaultTree48Storage, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> > >(const hkcdDynamicTree::DefaultTree48Storage& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned int>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage> >& query);
}   // namespace f4m_141f3a570
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
