// src/f4staging/f4blk_141530000_d_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14153dbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14153dbc0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;

    hkUint16 parent() const { return static_cast<hkUint16>(m_aabb.m_min.getInt16W()); }
    void setParent(hkUint16 index) { m_aabb.m_min.setInt24W(index); }
    hkUint16 child(int side) const { return reinterpret_cast<const hkUint16*>(this)[14 + side]; }
    void setChild(int side, hkUint16 index) { reinterpret_cast<hkUint16*>(this)[14 + side] = index; }

    void getAabb(hkAabb& aabb) const {
        hkVector4 maximum;
        maximum.setXYZ_0(m_aabb.m_max);
        aabb = hkAabb(m_aabb.m_min, maximum);
    }

    void setAabb(const hkAabb& aabb) {
        m_aabb.m_min.setXYZ(aabb.m_min);
        m_aabb.m_max.setXYZ(aabb.m_max);
    }
};

struct DynamicStorage16 {
    hkArray<Codec32> m_nodes;
    hkUint16 m_firstFree;

    void releaseNode(hkUint16 index) {
        *reinterpret_cast<hkUint16*>(&m_nodes[index]) = m_firstFree;
        m_firstFree = index;
    }
};

template<class Storage> struct Tree : Storage {
    unsigned m_numLeaves;
    unsigned m_path;
    hkUint16 m_root;

protected:
    hkUint16 internalRemove(hkUint16 leafIndex, const hkAabb& aabb);

    Codec32* getNode(hkUint16 index) { return &m_nodes[index]; }
    hkUint16 getIndex(const Codec32* node) const { return static_cast<hkUint16>(node - m_nodes.begin()); }
    int internalIndex(hkUint16 parent, hkUint16 child) { return getNode(parent)->child(1) == child; }

    void replaceChild(hkUint16 parent, hkUint16 oldChild, hkUint16 newChild) {
        getNode(parent)->setChild(internalIndex(parent, oldChild), newChild);
    }

    hkBool32 updateAabbFromChildrenAndCheckContainement(hkUint16 index, const hkAabb& aabb) {
        Codec32* n = getNode(index);
        hkAabb newAabb, c1;
        getNode(n->child(0))->getAabb(newAabb);
        getNode(n->child(1))->getAabb(c1);
        newAabb.setUnion(newAabb, c1);
        n->setAabb(newAabb);
        return newAabb.contains(aabb);
    }
};

