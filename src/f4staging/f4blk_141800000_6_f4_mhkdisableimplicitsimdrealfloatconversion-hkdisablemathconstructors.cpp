// src/f4staging/f4blk_141800000_6_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141806c90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_141806c90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// The dynamic AABB tree organizes the input bounds. The sorted tree selects
// the cluster with the most leaves for the next split.
// Layouts follow the debug records. Out-of-line members are declared only.
// Q14: Inline the tree walk and node allocation helpers under the Havok unit flags.

namespace hkcdDynamicTree
{
struct AnisotropicMetric
{
    struct MetricData
    {
        hkVector4f m_center;
        hkVector4f m_extent;
    };
    __forceinline void metricInitialize(const hkAabb &aabb, MetricData &data) const
    {
        aabb.getCenter2(data.m_center);
        aabb.getExtents(data.m_extent);
    }
    template <typename CODEC>
    __forceinline int metricSelect(const MetricData &data, const CODEC *nodeA, const CODEC *nodeB) const
    {
        hkAabb aabbA, aabbB;
        nodeA->getAabb(aabbA);
        nodeB->getAabb(aabbB);
        hkVector4f cA, cB, eA, eB;
        aabbA.getExtents(eA);
        aabbB.getExtents(eB);
        aabbA.getCenter2(cA);
        aabbB.getCenter2(cB);
        cA.sub(data.m_center);
        cB.sub(data.m_center);
        eA.add(data.m_extent);
        eB.add(data.m_extent);
        const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
        const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
        return (costA > costB) ? 1 : 0;
    }
};
template <typename T> struct CodecRaw
{
    typedef T Handle;
    static const T INVALID_NODE_HANDLE = 0;
    hkBool32 isInternal() const
    {
        return (hkBool32)m_children[0];
    }
    bool isLeaf() const
    {
        return m_children[0] == 0;
    }
    T getParent() const
    {
        return m_parent;
    }
    void setParent(const T &p)
    {
        m_parent = p;
    }
    T getChild(int i) const
    {
        return m_children[i];
    }
    void setChild(int i, T c)
    {
        m_children[i] = c;
    }
    T getData() const
    {
        return m_children[1];
    }
    void setData(T d)
    {
        m_children[0] = 0;
        m_children[1] = d;
    }
    void getAabb(hkAabb &out) const
    {
        out = m_aabb;
    }
    void setAabb(const hkAabb &in)
    {
        m_aabb = in;
    }
    void include(const hkAabb &aabb)
    {
        m_aabb.includeAabb(aabb);
    }
    void merge(const hkAabb &a, const hkAabb &b)
    {
        m_aabb.setUnion(a, b);
    }
    hkAabb m_aabb;
    T m_parent;
    T m_children[2];
};
struct CodecRawUint : CodecRaw<hkUint32>
{
};
template <int DUMMY, typename METRIC, typename CODEC> struct DynamicStorage : METRIC
{
    typedef CODEC Codec;
    typedef typename CODEC::Handle Handle;

    struct NodeArray : public hkArray<Codec>
    {
        __forceinline NodeArray()
        {
            m_size = 0;
            m_data = 0;
            m_capacityAndFlags = hkArrayBase<Codec>::DONT_DEALLOCATE_FLAG;
        }
    };

    DynamicStorage() : m_firstFree(0)
    {
    }

    hkResult reserveNodes(int count);

    NodeArray m_nodes;
    Handle m_firstFree;

    __forceinline Handle getNextFreeNode(Handle node) const
    {
        return *reinterpret_cast<const Handle *>(&m_nodes[(int)node]);
    }
    __forceinline Handle allocateNode()
    {
        if (m_firstFree == 0)
        {
            reserveNodes(1);
        }
        const Handle index = m_firstFree;
        m_firstFree = getNextFreeNode(m_firstFree);
        return index;
    }
};

struct DynamicStorage32 : public DynamicStorage<0, AnisotropicMetric, CodecRawUint>
{
};

template <typename STORAGE> struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;
    typedef typename STORAGE::Handle Handle;
    typedef Codec Node;
    typedef Handle Index;

