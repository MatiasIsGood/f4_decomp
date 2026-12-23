// src/f4staging/f4blk_141790000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417939a0
namespace f4m_1417939a0 {
// Quantized 16-bit axis-aligned bounding box.
struct __declspec(align(16)) hkAabb16
{
    union
    {
        struct
        {
            hkUint16 m_min[3];
            hkUint16 m_key;
            hkUint16 m_max[3];
            hkUint16 m_key1;
        };
        // Q14: 16-byte vector member makes struct assignment emit aligned SSE movaps/movdqa.
        __m128i m_quad;
    };

    __forceinline void setKey(hkUint32 key)
    {
        m_key = static_cast<hkUint16>(key & 0xffff);
        m_key1 = static_cast<hkUint16>(key >> 16);
    }

    void setExtents(const hkAabb16* aabbsIn, int numAabbsIn);
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        __forceinline bool operator()(const T& a, const T& b) const { return a.m_min[0] < b.m_min[0]; }
    };

    template <typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template <typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)
    {
        if (iSize > 1)
        {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    __forceinline void quickSort(T* pArr, int iSize)
    {
        quickSort(pArr, iSize, less<T>());
    }
}

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const void* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    unsigned short m_materialId;
    unsigned char m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    unsigned short m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    unsigned int m_motionToBodyRotation;
    unsigned __int64 m_userData;
};

template <typename KeyType, typename ValueType, typename AabbType>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        AabbType m_volume;
        unsigned int m_leafArrayIdx;
        unsigned int m_leafFlg;
        int m_totalNumberOfLeafs;

        __forceinline void setLeafData(unsigned int idx)
        {
            m_leafArrayIdx = idx;
            m_leafFlg = INVALID_IDX;
        }
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        AabbType m_aabbs[31];

        __forceinline void clear()
        {
            m_numAabbs = 0;
            m_age = 0;
        }

        __forceinline void addFooter()
        {
            AabbType* f0 = &m_aabbs[m_numAabbs];
            f0->m_min[0] = 0xFFFF;
            f0->m_min[1] = 0x7FFF;
            f0->m_min[2] = 0x7FFF;
            f0->m_max[1] = 0;
            f0->m_max[2] = 0;
            f0->m_max[0] = 0;

            AabbType* f1 = &m_aabbs[m_numAabbs + 1];
            f1->m_min[0] = 0xFFFF;
            f1->m_min[1] = 0x7FFF;
            f1->m_min[2] = 0x7FFF;
            f1->m_max[1] = 0;
            f1->m_max[2] = 0;
            f1->m_max[0] = 0;
        }
    };

    struct NodeManager
    {
        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    __forceinline Node* getNode(unsigned int idx)
    {
        return &m_nodeManager.m_nodes[static_cast<int>(idx)];
    }

    __forceinline unsigned int allocateLeafDataIdx()
    {
        m_numLeaves++;
        if (m_freeLeafDataIdx.getSize() != 0)
        {
            unsigned int idx = m_freeLeafDataIdx.back();
            m_freeLeafDataIdx.popBack();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
        else
        {
            unsigned int idx = static_cast<unsigned int>(m_leafDatas.getSize());
            m_leafDatas.expandOne();
            m_leafDatas[static_cast<int>(idx)].clear();
            return idx;
        }
    }

    static __forceinline void calcLeafAabb(Node* node, const LeafData* leafData)
    {
        node->m_volume.setExtents(leafData->m_aabbs, leafData->m_numAabbs);
    }

    static __forceinline void quickSortAabbs(AabbType* aabbs, int numAabbs)
    {
        hkAlgorithm::quickSort(aabbs, numAabbs);
    }

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

class hknpHybridBroadPhaseUtils
{
public:
    static __forceinline void setTreeLeafIdx(hknpBody& body, unsigned int nodeIdx)
    {
        body.m_broadPhaseId = (body.m_broadPhaseId & 0xE0000000) | nodeIdx;
    }

    static void buildLeaf(
        hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
        unsigned int nodeIdx,
        hknpBody* bodies,
        hknpBodyId* ids,
        int numObjects);
};

// Populates a hybrid AABB tree leaf node from a batch of physics bodies, computes its bounds,
// writes the two sentinel footers, and sorts the leaf's AABBs along the X axis.
// src: PC_PDB_2019 0x1417939a0
void hknpHybridBroadPhaseUtils::buildLeaf(
    hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    unsigned int nodeIdx,
    hknpBody* bodies,
    hknpBodyId* ids,
    int numObjects)
{
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;
    Tree::Node* node = tree->getNode(nodeIdx);
    unsigned int thisLeafIdx = tree->allocateLeafDataIdx();
    node->setLeafData(thisLeafIdx);

    // Q14: __restrict (HK_RESTRICT) allows the body AABB load to interleave with the broadPhaseId update.
    Tree::LeafData* __restrict leafData = &tree->m_leafDatas[static_cast<int>(thisLeafIdx)];
    leafData->m_numAabbs = numObjects;
    for (int i = 0; i < leafData->m_numAabbs; i++)
    {
        hknpBodyId idx = ids[i];
        hknpBody& body = bodies[idx.value()];
        leafData->m_aabbs[i] = body.m_aabb;
        leafData->m_aabbs[i].setKey(idx.value());
        setTreeLeafIdx(body, nodeIdx);
    }

    Tree::calcLeafAabb(node, leafData);
    leafData->addFooter();
    Tree::quickSortAabbs(leafData->m_aabbs, leafData->m_numAabbs);
}
}   // namespace f4m_1417939a0
