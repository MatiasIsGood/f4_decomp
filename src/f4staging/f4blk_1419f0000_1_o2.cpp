// src/f4staging/f4blk_1419f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f15a0
namespace f4m_1419f15a0 {
extern float DAT_142cbf224;

struct hkgpCgoInternal
{
    struct EdgeInfo
    {
        char unk00[0x20];
        float m_error;
    };
    struct TreeNode
    {
        EdgeInfo* m_key;
        int m_left;
        int m_right;
        int m_parent;
        int m_pad;
    };
    struct SortedTree
    {
        TreeNode* m_nodes;
        char pad[0xc];
        int m_root;
    };

    char unk00[0x120];
    SortedTree m_edgesTree;

    // src: PC_PDB_2019 0x1419f15a0
    EdgeInfo* getBestEdge();
};

// src: PC_PDB_2019 0x1419f15a0
hkgpCgoInternal::EdgeInfo* hkgpCgoInternal::getBestEdge()
{
    SortedTree* tree = &m_edgesTree;
    if (m_edgesTree.m_root != 0)
    {
        int node = tree->m_root;
        while (node != 0)
        {
            int left = tree->m_nodes[node].m_left;
            if (left == 0)
                break;
            node = left;
        }
        EdgeInfo* best = m_edgesTree.m_nodes[node].m_key;
        if (DAT_142cbf224 > best->m_error)
            return best;
    }
    return 0;
}
}   // namespace f4m_1419f15a0

// @f4 0x1419f1600
namespace f4m_1419f1600 {
namespace hkAlgorithm {
    template <typename T>
    class less {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Cmp>
    void quickSortRecursive(T* pArr, int lo, int hi, Cmp cmp);

    template <typename T, typename Cmp>
    inline void quickSort(T* pArr, int iSize, Cmp cmpLess) {
        if (iSize > 1) {
            quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
        }
    }

    template <typename T>
    inline void quickSort(T* pArr, int iSize) {
        quickSort(pArr, iSize, less<T>());
    }
}

struct Item_9f1600 {
    char pad[0x20];
    float m_val;
};

struct Slot_9f1600 {
    Item_9f1600* m_ptr;
    int m_freeIdx;
    int m_pad0;
    hkUint64 m_pad1;
};

struct Obj_9f1600 {
    char pad[0x120];
    hkArray<Slot_9f1600> m_slots;
    int m_firstFree;
    int m_numActive;

    int getFirst() const {
        for (int i = 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    int getNext(int idx) const {
        if (idx == 0) {
            return 0;
        }
        for (int i = idx + 1; i < m_slots.getSize(); ++i) {
            if (m_slots[i].m_freeIdx != i) {
                return i;
            }
        }
        return 0;
    }

    void collect(hkArray<float>& out) const;
};

void Obj_9f1600::collect(hkArray<float>& out) const {
    out.clear();
    if (m_numActive == 0) {
        return;
    }
    for (int i = getFirst(); i != 0; i = getNext(i)) {
        out.pushBack(m_slots[i].m_ptr->m_val);
    }
    hkAlgorithm::quickSort(out.begin(), out.getSize());
}
}   // namespace f4m_1419f1600
