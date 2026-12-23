// src/f4staging/f4blk_141790000_1_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141791240
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141791240 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hknpThreadContext;

struct hknpBodyIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    explicit __forceinline hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(static_cast<int>(v)) {}
    explicit __forceinline hknpBodyId(int v) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(v) {}
};

struct __declspec(align(16)) hkAabb16
{
    void setExtents(const hkAabb16*, int);
    void setExtentsOfCenters(const hkAabb16*, int);

    __forceinline void set(const hkAabb16& other)
    {
        *this = other;
    }

    __forceinline void setEmpty()
    {
        m_min[0] = m_min[1] = m_min[2] = 0xffff;
        m_max[0] = m_max[1] = m_max[2] = 0;
        m_key = 0;
        m_key1 = 0;
    }

    __forceinline void getKey(unsigned int& keyOut) const
    {
        keyOut = (static_cast<unsigned int>(m_key1) << 16) | static_cast<unsigned int>(m_key);
    }

    __forceinline void setKey(unsigned int key)
    {
        m_key = static_cast<unsigned short>(key);
        m_key1 = static_cast<unsigned short>(key >> 16);
    }

    __forceinline void getExtent(unsigned int e[3]) const
    {
        e[0] = m_max[0] - m_min[0];
        e[1] = m_max[1] - m_min[1];
        e[2] = m_max[2] - m_min[2];
    }

    __forceinline void getCenter2(unsigned int c[3]) const
    {
        c[0] = m_max[0] + m_min[0];
        c[1] = m_max[1] + m_min[1];
        c[2] = m_max[2] + m_min[2];
    }

    __forceinline void includeAabb(const hkAabb16& in)
    {
        m_max[0] = hkMath::max2(m_max[0], in.m_max[0]);
        m_max[1] = hkMath::max2(m_max[1], in.m_max[1]);
        m_max[2] = hkMath::max2(m_max[2], in.m_max[2]);
        m_min[0] = hkMath::min2(m_min[0], in.m_min[0]);
        m_min[1] = hkMath::min2(m_min[1], in.m_min[1]);
        m_min[2] = hkMath::min2(m_min[2], in.m_min[2]);
    }

    __forceinline void includePoint(unsigned int c[3])
    {
        m_max[0] = hkMath::max2(m_max[0], static_cast<unsigned short>(c[0]));
        m_max[1] = hkMath::max2(m_max[1], static_cast<unsigned short>(c[1]));
        m_max[2] = hkMath::max2(m_max[2], static_cast<unsigned short>(c[2]));
        m_min[0] = hkMath::min2(m_min[0], static_cast<unsigned short>(c[0]));
        m_min[1] = hkMath::min2(m_min[1], static_cast<unsigned short>(c[1]));
        m_min[2] = hkMath::min2(m_min[2], static_cast<unsigned short>(c[2]));
    }

    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

class __declspec(align(16)) hknpBody
{
public:
    hkTransformf m_transform;
    unsigned int m_flags;
    unsigned int m_collisionFilterInfo;
    const class hknpShape* m_shape;
    hkAabb16 m_aabb;
    unsigned char m_remainingBodyState[48];
};

namespace hkRadixSort
{
    struct SortData32
    {
        unsigned int m_key;
        int m_data;
    };
}

class Less
{
public:
    bool operator()(const hkRadixSort::SortData32& a, const hkRadixSort::SortData32& b) const
    {
        return a.m_key < b.m_key;
    }
};

namespace hkAlgorithm
{
    template <class T>
    __forceinline void swap(T& a, T& b)
    {
        T t = a;
        a = b;
        b = t;
    }
    template <class T> void insertionSort(T* data, int size);
    template <class T, class Compare> void quickSortRecursive(T* data, int first, int last, Compare less);

