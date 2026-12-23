// src/f4staging/f4blk_141f40000_1_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkcdRay.h"

// @f4 0x141f41420
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f41420 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hkcdStaticAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector DAT_143830df0;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getLeafData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, DAT_143830df0);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		// Node index held as a small value type.
		struct Index
		{
			__forceinline operator int() const { return m_value; }
			__forceinline Index& operator=(int value) { m_value = value; return *this; }

			int m_value;
		};

		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			Index m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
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
struct WrappedClosestPointQuery
{
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& leaf, hkVector4Parameter point, hkSimdReal& distanceSquared)
	{
		hkVector4 closest = point;
		hkSimdReal d;
		if (m_collector)
		{
			d = m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, point, closest, distanceSquared);
		}
		else
		{
			leaf.m_aabb.projectPoint(closest, closest);
			d = closest.distanceToSquared(point);
		}
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_closestPoint = closest;
			m_key = leaf.m_node->getLeafData();
		}
		return 1;
	}

	hkUint32 m_key;
	hkVector4 m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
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
			const int mask = (d0.isLessEqual(m_distanceSquared) ? 1 : 0) | (d1.isLessEqual(m_distanceSquared) ? 2 : 0);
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
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, m_radius);
			hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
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

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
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

// src: PC_PDB_2019 0x141f41420
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >& query);
}   // namespace f4m_141f41420
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141f418f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141f418f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1: Geometry/Internal/DataStructures/StaticTree (hkcdStaticTree, hkcdTreeQueries) as used by
// hkcdStaticAabbTree.cpp.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

extern const hkIntVector DAT_143830df0;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 6 bytes: 4 bits per side and axis relative to the parent, plus 24 bits of data.
	struct Aabb6BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline hkUint32 getLeafData() const { return (hkUint32(m_hiData) << 16) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 16) | m_loData; }

		__forceinline void loadBytes(hkIntVector& data) const
		{
			hkIntVector bytes; bytes.load<1, HK_IO_NATIVE_ALIGNED>((const hkUint32*)m_xyz);
			data.setSplit8To32(bytes);
		}

		// The child's offsets from the parent's box: squared nibbles scaled by the parent's extent / 226.
		static __forceinline void decompressOffsets(hkIntVectorParameter data, hkVector4Parameter scale, hkVector4& minOffset, hkVector4& maxOffset)
		{
			hkIntVector minBits; minBits.setShiftRight32<4>(data);
			hkIntVector maxBits; maxBits.setAnd(data, DAT_143830df0);
			minBits.convertS32ToF32(minOffset);
			maxBits.convertS32ToF32(maxOffset);
			minOffset.mul(minOffset);
			maxOffset.mul(maxOffset);
			minOffset.mul(scale);
			maxOffset.mul(scale);
		}


		hkUint8 m_xyz[3];
		hkUint8 m_hiData;
		hkUint16 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis6 : public hkcdCompressedAabbCodecs::Aabb6BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		// Node index held as a small value type.
		struct Index
		{
			__forceinline operator int() const { return m_value; }
			__forceinline Index& operator=(int value) { m_value = value; return *this; }

			int m_value;
		};

		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			Index m_index;
		};

		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_node = this->m_nodes.begin();
			context.m_index = 0;
			context.m_aabb = this->m_domain;
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
			children[0].m_index = index0;
			children[1].m_index = index1;
			children[0].m_node = &this->m_nodes[index0];
			children[1].m_node = &this->m_nodes[index1];
			hkVector4 scale; scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			hkIntVector data0; children[0].m_node->loadBytes(data0);
			hkIntVector data1; children[1].m_node->loadBytes(data1);
			hkVector4 minOffset0, maxOffset0; Node::decompressOffsets(data0, scale, minOffset0, maxOffset0);
			hkVector4 minOffset1, maxOffset1; Node::decompressOffsets(data1, scale, minOffset1, maxOffset1);
			children[0].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			children[0].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			children[1].m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
			children[1].m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
		}

		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = &this->m_nodes[slot.m_index];
			context.m_aabb = slot.m_aabb;
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6>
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
struct WrappedClosestPointQuery
{
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& leaf, hkVector4Parameter point, hkSimdReal& distanceSquared)
	{
		hkVector4 closest = point;
		hkSimdReal d;
		if (m_collector)
		{
			d = m_collector->processLeaf(leaf.m_node->getLeafData(), leaf.m_aabb, point, closest, distanceSquared);
		}
		else
		{
			leaf.m_aabb.projectPoint(closest, closest);
			d = closest.distanceToSquared(point);
		}
		if (d.isLess(distanceSquared))
		{
			distanceSquared = d;
			m_closestPoint = closest;
			m_key = leaf.m_node->getLeafData();
		}
		return 1;
	}

	hkUint32 m_key;
	hkVector4 m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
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
			const int mask = (d0.isLessEqual(m_distanceSquared) ? 1 : 0) | (d1.isLessEqual(m_distanceSquared) ? 2 : 0);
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
			const hkSimdReal& radius = m_radius;
			hkAabb expanded; expanded.setExpandBy(context.m_aabb, radius);
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction) != 0;
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdReal fraction = m_ray.m_direction.getComponent<3>();
			const hkSimdReal& radius = m_radius;
			hkAabb expanded0; expanded0.setExpandBy(children[0].m_aabb, radius);
			hkAabb expanded1; expanded1.setExpandBy(children[1].m_aabb, radius);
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

	NodeContext context;
	tree.getRootContext(context);
	const int stackBase = stackInstance.getSize();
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

// src: PC_PDB_2019 0x141f418f0
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<hkcdStaticTree::DefaultTreeStorage6, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> > >(const hkcdStaticTree::DefaultTreeStorage6& tree, hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>& stackInstance, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SphereCastWrapper<WrappedRaycastQuery<hkcdStaticTree::DefaultTreeStorage6> >& query);
}   // namespace f4m_141f418f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