    Tree()
    {
        m_root = 0;
        m_path = 0;
        m_numLeaves = 0;
    }

    hkResult rebuildBranchSAH(Handle root, hkBool useSah, int maxLeavesPerBranch, int numBins);
    void compactIndices();

    Index getRoot() const
    {
        return m_root;
    }
    Codec *getNode(Handle i)
    {
        return &this->m_nodes[0] + i;
    }
    const Codec *getNode(Handle i) const
    {
        return &this->m_nodes[0] + i;
    }
    Index getIndex(const Codec *node) const
    {
        return Index(node - this->m_nodes.begin());
    }
    bool isLeaf(const Index &i) const
    {
        return getNode(i)->isLeaf();
    }
    int getNodeData(const Index &i) const
    {
        return int(getNode(i)->m_children[1]);
    }
    Index internalIndex(const Handle &parentIdx, const Handle &childIdx) const
    {
        return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
    }
    void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
    {
        getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
    }

    __forceinline void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb &leafAabb)
    {
        Codec *newParent = getNode(this->allocateNode());
        Codec *node = getNode(insertionPoint);
        if (node->isInternal())
        {
            AnisotropicMetric::MetricData data;
            this->metricInitialize(leafAabb, data);
            while (node->isInternal())
            {
                Codec *children[2] = {getNode(node->getChild(0)), getNode(node->getChild(1))};
                node->include(leafAabb);
                node = children[this->metricSelect(data, children[0], children[1])];
            }
        }
        const Handle newParentIndex = getIndex(newParent);
        if (node->getParent() != 0)
        {
            replaceChild(node->getParent(), getIndex(node), newParentIndex);
        }
        else
        {
            m_root = newParentIndex;
        }
        newParent->setParent(node->getParent());
        newParent->setChild(0, getIndex(node));
        newParent->setChild(1, leafIndex);
        node->setParent(newParentIndex);
        getNode(leafIndex)->setParent(newParentIndex);
        hkAabb aabb;
        node->getAabb(aabb);
        aabb.includeAabb(leafAabb);
        newParent->setAabb(aabb);
    }

    __forceinline Index insert(const hkAabb &aabb, int data)
    {
        const Handle leafIndex = this->allocateNode();
        Codec *leaf = getNode(leafIndex);
        leaf->setData(Handle(data));
        leaf->setAabb(aabb);
        hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        if (m_root != 0)
        {
            internalInsert(leafIndex, m_root, leafAabb);
        }
        else
        {
            m_root = leafIndex;
            getNode(leafIndex)->setParent(0);
        }
        ++m_numLeaves;
        return leafIndex;
    }

    // Q14: depth-first successor of a node inside the subtree of root
    __forceinline Index nextLeafOrBranch(Index node, Index root) const
    {
        if (!isLeaf(node))
            return getNode(node)->m_children[0];
        Index parent = getNode(node)->m_parent;
        Index current = node;
        while (parent != root && getNode(parent)->m_children[1] == current)
        {
            current = parent;
            parent = getNode(current)->m_parent;
        }
        Index next = parent ? getNode(parent)->m_children[1] : current;
        if (parent == root && next == current)
            return 0;
        return next;
    }

    __forceinline Index nextNode(const Index &node, const Index &root) const
    {
        return node ? nextLeafOrBranch(node, root) : 0;
    }

    // Q14: leaf count walk; a leaf root counts as one
    __forceinline int countLeaves(const Index &root) const
    {
        int numLeaves = 0;
        if (root)
        {
            if (!isLeaf(root))
            {
                for (Index node = getNode(root)->m_children[0]; node;)
                {
                    numLeaves += isLeaf(node) ? 1 : 0;
                    Index next = nextLeafOrBranch(node, root);
                    node = next;
                }
            }
            else
            {
                numLeaves = 1;
            }
        }
        return numLeaves;
    }

    template <typename ARRAY> __forceinline void collectLeaves(Index root, ARRAY &leaves) const
    {
        if (root)
        {
            if (!isLeaf(root))
            {
                Index node = getNode(root)->m_children[0];
                do
                {
                    if (isLeaf(node))
                        leaves.pushBack(int(node));
                    node = nextNode(node, root);
                } while (node);
            }
            else
            {
                leaves.pushBack(int(root));
            }
        }
    }
    hkUint32 m_numLeaves;
    hkUint32 m_path;
    Handle m_root;
};