    template <class T, class Compare>
    __forceinline void quickSort(T* data, int size, Compare less)
    {
        if (size > 1)
            quickSortRecursive(data, 0, size - 1, less);
    }
}

template <class Index, class Key, class Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            Index m_childIdx[2];
        };

        struct NodeLeafType
        {
            Index m_leafArrayIdx;
            Index m_leafFlg;
        };

        __forceinline bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }
        __forceinline Index getChildIdx(int idx) const { return m_nodeData.m_childIdx[idx]; }
        __forceinline void setChild(int idx, Index childIdx) { m_nodeData.m_childIdx[idx] = childIdx; }

        Aabb m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
    };

    struct LeafData
    {
        __forceinline void incrementAge() { ++m_age; }
        __forceinline void calcLeafAabb(Aabb& aabbOut) const { aabbOut.setExtents(m_aabbs, m_numAabbs); }

        int m_numAabbs;
        unsigned int m_age;
        Aabb m_aabbs[31];
    };

    class NodeManager
    {
    public:
        void reserve(Index count);
        void removeAt(Index index);
        Node* newNode(Index& newNodeIdx);
        __forceinline Node* getNode(Index index) { return &m_nodes[index]; }

        hkArray<Node> m_nodes;
        hkArray<Index> m_freeList;
    };

    __forceinline Node* getNode(Index index) { return m_nodeManager.getNode(index); }
    __forceinline Node* getChild(const Node* node, int childIdx) { return m_nodeManager.getNode(node->m_nodeData.m_childIdx[childIdx]); }
    __forceinline Node* getRootNodeNonZero() { return m_nodeManager.getNode(m_rootNodeIdx); }

    __forceinline void deallocateLeafDataIdx(Index index)
    {
        m_freeLeafDataIdx.pushBack(index);
        --m_numLeaves;
    }

    static void collectNodes(Index root, const hknpHybridAabbTree* tree,
                             hkArray<Index>* internals, hkArray<Index>* leaves);
    int fixupVolume(Node* root);

    NodeManager m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<LeafData> m_leafDatas;
    hkArray<Index> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> HybridTree;

template <class Index, class Key, class Aabb>
class TraverseHelper
{
public:
    typedef hknpHybridAabbTree<Index, Key, Aabb> Tree;
    typedef typename Tree::Node Node;

    struct LevelData
    {
        int m_startIdx;
        int m_numLeft;
        int m_numRight;
        int m_lIdx;
        int m_rIdx;
    };

    TraverseHelper(int numLeaves, Node* root, const Tree* tree);
    ~TraverseHelper();

    __forceinline int getLeftStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx; }
    __forceinline int getRightStartIdx(int idx) const { return m_treeStructure[idx].m_startIdx + m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumLeft(int idx) const { return m_treeStructure[idx].m_numLeft; }
    __forceinline int getNumRight(int idx) const { return m_treeStructure[idx].m_numRight; }

    hkInplaceArray<LevelData, 32, hkContainerTempAllocator> m_treeStructure;
    hkInplaceArray<const Node*, 128, hkContainerTempAllocator> m_leaves;
    const Tree* m_tree;
};

class UpdateHelper
{
public:
    __forceinline UpdateHelper(int numLeaves, int freeListSize,
                               const hkArrayBase<const HybridTree::Node*>& leaves)
    {
        m_idxMap.setSize(freeListSize);
        m_leafSpace.setSize(numLeaves);
        m_leafOpened.setSize(numLeaves);

        for (int i = 0; i < leaves.getSize(); ++i)
            m_idxMap[leaves[i]->m_leafData.m_leafArrayIdx] = i;
        for (int i = 0; i < numLeaves; ++i)
            m_leafOpened[i] = 0;
    }

    ~UpdateHelper();

    __forceinline hkAabb16& getAabb(unsigned int leafIdx) { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline const hkAabb16& getAabb(unsigned int leafIdx) const { return m_leafSpace[m_idxMap[leafIdx]]; }
    __forceinline char& getLeafOpened(unsigned int leafIdx) { return m_leafOpened[m_idxMap[leafIdx]]; }
    __forceinline char getLeafOpened(unsigned int leafIdx) const { return m_leafOpened[m_idxMap[leafIdx]]; }

    hkInplaceArray<int, 128, hkContainerTempAllocator> m_idxMap;
    hkInplaceArray<char, 1024, hkContainerTempAllocator> m_leafOpened;
    hkInplaceArrayAligned16<hkAabb16, 64, hkContainerHeapAllocator> m_leafSpace;
};

template <class T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline explicit hkLocalArray(int capacity) : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        m_localMemory = this->m_data;
        this->m_capacityAndFlags = capacity | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (!wasReallocated())
            this->clear();
        hkDeallocateStack(m_localMemory, m_initialCapacity);
    }

private:
    T* m_localMemory;
    int m_initialCapacity;
};

template <class T>
class hkFixedArray
{
public:
    __forceinline hkFixedArray() {}
    __forceinline hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}
    __forceinline T& operator[](int i) { return m_data[i]; }
    __forceinline const T& operator[](int i) const { return m_data[i]; }
    __forceinline T* begin() { return m_data; }
    __forceinline const T* begin() const { return m_data; }
    __forceinline int getSize() const { return m_size; }

