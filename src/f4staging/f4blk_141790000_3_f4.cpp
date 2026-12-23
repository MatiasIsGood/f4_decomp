// src/f4staging/f4blk_141790000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkAabb16.h"
#include "hkPlanarPrelude.h"

// @f4 0x141793100
namespace f4m_141793100 {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId, m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUlong m_userData;
};

template<class Key, class Index, class Volume> class hknpHybridAabbTree {
  public:
    struct Node {
        __declspec(align(16)) Volume m_volume;
        struct NodeDataType {
            Index m_childIdx[2];
        } m_nodeData;
        int m_totalNumberOfLeafs;

        __forceinline void setChild(int side, Index index) {
            m_nodeData.m_childIdx[side] = index;
        }
    };
    struct LeafData;
    class NodeManager {
      public:
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
        Node *newNode(Index &newNodeIdx);
        __forceinline Node &getNode(int index) { return m_nodes[index]; }
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> Tree;

struct ObjectSet {
    __declspec(align(16)) hkAabb16 centerSpace;
    int startIdx, numObjects;
    unsigned nodeIdx;
};

class hknpHybridBroadPhaseUtils {
  public:
    static void buildLeaf(Tree *, unsigned, hknpBody *, hknpBodyId *, int);
    static void buildInternal(Tree *, unsigned, hkAabb16 &, hknpBody *, hknpBodyId *, int);
};

struct CenterBounds {
    unsigned max[3], min[3];

    __forceinline CenterBounds() {
        max[0] = max[1] = max[2] = 0;
        min[0] = min[1] = min[2] = ~0u;
    }

    __forceinline void includePoint(const unsigned (&center)[3]) {
        max[0] = hkMath::max2(max[0], center[0]);
        max[1] = hkMath::max2(max[1], center[1]);
        max[2] = hkMath::max2(max[2], center[2]);
        min[0] = hkMath::min2(min[0], center[0]);
        min[1] = hkMath::min2(min[1], center[1]);
        min[2] = hkMath::min2(min[2], center[2]);
    }

    __forceinline void setToAabb16(hkAabb16 &bounds) const {
        bounds.m_max[0] = static_cast<unsigned short>(max[0] >> 1);
        bounds.m_max[1] = static_cast<unsigned short>(max[1] >> 1);
        bounds.m_max[2] = static_cast<unsigned short>(max[2] >> 1);
        bounds.m_min[0] = static_cast<unsigned short>(min[0] >> 1);
        bounds.m_min[1] = static_cast<unsigned short>(min[1] >> 1);
        bounds.m_min[2] = static_cast<unsigned short>(min[2] >> 1);
    }
};

static __forceinline void getCenter2(const hkAabb16 &box, unsigned (&center)[3]) {
    center[0] = box.m_min[0] + box.m_max[0];
    center[1] = box.m_min[1] + box.m_max[1];
    center[2] = box.m_min[2] + box.m_max[2];
}

static __forceinline void splitInto2(hknpHybridAabbTree<unsigned, unsigned, hkAabb16> *tree, const hkAabb16 &centerSpace,
                hknpBody *bodies, hknpBodyId *ids, int leafStartIdx, int numLeaves, hkAabb16 &leftCSpace,
                hkAabb16 &rightCSpace, int &numChildrenLeft, int &numChildrenRight) {
    CenterBounds left, right;
    unsigned extentV[3];
    extentV[0] = centerSpace.m_max[0] - centerSpace.m_min[0];
    extentV[1] = centerSpace.m_max[1] - centerSpace.m_min[1];
    extentV[2] = centerSpace.m_max[2] - centerSpace.m_min[2];
    int majorAxis = extentV[0] < extentV[1] ? 1 : 0;
    if (extentV[majorAxis] < extentV[2])
        majorAxis = 2;
    unsigned center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];
    int l;
    if (extentV[majorAxis] > 1) {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do {
            unsigned centerL[3], centerR[3];
            while (l < r) {
                getCenter2(bodies[static_cast<int>(ids[l].m_value)].m_aabb, centerL);
                if (centerL[majorAxis] > center2)
                    break;
                ++l;
                left.includePoint(centerL);
            }
            while (r > l) {
                getCenter2(bodies[static_cast<int>(ids[r].m_value)].m_aabb, centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                --r;
                right.includePoint(centerR);
            }
            if (l >= r)
                break;
            hkMath::swap(ids[l], ids[r]);
            left.includePoint(centerR);
            right.includePoint(centerL);
            ++l;
            --r;
        } while (l <= r);
        left.setToAabb16(leftCSpace);
        right.setToAabb16(rightCSpace);
    } else {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }
    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// src: PC_PDB_2019 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(Tree *tree, unsigned rootIdx, hkAabb16 &rootSpace,
                                              hknpBody *bodies, hknpBodyId *ids, int numObjects) {
    hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<ObjectSet, 64, hkContainerTempAllocator> stack;
        ObjectSet *root = stack.expandByUnchecked(1);
        const __m128 bounds = _mm_load_ps(reinterpret_cast<const float *>(rootSpace.m_min));
        _mm_store_si128(reinterpret_cast<__m128i *>(&root->centerSpace), _mm_castps_si128(bounds));
        root->startIdx = 0;
        root->numObjects = numObjects;
        root->nodeIdx = rootIdx;

        do {
            ObjectSet os = stack.back();
            stack.popBack();
            if (os.numObjects < tree->m_numObjPerLeaf) {
                leafStack.pushBack(os);
                continue;
            }

            ObjectSet childOs[2];
            __declspec(align(16)) hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.centerSpace, bodies, ids, os.startIdx, os.numObjects,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            unsigned leftIdx, rightIdx;
            tree->m_nodeManager.newNode(leftIdx);
            childOs[0].nodeIdx = leftIdx;
            childOs[0].numObjects = numChildren[0];
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(0, childOs[0].nodeIdx);
            childOs[0].centerSpace = childCSpace[0];
            childOs[0].startIdx = os.startIdx;
            tree->m_nodeManager.newNode(rightIdx);
            childOs[1].centerSpace = childCSpace[1];
            childOs[1].startIdx = os.startIdx + numChildren[0];
            childOs[1].nodeIdx = rightIdx;
            tree->m_nodeManager.getNode(os.nodeIdx).setChild(1, childOs[1].nodeIdx);
            childOs[1].numObjects = numChildren[1];
            if (childOs[1].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);
            if (childOs[0].numObjects < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        } while (!stack.isEmpty());
    }
    for (int istack = 0; istack < leafStack.getSize(); ++istack) {
        const ObjectSet &os = leafStack[istack];
        buildLeaf(tree, os.nodeIdx, bodies, ids + os.startIdx, os.numObjects);
    }
}
}   // namespace f4m_141793100
