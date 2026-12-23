// src/f4staging/f4blk_141580000_9_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141589220
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141589220 {
#define HK_DISABLE_MATH_CONSTRUCTORS 1
#define HK_DISABLE_OLD_VECTOR4_INTERFACE 1
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION 1

// src: PDB 1.10.155
extern const hkIntVector DAT_143830df0;

struct hknpCollisionQueryCollector : hkBaseObject
{
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;

	__forceinline const hkSimdFloat32& getEarlyOutThreshold() const { return m_earlyOutThreshold; }
};

namespace hkAabbUtil
{
	// src: PC_PDB_2019 0x1417c3bd0
	void __cdecl calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& childA, const Codec3Axis& childB, hkAabb& aabbOutA, hkAabb& aabbOutB)
	{
		hkVector4f extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

		hkIntVector raw[2], bits[2];
		raw[0].load<1>((const hkUint32*)&childA);
		bits[0].setSplit8To32(raw[0]);
		raw[1].load<1>((const hkUint32*)&childB);
		bits[1].setSplit8To32(raw[1]);

		hkIntVector iminA; iminA.setShiftRight32<4>(bits[0]);
		hkIntVector iminB; iminB.setShiftRight32<4>(bits[1]);
		hkIntVector imaxA; imaxA.setAnd(bits[0], DAT_143830df0);
		hkIntVector imaxB; imaxB.setAnd(bits[1], DAT_143830df0);

		hkVector4f minA; iminA.convertS32ToF32(minA); minA.mul(minA);
		hkVector4f maxA; imaxA.convertS32ToF32(maxA); maxA.mul(maxA);
		hkVector4f minB; iminB.convertS32ToF32(minB); minB.mul(minB);
		hkVector4f maxB; imaxB.convertS32ToF32(maxB); maxB.mul(maxB);

		aabbOutA.m_min.setAddMul(parent.m_min, extent, minA);
		aabbOutA.m_max.setSubMul(parent.m_max, extent, maxA);
		aabbOutB.m_min.setAddMul(parent.m_min, extent, minB);
		aabbOutB.m_max.setSubMul(parent.m_max, extent, maxB);
	}
};

// src: PDB 1.10.155
struct Codec3Axis4 : Codec3Axis
{
	unsigned char m_data;

	// src: PC_PDB_2019 0x1415e8c90
	__forceinline unsigned int isInternal() const { return m_data & 1; }

	// src: PC_PDB_2019 0x1415e5e70
	__forceinline int getDelta() const { return m_data & 0xfe; }
};

// src: PDB 1.10.155
struct Codec3Axis5 : Codec3Axis
{
	unsigned char m_hiData;
	unsigned char m_loData;

	// src: PC_PDB_2019 0x1415e8ca0
	__forceinline unsigned int isInternal() const { return m_hiData & 0x80; }

	// src: PC_PDB_2019 0x1415e5e60
	__forceinline int getData() const { return (m_hiData << 8) | m_loData; }

	__forceinline int getDelta() const { return (((m_hiData & 0x7f) << 8) | m_loData) * 2; }
};

// src: PDB 1.10.155
template<typename CodecType>
struct DynamicStorage
{
	typedef CodecType Codec;

	hkArray<CodecType, hkContainerHeapAllocator> m_nodes;

	__forceinline int getNumNodes() const { return m_nodes.getSize(); }

	__forceinline CodecType* getNode(int index) { return &m_nodes[index]; }
	__forceinline const CodecType* getNode(int index, bool useCache) const { (void)useCache; return &m_nodes[index]; }
};

// src: PDB 1.10.155
class DynamicStorage4 : public DynamicStorage<Codec3Axis4>
{
};

// src: PDB 1.10.155
class DynamicStorage5 : public DynamicStorage<Codec3Axis5>
{
};

// src: PDB 1.10.155
template<typename StorageType>
class Tree : public StorageType
{
public:
	typedef typename StorageType::Codec Codec;

	struct Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline Slot() {}
		__forceinline const Slot& operator=(const Slot& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		const Codec* m_node;

		__forceinline NodeContext() {}
		__forceinline const NodeContext& operator=(const NodeContext& s)
		{
			m_aabb = s.m_aabb;
			m_index = s.m_index;
			m_node = s.m_node;
			return *this;
		}
		__forceinline const Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->m_nodes.isEmpty(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->m_nodes.begin();
		context.m_index = 0;
	}

	__forceinline void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
	{
		children[0].m_index = context.m_index + 1;
		children[1].m_index = context.m_index + context.m_node->getDelta();
		children[0].m_node = this->getNode(children[0].m_index, useCache);
		children[1].m_node = this->getNode(children[1].m_index, useCache);
		Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
	}

	__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool useCache) const
	{
		context.m_index = slot.m_index;
		context.m_node = this->getNode(slot.m_index, useCache);
		context.m_aabb = slot.m_aabb;
	}

	__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
	{
		slot = context;
	}
};
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	ElementType* m_localMemory;
	int m_initialCapacity;
};

