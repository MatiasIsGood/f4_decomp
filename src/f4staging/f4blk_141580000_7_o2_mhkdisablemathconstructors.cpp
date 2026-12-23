// src/f4staging/f4blk_141580000_7_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141587000
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141587000 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
template<class T> class hkLocalArray : public hkArray<T>
{
public:
    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141587000
namespace hkAabbUtil
{
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

extern const hkIntVector DAT_143830df0; // Low nibble of each expanded coordinate.

namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_xyz[3];
    };

    struct Codec3Axis4 : Codec3Axis
    {
        unsigned char m_data;
    };

    class DynamicStorage4
    {
    public:
        hkArray<Codec3Axis4> m_nodes;
    };

    template<class Storage> class Tree : public Storage
    {
    public:
        hkAabb m_domain;

        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };

        struct NodeContext : Slot
        {
            const Codec3Axis4* m_node;

            inline bool isInternal() const { return (m_node->m_data & 1) != 0; }
        };

        inline void initializeRootContext(NodeContext& context) const
        {
            context.m_aabb = m_domain;
            context.m_node = &m_nodes[0];
            context.m_index = 0;
        }

        inline void setSlotFromContext(Slot& slot, const NodeContext& context) const
        {
            slot = context;
        }

        inline void setContextFromSlot(NodeContext& context, const Slot& slot) const
        {
            static_cast<Slot&>(context) = slot;
            context.m_node = &m_nodes[slot.m_index];
        }

        // Q14: The section traversal inlines both child decodes.
        __forceinline void fetchChildren(const NodeContext& parent, NodeContext* children) const
        {
            // The right child offset shares its low bit with the internal node flag.
            children[0].m_index = parent.m_index + 1;
            children[1].m_index = parent.m_index + (parent.m_node->m_data & 0xfe);
            children[0].m_node = &m_nodes[children[0].m_index];
            children[1].m_node = &m_nodes[children[1].m_index];

            hkVector4f extent;
            extent.setSub(parent.m_aabb.m_max, parent.m_aabb.m_min);
            extent.mul(hkVector4f::getConstant<HK_QUADREAL_INV_226>());

            // Each packed coordinate has a high and a low nibble. Their squares
            // give inward offsets in units of the scaled parent extent.
            hkIntVector bitsA;
            hkIntVector bitsB;
            {
                hkIntVector bytes;
                bytes.load<1>(reinterpret_cast<const hkUint32*>(children[0].m_node));
                bitsA.setSplit8To32(bytes);
                bytes.load<1>(reinterpret_cast<const hkUint32*>(children[1].m_node));
                bitsB.setSplit8To32(bytes);
            }

            hkIntVector iminA, imaxA, iminB, imaxB;
            iminA.setShiftRight32<4>(bitsA);
            imaxA.setAnd(bitsA, DAT_143830df0);
            iminB.setShiftRight32<4>(bitsB);
            imaxB.setAnd(bitsB, DAT_143830df0);

            hkVector4f minA, maxA, minB, maxB;
            iminA.convertS32ToF32(minA);
            imaxA.convertS32ToF32(maxA);
            iminB.convertS32ToF32(minB);
            imaxB.convertS32ToF32(maxB);
            minA.mul(minA);
            maxA.mul(maxA);
            minB.mul(minB);
            maxB.mul(maxB);

            hkAabb& bounds0 = children[0].m_aabb;
            hkAabb& bounds1 = children[1].m_aabb;
            bounds0.m_min.setAddMul(parent.m_aabb.m_min, minA, extent);
            bounds0.m_max.setSubMul(parent.m_aabb.m_max, maxA, extent);
            bounds1.m_min.setAddMul(parent.m_aabb.m_min, minB, extent);
            bounds1.m_max.setSubMul(parent.m_aabb.m_max, maxB, extent);
        }
    };

    class DynamicStorage5;
    template<> class Tree<DynamicStorage5>
    {
    public:
        struct Slot
        {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };
    };
}

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> SectionTree;

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    // Only the inherited tree is read. No Section-sized copies or indexing here.
    struct Section : SectionTree {};
    struct CodecParameters { hkVector4f m_origin, m_scale; };
    struct Primitive;
};

struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
        const hknpCompressedMeshShapeTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
    struct BaseBinaryQuery { Decoder m_decoders[2]; };
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpClosestPointsQuery;
class hknpCompressedMeshShape;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
struct hknpQueryFilterData;

// src: PC_PDB_2019 0x1415bad60
struct hknpCompressedMeshShapeInternals
{
    struct BaseBinaryQuery : hknpCompressedMeshShapeTree::BaseBinaryQuery
    {
        int m_bitsShiftA, m_bitsShiftB;
    };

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
        hkTransformf m_queryToTarget, m_targetToQuery;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        // src: PC_PDB_2019 0x1415b7e50
        // Q14: The noalias annotation from the supplied draft affects context spills.
        // The PDB verifies the signature. The original alias contract remains unconfirmed.
        template<class Node> __declspec(noalias) void processLeaves(const Node& a, const Node& b);
    };

    struct GetClosestPointsToMeshQueryUnscaled : GetClosestPointsToMeshQueryBase
    {
        __forceinline hkSimdFloat32 maxDistanceSquared() const
        {
            const hkSimdFloat32 limit = m_collector->m_earlyOutThreshold;
            const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 distance;
            distance.setMax(zero, limit);
            hkSimdFloat32 squaredDistance = distance;
            squaredDistance.mul(distance);
            return squaredDistance;
        }

        __forceinline void transformBounds(const hkAabb& bounds, hkVector4f& center, hkVector4f& halfExtents) const
        {
            hkAabb bq;
            hkAabbUtil::calcAabb(m_targetToQuery, bounds, bq);
            bq.getCenter(center);
            bq.getHalfExtents(halfExtents);
        }

        static __forceinline unsigned withinDistance(
            hkVector4fParameter center, hkVector4fParameter lo, hkVector4fParameter hi,
            hkSimdFloat32Parameter squaredDistance)
        {
            hkVector4f closest, delta;
            closest.setMax(lo, center);
            closest.setMin(hi, closest);
            delta.setSub(center, closest);
            return delta.lengthSquared<3>().isLessEqual(squaredDistance);
        }

        // Q14: Every distance test inlines the comparison around calcAabb.
        template<class Node> __forceinline unsigned processNodes(const Node& a, const Node& b) const
        {
            const hkSimdFloat32 squaredDistance = maxDistanceSquared();
            hkVector4f center, halfExtents;
            transformBounds(b.m_aabb, center, halfExtents);
            const hkAabb box = a.m_aabb;
            hkVector4f lo;
            lo.setSub(box.m_min, halfExtents);
            halfExtents.setAdd(box.m_max, halfExtents);
            return withinDistance(center, lo, halfExtents, squaredDistance);
        }

        // Q14: Loading the upper vector explicitly keeps the first single-tree test
        // separate from the in-place additions used by the other child pairs.
        __forceinline unsigned processNodes(const hkAabb& box, const hkAabb& bounds) const
        {
            const hkSimdFloat32 squaredDistance = maxDistanceSquared();
            hkVector4f center, halfExtents;
            transformBounds(bounds, center, halfExtents);
            hkVector4f lo;
            lo.setSub(box.m_min, halfExtents);
            hkVector4f upper;
            upper.load<4>(&box.m_max(0));
            halfExtents.setAdd(upper, halfExtents);
            return withinDistance(center, lo, halfExtents, squaredDistance);
        }
    };
};

namespace hkcdTreeQueriesStacks
{
    template<int Capacity, class T> struct Dynamic
    {
        hkLocalArray<T> m_stack;

        // Q14: Each push inlines the capacity check and slot assignments.
        __forceinline void push(const SectionTree::Slot& a, const SectionTree::Slot& b)
        {
            T& entry = m_stack.expandOne();
            entry.m_a.m_aabb = a.m_aabb;
            entry.m_a.m_index = a.m_index;
            entry.m_b.m_aabb = b.m_aabb;
            entry.m_b.m_index = b.m_index;
        }

        inline void pop(SectionTree::Slot& a, SectionTree::Slot& b)
        {
            // SlotPair is POD. popBack changes the size without destroying the entry.
            const T& pair = m_stack.back();
            m_stack.popBack();
            a.m_aabb = pair.m_a.m_aabb;
            a.m_index = pair.m_a.m_index;
            b.m_aabb = pair.m_b.m_aabb;
            b.m_index = pair.m_b.m_index;
        }
    };
}

