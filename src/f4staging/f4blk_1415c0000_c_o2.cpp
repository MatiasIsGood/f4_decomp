// src/f4staging/f4blk_1415c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1415ccb50
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415ccb50 {
#define g_vectorfConstants DAT_143828450

extern const hkQuadFloat32 DAT_143828450[HK_QUADREAL_END];
extern const hkIntVector DAT_143830df0;

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
public:
    __forceinline T& expandOne()
    {
        return hkArrayBase<T>::_expandOne(hkContainerHeapAllocator().get(this));
    }

    __forceinline void popBack()
    {
        hkArrayBase<T>::popBack();
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int STACKSIZE, typename T>
struct Dynamic
{
    hkLocalArray<T> m_stack;

    __forceinline int getSize() const
    {
        return m_stack.getSize();
    }

    __forceinline T& push()
    {
        return m_stack.expandOne();
    }

    __forceinline const T& pop()
    {
        const T& top = m_stack.back();
        m_stack.popBack();
        return top;
    }
};
}

namespace hkcdStaticTree
{
struct Codec3Axis4
{
    hkUint8 m_xyz[3];
    hkUint8 m_data;

    __forceinline hkBool32 isInternal() const
    {
        return m_data & 1;
    }

    __forceinline hkUint32 getLeftIndex(hkUint32 parentIndex) const
    {
        return parentIndex + 1;
    }

    __forceinline hkUint32 getRightIndex(hkUint32 parentIndex) const
    {
        return parentIndex + (m_data & 0xfe);
    }

    static __forceinline void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right, hkAabb& leftOut, hkAabb& rightOut)
    {
        hkIntVector raw0;
        raw0.load<1>(reinterpret_cast<const hkUint32*>(&left));
        raw0.setSplit8To32(raw0);

        hkVector4f scale;
        scale.setSub(parent.m_max, parent.m_min);
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

        hkIntVector raw1;
        raw1.load<1>(reinterpret_cast<const hkUint32*>(&right));
        raw1.setSplit8To32(raw1);

        hkIntVector hi0, lo0, hi1, lo1;
        hi0.setShiftRight32<4>(raw0);
        lo0.setAnd(raw0, DAT_143830df0);
        hi1.setShiftRight32<4>(raw1);
        lo1.setAnd(raw1, DAT_143830df0);

        hkVector4f fMin0, fMax0, fMin1, fMax1;
        hi0.convertS32ToF32(fMin0);
        lo0.convertS32ToF32(fMax0);
        fMin0.mul(fMin0);
        fMax0.mul(fMax0);
        hi1.convertS32ToF32(fMin1);
        lo1.convertS32ToF32(fMax1);
        fMin1.mul(fMin1);
        fMax1.mul(fMax1);

        leftOut.m_min.setAddMul(parent.m_min, fMin0, scale);
        leftOut.m_max.setSubMul(parent.m_max, fMax0, scale);
        rightOut.m_min.setAddMul(parent.m_min, fMin1, scale);
        rightOut.m_max.setSubMul(parent.m_max, fMax1, scale);
    }
};

struct Codec3Axis5
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint8 m_loData;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Codec;
    hkArray<Codec3Axis4> m_nodes;
};

class DynamicStorage5
{
public:
    typedef Codec3Axis5 Codec;
    hkArray<Codec3Axis5> m_nodes;
};