// src: PDB 1.10.155
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		__forceinline void load(const float* parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}

		hkVector4f m_origin;
		hkVector4f m_scale;
	};

	struct Primitive
	{
		unsigned char m_indices[4];
	};

	struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			__forceinline unsigned int getFirstShared() const { return m_data >> 8; }
			__forceinline unsigned int getFirstLocal() const { return m_data & 0xff; }

			unsigned int m_data;
		};
		struct Primitives
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};
		struct DataRuns
		{
			__forceinline unsigned int getFirst() const { return m_data >> 8; }

			unsigned int m_data;
		};

		float m_codecParms[6];
		unsigned int m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
		unsigned char m_numPackedVertices;
		unsigned char m_numSharedIndices;
		unsigned short m_leafIndex;
		unsigned char m_page;
		unsigned char m_flags;
		unsigned char m_layerData;
		unsigned char m_unusedData;
	};

	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;

	// src: PC_PDB_2019 0x1415e61d0
	__forceinline const Section& getLeafTree(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
	{
		return m_sections[context.m_node->getData()];
	}
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTreeDataRun
{
	hknpCompressedMeshShapeTreeDataRunData m_value;
	unsigned char m_index;
	unsigned char m_count;
};

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
};

// src: PDB 1.10.155
template<>
struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> : hkcdStaticMeshTreeBase
{
	typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> MeshTreeType;

	struct Decoder
	{
		// src: PC_PDB_2019 0x141601ec0
		__forceinline void setSection(int sectionIndex, bool requireSectionTree)
		{
			if (sectionIndex != m_sectionIndex || (requireSectionTree && m_nodeSectionIndex != sectionIndex))
			{
				m_section = &m_mesh->m_sections[sectionIndex];
				m_nodeSectionIndex = requireSectionTree ? sectionIndex : -1;
				m_sectionIndex = sectionIndex;
				m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
				m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
				m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
				m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
				m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
				m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
				m_packedParms.load(m_section->m_codecParms);
				m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
			}
		}

		// src: PC_PDB_2019 0x141601db0
		__forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
		{
			const int sectionIndex = static_cast<int>(section - m_mesh->m_sections.begin());
			setSection(sectionIndex, true);
		}

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const MeshTreeType* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		// src: PC_PDB_2019 0x1415e4290
		__forceinline unsigned int enterSubTrees(const MeshTreeType& meshA, const hkcdStaticMeshTreeBase::Section*& sectionA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&, const MeshTreeType& meshB, const hkcdStaticMeshTreeBase::Section*& sectionB, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext&)
		{
			m_decoders[0].setSection(sectionA);
			m_decoders[1].setSection(sectionB);
			return 1;
		}

		// src: PC_PDB_2019 0x1415e8f10
		__forceinline void leaveSubTrees(const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&, const hkcdStaticMeshTreeBase::Section&, const MeshTreeType&) const
		{
		}

		Decoder m_decoders[2];
	};

	hkArray<unsigned int, hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun, hkContainerHeapAllocator> m_primitiveDataRuns;
};

// src: PDB 1.10.155
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpBody;
struct hknpShape;
struct hknpShapeKeyMask;

// src: PDB 1.10.155
struct hknpShapeQueryInfo
{
	hkPadSpu<const hknpBody*> m_body;
	hkPadSpu<const hknpShape*> m_rootShape;
	hkPadSpu<const hknpShape*> m_parentShape;
	unsigned __int64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
	hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
	hkPadSpu<float> m_shapeConvexRadius;
	hkPadSpu<unsigned int> m_shapeIsScaled;
	hkPadSpu<unsigned int> m_shapeScaleMode;
	hkVector4f m_shapeScale;
	hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
struct hknpCompressedMeshShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

namespace hknpCompressedMeshShapeInternals
{
// src: PDB 1.10.155
struct BaseBinaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseBinaryQuery
{
	int m_bitsShiftA;
	int m_bitsShiftB;
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryBase : BaseBinaryQuery
{
	hknpCollisionQueryContext* m_queryContext;
	const hknpClosestPointsQuery* m_query;
	const hknpCompressedMeshShape* m_queryShape;
	const hknpShapeQueryInfo* m_queryShapeInfo;
	const hknpShapeTagCodec* m_queryShapeTagCodec;
	const hknpCompressedMeshShape* m_targetShape;
	const hknpShapeQueryInfo* m_targetShapeInfo;
	const hknpShapeTagCodec* m_targetShapeTagCodec;
	const hknpQueryFilterData* m_targetShapeFilterData;
	hkTransformf m_queryToTarget;
	hkTransformf m_targetToQuery;
	bool m_queryAndTargetSwapped;
	hknpCollisionQueryCollector* m_collector;

	// src: PC_PDB_2019 0x1415b7e50
	template<typename NodeContextType>
	void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB);
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryUnscaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3930
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(aabbA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(aabbA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared = m_collector->getEarlyOutThreshold();
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), maxDistanceSquared);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		return distanceSquared(a.m_aabb, b.m_aabb).isLessEqual(maxDistanceSquared);
	}
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks
{
// src: PDB 1.10.155
template<int Size, typename ElementType>
struct Dynamic
{
	hkLocalArray<ElementType> m_stack;

	__forceinline int getSize() const { return m_stack.getSize(); }

	__forceinline ElementType& push()
	{
		return m_stack.expandOne();
	}

	__forceinline const ElementType& pop()
	{
		const ElementType& top = m_stack[m_stack.getSize() - 1];
		m_stack.popBack();
		return top;
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename QueryType>
	struct UseTwoWayBinary
	{
		enum { Exist = 0 };
	};

	template<typename QueryType>
	struct IfProcessSelf
	{
		template<typename NodeContextType>
		__forceinline static unsigned int call(QueryType&, const NodeContextType&)
		{
			return 0;
		}
	};

	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		__forceinline SlotPair() {}
		__forceinline SlotPair(const typename TreeA::Slot& a, const typename TreeB::Slot& b) : m_nodeA(a), m_nodeB(b) {}

		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);

	template<typename QueriesType, int HasSubTreesA, int HasSubTreesB>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		__forceinline static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const auto& sectionA = treeA.getLeafTree(contextA);
			const auto& sectionB = treeB.getLeafTree(contextB);
			processSubTrees(self, treeA, treeB, sectionA, sectionB, stackInstance, query, contextA, contextB);
		}

		template<typename TreeA, typename TreeB, typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
		__forceinline static void processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			const SubTreeA* subTreeA_Addr = &subTreeA;
			const SubTreeB* subTreeB_Addr = &subTreeB;
			if (query.enterSubTrees(treeA, subTreeA_Addr, contextA, treeB, subTreeB_Addr, contextB))
				Forwarder<TreeA, TreeB, 1>::template forward<SubTreeA, SubTreeB, StackType, QueryType>(self, treeA, treeB, subTreeA, subTreeB, stackInstance, query, contextA, contextB);
			query.leaveSubTrees(subTreeA, treeA, subTreeB, treeB);
		}