protected:
    hkPadSpu<T*> m_data;
    hkPadSpu<int> m_size;
};

template <class T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    __forceinline hkLocalBuffer(int capacity, const char* what = "")
    {
        this->m_data = hkAllocateStack<T>(capacity, what);
        this->m_size = capacity;
    }

    __forceinline ~hkLocalBuffer()
    {
        hkDeallocateStack(this->m_data.val(), this->m_size.val());
    }
};

struct KeyCenter2
{
    hknpBodyId m_key;
    unsigned int m_center2[3];
};

struct UpdateWorkStruct
{
    unsigned int m_nodeIdx;
    int m_bufferStartIdx;
    int m_numValidEntries;
    int m_bufferSize;
    int m_writeIdxBufferIdx;
    int m_tHelperIdx;
};

struct BuildWorkStruct
{
    unsigned int m_nodeIdx;
    KeyCenter2* m_singleBodyInfos;
    int m_numSingleBodies;
    int m_bufferSize;
};

class hknpHybridBroadPhaseUtils
{
public:
    static void update(hknpThreadContext* threadContext, HybridTree* tree, hknpBody* bodies,
                       hkAabb16* previousAabbsCurrentlyUnused, bool staticBodies, int numLeavesToUpdate);
    static void buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                              hknpBody* bodies, hknpBodyId* ids, int numObjects);
    static void buildLeaf(HybridTree* tree, unsigned int node, hknpBody* bodies, hknpBodyId* ids, int size);
};

static_assert(sizeof(hknpBody) == 144 && offsetof(hknpBody, m_aabb) == 0x50, "hknpBody layout");
static_assert(sizeof(HybridTree::Node) == 32 && sizeof(HybridTree::LeafData) == 512, "tree record layout");
static_assert(offsetof(HybridTree, m_rootNodeIdx) == 0x20 && offsetof(HybridTree, m_numObjPerLeaf) == 0x50, "tree layout");
static_assert(offsetof(UpdateHelper, m_leafSpace) == 0x620, "update helper layout");
static_assert(sizeof(hkLocalBuffer<KeyCenter2>) == 16, "hkLocalBuffer size");
static_assert(sizeof(hknpBodyId) == 4, "hknpBodyId size");

static __forceinline void includeCentersToAabb(KeyCenter2* idxStart, int numIdx, hkAabb16& aabbInOut)
{
    for (int i = 0; i < numIdx; ++i)
    {
        unsigned int center[3];
        center[0] = idxStart[i].m_center2[0] >> 1;
        center[1] = idxStart[i].m_center2[1] >> 1;
        center[2] = idxStart[i].m_center2[2] >> 1;
        aabbInOut.includePoint(center);
    }
}

static __forceinline int getMajorAxis(const unsigned int extent[3])
{
    int majorAxis = extent[0] < extent[1] ? 1 : 0;
    if (extent[majorAxis] < extent[2])
        majorAxis = 2;
    return majorAxis;
}

static __forceinline void buildLeafIncremental(HybridTree::Node* node, HybridTree::LeafData& leaf, hknpBody*)
{
    leaf.calcLeafAabb(node->m_volume);
    hkAlgorithm::insertionSort(leaf.m_aabbs, leaf.m_numAabbs);
}

static __forceinline void recomputeLeafCSpaces(HybridTree* tree, const HybridTree::Node* leaf,
                                               UpdateHelper& uHelper, const HybridTree::LeafData* leafDatas)
{
    const unsigned int leafIdx = leaf->m_leafData.m_leafArrayIdx;
    const HybridTree::LeafData& thisLeaf = leafDatas[leafIdx];
    if (thisLeaf.m_numAabbs != 0) {
        hkAabb16& aabb = uHelper.getAabb(leafIdx);
        aabb.setExtentsOfCenters(thisLeaf.m_aabbs, thisLeaf.m_numAabbs);
        aabb.m_key = 0;
    } else {
        char& isOpened = uHelper.getLeafOpened(leafIdx);
        tree->deallocateLeafDataIdx(leafIdx);
        isOpened = 1;
    }
}

