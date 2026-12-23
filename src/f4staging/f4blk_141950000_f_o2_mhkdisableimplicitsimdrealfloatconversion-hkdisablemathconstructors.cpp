// src/f4staging/f4blk_141950000_f_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x14195f3a0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195f3a0 {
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

	// Node of the pointer-sized dynamic tree (64 bytes): pointer-sized node indices.
	struct CodecPtr
	{
		typedef hkUlong Index;

		__forceinline bool isLeaf() const { return hkUint32(m_children[0]) == 0; }

		hkAabb m_aabb;
		Index m_parent;
		Index m_children[2];
		Index m_pad;
	};

	struct DynamicStoragePtr : public DynamicStorage<CodecPtr>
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
			children[0].m_index = index0;
			children[0].m_node = &getNode(index0);
			children[0].m_aabb = children[0].m_node->m_aabb;
			const Index index1 = context.m_node->m_children[1];
			children[1].m_index = index1;
			children[1].m_node = &getNode(index1);
			children[1].m_aabb = children[1].m_node->m_aabb;
		}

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

};

struct hkgpMeshBase
{
	struct Vertex
	{
		Vertex* m_prev;
		Vertex* m_next;
		hkUint64 m_data;
		hkUint64 m_tag;
		hkVector4 m_position;
	};

	struct Triangle
	{
		Triangle* m_prev;
		Triangle* m_next;
		Vertex* m_vertices[3];
	};
};

struct hkGeometryProcessing
{
	static hkSimdReal __cdecl squaredDistanceFromPointToTriangle(const hkVector4& point, const hkVector4& a, const hkVector4& b, const hkVector4& c, hkVector4& projectionOut, hkVector4* barycentricOut);
};

// Nearest triangle of a mesh tree: keeps the projection, its barycentric coordinates and the triangle.
struct NearestFeaturePolicy
{
	__forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* triangle, const hkVector4& point, hkSimdReal& distanceSquared)
	{
		const hkVector4 vertices[3] = { triangle->m_vertices[0]->m_position, triangle->m_vertices[1]->m_position, triangle->m_vertices[2]->m_position };
		hkVector4 projection;
		hkVector4 barycentric;
		const hkSimdReal d = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, vertices[0], vertices[1], vertices[2], projection, &barycentric);
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_projection = projection;
			m_barycentric = barycentric;
			m_triangle = triangle;
		}
		return 1;
	}

	template <typename NODE_CONTEXT>
	__forceinline hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkVector4& point, hkSimdReal& distanceSquared)
	{
		return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->m_children[1], point, distanceSquared);
	}

	template <typename NODE_CONTEXT>
	__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
	{
		return true;
	}

	hkVector4 m_projection;
	hkVector4 m_barycentric;
	hkgpMeshBase::Triangle* m_triangle;
};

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
	struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 cp; cp.setMax(context.m_aabb.m_min, m_point);
			cp.setMin(context.m_aabb.m_max, cp);
			return m_point.distanceToSquared(cp);
		}

		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context)
		{
			return distanceSquared(context).isLessEqual(m_distanceSquared) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal d0 = distanceSquared(children[0]);
			const hkSimdReal d1 = distanceSquared(children[1]);
			const int mask = ((d0.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[0])) ? 1 : 0) | ((d1.isLessEqual(m_distanceSquared) && this->m_query->isNodeEnabled(children[1])) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = d1.isLess(d0) ? 1 : 0;
			}
			return mask;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
		}

		hkVector4 m_point;
		hkSimdReal m_distanceSquared;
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

// src: PC_PDB_2019 0x14195f3a0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<NearestFeaturePolicy> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, unsigned __int64>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromPointWrapper<NearestFeaturePolicy>& query);
}   // namespace f4m_14195f3a0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