		template<typename TreeA, typename TreeB, int Forward>
		struct Forwarder
		{
			template<typename SubTreeA, typename SubTreeB, typename StackType, typename QueryType>
			__forceinline static void forward(bool self, const TreeA&, const TreeB&, const SubTreeA& subTreeA, const SubTreeB& subTreeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext&, const typename TreeB::NodeContext&)
			{
				QueriesType::template binary<SubTreeA, SubTreeB, StackType, QueryType>(self, subTreeA, subTreeB, stackInstance, query, 0, 0);
			}
		};
	};
};

// src: PC_PDB_2019 0x141589220
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>(bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* rootContextB)
{
	typedef hknpCompressedMeshShapeTree TreeA;
	typedef hknpCompressedMeshShapeTree TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	const int stackBase = stackInstance.getSize();

	TreeA::NodeContext contextA;
	if (rootContextA) contextA = *rootContextA; else treeA.initializeRootContext(contextA, true);
	TreeB::NodeContext contextB;
	if (rootContextB) contextB = *rootContextB; else treeB.initializeRootContext(contextB, true);
	TreeA::Slot slotA; treeA.setSlotFromContext(contextA, slotA);
	TreeB::Slot slotB; treeB.setSlotFromContext(contextB, slotB);

	if (self || query.processNodes(contextA, contextB))
	{
		for (;;)
		{
			if (self && contextA.m_node == contextB.m_node)
			{
				if (contextA->isInternal())
				{
					TreeA::NodeContext children[2];
					treeA.fetchChildren(contextA, children, true);
					slotA = children[0];
					slotB = children[1];

					stackInstance.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stackInstance.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled>::Exist)
					{
						hkVector4f extentsA;
						contextA.m_aabb.getExtents(extentsA);
						hkVector4f extentsB;
						contextB.m_aabb.getExtents(extentsB);
						if (extentsA.lengthSquared<3>() > extentsB.lengthSquared<3>())
							goto descendA;
						else
							goto descendB;
					}

					TreeB::NodeContext childrenB[2];
					treeB.fetchChildren(contextB, childrenB, true);

					const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
					const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
					const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);
					const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);

					TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
					TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

					if (c11)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stackInstance.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stackInstance.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stackInstance.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stackInstance.push() = PairType(childrenA[0], slotB);
					}
				}
			}
			else if (contextB->isInternal())
			{
			descendB:
				TreeB::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);

				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);

				TreeB::Slot slotsB0; treeB.setSlotFromContext(childrenB[0], slotsB0);
				TreeB::Slot slotsB1; treeB.setSlotFromContext(childrenB[1], slotsB1);

				if (c1)
				{
					stackInstance.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stackInstance.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 1, 1>::processLeaves(self, treeA, treeB, stackInstance, query, contextA, contextB);
			}

			if (stackInstance.getSize() > stackBase)
			{
				const PairType& slotPair = stackInstance.pop();
				slotA = slotPair.m_nodeA;
				slotB = slotPair.m_nodeB;
				treeA.setContextFromSlot(slotA, contextA, true);
				treeB.setContextFromSlot(slotB, contextB, true);
			}
			else
			{
				break;
			}
		}
	}
}
}   // namespace f4m_141589220
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