typedef Tree<DynamicStorage32> DefaultTree32;
} // namespace hkcdDynamicTree

struct hkSortedTreeBase
{
    struct Prng
    {
        Prng()
        {
            reset();
        }
        void reset()
        {
            m_x = 123456789;
            m_y = 234567891;
            m_z = 345678912;
            m_w = 456789123;
            m_c = 0;
        }
        hkUint32 m_x, m_y, m_z, m_w, m_c;
    };

    struct CompareValues
    {
        template <typename T> static int compare(const T &a, const T &b)
        {
            return a < b ? -1 : (b < a ? 1 : 0);
        }
    };
};

template <typename T, typename COMP = hkSortedTreeBase::CompareValues, typename INDEX = int, int GROWTH = 16>
struct hkSortedTree : public hkSortedTreeBase
{
    struct Node
    {
        T m_value;
        INDEX m_children[2];
        INDEX m_parent;
    };

    hkSortedTree(int numNodes = 0)
    {
        clear(numNodes);
    }

    void clear(int numNodes = 0);
    void preAllocateNodes(int numNodes);
    INDEX insert(const T &value);
    INDEX allocateNode();
    void insertNode(INDEX index);
    void removeNode(INDEX node);

    int getSize() const
    {
        return m_size;
    }
    const T &getValue(INDEX node) const
    {
        const Node &n = m_nodes[node];
        return n.m_value;
    }

    INDEX getMax() const
    {
        INDEX node = m_root;
        while (node && m_nodes[node].m_children[1])
            node = m_nodes[node].m_children[1];
        return node;
    }

    void releaseNode(INDEX node)
    {
        m_nodes[node].m_parent = m_free;
        m_free = node;
    }

    void remove(INDEX node)
    {
        removeNode(node);
        releaseNode(node);
        --m_size;
    }

    INDEX getFirst() const
    {
        for (int i = 1; i < m_nodes.getSize(); ++i)
            if (m_nodes[i].m_children[0] != (INDEX)i)
                return (INDEX)i;
        return 0;
    }

    INDEX getNext(INDEX nodeIndex) const
    {
        if (nodeIndex)
        {
            for (int i = nodeIndex + 1; i < m_nodes.getSize(); ++i)
                if (m_nodes[i].m_children[0] != (INDEX)i)
                    return (INDEX)i;
        }
        return 0;
    }

    hkArray<Node> m_nodes;
    int m_size;
    INDEX m_root;
    INDEX m_free;
    Prng m_prng;
};

namespace hkGeometryProcessingInternals
{
struct ClusterQueueNode
{
    __forceinline ClusterQueueNode(const hkcdDynamicTree::DefaultTree32 &tree, hkUint32 node)
        : m_node(int(node)), m_numLeaves(tree.countLeaves(node))
    {
    }

    bool operator<(const ClusterQueueNode &other) const
    {
        return m_numLeaves < other.m_numLeaves;
    }

    int m_node;
    int m_numLeaves;
};
} // namespace hkGeometryProcessingInternals

// Q14: The queue reuses released nodes before growing its storage.
template <typename T, typename COMP, typename INDEX, int GROWTH>
__forceinline INDEX hkSortedTree<T, COMP, INDEX, GROWTH>::allocateNode()
{
    if (m_free == 0)
        this->preAllocateNodes(GROWTH);
    const INDEX index = m_free;
    m_free = m_nodes[index].m_parent;
    return index;
}