template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;

    struct Slot
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkAabb m_domain;
        hkPadSpu<int> m_nodeIndex;
    };

    struct NodeContext : public Slot
    {
        const Codec* m_node;
    };

    hkAabb m_domain;

    __forceinline hkBool32 isEmpty() const
    {
        return this->m_nodes.getSize() == 0;
    }

    __forceinline void initRootContext(NodeContext& context) const
    {
        context.m_domain = m_domain;
        context.m_nodeIndex = 0;
        context.m_node = this->m_nodes.begin();
    }

    __forceinline hkBool32 isInternal(const NodeContext& context) const
    {
        return context.m_node->isInternal();
    }

    __forceinline void fetchChildren(const NodeContext& context, NodeContext children[2]) const
    {
        const int leftIndex = static_cast<int>(context.m_node->getLeftIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        const int rightIndex = static_cast<int>(context.m_node->getRightIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        children[0].m_nodeIndex = leftIndex;
        children[1].m_nodeIndex = rightIndex;
        const Codec* leftNode = &this->m_nodes[leftIndex];
        const Codec* rightNode = &this->m_nodes[rightIndex];
        children[0].m_node = leftNode;
        children[1].m_node = rightNode;

        Codec::unpack(context.m_domain, *leftNode, *rightNode, children[0].m_domain, children[1].m_domain);
    }

    template <typename OTHER_SLOT>
    __forceinline void setSlotFromContext(const NodeContext& context, OTHER_SLOT& slot) const
    {
        slot.m_domain = context.m_domain;
        slot.m_nodeIndex = context.m_nodeIndex;
    }

    template <typename OTHER_SLOT>
    __forceinline void setContextFromSlot(const OTHER_SLOT& slot, NodeContext& context) const
    {
        context.m_nodeIndex = slot.m_nodeIndex;
        context.m_node = &this->m_nodes[slot.m_nodeIndex];
        context.m_domain = slot.m_domain;
    }
};
}

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        unsigned int m_sharedVertices;
        unsigned int m_primitives;
        unsigned int m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };
};

namespace hknpCompressedMeshShapeInternals
{
struct HeightFieldCollectorState
{
    hkUint8 m_pad00[0x10];
    hkSimdFloat32 m_earlyOutDistance;
};

struct GetClosestPointsToHeightFieldQueryBase
{
    hkUint8 m_pad00[0xb0];
    const hknpHeightFieldShape* m_heightFieldShape;
    hkUint8 m_padB8[0x28];
    const HeightFieldCollectorState* m_collector;
    hkUint8 m_padE8[0xbc];
    int m_first;
    hkUint8 m_pad1A8[0x08];

    template <typename NODE_CONTEXT>
    hkUint32 processLeaf(const NODE_CONTEXT& context);
};

struct GetClosestPointsToHeightFieldQueryScaled1 : public GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_targetToQueryWithScale;

    __forceinline hkBool32 processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distanceSquared;
        hkAabb transformedAabb;
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, context.m_domain, transformedAabb);

        return m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistanceSquared, &distanceSquared);
    }

    __forceinline hkUint32 processNode(
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& left,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& right)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distance0;
        hkSimdFloat32 distance1;
        hkAabb aabb0;
        hkAabb aabb1;
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, left.m_domain, aabb0);
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, right.m_domain, aabb1);

        const bool hit0 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistanceSquared, &distance0) != 0;
        const bool hit1 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistanceSquared, &distance1) != 0;

        const hkUint32 mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
        if (mask == 3)
        {
            m_first = distance1.isLess(distance0) ? 1 : 0;
        }
        return mask;
    }

    __forceinline int getFirst() const
    {
        return m_first;
    }
};
}

template <template <int, typename> class STACK, int STACKSIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <int F>
    struct ProcessRootHelper
    {
        template <typename QUERY, typename NODE_CONTEXT>
        static __forceinline hkBool32 call(QUERY& query, const NODE_CONTEXT& context)
        {
            return query.processNode(context);
        }
    };

    template <typename TREE, typename STACK_INSTANCE, typename QUERY>
    static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
    {
        if (tree.isEmpty())
        {
            return;
        }

        typename TREE::NodeContext context;
        tree.initRootContext(context);
        const int stackBase = stackInstance.getSize();

        if (!ProcessRootHelper<FLAGS>::call(query, context))
        {
            return;
        }

        typename TREE::NodeContext children[2];
        for (;;)
        {
            if (tree.isInternal(context))
            {
                tree.fetchChildren(context, children);

                switch (query.processNode(children[0], children[1]))
                {
                case 0:
                    if (stackInstance.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context);
                    continue;
                case 1:
                    context = children[0];
                    continue;
                case 2:
                    context = children[1];
                    continue;
                case 3:
                    {
                        const int first = query.getFirst();
                        tree.setSlotFromContext(children[1 - first], stackInstance.push());
                        context = children[first];
                        continue;
                    }
                }
            }
            else
            {
                query.processLeaf(context);
            }

            if (stackInstance.getSize() <= stackBase)
            {
                break;
            }
            tree.setContextFromSlot(stackInstance.pop(), context);
        }
    }
};

