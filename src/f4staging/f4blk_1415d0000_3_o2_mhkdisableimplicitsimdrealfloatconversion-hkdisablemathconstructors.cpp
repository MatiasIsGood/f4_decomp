// src/f4staging/f4blk_1415d0000_3_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x1415d3cc0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d3cc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Havok 2014.1 static AABB trees (hkcdStaticTree, hkcdStaticMeshTree) and their traversal (hkcdTreeQueries) as
// instantiated in hknpCompressedMeshShape.cpp for the two-level compressed mesh tree.

template <typename T>
class hkLocalArray : public hkArray<T>
{
	public:

		T* m_localMemory;
		int m_initialCapacity;
};

// The nibble mask {15, 15, 15, 0} of the compressed AABB codecs.
extern const hkIntVector DAT_143830df0;

namespace hkcdCompressedAabbCodecs
{
	// AABB compressed in 3 bytes: 4 bits per side and axis relative to the parent, on a quadratic scale.
	struct Aabb3BytesCodec
	{
		// The packed nibbles widened to one int per axis.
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
	};

	// 3-byte AABB plus 8 bits of data.
	struct Aabb4BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_data & 1) == 0; }

		hkUint8 m_data;
	};

	// 3-byte AABB plus 16 bits of data: a leaf's data, or an internal node's offset to its second child.
	struct Aabb5BytesCodec : public Aabb3BytesCodec
	{
		__forceinline bool isLeaf() const { return (m_hiData & 0x80) == 0; }

		__forceinline int getLeafData() const { return (m_hiData << 8) | m_loData; }

		__forceinline int getChildOffset() const { return ((m_hiData & 0x7f) << 8) | m_loData; }

		hkUint8 m_hiData;
		hkUint8 m_loData;
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis4 : public hkcdCompressedAabbCodecs::Aabb4BytesCodec
	{
	};

	struct Codec3Axis5 : public hkcdCompressedAabbCodecs::Aabb5BytesCodec
	{
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Node;

		hkArray<CODEC> m_nodes;
		hkAabb m_domain;
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
	{
	};

	class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
	{
	};

	template <typename STORAGE>
	struct Tree : public STORAGE
	{
		typedef typename STORAGE::Node Node;

		enum { IS_TWO_LEVEL = 0 };

		// A stacked node: its box and index.
		struct Slot
		{
			hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;

			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};

		// A node being visited: its box, index and address.
		struct NodeContext : public Slot
		{
			const Node* m_node;
		};

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }

			__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb.m_min = this->m_domain.m_min;
			context.m_aabb.m_max = this->m_domain.m_max;
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
		}

		__forceinline bool isInternal(const NodeContext& context) const { return !context.m_node->isLeaf(); }

		template <typename QUERY>
		__forceinline void processLeaf(QUERY& query, const NodeContext& leaf) const { query.processLeaf(leaf); }

		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int index0 = context.m_index + 1;
			children[0].m_index = index0;
			const int index1 = context.m_index + context.m_node->getChildOffset() * 2;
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
			slot.m_aabb.m_min = context.m_aabb.m_min;
			slot.m_aabb.m_max = context.m_aabb.m_max;
			slot.m_index = context.m_index;
		}

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb.m_min = slot.m_aabb.m_min;
			context.m_aabb.m_max = slot.m_aabb.m_max;
		}
	};
}

namespace hkcdTreeQueriesStacks
{
	// A traversal stack on hkLocalArray storage.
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

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	// A packed run: offset in the upper 24 bits, count in the lower 8.
	struct Interval
	{
		__forceinline hkUint32 getOffset() const { return m_data >> 8; }
		__forceinline hkUint32 getCount() const { return m_data & 0xff; }

		hkUint32 m_data;
	};

	// One section: a small tree of primitives with its own vertex codec.
	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		hkFloat32 m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		Interval m_sharedVertices;
		Interval m_primitives;
		Interval m_dataRuns;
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
	hkArray<Section> m_sections;
	hkArray<hkUint32> m_primitives;
	hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint16 m_value;
	hkUint8 m_index;
	hkUint8 m_count;
};

