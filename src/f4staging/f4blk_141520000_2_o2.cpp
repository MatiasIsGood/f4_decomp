// src/f4staging/f4blk_141520000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141522210
namespace f4m_141522210 {
namespace hkcdDynamicTree {
struct DynamicStorage16;
template <class T>
struct Tree {
    void optimizeIncremental(int, int);
};
}

struct TreeHolder {
    char m_space[0x10];
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> tree;
};

struct TreeOwner {
    char m_space[0xc0];
    TreeHolder* m_treeHolder;
};

void FUN_141522210(void* p) {
    TreeHolder* holder = ((TreeOwner*)p)->m_treeHolder;
    int count = 1;
    holder->tree.optimizeIncremental(count, count + 1);
}
}   // namespace f4m_141522210

// @f4 0x141522230
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141522230 {
// hknpDynamicCompoundShape::rebuild: rebuild the instance tree with SAH, compact it, then record each leaf's node
// index in the instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes.begin()[i]; }

        hkArray<Node> m_nodes;
        Index m_firstFree;
        int m_numLeaves;
        hkUint64 m_path;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        hkResult rebuildBranchSAH(Index branch, hkBool updateParents, int maxLeavesPerBranch, int sahLeaves);
        void compactIndices();

        Index m_root;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// Private stand-in for the referenced object holding the instance bounding volume tree.
struct hknpDynamicCompoundShapeTreeStandIn : public hkReferencedObject
{
    hkcdDynamicTree16 m_tree;
};

class hknpDynamicCompoundShape
{
public:
    void rebuild();

    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
    hkUint8 m_pad68[0x58];
    hknpDynamicCompoundShapeTreeStandIn* m_boundingVolumeData;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

// src: PC_PDB_2019 0x141522230
void hknpDynamicCompoundShape::rebuild()
{
    hkcdDynamicTree16& tree = m_boundingVolumeData->m_tree;
    const hkResult result = tree.rebuildBranchSAH(tree.m_root, true, 32, 16);
    if (result == HK_SUCCESS)
    {
        tree.compactIndices();
    }
    hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping mapping;
    mapping.m_shape = this;
    m_boundingVolumeData->m_tree.collectLeavesWithCollector(m_boundingVolumeData->m_tree.m_root, mapping);
}
}   // namespace f4m_141522230
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141522760
namespace f4m_141522760 {
struct Record_141522760 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint64_t unk20;       
    uint64_t unk28;       
    uint64_t unk30;       
    uint32_t unk38;       
    uint16_t unk3c;       
    uint16_t unk3e;       
    uint64_t unk40;       
    uint64_t unk48;       
    uint64_t unk50;       
    uint64_t unk58;       
    uint64_t unk60;       
    uint64_t unk68;       
    uint64_t unk70;       
    uint64_t unk78;       
};

struct Value_141522760 {
    __m128 head;                 
    uint32_t unk10;              
    uint32_t unk14;              
    uint32_t unk18;              
};

struct Table_141522760 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    Value_141522760* values;        
};

struct Source_141522760 {
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t unk50;                 
    uint64_t unk58;                 
    Record_141522760* records;      
    uint64_t unk68;                 
    uint64_t unk70;                 
    uint64_t unk78;                 
    uint64_t unk80;                 
    uint64_t unk88;                 
    uint64_t unk90;                 
    uint64_t unk98;                 
    uint64_t unka0;                 
    uint64_t unka8;                 
    uint64_t unkb0;                 
    uint64_t unkb8;                 
    Table_141522760* table;         
};

void FUN_141522760(Source_141522760* source, int16_t index, Value_141522760* out)
{
    uint16_t tableIndex = source->records[index].unk3c;
    const Value_141522760& value = source->table->values[tableIndex];

    __m128i tail = _mm_load_si128(reinterpret_cast<const __m128i*>(&value.unk10));
    _mm_store_ps(reinterpret_cast<float*>(&out->unk10),
                 _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(tail, 4), 4)));
    out->head = value.head;
}
}   // namespace f4m_141522760