template<template<int, class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries
{
    template<class A, class B> struct SlotPair
    {
        hkBool::CompileTimeTrueType operator== (const hkTrait::TypeIsPod&) const;
        typename A::Slot m_a;
        typename B::Slot m_b;
    };

    template<class A, class B, class Stack, class Query>
    static void binary(bool self, const A& treeA, const B& treeB, Stack& stackInstance, Query& query,
                       const typename A::NodeContext* rootContextA, const typename B::NodeContext* rootContextB);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef Section::NodeContext NodeContext;
typedef Queries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree> Pair;
typedef hkcdTreeQueriesStacks::Dynamic<64, Pair> Stack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled Query;

static_assert(sizeof(hkcdStaticTree::Codec3Axis4) == 4, "Packed node size");
static_assert(sizeof(SectionTree) == 48, "Section tree prefix size");
static_assert(sizeof(SectionTree::Slot) == 48, "Slot size");
static_assert(offsetof(NodeContext, m_node) == 48, "Node pointer offset");
static_assert(sizeof(Query) == 528, "Unscaled query size");
static_assert(sizeof(Stack) == 32, "Stack size");
static_assert(sizeof(Pair) == 96, "Stack entry size");
static_assert(sizeof(NodeContext) == 64, "Node context size");
static_assert(offsetof(Query, m_targetToQuery) == 448, "Transform offset");
static_assert(offsetof(Query, m_collector) == 520, "Collector offset");

// src: PC_PDB_2019 0x141587000
template<> template<>
void Queries::binary<Section, Section, Stack, Query>(
    bool self, const Section& treeA, const Section& treeB, Stack& stackInstance, Query& query,
    const NodeContext* rootContextA, const NodeContext* rootContextB)
{
    if (treeA.m_nodes.isEmpty() | treeB.m_nodes.isEmpty())
        return;

    // The enclosing mesh traversal may already have pending pairs.
    const int stackBase = stackInstance.m_stack.getSize();
    NodeContext contextA, contextB;
    if (rootContextA)
        contextA = *rootContextA;
    else
        treeA.initializeRootContext(contextA);
    if (rootContextB)
        contextB = *rootContextB;
    else
        treeB.initializeRootContext(contextB);

    Section::Slot slotA, slotB;
    treeA.setSlotFromContext(slotA, contextA);
    treeB.setSlotFromContext(slotB, contextB);
    if (!self && !query.processNodes(contextA, contextB))
        return;

    for (;;)
    {
        if (self && contextA.m_node == contextB.m_node)
        {
            if (contextA.isInternal())
            {
                NodeContext children[2];
                treeA.fetchChildren(contextA, children);
                Section::Slot slots[2];
                treeA.setSlotFromContext(slots[0], children[0]);
                treeA.setSlotFromContext(slots[1], children[1]);
                // Visit the left subtree now and test the cross pair only once.
                stackInstance.push(slots[1], slots[1]);
                if (query.processNodes(children[0], children[1]))
                    stackInstance.push(slots[0], slots[1]);
                slotA = slots[0];
                slotB = slots[0];
                contextA = children[0];
                contextB = children[0];
                continue;
            }
        }
        else if (contextA.isInternal())
        {
            NodeContext childrenA[2];
            treeA.fetchChildren(contextA, childrenA);
            Section::Slot slots[2];
            treeA.setSlotFromContext(slots[0], childrenA[0]);
            treeA.setSlotFromContext(slots[1], childrenA[1]);
            if (contextB.isInternal())
            {
                NodeContext childrenB[2];
                treeB.fetchChildren(contextB, childrenB);
                // Test in traversal order and push in reverse. The first index selects B.
                const unsigned c00 = query.processNodes(childrenA[0], childrenB[0]);
                const unsigned c10 = query.processNodes(childrenA[0], childrenB[1]);
                const unsigned c01 = query.processNodes(childrenA[1], childrenB[0]);
                const unsigned c11 = query.processNodes(childrenA[1], childrenB[1]);
                Section::Slot slotsB0, slotsB1;
                treeB.setSlotFromContext(slotsB0, childrenB[0]);
                treeB.setSlotFromContext(slotsB1, childrenB[1]);
                if (c11)
                    stackInstance.push(slots[1], slotsB1);
                if (c01)
                    stackInstance.push(slots[1], slotsB0);
                if (c10)
                    stackInstance.push(slots[0], slotsB1);
                if (c00)
                    stackInstance.push(slots[0], slotsB0);
            }
            else
            {
                const unsigned c0 = query.processNodes(childrenA[0].m_aabb, contextB.m_aabb);
                if (query.processNodes(childrenA[1], contextB))
                    stackInstance.push(slots[1], slotB);
                if (c0)
                    stackInstance.push(slots[0], slotB);
            }
        }
        else
        {
            // Q14: A is a leaf here. The separate block for B keeps the two
            // distance tests and the child index loads in the original order.
            if (contextB.isInternal())
                goto splitTarget;
            query.processLeaves(contextA, contextB);
            goto resumeTraversal;

        splitTarget:
            {
                NodeContext children[2];
                treeB.fetchChildren(contextB, children);
                Section::Slot slotsB0, slotsB1;
                const unsigned c0 = query.processNodes(contextA, children[0]);
                const unsigned c1 = query.processNodes(contextA, children[1]);
                treeB.setSlotFromContext(slotsB0, children[0]);
                treeB.setSlotFromContext(slotsB1, children[1]);
                if (c1)
                    stackInstance.push(slotA, slotsB1);
                if (c0)
                    stackInstance.push(slotA, slotsB0);
            }
        }

    resumeTraversal:
        if (stackInstance.m_stack.getSize() <= stackBase)
            break;
        stackInstance.pop(slotA, slotB);
        treeA.setContextFromSlot(contextA, slotA);
        treeB.setContextFromSlot(contextB, slotB);
    }
}
}   // namespace f4m_141587000
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141587f60
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141587f60 {
#define HK_DISABLE_MATH_CONSTRUCTORS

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
	void calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

namespace hkcdStaticTree
{
// src: PDB 1.10.155
struct Codec3Axis
{
	unsigned char m_xyz[3];

	// src: PC_PDB_2019 0x141578160
	static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& a, const Codec3Axis& b, hkAabb& aabbA, hkAabb& aabbB)
	{
		hkVector4 extent;
		extent.setSub(parent.m_max, parent.m_min);
		extent.mul(hkVector4::getConstant<HK_QUADREAL_INV_226>());

		// Expand both packed nodes. Their two nibbles give squared inward
		// offsets from the corresponding faces of the parent box.
		hkIntVector bitsA;
		hkIntVector bitsB;
		{
			hkIntVector bytes;
			bytes.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&a));
			bitsA.setSplit8To32(bytes);
			bytes.load<1, HK_IO_BYTE_ALIGNED>(reinterpret_cast<const hkUint32*>(&b));
			bitsB.setSplit8To32(bytes);
		}

		hkIntVector iminA, imaxA, iminB, imaxB;
		iminA.setShiftRight32<4>(bitsA);
		imaxA.setAnd(bitsA, DAT_143830df0);
		iminB.setShiftRight32<4>(bitsB);
		imaxB.setAnd(bitsB, DAT_143830df0);

		hkVector4 minA, maxA, minB, maxB;
		iminA.convertS32ToF32(minA);
		imaxA.convertS32ToF32(maxA);
		iminB.convertS32ToF32(minB);
		imaxB.convertS32ToF32(maxB);
		minA.mul(minA);
		maxA.mul(maxA);
		minB.mul(minB);
		maxB.mul(maxB);

		aabbA.m_min.setAddMul(parent.m_min, minA, extent);
		aabbA.m_max.setSubMul(parent.m_max, maxA, extent);
		aabbB.m_min.setAddMul(parent.m_min, minB, extent);
		aabbB.m_max.setSubMul(parent.m_max, maxB, extent);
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
	struct Slot
	{
		hkAabb m_aabb;
		hkPadSpu<int> m_index;

		__forceinline const Slot& operator=(const Slot& other)
		{
			m_aabb = other.m_aabb;
			m_index = other.m_index;
			return *this;
		}
	};

	struct NodeContext : Slot
	{
		const typename StorageType::Codec* m_node;

		__forceinline const NodeContext& operator=(const NodeContext& other)
		{
			Slot::operator=(other);
			m_node = other.m_node;
			return *this;
		}
		__forceinline const typename StorageType::Codec* operator->() const { return m_node; }
	};

	hkAabb m_domain;

	__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }

	__forceinline unsigned int isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

	__forceinline void initializeRootContext(NodeContext& context, bool useCache) const
	{
		context.m_aabb = m_domain;
		context.m_node = this->getNode(0, useCache);
		context.m_index = 0;
	}

	void fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const;

	template<typename SlotType>
	__forceinline void setContextFromSlot(const SlotType& slot, NodeContext& context, bool useCache) const
	{
		context.m_aabb = slot.m_aabb;
		context.m_index = slot.m_index;
		context.m_node = this->getNode(context.m_index, useCache);
	}

	template<typename SlotType>
	__forceinline void setSlotFromContext(const NodeContext& context, SlotType& slot) const
	{
		slot.m_aabb = context.m_aabb;
		slot.m_index = context.m_index;
	}
};