// Key and vertex-packing parameters of a static mesh tree.
template <typename KEY, typename SECTION_KEY, int BITS_PER_PRIMITIVE_KEY, int BITS_PER_SECTION_KEY>
struct hkcdStaticMeshTreeCommonConfig
{
};

// The mesh tree with its vertex and per-primitive data storage.
template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<DATARUN> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }
};

struct hknpCompressedMeshShapeData
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hknpCompressedMeshShapeTree m_meshTree;
};

struct hknpCompressedMeshShape
{
	void* m_vtable;
	hkUint32 m_memSizeAndRefCount;
	hkUint8 m_type;
	hkUint8 m_dispatchType;
	hkUint16 m_flags;
	hkUint8 m_numShapeKeyBits;
	hkUint8 m_shapeTagCodecType;
	hkReal m_convexRadius;
	hkUint64 m_userData;
	void* m_properties;
	hkUint32 m_shapeTagCodecInfo;
	hkUint32 m_numShapeKeys;
	hkAabb m_aabb;
	void* m_edgeWeldingMap;
	void* m_quadTree;
	hknpCompressedMeshShapeData* m_data;
};

// A shape key mask of a compressed mesh: the section bits (256 per section) then the node bits.
struct hknpCompressedMeshShapeKeyMask
{
	__forceinline bool isNodeEnabled(int nodeIndex) const
	{
		const hkUint32* nodeBits = &m_filter[m_shape->m_data->m_meshTree.m_sections.getSize() << 3];
		return ((nodeBits[nodeIndex / 32] >> (nodeIndex % 32)) & 1) != 0;
	}

	void* m_vtable;
	const hknpCompressedMeshShape* m_shape;
	hkArray<hkUint32> m_filter;
};

struct hknpCollisionQueryContext;
struct hknpShapeCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;
class hknpShape;

class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector();
		virtual void reset() = 0;

		unsigned int m_hints;
		hkSimdFloat32 m_earlyOutHitFraction;
};

