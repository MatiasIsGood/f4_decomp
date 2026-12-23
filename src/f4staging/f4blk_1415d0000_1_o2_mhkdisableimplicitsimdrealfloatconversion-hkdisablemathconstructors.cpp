// src/f4staging/f4blk_1415d0000_1_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x1415d1040
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1040 {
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

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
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

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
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
class hknpCollisionQueryCollector;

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

	// Closest points of the mesh to a convex shape, in the mesh's space.
	struct GetClosestPointsToConvexQueryUnscaled
	{
		// Per-child node filter the AABB-distance wrappers call after their distance test; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
	};

	// Collects the keys of the primitives that overlap an AABB.
	template <typename RESULT>
	struct AabbOverlaps
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves);

		void* m_collector;
		BaseUnaryQuery m_base;
		RESULT* m_result;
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

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		QUERY* m_query;
	};

	// Visits the leaves within m_distanceSquared of the AABB (m_center, m_extents), the closer child first.
	template <typename QUERY>
	struct ClosestFromAabbWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkSimdReal distanceSquared(const NODE_CONTEXT& context) const
		{
			hkVector4 emin; emin.setSub(context.m_aabb.m_min, m_extents);
			hkVector4 emax; emax.setAdd(context.m_aabb.m_max, m_extents);
			hkVector4 cp; cp.setMax(emin, m_center);
			cp.setMin(emax, cp);
			return m_center.distanceToSquared(cp);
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

		hkAabb m_aabb;
		hkVector4 m_center;
		hkVector4 m_extents;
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

typedef hkcdTreeQueriesDynamic::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> hkClosestFromAabbConvexWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkClosestFromAabbConvexWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkClosestFromAabbConvexWrapper& query);

// src: PC_PDB_2019 0x1415d1040
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkClosestFromAabbConvexWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkClosestFromAabbConvexWrapper& query);
}   // namespace f4m_1415d1040
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d1520
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1520 {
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

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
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

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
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
struct hknpCollisionResult;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;

// Receives the hits of a query; m_earlyOutHitFraction bounds the hits still wanted.
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const = 0;

		hkPadSpu<hkUint32> m_hints;
		hkSimdReal m_earlyOutHitFraction;
};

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

	// Ray cast against the primitives of the mesh, one section at a time.
	struct RayCastQueryBase
	{
		// Per-node filter of the tree walks; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkUint32 m_flags;
	};

	// TYPE 1 also tests the shape key mask of each primitive.
	template <int TYPE>
	struct RayCastQuery : public RayCastQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
	};
}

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
		typedef typename TREE::NodeContext NodeContext;

		// Children test for queries without a processChildren member: each child through processNode.
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
			}
		};

		// Children test through the query's own processChildren.
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return query.template processChildren<TREE>(children);
			}
		};

		template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
		template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
		template <typename Q> static hkTrait::No hasProcessChildren(...);

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
		{
			typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
			return (IfProcessChildrenResult)Test::call(query, children);
		}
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

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		hkPadSpu<QUERY*> m_query;
	};

	// Ray cast whose early-out fraction lives in the query's collector.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (!this->m_query->isNodeEnabled(context))
			{
				return 0;
			}
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
			{
				return 0;
			}
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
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
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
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

typedef hkcdTreeQueriesDynamic::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0> > hkRayCastWrapper0;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkRayCastWrapper0>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkRayCastWrapper0& query);

// src: PC_PDB_2019 0x1415d1520
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkRayCastWrapper0>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkRayCastWrapper0& query);
}   // namespace f4m_1415d1520
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d1ac0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d1ac0 {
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

		__forceinline hkAabb getDomain() const { return this->m_domain; }

		__forceinline void getRootContext(NodeContext& context) const
		{
			context.m_aabb = getDomain();
			context.m_index = 0;
			context.m_node = this->m_nodes.begin();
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

		__forceinline const Node* getNode(int index) const { return &this->m_nodes[index]; }

		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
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
struct hknpCollisionResult;
struct hknpRayCastQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
class hknpShapeTagCodec;

// Receives the hits of a query; m_earlyOutHitFraction bounds the hits still wanted.
class hknpCollisionQueryCollector : public hkBaseObject
{
	public:

		virtual ~hknpCollisionQueryCollector() {}
		virtual void reset() = 0;
		virtual void addHit(const hknpCollisionResult& hit) = 0;
		virtual bool hasHit() const = 0;

		hkPadSpu<hkUint32> m_hints;
		hkSimdReal m_earlyOutHitFraction;
};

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

	// Ray cast against the primitives of the mesh, one section at a time.
	struct RayCastQueryBase
	{
		// Per-node filter of the tree walks; nodes are filtered per section here.
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 isNodeEnabled(const NODE_CONTEXT& node) const
		{
			return true;
		}

		BaseUnaryQuery m_base;
		hknpCollisionQueryContext* m_queryContext;
		const hknpRayCastQuery* m_query;
		const hknpCompressedMeshShape* m_shape;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hknpCollisionQueryCollector* m_collector;
		hkUint32 m_flags;
	};

	// TYPE 1 also tests the shape key mask of each primitive.
	template <int TYPE>
	struct RayCastQuery : public RayCastQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
	};
}

