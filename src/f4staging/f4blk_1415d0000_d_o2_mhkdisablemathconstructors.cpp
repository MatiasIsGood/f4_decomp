// src/f4staging/f4blk_1415d0000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdlib.h>

// @f4 0x1415ddc70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415ddc70 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];

    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    Index getChild(int side) const { return m_children[side]; }
};

struct CodecRawUlong : CodecRaw<hkUlong> {};
struct DynamicStoragePtr {
    hkArray<CodecRawUlong> m_nodes;
    hkUlong m_firstFree;
};

template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    const CodecRawUlong* getNode(hkUlong node) const { return this->m_nodes.begin() + node; }

    __forceinline int getLevel(hkUlong node) const {
        int level = 0;
        while (getNode(node)->m_parent) {
            node = getNode(node)->m_parent;
            ++level;
        }
        return level;
    }

    __forceinline hkUlong nextRightNode(hkUlong node, hkUlong root) const {
        hkUlong parent;
        while ((parent = getNode(node)->m_parent) != root && getNode(parent)->getChild(1) == node) {
            node = parent;
        }
        hkUlong next = parent ? getNode(parent)->getChild(1) : node;
        node = parent == root && next == node ? 0 : next;
        return node;
    }

    __forceinline hkUlong nextLeftNode(hkUlong node, hkUlong root) const {
        if (getNode(node)->isInternal())
            return getNode(node)->getChild(0);
        return nextRightNode(node, root);
    }

    __forceinline int getHeight(hkUlong node) const {
        int maxHeight = 0;
        if (node) {
            const hkUlong parent = node;
            int level = getLevel(parent);
            if (getNode(node)->isInternal()) {
                node = getNode(node)->getChild(0);
                while (node) {
                    if (!getNode(node)->isInternal())
                        maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
                    node = nextLeftNode(node, parent);
                }
            } else {
                maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
            }
        }
        return maxHeight;
    }

    hkUlong rotateLeft(hkUlong node);
    hkUlong rotateRight(hkUlong node);
    void balance(int maxDelta, hkUlong node);
};

template <>
// src: PC_PDB_2019 0x1415ddc70
void Tree<DynamicStoragePtr>::balance(int maxDelta, hkUlong node)
{
    if (!node) {
        node = m_root;
        if (!node)
            return;
    }
    const CodecRawUlong* p = getNode(node);
    if (!p->isInternal())
        return;

    balance(maxDelta, p->getChild(0));
    balance(maxDelta, p->getChild(1));

    int prevHdAbs = 0;
    while (node) {
        p = getNode(node);
        int hd = getHeight(p->getChild(0)) - getHeight(p->getChild(1));
        if (abs(hd) <= prevHdAbs || abs(hd) <= maxDelta)
            break;
        prevHdAbs = abs(hd);
        node = hd < 0 ? rotateLeft(node) : rotateRight(node);
    }
}
}
}   // namespace f4m_1415ddc70
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