static __forceinline void fillKeysWithLeafData(const HybridTree::LeafData& leafData, KeyCenter2* idxStartBufferOut)
{
    for (int i = 0; i < leafData.m_numAabbs; ++i) {
        unsigned int key;
        leafData.m_aabbs[i].getKey(key);
        idxStartBufferOut->m_key = hknpBodyId(key);
        leafData.m_aabbs[i].getCenter2(idxStartBufferOut->m_center2);
        idxStartBufferOut++;
    }
}

// src: PC_PDB_2019 0x141791240
void hknpHybridBroadPhaseUtils::update(hknpThreadContext*, HybridTree* tree, hknpBody* bodies,
                                      hkAabb16*, bool staticBodies, const int numLeavesToUpdate)
{
    if (tree->m_rootNodeIdx == 0x7fffffff || tree->m_numObjects == 0)
        return;

    tree->m_nodeManager.reserve(4 * tree->m_numLeaves);
    TraverseHelper<unsigned int, unsigned int, hkAabb16> tHelper(tree->m_numLeaves, tree->getRootNodeNonZero(), tree);
    const hkInplaceArray<const HybridTree::Node*, 128, hkContainerTempAllocator>& leaves = tHelper.m_leaves;
    unsigned int maxLeafIdx = 0;
    for (int i = 0; i < leaves.getSize(); ++i)
        maxLeafIdx = hkMath::max2(maxLeafIdx, leaves[i]->m_leafData.m_leafArrayIdx);
    const int numLeaves = tree->m_numLeaves;
    UpdateHelper uHelper(numLeaves, maxLeafIdx + 1, leaves);

    if (!staticBodies) {
        for (int i = 0; i < tree->m_numLeaves; ++i) {
            HybridTree::LeafData* __restrict leaf = &tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            const int numAabbs = leaf->m_numAabbs;
            int j = 0;
            for (; j < (numAabbs & ~1); j += 2) {
                unsigned int idx0, idx1;
                leaf->m_aabbs[j].getKey(idx0);
                leaf->m_aabbs[j + 1].getKey(idx1);
                leaf->m_aabbs[j].set(bodies[idx0].m_aabb);
                leaf->m_aabbs[j + 1].set(bodies[idx1].m_aabb);
                leaf->m_aabbs[j].setKey(idx0);
                leaf->m_aabbs[j + 1].setKey(idx1);
            }
            for (; j < numAabbs; ++j) {
                unsigned int idx;
                leaf->m_aabbs[j].getKey(idx);
                leaf->m_aabbs[j].set(bodies[idx].m_aabb);
                leaf->m_aabbs[j].setKey(idx);
            }
        }
    }

    if (tree->m_numLeaves > numLeavesToUpdate) {
        hkLocalArray<hkRadixSort::SortData32> sortDatas(leaves.getSize());
        sortDatas.setSize(leaves.getSize());
        for (int i = 0; i < leaves.getSize(); ++i) {
            HybridTree::LeafData& leafData = tree->m_leafDatas[leaves[i]->m_leafData.m_leafArrayIdx];
            sortDatas[i].m_key = leafData.m_age;
            sortDatas[i].m_data = i;
            leafData.incrementAge();
        }
        hkAlgorithm::quickSort(sortDatas.begin(), sortDatas.getSize(), Less());
        for (int i = leaves.getSize() - numLeavesToUpdate; i < leaves.getSize(); ++i)
            tree->m_leafDatas[leaves[sortDatas[i].m_data]->m_leafData.m_leafArrayIdx].m_age = 0;
    }

    for (int i = 0; i < leaves.getSize(); ++i) {
        const HybridTree::Node* leaf = leaves[i];
        HybridTree::LeafData& leafData = tree->m_leafDatas[leaf->m_leafData.m_leafArrayIdx];
        recomputeLeafCSpaces(tree, leaf, uHelper, tree->m_leafDatas.begin());
        if (!staticBodies && leafData.m_age != 0)
            buildLeafIncremental(const_cast<HybridTree::Node*>(leaf), leafData, bodies);
    }

    hkArray<BuildWorkStruct, hkContainerTempAllocator> buildWorks;
    buildWorks.reserve(tree->m_numLeaves);
    hkLocalBuffer<KeyCenter2> singleBodyBuffer[2] = {
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects),
        hkLocalBuffer<KeyCenter2>(tree->m_numObjects)
    };
    hkInplaceArray<UpdateWorkStruct, 64, hkContainerTempAllocator> stack;
    {
        UpdateWorkStruct* rootWork = stack.expandByUnchecked(1);
        rootWork->m_nodeIdx = tree->m_rootNodeIdx;
        rootWork->m_bufferStartIdx = 0;
        rootWork->m_numValidEntries = 0;
        rootWork->m_bufferSize = tree->m_numObjects;
        rootWork->m_writeIdxBufferIdx = 0;
        rootWork->m_tHelperIdx = 0;
    }
    hkInplaceArray<unsigned int, 64, hkContainerTempAllocator> toDeleteRootNodes;

    do {
        UpdateWorkStruct thisWork = stack.back();
        stack.popBack();
        const int readBufferIdx = thisWork.m_writeIdxBufferIdx ^ 1;
        HybridTree::Node* const thisWorkNode = tree->getNode(thisWork.m_nodeIdx);
        if (thisWorkNode->isLeaf() || thisWork.m_bufferSize <= tree->m_numObjPerLeaf) {
            BuildWorkStruct& bWork = buildWorks.expandOne();
            bWork.m_nodeIdx = thisWork.m_nodeIdx;
            bWork.m_singleBodyInfos = &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx];
            bWork.m_numSingleBodies = thisWork.m_numValidEntries;
            bWork.m_bufferSize = thisWork.m_bufferSize;
            continue;
        }

        int numObjInChildTrees[2] = { 0, 0 };
        int numOpenedInChild[2] = { 0, 0 };
        const HybridTree::Node* const* childLeaves[2] = {
            &leaves[tHelper.getLeftStartIdx(thisWork.m_tHelperIdx)],
            &leaves[tHelper.getRightStartIdx(thisWork.m_tHelperIdx)]
        };
        const int numLeavesArr[2] = {
            tHelper.getNumLeft(thisWork.m_tHelperIdx),
            tHelper.getNumRight(thisWork.m_tHelperIdx)
        };
        hkAabb16 childCenterSpaces[2];
        childCenterSpaces[0].setEmpty();
        for (int i = 0; i < numLeavesArr[0]; ++i) {
            const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[0] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[0].includeAabb(uHelper.getAabb(leafIdx));
            }
        }
        childCenterSpaces[1].setEmpty();
        for (int i = 0; i < numLeavesArr[1]; ++i) {
            const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
            if (!uHelper.getLeafOpened(leafIdx)) {
                numObjInChildTrees[1] += tree->m_leafDatas[leafIdx].m_numAabbs;
                childCenterSpaces[1].includeAabb(uHelper.getAabb(leafIdx));
            }
        }

        hkAabb16 centerSpace = childCenterSpaces[0];
        centerSpace.includeAabb(childCenterSpaces[1]);
        includeCentersToAabb(&singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx], thisWork.m_numValidEntries, centerSpace);

        unsigned int extent[3];
        centerSpace.getExtent(extent);
        const int majorAxis = getMajorAxis(extent);
        const unsigned int centerR = (centerSpace.m_max[majorAxis] >> 1) + (centerSpace.m_min[majorAxis] >> 1);
        const unsigned int centerMod = extent[majorAxis] >> 4;
        const unsigned int centerRPlus = centerR + (extent[majorAxis] >> 4);

        if (childCenterSpaces[0].m_max[majorAxis] > centerRPlus) {
            for (int i = 0; i < numLeavesArr[0]; ++i) {
                const unsigned int leafIdx = childLeaves[0][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_max[majorAxis] > centerRPlus) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[0] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                }
            }
        }
        if (childCenterSpaces[1].m_min[majorAxis] < centerR - centerMod) {
            for (int i = 0; i < numLeavesArr[1]; ++i) {
                const unsigned int leafIdx = childLeaves[1][i]->m_leafData.m_leafArrayIdx;
                char& isOpened = uHelper.getLeafOpened(leafIdx);
                if (tree->m_leafDatas[leafIdx].m_age != 0)
                    continue;
                if (isOpened)
                    continue;
                if (uHelper.getAabb(leafIdx).m_min[majorAxis] < centerR - centerMod) {
                    const HybridTree::LeafData& leafData = tree->m_leafDatas[leafIdx];
                    fillKeysWithLeafData(leafData, &singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_numValidEntries]);
                    numOpenedInChild[1] += leafData.m_numAabbs;
                    thisWork.m_numValidEntries += leafData.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                    isOpened = 1;
                    numObjInChildTrees[1] -= leafData.m_numAabbs;
                }
            }
        }

        KeyCenter2* const starts[2] = {
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx],
            &singleBodyBuffer[thisWork.m_writeIdxBufferIdx][thisWork.m_bufferStartIdx + thisWork.m_bufferSize - numObjInChildTrees[1] - 1]
        };
        KeyCenter2* leftEntry = starts[0];
        KeyCenter2* rightEntry = starts[1];
        const unsigned int centerR2 = centerR + centerR;
        for (int i = 0; i < thisWork.m_numValidEntries; ++i) {
            const KeyCenter2 thisData = singleBodyBuffer[readBufferIdx][thisWork.m_bufferStartIdx + i];
            if (thisData.m_center2[majorAxis] <= centerR2) {
                *leftEntry = thisData;
                leftEntry++;
            } else {
                *rightEntry = thisData;
                rightEntry--;
            }
        }

        const int rightStartIdx = thisWork.m_bufferStartIdx + static_cast<int>(rightEntry - starts[0]) + 1;
        UpdateWorkStruct childWorks[2];
        childWorks[0].m_bufferStartIdx = thisWork.m_bufferStartIdx;
        childWorks[0].m_numValidEntries = static_cast<int>(leftEntry - starts[0]);
        childWorks[0].m_bufferSize = rightStartIdx - thisWork.m_bufferStartIdx;
        childWorks[0].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[0].m_nodeIdx = thisWorkNode->getChildIdx(0);
        childWorks[0].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_lIdx;

        childWorks[1].m_bufferStartIdx = rightStartIdx;
        childWorks[1].m_numValidEntries = static_cast<int>(starts[1] - rightEntry);
        childWorks[1].m_bufferSize = thisWork.m_bufferSize - childWorks[0].m_bufferSize;
        childWorks[1].m_writeIdxBufferIdx = readBufferIdx;
        childWorks[1].m_nodeIdx = thisWorkNode->getChildIdx(1);
        childWorks[1].m_tHelperIdx = tHelper.m_treeStructure[thisWork.m_tHelperIdx].m_rIdx;

        const unsigned int childIdx[2] = {
            thisWorkNode->getChildIdx(0),
            thisWorkNode->getChildIdx(1)
        };
        HybridTree::Node* childNode[2] = {
            tree->getChild(thisWorkNode, 0),
            tree->getChild(thisWorkNode, 1)
        };

        if (childWorks[0].m_bufferSize == 0) {
            *thisWorkNode = *childNode[1];
            childWorks[1].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[1]);
            toDeleteRootNodes.pushBack(childIdx[0]);
        }
        if (childWorks[1].m_bufferSize == 0) {
            *thisWorkNode = *childNode[0];
            childWorks[0].m_nodeIdx = thisWork.m_nodeIdx;
            tree->m_nodeManager.removeAt(childIdx[0]);
            toDeleteRootNodes.pushBack(childIdx[1]);
        }
        if (childWorks[0].m_bufferSize != 0)
            stack.pushBack(childWorks[0]);
        if (childWorks[1].m_bufferSize != 0)
            stack.pushBack(childWorks[1]);
    } while (stack.getSize() != 0);

    for (int i = 0; i < toDeleteRootNodes.getSize(); ++i) {
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        hkLocalArray<unsigned int> leaves(tree->m_numLeaves);
        HybridTree::collectNodes(toDeleteRootNodes[i], tree, &internals, &leaves);
        for (int il = 0; il < leaves.getSize(); ++il)
            tree->m_nodeManager.removeAt(leaves[il]);
        for (int il = 0; il < internals.getSize(); ++il)
            tree->m_nodeManager.removeAt(internals[il]);
    }

    while (buildWorks.getSize() != 0) {
        BuildWorkStruct buildWork = buildWorks.back();
        buildWorks.popBack();
        HybridTree::Node* const buildWorkNode = tree->getNode(buildWork.m_nodeIdx);
        if (buildWork.m_numSingleBodies == 0 && buildWorkNode->isLeaf()) {
            HybridTree::LeafData& thisLeaf = tree->m_leafDatas[buildWorkNode->m_leafData.m_leafArrayIdx];
            if (!staticBodies && thisLeaf.m_age == 0)
                buildLeafIncremental(buildWorkNode, thisLeaf, bodies);
            continue;
        }

        const bool haveToBuild = buildWork.m_bufferSize > tree->m_numObjPerLeaf;
        hkAabb16 localRootCenterSpace;
        localRootCenterSpace.setEmpty();
        if (haveToBuild)
            includeCentersToAabb(buildWork.m_singleBodyInfos, buildWork.m_numSingleBodies, localRootCenterSpace);

        hkLocalArray<unsigned int> leaves(tree->m_numLeaves + 1);
        hkLocalArray<unsigned int> internals(tree->m_numLeaves);
        if (buildWorkNode->isLeaf())
            leaves.pushBackUnchecked(buildWork.m_nodeIdx);

        hkArray<hknpBodyId, hkContainerTempAllocator> thisIdxBuffer(buildWork.m_numSingleBodies);
        thisIdxBuffer.reserve(buildWork.m_bufferSize);
        for (int i = 0; i < buildWork.m_numSingleBodies; ++i)
            thisIdxBuffer[i] = buildWork.m_singleBodyInfos[i].m_key;

        for (int child = 0; child < 2; ++child) {
            if (!buildWorkNode->isLeaf())
                HybridTree::collectNodes(buildWorkNode->m_nodeData.m_childIdx[child], tree, &internals, &leaves);
            for (int ileaf = 0; ileaf < leaves.getSize(); ++ileaf) {
                const unsigned int leafIdx = tree->getNode(leaves[ileaf])->m_leafData.m_leafArrayIdx;
                if (!uHelper.getLeafOpened(leafIdx)) {
                    if (haveToBuild)
                        localRootCenterSpace.includeAabb(uHelper.getAabb(leafIdx));
                    const HybridTree::LeafData& thisLeaf = tree->m_leafDatas[leafIdx];
                    for (int ie = 0; ie < thisLeaf.m_numAabbs; ++ie) {
                        unsigned int key;
                        thisLeaf.m_aabbs[ie].getKey(key);
                        const hknpBodyId bid(key);
                        thisIdxBuffer.pushBackUnchecked(bid);
                    }
                    buildWork.m_numSingleBodies += thisLeaf.m_numAabbs;
                    tree->deallocateLeafDataIdx(leafIdx);
                }
                if (buildWork.m_nodeIdx != leaves[ileaf])
                    tree->m_nodeManager.removeAt(leaves[ileaf]);
            }
            for (int iInt = 0; iInt < internals.getSize(); ++iInt)
                tree->m_nodeManager.removeAt(internals[iInt]);
            leaves.clear();
            internals.clear();
        }

        if (haveToBuild)
            buildInternal(tree, buildWork.m_nodeIdx, localRootCenterSpace, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
        else
            buildLeaf(tree, buildWork.m_nodeIdx, bodies, thisIdxBuffer.begin(), buildWork.m_numSingleBodies);
    }

    tree->fixupVolume(tree->getRootNodeNonZero());
}