// src: PC_PDB_2019 0x1415ccb50
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1>(
    const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query);
}   // namespace f4m_1415ccb50
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415ccf50
#pragma push_macro("g_vectorfConstants")
namespace f4m_1415ccf50 {
// Closest points from a mesh tree section to a height field: a depth first walk of the section's node tree
// (Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp)
#define g_vectorfConstants DAT_143828450

extern const hkQuadFloat32 DAT_143828450[HK_QUADREAL_END];
extern const hkIntVector DAT_143830df0;

// Computes the world space box of a box under a transform
namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

// A height field.  src: PC_PDB_2019 (declaration of the call made here)
class hknpHeightFieldShape
{
public:
    // Squared distance of the closest point of the field to a box, not more than maxDistanceSquared
    hkBool32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

// An array that starts in memory owned by the array itself and moves to the heap when it grows past it
template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
public:
    __forceinline T& expandOne()
    {
        return hkArrayBase<T>::_expandOne(hkContainerHeapAllocator().get(this));
    }

    __forceinline void popBack()
    {
        hkArrayBase<T>::popBack();
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
// The traversal stack: an array of slots that grows and shrinks at its end
template <int STACKSIZE, typename T>
struct Dynamic
{
    hkLocalArray<T> m_stack;

    __forceinline int getSize() const
    {
        return m_stack.getSize();
    }

    __forceinline T& push()
    {
        return m_stack.expandOne();
    }

    __forceinline const T& pop()
    {
        const T& top = m_stack.back();
        m_stack.popBack();
        return top;
    }
};
}

namespace hkcdStaticTree
{
// A node of a tree with 4 bit coordinates: three split coordinates and the offset of the right child
struct Codec3Axis4
{
    hkUint8 m_xyz[3];
    hkUint8 m_data;

    __forceinline hkBool32 isInternal() const
    {
        return m_data & 1;
    }

    __forceinline hkUint32 getLeftIndex(hkUint32 parentIndex) const
    {
        return parentIndex + 1;
    }

    __forceinline hkUint32 getRightIndex(hkUint32 parentIndex) const
    {
        return parentIndex + (m_data & 0xfe);
    }

    // The boxes of both children of a parent box
    static __forceinline void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right, hkAabb& leftOut, hkAabb& rightOut)
    {
        hkIntVector raw0;
        raw0.load<1>(reinterpret_cast<const hkUint32*>(&left));
        raw0.setSplit8To32(raw0);

        hkVector4f scale;
        scale.setSub(parent.m_max, parent.m_min);
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

        hkIntVector raw1;
        raw1.load<1>(reinterpret_cast<const hkUint32*>(&right));
        raw1.setSplit8To32(raw1);

        hkIntVector hi0, lo0, hi1, lo1;
        hi0.setShiftRight32<4>(raw0);
        lo0.setAnd(raw0, DAT_143830df0);
        hi1.setShiftRight32<4>(raw1);
        lo1.setAnd(raw1, DAT_143830df0);

        hkVector4f fMin0, fMax0, fMin1, fMax1;
        hi0.convertS32ToF32(fMin0);
        lo0.convertS32ToF32(fMax0);
        fMin0.mul(fMin0);
        fMax0.mul(fMax0);
        hi1.convertS32ToF32(fMin1);
        lo1.convertS32ToF32(fMax1);
        fMin1.mul(fMin1);
        fMax1.mul(fMax1);

        leftOut.m_min.setAddMul(parent.m_min, fMin0, scale);
        leftOut.m_max.setSubMul(parent.m_max, fMax0, scale);
        rightOut.m_min.setAddMul(parent.m_min, fMin1, scale);
        rightOut.m_max.setSubMul(parent.m_max, fMax1, scale);
    }
};

// The node of a tree with 5 bit coordinates (not decoded here)
struct Codec3Axis5
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint8 m_loData;
};

// The nodes of a tree with 4 bit coordinates
class DynamicStorage4
{
public:
    typedef Codec3Axis4 Codec;
    hkArray<Codec3Axis4> m_nodes;
};

// The nodes of a tree with 5 bit coordinates
class DynamicStorage5
{
public:
    typedef Codec3Axis5 Codec;
    hkArray<Codec3Axis5> m_nodes;
};

// A box tree: a root box and the nodes that split it
template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;

    struct Slot
    {
        // Tells the array helpers that a slot is plain data, as the Havok headers do for their plain data types
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkAabb m_domain;
        hkPadSpu<int> m_nodeIndex;
    };

