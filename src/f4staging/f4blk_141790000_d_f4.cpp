// src/f4staging/f4blk_141790000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14179df10
namespace f4m_14179df10 {
struct hkAabb16 {
    union {
        struct { unsigned short m_min[3], m_key, m_max[3], m_key1; };
        unsigned int m_packed[4];
    };
    bool overlaps(const hkAabb16 &other) const {
        unsigned int delta = (m_max[2] - other.m_min[2]) | (other.m_max[2] - m_min[2]) |
            (other.m_packed[2] - m_packed[0]) | (m_packed[2] - other.m_packed[0]);
        return !(delta & 0x80008000u);
    }
};
struct hknpBodyId {
    unsigned m_value;
    explicit hknpBodyId(unsigned value) : m_value(value) {}
};
struct hknpQueryFilterData {
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpBody { hkTransformf m_transform; char m_properties[80]; };
struct hknpCollisionFilter : hkReferencedObject {
    virtual void filterBodyPairs();
    virtual void filterBodyPair();
    virtual bool isCollisionEnabled(int type, const hknpQueryFilterData& filterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(int type, unsigned char layer) const;
};
struct hknpBroadPhase {
    struct AabbQuery {
        hkAabb16 m_aabb16;
        const hknpCollisionFilter *m_collisionFilter;
        hknpQueryFilterData m_filterData;
        const hknpBody *m_bodies;
    };
};
template<class Index, class Data, class Bounds>
class hknpHybridAabbTree {
public:
    struct Node { Bounds m_volume; int m_children[2]; int m_totalNumberOfLeafs; int m_parent; };
    struct LeafData { int m_numAabbs; unsigned m_age; unsigned m_reserved[2]; Bounds m_aabbs[31]; };
    struct NodeManager { hkArray<Node> m_nodes; hkArray<Index> m_freeNodes; } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hknpHybridBroadPhaseUtils {
public:
    static void queryAabb(const hknpBroadPhase::AabbQuery &, const BroadPhaseTree *, unsigned, hkArray<hknpBodyId> &);
};

// src: PC_PDB_2019 0x14179df10
void hknpHybridBroadPhaseUtils::queryAabb(const hknpBroadPhase::AabbQuery &query, const BroadPhaseTree *tree,
        unsigned rootIdx, hkArray<hknpBodyId> &hits) {
    hkInplaceArray<int,128> leaves;
    if (tree->m_rootNodeIdx != 0x7fffffff) {
        int index = rootIdx;
        hkInplaceArray<int,128> stack;
        for (;;) {
            const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
            if (query.m_aabb16.overlaps(node.m_volume)) {
                if (node.m_children[1] != 0x7fffffff) {
                    int left = node.m_children[0];
                    index = node.m_children[1];
                    stack.pushBack(left);
                    continue;
                }
                leaves.pushBack(node.m_children[0]);
            }
            if (stack.getSize() == 0) break;
            index = stack.back();
            stack.popBack();
        }
    }
    for (int i = 0; i < leaves.getSize(); ++i) {
        const BroadPhaseTree::LeafData &leafData = tree->m_leafDatas[leaves[i]];
        const int count = leafData.m_numAabbs;
        for (int j = 0; j < count; ++j) {
            const hkAabb16 &aabb = leafData.m_aabbs[j];
            if (aabb.overlaps(query.m_aabb16)) {
                const unsigned bodyId = (unsigned(aabb.m_key1) << 16) | aabb.m_key;
                if (!query.m_collisionFilter || query.m_collisionFilter->isCollisionEnabled(5, query.m_filterData, query.m_bodies[bodyId]))
                    hits.pushBack(hknpBodyId(bodyId));
            }
        }
    }
}
}   // namespace f4m_14179df10