struct OptimizeStruct
{
    hkAabb16 m_centerSpace;
    int m_leafStartIdx;
    int m_numLeaves;
    unsigned int m_internalNodeIdx;
    int m_childIdx;
};

static __forceinline void setEmpty(unsigned int max[3], unsigned int min[3])
{
    max[0] = max[1] = max[2] = 0;
    min[0] = min[1] = min[2] = 0xffffffff;
}

static __forceinline void includePoint(unsigned int max[3], unsigned int min[3], unsigned int p[3])
{
    max[0] = hkMath::max2(max[0], p[0]);
    max[1] = hkMath::max2(max[1], p[1]);
    max[2] = hkMath::max2(max[2], p[2]);
    min[0] = hkMath::min2(min[0], p[0]);
    min[1] = hkMath::min2(min[1], p[1]);
    min[2] = hkMath::min2(min[2], p[2]);
}

static __forceinline void setToAabb16(unsigned int max2[3], unsigned int min2[3], hkAabb16& out)
{
    out.m_max[0] = static_cast<unsigned short>(max2[0] >> 1);
    out.m_max[1] = static_cast<unsigned short>(max2[1] >> 1);
    out.m_max[2] = static_cast<unsigned short>(max2[2] >> 1);
    out.m_min[0] = static_cast<unsigned short>(min2[0] >> 1);
    out.m_min[1] = static_cast<unsigned short>(min2[1] >> 1);
    out.m_min[2] = static_cast<unsigned short>(min2[2] >> 1);
}

