// src/f4staging/f4blk_141600000_1_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416014f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416014f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // Tree node of the pointer-sized storage: bounds, parent index and two child indices (0 = none).
    // Field names are plain guesses; only the offsets are known.
    struct CodecRawUlong
    {
        hkAabb aabb;
        hkUlong parent;
        hkUlong children[2];
        hkUlong uiUnknown38;   // meaning unknown

        // Name is a guess: only the low 32 bits of the first child are tested.
        hkBool32 isInternal() const { return (hkBool32)children[0]; }
    };

    struct DynamicStoragePtr
    {
        typedef CodecRawUlong Node;

        Node* nodes;
        hkUint64 uiUnknown08;   // meaning unknown
        hkUint64 uiUnknown10;   // meaning unknown
    };

    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;

        Node* getNode(hkUlong index) { return this->nodes + index; }
        hkUlong internalIndex(const Node* node) const { return (hkUlong)(node - this->nodes); }
        hkUlong getIndex(const Node* node) const { return internalIndex(node); }
        hkUlong getParent(const Node* node) const { return node->parent; }
        void setParent(Node* node, hkUlong index) { node->parent = index; }
        void setChild(Node* node, int i, hkUlong index) { node->children[i] = index; }
        void updateAabbFromChildren(hkUlong index)
        {
            Node* node = getNode(index);
            const Node* child0 = getNode(node->children[0]);
            const Node* child1 = getNode(node->children[1]);
            hkAabb aabb0 = child0->aabb;
            hkAabb aabb1 = child1->aabb;
            node->aabb.setUnion(aabb0, aabb1);
        }

        unsigned __int64 rotateLeft(unsigned __int64 node);
    };

    // Rotates the right child l of node up into node's place; returns l's index, or 0 when node or l is a leaf.
    // src: PC_PDB_2019 0x1416014f0
    template <class STORAGE>
    unsigned __int64 Tree<STORAGE>::rotateLeft(unsigned __int64 node)
    {
        Node* n = getNode(node);
        if (!n->isInternal())
            return 0;
        Node* l = getNode(n->children[1]);
        if (!l->isInternal())
            return 0;

        hkUlong parent = getParent(n);
        Node* lr = getNode(l->children[0]);
        setParent(lr, getIndex(n));
        setChild(n, 1, getIndex(lr));
        setParent(n, getIndex(l));
        setChild(l, 0, getIndex(n));
        setParent(l, parent);
        updateAabbFromChildren(getIndex(n));
        updateAabbFromChildren(getIndex(l));

        if (parent)
            setChild(getNode(parent), getNode(parent)->children[1] == node ? 1 : 0, getIndex(l));
        else
            m_root = getIndex(l);
        return getIndex(l);
    }

    template unsigned __int64 Tree<DynamicStoragePtr>::rotateLeft(unsigned __int64 node);
}
}   // namespace f4m_1416014f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
