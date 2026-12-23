// src/f4staging/f4blk_1415d0000_0_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415d0820
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d0820 {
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

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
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
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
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

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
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
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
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

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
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
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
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
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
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

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0820
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace f4m_1415d0820
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0c30
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415d0c30 {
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

		// The child's box inside its parent's.
		__forceinline void unpackScaled(const hkAabb& parent, hkVector4Parameter scale, hkAabb& aabbOut) const
		{
			hkIntVector data; loadBytes(data);
			hkVector4 minOffset, maxOffset; decompressOffsets(data, scale, minOffset, maxOffset);
			aabbOut.m_min.setAdd(parent.m_min, minOffset);
			aabbOut.m_max.setSub(parent.m_max, maxOffset);
		}

		__forceinline void unpack(const hkAabb& parent, hkAabb& aabbOut) const
		{
			hkVector4 scale; scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());
			unpackScaled(parent, scale, aabbOut);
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
			NodeContext& left = children[0];
			NodeContext& right = children[1];
			left.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset0);
			left.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset0);
			right.m_aabb.m_max.setSub(context.m_aabb.m_max, maxOffset1);
			right.m_aabb.m_min.setAdd(context.m_aabb.m_min, minOffset1);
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

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
	enum { IS_TWO_LEVEL = 1 };

	__forceinline const Section& getSection(const NodeContext& leaf) const { return m_sections[leaf.m_node->getLeafData()]; }

	hkArray<hkUint32> m_packedVertices;
	hkArray<hkUint64> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun> m_primitiveDataRuns;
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
		struct Default
		{
			template <typename NODE_CONTEXT>
			static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
			{
				const int first = 0;
				return (query.processNode(children[first]) ? 1 : 0) | (query.processNode(children[1 - first]) ? 2 : 0);
			}
		};

		template <typename NODE_CONTEXT>
		static __forceinline IfProcessChildrenResult call(QUERY& query, const NODE_CONTEXT* children) { return (IfProcessChildrenResult)Default::call(query, children); }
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

	// Visits every leaf whose box overlaps the AABB.
	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
	{
		template <typename NODE_CONTEXT>
		__forceinline bool processNode(const NODE_CONTEXT& context) const
		{
			return m_aabb.overlaps(context.m_aabb) != 0;
		}

		hkAabb m_aabb;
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
	{
		const hkVector4 queryMin = query.m_aabb.m_min;
		const hkVector4 queryMax = query.m_aabb.m_max;
		hkVector4Comparison maxcomp = context.m_aabb.m_min.lessEqual(queryMax);
		hkVector4Comparison mincomp = queryMin.lessEqual(context.m_aabb.m_max);
		hkVector4Comparison both;
		both.setAnd(mincomp, maxcomp);
		if (!both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
		{
			return;
		}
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
				{
					const int first = 0;
					context = children[first];
				}
				continue;
				case PROCESS_SECOND:
				{
					const int second = 1;
					context = children[second];
				}
				continue;
				case PROCESS_BOTH:
				{
					const int first = 0;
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

typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> hkAabbOverlapsArrayQuery;
typedef hkcdTreeQueriesDynamic::AabbOverlapsNoEarlyExitWrapper<hkAabbOverlapsArrayQuery> hkNoEarlyExitArrayWrapper;

template <>
template <>
void hkcdTreeQueriesDynamic::unary<hkcdStaticMeshTreeBase::Section, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hkcdStaticMeshTreeBase::Section& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);

// src: PC_PDB_2019 0x1415d0c30
template void hkcdTreeQueriesDynamic::unary<hknpCompressedMeshShapeTree, hkcdDynamicStack5, hkNoEarlyExitArrayWrapper>(
	const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack5& stackInstance, hkNoEarlyExitArrayWrapper& query);
}   // namespace f4m_1415d0c30
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
