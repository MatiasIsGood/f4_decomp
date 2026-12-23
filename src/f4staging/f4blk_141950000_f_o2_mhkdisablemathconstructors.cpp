// src/f4staging/f4blk_141950000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14195f1b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14195f1b0 {
// src: PC_PDB_2019 0x14195f1b0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const unsigned int DAT_143830df0[4]; }

hkUint32 __cdecl hkcdIntersectTriangleTriangle(const hkVector4f (&vertsA)[3], const hkVector4f (&vertsB)[3]);

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};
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

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};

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

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
	__forceinline void setFraction(const hkSimdFloat32& f)
	{
		m_direction.setComponent<3>(f);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32& fractionOut)
{
	hkVector4f d0; d0.setSub(aabb.m_min, ray.m_origin);
	hkVector4f d1; d1.setSub(aabb.m_max, ray.m_origin);
	d0.mul(ray.m_invDirection);
	d1.mul(ray.m_invDirection);
	hkVector4f tMin; tMin.setMin(d0, d1);
	hkVector4f tMax; tMax.setMax(d0, d1);
	hkSimdFloat32 nearVal = tMin.horizontalMax<3>();
	hkSimdFloat32 farVal = tMax.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	farVal.setMin(farVal, ray.getFraction());
	fractionOut = nearVal;
	return nearVal <= farVal;
}

static __forceinline hkBool32 hkcdIntersectRayAabb(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32* fractionOut)
{
	return hkcdRayDirectionAabbIntersect(ray, aabb, *fractionOut);
}

class hkcdAabbTreeQueries
{
public:
	class RaycastCollector
	{
	public:
		virtual ~RaycastCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, hkSimdFloat32& fractionInOut) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedRaycastQuery
{
	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkUint32 m_hasHit;
	__forceinline void processLeaf(const typename TREE::NodeContext& context, hkcdRay& ray)
	{
		hkSimdFloat32 fraction = ray.getFraction();
		m_hasHit |= m_collector->processLeaf(context.m_node->getData(), context.m_aabb, fraction);
		ray.setFraction(fraction);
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

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}

namespace hkgpMeshInternals
{
	struct SimpleCollector
	{
		hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_triangles;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			m_triangles.pushBack(reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData()));
			return 1;
		}
	};

	struct TriangleOverlap
	{
		hkUint32 m_found;
		hkVector4f m_vertices[3];
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			const hkgpMeshBase::Triangle* tri = reinterpret_cast<const hkgpMeshBase::Triangle*>(context.m_node->getData());
			hkVector4f triVerts[3] = {
				tri->m_vertices[0]->m_position,
				tri->m_vertices[1]->m_position,
				tri->m_vertices[2]->m_position
			};
			m_found |= hkcdIntersectTriangleTriangle(m_vertices, triVerts);
			return !m_found;
		}
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			hkVector4fComparison r = x.m_max.greaterEqual(y.m_min);
			r.setAnd(r, y.m_max.greaterEqual(x.m_min));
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
				m_selectResult = (d1 < d0);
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
	struct RayCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct SphereCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		hkSimdFloat32 m_radius;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkAabb aabb;
			aabb.m_min.setSub(context.m_aabb.m_min, m_radius);
			aabb.m_max.setAdd(context.m_aabb.m_max, m_radius);
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkAabb aabb0, aabb1;
			aabb0.m_min.setSub(children[0].m_aabb.m_min, m_radius);
			aabb0.m_max.setAdd(children[0].m_aabb.m_max, m_radius);
			aabb1.m_min.setSub(children[1].m_aabb.m_min, m_radius);
			aabb1.m_max.setAdd(children[1].m_aabb.m_max, m_radius);
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, aabb0, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, aabb1, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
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
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>
>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>&
);
}   // namespace f4m_14195f1b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