// Ray against AABB (slab test in ray space): true when the ray enters the box before *hitFractionInOut,
// which then receives the entry fraction.
__forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal* hitFractionInOut)
{
	hkAabb local; local.m_min.setSub(aabb.m_min, ray.m_origin); local.m_max.setSub(aabb.m_max, ray.m_origin);
	const hkSimdReal fraction = *hitFractionInOut;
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
		typedef typename TREE::NodeContext NodeContext;

		// Children test for queries without a processChildren member: each child through processNode.
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return (query.processNode(children[0]) ? 1 : 0) | (query.processNode(children[1]) ? 2 : 0);
			}
		};

		// Children test through the query's own processChildren.
		struct Member
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				return query.template processChildren<TREE>(children);
			}
		};

		template <typename Q, int (Q::*)(const NodeContext*) const> struct ConstMemberCheck {};
		template <typename Q> static hkTrait::Yes hasProcessChildren(ConstMemberCheck<Q, &Q::template processChildren<TREE, NodeContext> >*);
		template <typename Q> static hkTrait::No hasProcessChildren(...);

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children)
		{
			typedef typename hkTrait::If<sizeof(hasProcessChildren<QUERY>(0)) == sizeof(hkTrait::Yes), Member, Default>::Type Test;
			return (IfProcessChildrenResult)Test::call(query, children);
		}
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

	template <typename QUERY>
	struct BaseWrapper
	{
		template <typename TREE, typename SUBTREE, typename NODE_CONTEXT>
		__forceinline hkUint32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const NODE_CONTEXT& leaf) const
		{
			return m_query->m_base.enterSubTree(tree, subTree, leaf);
		}

		hkPadSpu<QUERY*> m_query;
	};

	// Ray cast whose early-out fraction lives in the query's collector.
	template <typename QUERY>
	struct RayCastWrapperExternal : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (!this->m_query->isNodeEnabled(context))
			{
				return 0;
			}
			hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
		}

		template <typename TREE, typename NODE_CONTEXT>
		__forceinline int processChildren(const NODE_CONTEXT* children) const
		{
			if (!this->m_query->isNodeEnabled(children[0]) && !this->m_query->isNodeEnabled(children[1]))
			{
				return 0;
			}
			const hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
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
		__forceinline void processLeaf(const NODE_CONTEXT& leaf) const
		{
			this->m_query->processLeaf(leaf, m_ray);
		}

		hkcdRay m_ray;
		mutable int m_selectResult;
	};

	// Visibility test: stops visiting the tree as soon as the query reports a hit.
	template <typename QUERY>
	struct VisibilityWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			if (m_isVisible)
			{
				if (!this->m_query->isNodeEnabled(context))
				{
					return 0;
				}
				hkSimdReal fraction = this->m_query->m_collector->m_earlyOutHitFraction;
				return hkcdIntersectRayAabb(m_ray, context.m_aabb, &fraction);
			}
			return 0;
		}

		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& leaf)
		{
			if (m_isVisible)
			{
				m_isVisible = this->m_query->processLeaf(leaf, m_ray) ? true : false;
			}
		}

		hkcdRay m_ray;
		hkBool m_isVisible;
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
					tree.setSlotFromContext(children[1], stackInstance.push());
					context = children[0];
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

typedef hkcdTreeQueriesDynamic::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1> > hkVisibilityWrapper1;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkVisibilityWrapper1>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkVisibilityWrapper1& query);

// src: PC_PDB_2019 0x1415d1ac0
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkVisibilityWrapper1>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkVisibilityWrapper1& query);
}   // namespace f4m_1415d1ac0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