// src: PC_PDB_2019 0x1415e4db0
template<>
__forceinline void Tree<DynamicStorage5>::fetchChildren(const NodeContext& context, NodeContext* children, bool useCache) const
{
	children[0].m_index = context.m_index + 1;
	children[1].m_index = context.m_index + context.m_node->getDelta();
	children[0].m_node = this->getNode(children[0].m_index, useCache);
	children[1].m_node = this->getNode(children[1].m_index, useCache);
	Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
}
} // namespace hkcdStaticTree

// src: PDB 1.10.155
template<typename ElementType>
class hkLocalArray : public hkArray<ElementType, hkContainerHeapAllocator>
{
public:
	// Q14: Pop the logical stack before copying out the trivially destructible pair.
	// The caller reads this entry immediately, before any push can reuse its storage.
	__forceinline const ElementType& popSlot()
	{
		static_assert(__has_trivial_destructor(ElementType), "The slot must not require destruction");
		const ElementType& result = this->back();
		--this->m_size;
		return result;
	}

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
			// The origin and scale are packed as six consecutive floats.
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
		__forceinline void setSection(int sectionIndex)
		{
			// Q14: Resolve the section before updating either cached index.
			m_section = &m_mesh->m_sections[sectionIndex];
			m_nodeSectionIndex = sectionIndex;
			m_sectionIndex = sectionIndex;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = &m_mesh->m_sharedVertices[m_section->m_page << 16];
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = (int)m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			// Convert the shared index base to the section's local numbering.
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}

