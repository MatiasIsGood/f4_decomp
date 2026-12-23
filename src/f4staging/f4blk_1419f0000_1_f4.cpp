// src/f4staging/f4blk_1419f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f10a0
namespace f4m_1419f10a0 {
class hkgpCgo
{
public:
    struct ClusterData
    {
        float m_minError;
        float m_maxError;
        int m_count;

        bool operator<(const ClusterData& other) const { return m_minError < other.m_minError; }
    };
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Less>
    void __cdecl quickSortRecursive(T* data, int first, int last, Less compare);

    template <typename T, typename Less>
    inline void quickSort(T* data, int count, Less compare)
    {
        if (count > 1) {
            quickSortRecursive(data, 0, count - 1, compare);
        }
    }
}

class hkGeometryProcessing
{
public:
    static void generateClusters(const hkArray<float>& values, const hkArray<hkSimdFloat32>* weights,
        int clusterCount, hkArray<int>& clusterIndices, int maxIterations);
};

template <typename Key, typename Compare, typename Index, int BlockSize>
class hkSortedTree
{
    struct Node
    {
        Key m_key;
        Index m_left;
        Index m_right;
        Index m_parent;
        Index m_balance;
    };

    hkArray<Node> m_nodes;
    Index m_freeNode;
    Index m_root;
    int m_size;
    hkUint32 m_randomState[5];

public:
    template <typename Visitor>
    void traverseMinMax(Visitor& visitor, Index root) const;

    template <typename Visitor>
    __forceinline void traverseMinMax(Visitor& visitor) const
    {
        if (m_root != 0) {
            const Node& node = m_nodes[m_root];
            if (node.m_left != 0) {
                traverseMinMax(visitor, node.m_left);
            }
            visitor(m_root, node.m_key);
            if (node.m_right != 0) {
                traverseMinMax(visitor, node.m_right);
            }
        }
    }
};

static const float kUnboundedError = 3.40282e+38f;

class hkgpCgoInternal
{
public:
    struct EdgeInfo
    {
        unsigned char m_edgeState[0x20];
        float m_error;
    };

    struct ErrorCollector
    {
        hkArray<float> m_errors;

        void operator()(int, const EdgeInfo* edge)
        {
            if (edge->m_error < kUnboundedError) {
                m_errors.pushBack(edge->m_error);
            }
        }
    };

    void analyze(hkArray<hkgpCgo::ClusterData>& clusters) const;

private:
    unsigned char m_meshState[0x120];
    hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgeQueue;
};

// src: PC_PDB_2019 0x1419f10a0
void hkgpCgoInternal::analyze(hkArray<hkgpCgo::ClusterData>& clusters) const
{
    ErrorCollector collector;
    m_edgeQueue.traverseMinMax(collector);

    hkArray<int> clusterIndices;
    hkGeometryProcessing::generateClusters(collector.m_errors, 0, clusters.getSize(), clusterIndices, 512);

    for (int i = 0; i < clusters.getSize(); ++i) {
        clusters[i].m_minError = kUnboundedError;
        clusters[i].m_maxError = -kUnboundedError;
        clusters[i].m_count = 0;
    }

    for (int i = 0; i < collector.m_errors.getSize(); ++i) {
        hkgpCgo::ClusterData& cluster = clusters[clusterIndices[i]];
        cluster.m_minError = hkMath::min2(cluster.m_minError, collector.m_errors[i]);
        cluster.m_maxError = hkMath::max2(cluster.m_maxError, collector.m_errors[i]);
        ++cluster.m_count;
    }

    hkAlgorithm::quickSort(clusters.begin(), clusters.getSize(), hkAlgorithm::less<hkgpCgo::ClusterData>());
    for (int i = 0; i < clusters.getSize(); ++i) {
        if (clusters[i].m_count == 0) {
            clusters.removeAtAndCopy(i);
            --i;
        }
    }
}
}   // namespace f4m_1419f10a0