    // A slot together with the node it was made from
    struct NodeContext : public Slot
    {
        const Codec* m_node;
    };

    hkAabb m_domain;

    __forceinline hkBool32 isEmpty() const
    {
        return this->m_nodes.getSize() == 0;
    }

    __forceinline void initRootContext(NodeContext& context) const
    {
        context.m_domain = m_domain;
        context.m_nodeIndex = 0;
        context.m_node = this->m_nodes.begin();
    }

    __forceinline hkBool32 isInternal(const NodeContext& context) const
    {
        return context.m_node->isInternal();
    }

    // Makes the contexts of both children of an inner node
    __forceinline void fetchChildren(const NodeContext& context, NodeContext children[2]) const
    {
        const int leftIndex = static_cast<int>(context.m_node->getLeftIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        const int rightIndex = static_cast<int>(context.m_node->getRightIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        children[0].m_nodeIndex = leftIndex;
        children[1].m_nodeIndex = rightIndex;
        const Codec* leftNode = &this->m_nodes[leftIndex];
        const Codec* rightNode = &this->m_nodes[rightIndex];
        children[0].m_node = leftNode;
        children[1].m_node = rightNode;

        Codec::unpack(context.m_domain, *leftNode, *rightNode, children[0].m_domain, children[1].m_domain);
    }

    template <typename OTHER_SLOT>
    __forceinline void setSlotFromContext(const NodeContext& context, OTHER_SLOT& slot) const
    {
        slot.m_domain = context.m_domain;
        slot.m_nodeIndex = context.m_nodeIndex;
    }

    template <typename OTHER_SLOT>
    __forceinline void setContextFromSlot(const OTHER_SLOT& slot, NodeContext& context) const
    {
        context.m_nodeIndex = slot.m_nodeIndex;
        context.m_node = &this->m_nodes[slot.m_nodeIndex];
        context.m_domain = slot.m_domain;
    }
};
}

struct hkcdStaticMeshTreeBase
{
    // One part of a mesh: its box tree and where its data starts
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        unsigned int m_sharedVertices;
        unsigned int m_primitives;
        unsigned int m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };
};

namespace hknpCompressedMeshShapeInternals
{
// What the height field collector has found so far
struct HeightFieldCollectorState
{
    void* unk0;   // 0x0
    void* unk8;   // 0x8
    hkSimdFloat32 m_earlyOutDistance;   // 0x10
};

// The part of the height field query every scaling variant shares
struct GetClosestPointsToHeightFieldQueryBase
{
    void* unk0;   // 0x0
    void* unk8;   // 0x8
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    const hknpHeightFieldShape* m_heightFieldShape;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    const HeightFieldCollectorState* m_collector;   // 0xe0
    unsigned int unkE8;   // 0xe8
    unsigned int unkEC;   // 0xec
    unsigned int unkF0;   // 0xf0
    unsigned int unkF4;   // 0xf4
    unsigned int unkF8;   // 0xf8
    unsigned int unkFC;   // 0xfc
    unsigned int unk100;   // 0x100
    unsigned int unk104;   // 0x104
    unsigned int unk108;   // 0x108
    unsigned int unk10C;   // 0x10c
    unsigned int unk110;   // 0x110
    unsigned int unk114;   // 0x114
    unsigned int unk118;   // 0x118
    unsigned int unk11C;   // 0x11c
    unsigned int unk120;   // 0x120
    unsigned int unk124;   // 0x124
    unsigned int unk128;   // 0x128
    unsigned int unk12C;   // 0x12c
    unsigned int unk130;   // 0x130
    unsigned int unk134;   // 0x134
    unsigned int unk138;   // 0x138
    unsigned int unk13C;   // 0x13c
    unsigned int unk140;   // 0x140
    unsigned int unk144;   // 0x144
    unsigned int unk148;   // 0x148
    unsigned int unk14C;   // 0x14c
    unsigned int unk150;   // 0x150
    unsigned int unk154;   // 0x154
    unsigned int unk158;   // 0x158
    unsigned int unk15C;   // 0x15c
    unsigned int unk160;   // 0x160
    unsigned int unk164;   // 0x164
    unsigned int unk168;   // 0x168
    unsigned int unk16C;   // 0x16c
    unsigned int unk170;   // 0x170
    unsigned int unk174;   // 0x174
    unsigned int unk178;   // 0x178
    unsigned int unk17C;   // 0x17c
    unsigned int unk180;   // 0x180
    unsigned int unk184;   // 0x184
    unsigned int unk188;   // 0x188
    unsigned int unk18C;   // 0x18c
    unsigned int unk190;   // 0x190
    unsigned int unk194;   // 0x194
    unsigned int unk198;   // 0x198
    unsigned int unk19C;   // 0x19c
    unsigned int unk1A0;   // 0x1a0
    int m_first;   // 0x1a4
    void* unk1A8;   // 0x1a8