		// src: PC_PDB_2019 0x141601db0
		__forceinline void setSection(const hkcdStaticMeshTreeBase::Section*& section)
		{
			const int sectionIndex = static_cast<int>(section - m_mesh->m_sections.begin());
			if (sectionIndex != m_sectionIndex || m_nodeSectionIndex != sectionIndex)
			{
				setSection(sectionIndex);
			}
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
};

// src: PDB 1.10.155
struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
	// src: PC_PDB_2019 0x1415e3890
	__forceinline hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
	{
		// Scale A in query space, then transform B into the same space.
		hkAabb scaledA = aabbA;
		scaledA.m_min.mul(m_queryShapeInfo->m_shapeScale);
		scaledA.m_max.mul(m_queryShapeInfo->m_shapeScale);

		hkAabb targetInA;
		hkAabbUtil::calcAabb(m_targetToQuery, aabbB, targetInA);

		hkVector4f centerB;
		targetInA.getCenter(centerB);
		hkVector4f halfExtents;
		targetInA.getHalfExtents(halfExtents);

		hkAabb aabbSum;
		aabbSum.m_min.setSub(scaledA.m_min, halfExtents);
		aabbSum.m_max.setAdd(scaledA.m_max, halfExtents);

		hkVector4f projection;
		projection.setMax(aabbSum.m_min, centerB);
		projection.setMin(aabbSum.m_max, projection);
		return centerB.distanceToSquared(projection);
	}