static __forceinline void splitInto2(HybridTree* tree, const hkAabb16& centerSpace, hknpBody* bodies, hknpBodyId* ids,
                                     int leafStartIdx, int numLeaves, hkAabb16& leftCSpace, hkAabb16& rightCSpace,
                                     int& numChildrenLeft, int& numChildrenRight)
{
    (void)tree;
    unsigned int leftMax[3], leftMin[3];
    unsigned int rightMax[3], rightMin[3];
    setEmpty(leftMax, leftMin);
    setEmpty(rightMax, rightMin);

    unsigned int extentV[3];
    centerSpace.getExtent(extentV);
    const int majorAxis = getMajorAxis(extentV);
    const unsigned int center2 = centerSpace.m_min[majorAxis] + centerSpace.m_max[majorAxis];

    int l;
    if (extentV[majorAxis] > 1)
    {
        l = leafStartIdx;
        int r = leafStartIdx + numLeaves - 1;
        do
        {
            unsigned int centerL[3];
            while (l < r)
            {
                const int bodyIdx = static_cast<int>(ids[l].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerL);
                if (centerL[majorAxis] > center2)
                    break;
                l++;
                includePoint(leftMax, leftMin, centerL);
            }
            unsigned int centerR[3];
            while (r > l)
            {
                const int bodyIdx = static_cast<int>(ids[r].value());
                bodies[bodyIdx].m_aabb.getCenter2(centerR);
                if (centerR[majorAxis] <= center2)
                    break;
                r--;
                includePoint(rightMax, rightMin, centerR);
            }
            if (l < r)
            {
                hkAlgorithm::swap(ids[l], ids[r]);
                includePoint(leftMax, leftMin, centerR);
                includePoint(rightMax, rightMin, centerL);
                l++;
                r--;
            }
            else
            {
                break;
            }
        }
        while (l <= r);
        setToAabb16(leftMax, leftMin, leftCSpace);
        setToAabb16(rightMax, rightMin, rightCSpace);
    }
    else
    {
        leftCSpace = centerSpace;
        rightCSpace = centerSpace;
        l = leafStartIdx + (numLeaves >> 1);
    }

    numChildrenLeft = l - leafStartIdx;
    numChildrenRight = numLeaves - numChildrenLeft;
}