// src: PC_PDB_2019 0x14153dbc0
template<> hkUint16 Tree<DynamicStorage16>::internalRemove(hkUint16 leafIndex, const hkAabb& aabb) {
    if (leafIndex != m_root) {
        Codec32* leaf = getNode(leafIndex);
        Codec32* parent = getNode(leaf->parent());
        Codec32* sibling = getNode(parent->child(1 - internalIndex(leaf->parent(), leafIndex)));
        if (parent->parent()) {
            sibling->setParent(parent->parent());
            replaceChild(parent->parent(), leaf->parent(), getIndex(sibling));
            releaseNode(leaf->parent());
            parent = getNode(sibling->parent());
            do {
                hkUint16 newParent = parent->parent();
                hkUint16 index = getIndex(parent);
                if (updateAabbFromChildrenAndCheckContainement(index, aabb))
                    return index;
                parent = newParent ? getNode(newParent) : 0;
            } while (parent);
        } else {
            releaseNode(m_root);
            m_root = getIndex(sibling);
            sibling->setParent(0);
        }
    } else {
        m_root = 0;
    }
    return m_root;
}
}
}   // namespace f4m_14153dbc0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14153df50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14153df50 {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
struct Codec32 {
    hkAabb m_aabb;
    // The W lanes hold the parent and child indices. A free node links through its first halfword.
    hkUint16 nextFree() const { return reinterpret_cast<const hkUint16 *>(&m_aabb.m_min)[0]; }
    hkUint16 parent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
    void setParent(hkUint16 id) { m_aabb.m_min.setInt24W(id); }
    hkUint16 *children() { return reinterpret_cast<hkUint16 *>(&m_aabb.m_max.m_quad.m128_f32[3]); }
    void getUpperXYZ(hkVector4f &upper) const {
        const __m128i high = _mm_castps_si128(m_aabb.m_max.m_quad);
        upper.m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(high, 4), 4));
    }
    void getAabb(hkAabb &out) const {
        out.m_min = m_aabb.m_min;
        getUpperXYZ(out.m_max);
    }
    void include(const hkAabb &bounds) {
        hkAabb merged;
        merged.m_min.setMin(bounds.m_min, m_aabb.m_min);
        hkVector4f upper;
        getUpperXYZ(upper);
        hkVector4f &lowerBound = m_aabb.m_min;
        hkVector4f &upperBound = m_aabb.m_max;
        merged.m_max.setMax(bounds.m_max, upper);
        lowerBound.setXYZ(merged.m_min);
        upperBound.setXYZ(merged.m_max);
    }
    void setAabb(const hkAabb &bounds) {
        m_aabb.m_min.setXYZ(bounds.m_min);
        m_aabb.m_max.setXYZ(bounds.m_max);
    }
};
struct AnisotropicMetric {
    struct MetricData { hkVector4f m_center, m_extent; };
    template<class Node> __forceinline int metricSelect(const MetricData &leaf, const Node *a, const Node *b) const {
        hkAabb aabbA, aabbB;
        hkVector4f centerA, extentA, centerB, extentB;
        a->getAabb(aabbA);
        b->getAabb(aabbB);
        centerA.setAdd(aabbA.m_min, aabbA.m_max);
        aabbA.getExtents(extentA);
        centerA.sub(leaf.m_center);
        extentA.add(leaf.m_extent);
        centerB.setAdd(aabbB.m_min, aabbB.m_max);
        aabbB.getExtents(extentB);
        centerB.sub(leaf.m_center);
        extentB.add(leaf.m_extent);
        const hkSimdFloat32 costA = centerA.lengthSquared<3>() * extentA.horizontalAdd<3>();
        const hkSimdFloat32 costB = centerB.lengthSquared<3>() * extentB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template<int N, class Metric, class Codec> struct DynamicStorage : Metric {
    hkArray<Codec> m_nodes;
    hkUint16 m_firstFree;
    hkResult reserveNodes(int numAdditionalNodes);
    __forceinline hkUint16 allocateNode() {
        if (!m_firstFree) reserveNodes(1);
        const hkUint16 index = m_firstFree;
        m_firstFree = m_nodes[m_firstFree].nextFree();
        return index;
    }
    Codec *node(hkUint16 index) { return &m_nodes[index]; }
    hkUint16 indexOf(const Codec *n) const { return (hkUint16)(n - m_nodes.begin()); }
};
struct DynamicStorage16 : DynamicStorage<0, AnisotropicMetric, Codec32> {};
template<class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUint16 m_root;
    void optimizeIncremental(int passes, int lookahead);
    void freeNode(hkUint16 index) {
        reinterpret_cast<hkUint16*>(&node(index)->m_aabb.m_min)[0] = m_firstFree;
        m_firstFree = index;
    }
    __forceinline hkUint16 internalRemove(hkUint16 leaf) {
        Codec32 *removed = node(leaf);
        hkAabb previous;
        removed->getAabb(previous);
        return internalRemove(leaf, previous);
    }
    __forceinline hkUint16 internalRemove(hkUint16 leaf, const hkAabb &previous) {
        Codec32 *removed = node(leaf);
        if (leaf != m_root) {
            Codec32 *parent = node(removed->parent());
            Codec32 *sibling = node(parent->children()[1 - (parent->children()[1] == leaf)]);
            const hkUint16 upper = node(removed->parent())->parent();
            if (upper) {
                sibling->setParent(upper);
                Codec32 *grand = node(parent->parent());
                node(parent->parent())->children()[grand->children()[1] == removed->parent()] = indexOf(sibling);
                freeNode(removed->parent());
                Codec32 *ancestor = node(sibling->parent());
                do {
                    hkUint16 up = ancestor->parent();
                    const hkUint16 id = indexOf(ancestor);
                    hkAabb merged, right;
                    const Codec32 *leftChild = node(node(id)->children()[0]);
                    leftChild->getUpperXYZ(merged.m_max);
                    merged.m_min = leftChild->m_aabb.m_min;
                    const Codec32 *rightChild = node(node(id)->children()[1]);
                    rightChild->getUpperXYZ(right.m_max);
                    merged.m_max.setMax(merged.m_max, right.m_max);
                    right.m_min = rightChild->m_aabb.m_min;
                    merged.m_min.setMin(merged.m_min, right.m_min);
                    node(id)->setAabb(merged);
                    if (merged.contains(previous)) return id;
                    ancestor = up ? node(up) : 0;
                } while (ancestor);
            } else {
                freeNode(m_root);
                m_root = indexOf(sibling);
                sibling->setParent(0);
            }
        } else m_root = 0;
        return m_root;
    }
    __forceinline void internalInsert(hkUint16 root, hkUint16 leaf) {
        hkAabb bounds;
        node(leaf)->getAabb(bounds);
        if (root) {
            const hkUint16 branch = allocateNode();
            Codec32 *parent = node(branch);
            Codec32 *sibling = node(root);
            hkUint16 left;
            while ((left = sibling->children()[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(bounds.m_min, bounds.m_max);
                metric.m_extent.setSub(bounds.m_max, bounds.m_min);
                Codec32 *children[2] = {node(left), node(sibling->children()[1])};
                sibling->include(bounds);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            const hkUint16 parentId = indexOf(parent);
            if (sibling->parent()) {
                const hkUint16 previous = sibling->parent();
                const bool right = node(previous)->children()[1] == indexOf(sibling);
                node(previous)->children()[right] = parentId;
            } else {
                m_root = parentId;
            }
            parent->setParent(sibling->parent());
            parent->children()[0] = indexOf(sibling);
            parent->children()[1] = leaf;
            sibling->setParent(parentId);
            node(leaf)->setParent(parentId);
            hkAabb merged;
            sibling->getAabb(merged);
            merged.includeAabb(bounds);
            parent->setAabb(merged);
        } else {
            m_root = leaf;
            node(leaf)->setParent(0);
        }
    }
};
// src: PC_PDB_2019 0x14153df50
template<> void Tree<DynamicStorage16>::optimizeIncremental(int passes, int lookahead) {
    if (passes <= 0 || !m_root || !node(m_root)->children()[0]) return;
    do {
        unsigned path = m_path++;
        Codec32 *selected = node(m_root);
        do {
            selected = node(selected->children()[path & 1]);
            path = _rotr(path, 1);
        } while (selected->children()[0]);
        const hkUint16 leaf = indexOf(selected);
        hkUint16 ins = internalRemove(leaf);
        if (ins) {
            if (lookahead >= 0) {
                int n = lookahead;
                while (n-- && 0 != node(ins)->parent())
                    ins = node(ins)->parent();
            } else {
                ins = m_root;
            }
        }
        internalInsert(ins, leaf);
    } while (--passes);
}
}
}   // namespace f4m_14153df50
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
