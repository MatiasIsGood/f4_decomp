// src/f4staging/f4blk_141580000_5_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141585fc0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141585fc0 {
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

	int getDelta() const;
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
			unsigned int m_data;
		};
		struct Primitives
		{
			unsigned int m_data;
		};
		struct DataRuns
		{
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
};

// src: PDB 1.10.155
template<typename TypeA, typename TypeB, int BitsA, int BitsB>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

// src: PDB 1.10.155
template<typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		const DataRunType* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};

	struct BaseBinaryQuery
	{
		Decoder m_decoders[2];
	};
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
	__declspec(noalias) void processLeaves(const NodeContextType& leafA, const NodeContextType& leafB); // Q14: intra-TU IPA noalias of processLeaves
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3890
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		hkAabb scaledA = aabbA;
		scaledA.m_min.mul(m_queryShapeInfo->m_shapeScale);
		scaledA.m_max.mul(m_queryShapeInfo->m_shapeScale);

		hkAabb aabbBinA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, aabbBinA);

		hkVector4f centerB;
		aabbBinA.getCenter(centerB);
		hkVector4f halfExtentsB;
		aabbBinA.getHalfExtents(halfExtentsB);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(scaledA.m_min, halfExtentsB);
		aabbSum.m_max.setAdd(scaledA.m_max, halfExtentsB);

		hkVector4f closestPoint;
		closestPoint.setMax(aabbSum.m_min, centerB);
		closestPoint.setMin(aabbSum.m_max, closestPoint);
		return centerB.distanceToSquared(closestPoint);
	}

	// src: PC_PDB_2019 0x1415bad60
	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared;
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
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

	template<typename Queries, int A, int B>
	struct BinaryTrampoline
	{
		template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
		static __forceinline void processLeaves(bool, const TreeA&, const TreeB&, StackType&, QueryType& query, const typename TreeA::NodeContext& contextA, const typename TreeB::NodeContext& contextB)
		{
			query.processLeaves(contextA, contextB);
		}
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);
};

// src: PC_PDB_2019 0x141585fc0
template<> template<> void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::binary<hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>(bool self, const hkcdStaticMeshTreeBase::Section& treeA, const hkcdStaticMeshTreeBase::Section& treeB, hkcdTreeQueriesStacks::Dynamic<64, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> >& stackInstance, hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextA, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* rootContextB)
{
	typedef hkcdStaticMeshTreeBase::Section TreeA;
	typedef hkcdStaticMeshTreeBase::Section TreeB;
	typedef SlotPair<TreeA, TreeB> PairType;
	typedef hkcdTreeQueriesStacks::Dynamic<64, PairType> LocalStackType;

	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	LocalStackType& stack = reinterpret_cast<LocalStackType&>(stackInstance);
	const int stackBase = stack.getSize();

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

					stack.push() = PairType(slotB, slotB);

					if (query.processNodes(children[0], children[1]))
					{
						stack.push() = PairType(slotA, slotB);
					}

					slotB = slotA;
					contextA = children[0];
					contextB = contextA;
					continue;
				}
				else if (IfProcessSelf<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::call(query, contextA))
				{
					BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
				}
			}
			else if (contextA->isInternal())
			{
				TreeA::NodeContext childrenA[2];
				treeA.fetchChildren(contextA, childrenA, true);

				if (contextB->isInternal())
				{
					if (UseTwoWayBinary<hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled>::Exist)
					{
						if (treeA.m_nodes.getSize() > treeB.m_nodes.getSize())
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
						stack.push() = PairType(childrenA[1], slotsB1);
					}
					if (c10)
					{
						stack.push() = PairType(childrenA[1], slotsB0);
					}
					if (c01)
					{
						stack.push() = PairType(childrenA[0], slotsB1);
					}
					if (c00)
					{
						stack.push() = PairType(childrenA[0], slotsB0);
					}
				}
				else
				{
				descendA:
					const unsigned int c0 = query.processNodes(childrenA[0], contextB);
					const unsigned int c1 = query.processNodes(childrenA[1], contextB);
					if (c1)
					{
						stack.push() = PairType(childrenA[1], slotB);
					}
					if (c0)
					{
						stack.push() = PairType(childrenA[0], slotB);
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
					stack.push() = PairType(slotA, slotsB1);
				}
				if (c0)
				{
					stack.push() = PairType(slotA, slotsB0);
				}
			}
			else
			{
				BinaryTrampoline<hkcdTreeQueries, 0, 0>::processLeaves(self, treeA, treeB, stack, query, contextA, contextB);
			}

			if (stack.getSize() > stackBase)
			{
				const PairType& slotPair = stack.pop();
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
}   // namespace f4m_141585fc0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