// @f4-second-body 0x141793100
void hknpHybridBroadPhaseUtils::buildInternal(HybridTree* tree, unsigned int rootIdx, hkAabb16& rootSpace,
                                              hknpBody* bodies, hknpBodyId* ids, int numObjects)
{
    hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> leafStack;
    {
        hkInplaceArrayAligned16<OptimizeStruct, 64, hkContainerTempAllocator> stack;
        OptimizeStruct* init = stack.expandByUnchecked(1);
        init->m_leafStartIdx = 0;
        init->m_numLeaves = numObjects;
        init->m_centerSpace = rootSpace;
        init->m_internalNodeIdx = rootIdx;

        while (!stack.isEmpty())
        {
            OptimizeStruct os = stack.back();
            stack.popBack();

            if (os.m_numLeaves < tree->m_numObjPerLeaf)
            {
                leafStack.pushBack(os);
                continue;
            }

            OptimizeStruct childOs[2];
            hkAabb16 childCSpace[2];
            int numChildren[2];
            splitInto2(tree, os.m_centerSpace, bodies, ids, os.m_leafStartIdx, os.m_numLeaves,
                       childCSpace[0], childCSpace[1], numChildren[0], numChildren[1]);

            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[0].m_internalNodeIdx = childIdx;
                childOs[0].m_numLeaves = numChildren[0];
                childOs[0].m_leafStartIdx = os.m_leafStartIdx;
                childOs[0].m_centerSpace = childCSpace[0];
                tree->getNode(os.m_internalNodeIdx)->setChild(0, childIdx);
            }
            {
                unsigned int childIdx;
                tree->m_nodeManager.newNode(childIdx);
                childOs[1].m_internalNodeIdx = childIdx;
                childOs[1].m_leafStartIdx = os.m_leafStartIdx + numChildren[0];
                childOs[1].m_numLeaves = numChildren[1];
                childOs[1].m_centerSpace = childCSpace[1];
                tree->getNode(os.m_internalNodeIdx)->setChild(1, childIdx);
            }

            if (childOs[1].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[1]);
            else
                stack.pushBack(childOs[1]);

            if (childOs[0].m_numLeaves < tree->m_numObjPerLeaf)
                leafStack.pushBack(childOs[0]);
            else
                stack.pushBack(childOs[0]);
        }
    }

    for (int i = 0; i < leafStack.getSize(); ++i)
    {
        const OptimizeStruct& os = leafStack[i];
        buildLeaf(tree, os.m_internalNodeIdx, bodies, ids + os.m_leafStartIdx, os.m_numLeaves);
    }
}
}   // namespace f4m_141791240
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