namespace hkAabbUtil
{
	void calcAabb(const hkTransformf& localToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

// Slab test of a ray against a box: the entry fraction is written back, a hit enters before *hitFractionInOut.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	hkVector4 t0; t0.setMul(ray.m_invDirection, local.m_min);
	hkVector4 t1; t1.setMul(ray.m_invDirection, local.m_max);
	hkVector4 tMin; tMin.setMin(t0, t1);
	hkVector4 tMax; tMax.setMax(t0, t1);
	hkSimdReal tNear; tNear.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
	hkSimdReal tFar; tFar.setMin(tMax.horizontalMin<3>(), *hitFractionInOut);
	*hitFractionInOut = tNear;
	return tNear.isLessEqual(tFar);
}

namespace hknpCompressedMeshShapeInternals
{
	// Query state shared by the single-shape queries: the section being decoded and the shape key mask.
	struct BaseUnaryQuery
	{
		// Called on a leaf of the mesh tree: false when the shape key mask disables it, else selects its section.
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			if (m_shapeKeyMask && !m_shapeKeyMask->isNodeEnabled(leaf.m_index))
			{
				return 0;
			}
			const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
			const int sectionIndex = (int)(subTree - sections);
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = sectionIndex;
				m_sectionIndex = sectionIndex;
				const hkcdStaticMeshTreeBase::Section& section = *m_section;
				m_packedVertices = m_mesh->m_packedVertices.begin() + section.m_firstPackedVertex;
				m_sharedVertices = &m_mesh->m_sharedVertices[section.m_page << 16];
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + section.m_sharedVertices.getOffset();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + section.m_dataRuns.getOffset();
				m_firstSharedIndex = section.m_sharedVertices.getCount();
				m_primitives = m_mesh->m_primitives.begin() + section.m_primitives.getOffset();
				m_offset.load<4, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[0]);
				m_scale.load<3, HK_IO_NATIVE_ALIGNED>(&section.m_codecParms[3]);
				m_scale.zeroComponent<3>();
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getCount();
			}
			return 1;
		}

		hknpCollisionQueryContext* m_queryContext;
		const hknpCompressedMeshShape* m_shape;
		hkUint32 m_shapeTagFilter;
		hkUint32 m_numKeyBits;
		hkUint64 m_rootKey;
		hkVector4 m_offset;
		hkVector4 m_scale;
		const hknpCompressedMeshShapeTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkUint32* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
		hkUint32 m_shapeKeyBase;
		hkUint64 m_sectionKeyBase;
		hkUint64 m_primitiveKeyBase;
		const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
	};

	// Casts a shape through the mesh: the decoding state, then the cast's own data.
	struct ShapeCastQueryBase : public BaseUnaryQuery
	{
		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
		{
			return BaseUnaryQuery::enterSubTree(tree, subTree, leaf);
		}

		hkTransformf m_queryToTarget;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* m_queryShapeFilterData;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		bool m_queryAndTargetSwapped;
		const hknpShape* m_queryShape;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* m_startPointCollector;
	};

	// Casts a shape through a scaled mesh: the tree's boxes are moved into the cast's space before the slab test.
	struct ShapeCastQueryScaled : public ShapeCastQueryBase
	{
		template <typename TREE, typename NODE_CONTEXT>
		__forceinline hkUint32 processNode(const NODE_CONTEXT& node) const
		{
			hkSimdReal fraction = m_collector->m_earlyOutHitFraction;
			hkAabb aabb; hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, aabb);
			hkAabb expanded; expanded.m_min.setSub(aabb.m_min, m_halfExtent); expanded.m_max.setAdd(aabb.m_max, m_halfExtent);
			return hkcdIntersectRayAabb(m_ray, expanded, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children)
		{
			hkAabb aabb0; hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabb aabb1; hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkAabb expanded0; expanded0.m_min.setSub(aabb0.m_min, m_halfExtent); expanded0.m_max.setAdd(aabb0.m_max, m_halfExtent);
			hkAabb expanded1; expanded1.m_min.setSub(aabb1.m_min, m_halfExtent); expanded1.m_max.setAdd(aabb1.m_max, m_halfExtent);
			hkSimdReal t0 = m_collector->m_earlyOutHitFraction;
			hkSimdReal t1 = t0;
			const int mask = (hkcdIntersectRayAabb(m_ray, expanded0, &t0) ? 1 : 0) | (hkcdIntersectRayAabb(m_ray, expanded1, &t1) ? 2 : 0);
			if (mask == 3)
			{
				m_selectResult = t1.isLess(t0) ? 1 : 0;
			}
			return mask;
		}

		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};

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

	// Children are tested one by one through processNode unless the query tests both at once.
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

	// Leaves of a two-level tree (N = 1) are sub-trees walked with the same stack and query.
	template <typename BASE, int N>
	struct UnaryTrampoline
	{
		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			tree.processLeaf(query, leaf);
		}
	};

	template <typename BASE>
	struct UnaryTrampoline<BASE, 1>
	{
		template <typename TREE, typename SUBTREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			const SUBTREE* enteredTree = &subTree;
			if (query.enterSubTree(tree, enteredTree, leaf))
			{
				BASE::unary(*enteredTree, stackInstance, query);
			}
		}

		template <typename TREE, typename STACK_INSTANCE, typename QUERY>
		static __forceinline void processLeaf(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query, const typename TREE::NodeContext& leaf)
		{
			processSubTree(tree, tree.getSection(leaf), stackInstance, query, leaf);
		}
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
	if (!query.template processNode<TREE>(context))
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
			UnaryTrampoline<hkcdTreeQueries, (TREE::IS_TWO_LEVEL ? 1 : 0)>::processLeaf(tree, stackInstance, query, context);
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

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack5;

typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled hkShapeCastScaledQuery;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkShapeCastScaledQuery>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkShapeCastScaledQuery& query);

// src: PC_PDB_2019 0x1415d3cc0
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkShapeCastScaledQuery>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkShapeCastScaledQuery& query);
}   // namespace f4m_1415d3cc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