template <typename T, typename COMP, typename INDEX, int GROWTH>
inline void hkSortedTree<T, COMP, INDEX, GROWTH>::insertNode(INDEX nodeIndex)
{
    // Use the full node stride, including both child indices and the parent.
    Node *const nodes = &m_nodes[0];
    const hkLong offset = hkLong(sizeof(Node)) * nodeIndex;
    Node &node = *hkAddByteOffset(nodes, offset);
    if (m_root)
    {
        INDEX parentIndex = m_root;
        for (;;)
        {
            Node &parent = m_nodes[parentIndex];
            const int side = COMP::compare(node.m_value, parent.m_value) >= 0;

            const INDEX child = parent.m_children[side];
            if (child)
            {
                parentIndex = child;
            }
            else
            {
                parent.m_children[side] = nodeIndex;
                node.m_parent = parentIndex;
                break;
            }
        }
    }
    else
    {
        m_root = nodeIndex;
        node.m_parent = 0;
    }
    node.m_children[0] = node.m_children[1] = 0;
}

template <typename T, typename COMP, typename INDEX, int GROWTH>
inline INDEX hkSortedTree<T, COMP, INDEX, GROWTH>::insert(const T &value)
{
    if (m_free == 0)
        this->preAllocateNodes(GROWTH);

    INDEX nodeIndex = m_free;
    m_free = m_nodes[m_free].m_parent;

    Node *const storage = &m_nodes[0];
    const hkLong distance = hkLong(sizeof(Node)) * nodeIndex;
    hkAddByteOffset(storage, distance)->m_value = value;

    insertNode(nodeIndex);

    ++m_size;

    return nodeIndex;
}

struct hkGeometryProcessing
{
    static void generateClusters(const hkAabb *aabbs, int numAabbs, int maxClusters,
                                 hkArray<int> &clusterRoots, hkArray<int> &clusterNexts);
};

// src: PC_PDB_2019 0x141806c90
void hkGeometryProcessing::generateClusters(const hkAabb *aabbs, int numAabbs, int maxClusters,
                                            hkArray<int> &clusterRoots, hkArray<int> &clusterNexts)
{
    clusterRoots.clear();
    clusterNexts.clear();
    clusterNexts.setSize(numAabbs, -1);
    if (!numAabbs)
        return;

    if (maxClusters >= numAabbs)
    {
        clusterRoots.setSize(numAabbs);
        for (int i = 0; i < numAabbs; ++i)
            clusterRoots[i] = i;
    }
    else
    {
        hkcdDynamicTree::DefaultTree32 tree;
        hkcdDynamicTree::DefaultTree32 &tr = tree;
        for (int i = 0; i < numAabbs; ++i)
        {
            tr.insert(aabbs[i], i);
        }
        {
            const hkResult res = tr.rebuildBranchSAH(tr.getRoot(), true, 32, 16);
            if (res == HK_SUCCESS)
            {
                tr.compactIndices();
            }
        }

        typedef hkGeometryProcessingInternals::ClusterQueueNode ClusterQueueNode;
        hkSortedTree<ClusterQueueNode> queue;
        queue.preAllocateNodes(maxClusters);
        ClusterQueueNode rootNode(tr, tr.getRoot());
        const ClusterQueueNode &rootRef = rootNode;
        queue.insert(rootRef);
        while (queue.getSize() < maxClusters)
        {
            const int maxNode = queue.getMax();
            const ClusterQueueNode &top = queue.getValue(maxNode);
            const hkcdDynamicTree::DefaultTree32::Node *node = tr.getNode(top.m_node);
            if (node->isLeaf())
                break;
            queue.remove(maxNode);
            queue.insert(ClusterQueueNode(tr, node->m_children[0]));
            queue.insert(ClusterQueueNode(tr, node->m_children[1]));
        }

        hkArray<int> leaves;
        for (int i = queue.getFirst(); i; i = queue.getNext(i))
        {
            leaves.clear();
            tr.collectLeaves(queue.getValue(i).m_node, leaves);
            for (int j = 0; j < leaves.getSize(); ++j)
            {
                leaves[j] = tr.getNodeData(leaves[j]);
            }
            int root = leaves[0];
            clusterRoots.pushBack(root);
            for (int j = 1; j < leaves.getSize(); ++j)
            {
                clusterNexts[root] = leaves[j];
                root = leaves[j];
            }
        }
    }
}
}   // namespace f4m_141806c90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