    template <typename NODE_CONTEXT>
    hkUint32 processLeaf(const NODE_CONTEXT& context);
};

// The query of a mesh in the field's space; the mesh is scaled by the transforms
struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_heightfieldToWorld;   // 0x1b0
    hkTransformf m_worldToHeightfield;   // 0x1f0
    hkTransformf m_targetToWorldWithScale;   // 0x230

    // Transforms the box of each node into the field's space and asks the field for the squared
    // distance of each one; the bits of the result tell which nodes are close enough
    template <typename NODE_CONTEXT>
    __forceinline hkUint32 processNodes(int numNodes, const NODE_CONTEXT* nodes, hkSimdFloat32* distancesSquared) const
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkUint32 hits = 0;
        for (int i = 0; i < numNodes; ++i)
        {
            hkAabb transformedAabb;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, nodes[i].m_domain, transformedAabb);
            hits |= m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistanceSquared, &distancesSquared[i]);
        }
        return hits;
    }

    // Asks for one node
    template <typename TREE, typename NODE_CONTEXT>
    __forceinline hkUint32 processNode(const NODE_CONTEXT& context) const
    {
        hkSimdFloat32 distanceSquared;
        return processNodes(1, &context, &distanceSquared);
    }

    // Asks for both children of a node and remembers which of the two is the closer one
    template <typename TREE, typename NODE_CONTEXT>
    __forceinline int processChildren(const NODE_CONTEXT* children)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distance0;
        hkSimdFloat32 distance1;
        hkAabb aabb0;
        hkAabb aabb1;
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_domain, aabb0);
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_domain, aabb1);

        const bool hit0 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistanceSquared, &distance0) != 0;
        const bool hit1 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistanceSquared, &distance1) != 0;

        const int mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
        if (mask == 3)
        {
            m_first = distance1.isLess(distance0) ? 1 : 0;
        }
        return mask;
    }

    // The child to descend into first
    __forceinline int getFirst() const
    {
        return m_first;
    }
};
}

// Traversals of box trees
template <template <int, typename> class STACK, int STACKSIZE, int FLAGS>
struct hkcdTreeQueries
{
    // Asks the query for both children of a node
    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        template <typename NODE_CONTEXT>
        static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
        {
            return query.template processChildren<TREE>(children);
        }
    };

    // Visits every node of the tree whose box is close enough, closer children first
    template <typename TREE, typename STACK_INSTANCE, typename QUERY>
    static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
    {
        if (tree.isEmpty())
        {
            return;
        }

        typename TREE::NodeContext context;
        tree.initRootContext(context);
        const int stackBase = stackInstance.getSize();

        if (!query.template processNode<TREE>(context))
        {
            return;
        }

        typename TREE::NodeContext children[2];
        for (;;)
        {
            if (tree.isInternal(context))
            {
                tree.fetchChildren(context, children);

                switch (IfProcessChildren<QUERY, TREE>::call(query, children))
                {
                case 0:
                    goto popNode;
                case 1:
                    context = children[0];
                    continue;
                case 2:
                    context = children[1];
                    continue;
                case 3:
                    {
                        const int first = query.getFirst();
                        tree.setSlotFromContext(children[1 - first], stackInstance.push());
                        context = children[first];
                        continue;
                    }
                }
            }
            else
            {
                query.processLeaf(context);
            }

        popNode:
            if (stackInstance.getSize() <= stackBase)
            {
                break;
            }
            tree.setContextFromSlot(stackInstance.pop(), context);
        }
    }
};

// src: PC_PDB_2019 0x1415ccf50
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2>(
    const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query);
}   // namespace f4m_1415ccf50
#pragma pop_macro("g_vectorfConstants")