	// src: PC_PDB_2019 0x1415bad60
	template<typename NodeContextType>
	__forceinline unsigned int processNodes(const NodeContextType& a, const NodeContextType& b) const
	{
		hkSimdFloat32 maxDistanceSquared;
		maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
		maxDistanceSquared = maxDistanceSquared * maxDistanceSquared;
		const hkAabb boundsA = a.m_aabb;
		return distanceSquared(boundsA, b.m_aabb).isLessEqual(maxDistanceSquared);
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
		return m_stack.popSlot();
	}
};
} // namespace hkcdTreeQueriesStacks

// src: PDB 1.10.155
template<template<int, typename> class StackTemplate, int StackSize, int Flags>
struct hkcdTreeQueries
{
	template<typename TreeA, typename TreeB>
	struct SlotPair
	{
		typename TreeA::Slot m_nodeA;
		typename TreeB::Slot m_nodeB;

		SlotPair() { }
		SlotPair(const typename TreeA::Slot& nodeA, const typename TreeB::Slot& nodeB) : m_nodeA(nodeA), m_nodeB(nodeB) { }
	};

	template<typename TreeA, typename TreeB, typename StackType, typename QueryType>
	static void binary(bool self, const TreeA& treeA, const TreeB& treeB, StackType& stackInstance, QueryType& query, const typename TreeA::NodeContext* rootContextA, const typename TreeB::NodeContext* rootContextB);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshQueries;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> TreeType;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef hknpCompressedMeshShapeTree Mesh;
typedef MeshQueries::SlotPair<Mesh, Mesh> SlotPairType;
typedef hkcdTreeQueriesStacks::Dynamic<64, SlotPairType> MeshStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledQuery;

static_assert(sizeof(hkcdStaticTree::Codec3Axis5) == 5, "Packed node size");
static_assert(sizeof(Mesh) == 160, "Mesh tree size");
static_assert(sizeof(Section) == 96, "Section size");
static_assert(offsetof(Section, m_firstPackedVertex) == 72, "Packed vertex index offset");
static_assert(offsetof(Section, m_page) == 92, "Page offset");
static_assert(sizeof(TreeType::NodeContext) == 64, "Node context size");
static_assert(offsetof(TreeType::NodeContext, m_node) == 48, "Node pointer offset");
static_assert(sizeof(SlotPairType) == 96, "Deferred pair size");
static_assert(sizeof(MeshStack) == 32, "Stack size");
static_assert(sizeof(ScaledQuery) == 528, "Scaled query size");
static_assert(offsetof(ScaledQuery, m_collector) == 520, "Collector offset");

// src: PC_PDB_2019 0x141587f60
template<> template<>
void MeshQueries::binary<Mesh, Mesh, MeshStack, ScaledQuery>(
	bool self, const Mesh& treeA, const Mesh& treeB, MeshStack& stackInstance, ScaledQuery& query,
	const TreeType::NodeContext* rootContextA, const TreeType::NodeContext* rootContextB)
{
	if ((treeA.isEmpty() | treeB.isEmpty()) != 0)
		return;

	const int stackBase = stackInstance.getSize();

	// Leave any caller-owned entries on the stack when this traversal finishes.
	TreeType::NodeContext contextA;
	if (rootContextA)
		contextA = *rootContextA;
	else
		treeA.initializeRootContext(contextA, true);

	TreeType::NodeContext contextB;
	if (rootContextB)
		contextB = *rootContextB;
	else
		treeB.initializeRootContext(contextB, true);

	TreeType::Slot slotA;
	treeA.setSlotFromContext(contextA, slotA);
	TreeType::Slot slotB;
	treeB.setSlotFromContext(contextB, slotB);

	if (!self && !query.processNodes(contextA, contextB))
		return;

	for (;;)
	{
		if (self && contextA.m_node == contextB.m_node)
		{
			if (contextA.m_node->isInternal())
			{
				TreeType::NodeContext children[2];
				treeA.fetchChildren(contextA, children, true);
				TreeType::Slot slots[2];
				treeA.setSlotFromContext(children[0], slots[0]);
				treeA.setSlotFromContext(children[1], slots[1]);

				stackInstance.push() = SlotPairType(slots[1], slots[1]);
				if (query.processNodes(children[0], children[1]))
					stackInstance.push() = SlotPairType(slots[0], slots[1]);

				// Q14: Both slots advance to the left child before the contexts are copied.
				slotA = slots[0];
				slotB = slots[0];
				contextA = children[0];
				contextB = children[0];
				continue;
			}
		}
		else if (contextA.m_node->isInternal())
		{
			TreeType::NodeContext childrenA[2];
			treeA.fetchChildren(contextA, childrenA, true);

			if (contextB.m_node->isInternal())
			{
				TreeType::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);
				hknpCompressedMeshShapeTree::Slot slotsB0;
				hknpCompressedMeshShapeTree::Slot slotsB1;

				const unsigned int c00 = query.processNodes(childrenA[0], childrenB[0]);
				const unsigned int c01 = query.processNodes(childrenA[0], childrenB[1]);
				const unsigned int c10 = query.processNodes(childrenA[1], childrenB[0]);

				const unsigned int c11 = query.processNodes(childrenA[1], childrenB[1]);
				treeB.setSlotFromContext(childrenB[0], slotsB0);
				treeB.setSlotFromContext(childrenB[1], slotsB1);
				// Push in reverse order so the first surviving pair is visited next.
				if (c11)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotsB1;
				}
				if (c10)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotsB0;
				}
				if (c01)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotsB1;
				}
				if (c00)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotsB0;
				}
			}
			else
			{
				const unsigned int c0 = query.processNodes(childrenA[0], contextB);

				if (query.processNodes(childrenA[1], contextB))
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[1], pair.m_nodeA);
					pair.m_nodeB = slotB;
				}
				if (c0)
				{
					SlotPairType& pair = stackInstance.push();
					treeA.setSlotFromContext(childrenA[0], pair.m_nodeA);
					pair.m_nodeB = slotB;
				}
			}
		}
		else
		{
			// Q14: Keep the target split in its own block when A is a leaf.
			if (contextB.m_node->isInternal())
				goto splitTarget;
			{
				// A pair of mesh leaves starts a section query on the same stack.
				const Section* sectionA = &treeA.getLeafTree(contextA);
				const Section* sectionB = &treeB.getLeafTree(contextB);
				if (query.enterSubTrees(treeA, sectionA, contextA, treeB, sectionB, contextB))
				{
					MeshQueries::binary<Section, Section, MeshStack, ScaledQuery>(
						self, *sectionA, *sectionB, stackInstance, query, 0, 0);
				}
				query.leaveSubTrees(*sectionA, treeA, *sectionB, treeB);
			}
			goto resumeTraversal;

		splitTarget:
			{
				TreeType::NodeContext childrenB[2];
				treeB.fetchChildren(contextB, childrenB, true);
				TreeType::Slot slotsB0, slotsB1;
				const unsigned int c0 = query.processNodes(contextA, childrenB[0]);
				const unsigned int c1 = query.processNodes(contextA, childrenB[1]);
				treeB.setSlotFromContext(childrenB[0], slotsB0);
				treeB.setSlotFromContext(childrenB[1], slotsB1);
				if (c1)
				{
					SlotPairType& pair = stackInstance.push();
					pair.m_nodeA = slotA;
					pair.m_nodeB = slotsB1;
				}
				if (c0)
				{
					SlotPairType& pair = stackInstance.push();
					pair.m_nodeA = slotA;
					pair.m_nodeB = slotsB0;
				}
			}
		}

	resumeTraversal:
		if (stackInstance.getSize() <= stackBase)
			return;

		const SlotPairType& slotPair = stackInstance.pop();
		slotA = slotPair.m_nodeA;
		slotB = slotPair.m_nodeB;
		treeA.setContextFromSlot(slotA, contextA, true);
		treeB.setContextFromSlot(slotB, contextB, true);
	}
}
}   // namespace f4m_141587f60
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
