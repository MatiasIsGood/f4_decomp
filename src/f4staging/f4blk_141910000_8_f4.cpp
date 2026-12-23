// src/f4staging/f4blk_141910000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141918310
namespace f4m_141918310 {
struct hkAabb16
{
    unsigned __int16 m_key;
    unsigned __int16 m_pad02;
    unsigned __int16 m_pad04;
    unsigned __int16 m_pad06;
    unsigned __int16 m_pad08;
    unsigned __int16 m_pad0a;
    unsigned __int16 m_pad0c;
    unsigned __int16 m_pad0e;
};

template <class T, class U, class V>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        unsigned char pad00[0x10];
        int m_childIdx0;
        unsigned char pad14[0xc];
    };

    struct __declspec(align(16)) LeafData
    {
        int m_numAabbs;
        unsigned char pad04[0x12];
        hkAabb16 m_aabbs[30];
    };

    struct NodeManager
    {
        Node* m_nodes;
        unsigned char pad08[0x18];
    };

    NodeManager m_nodeManager;            // 0x00
    unsigned int m_rootNodeIdx;           // 0x20
    int m_numLeaves;                      // 0x24
    int m_numObjects;                     // 0x28
    unsigned char pad2c[4];               // 0x2c
    LeafData* m_leafDatasData;            // 0x30
    unsigned char pad38[0x28];            // 0x38

    static void collectLeaves(unsigned int rootNodeIdx, const hknpHybridAabbTree* tree, hkArray<unsigned int>& leaves);
    void checkDuplicationOfStoredKeys();
};

// src: PC_PDB_2019 0x141918310
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::checkDuplicationOfStoredKeys()
{
    hkArray<unsigned int> leafIdx;

    collectLeaves(m_rootNodeIdx, this, leafIdx);

    hkArray<unsigned int> keys;

    for (int i = 0; i < leafIdx.getSize(); ++i)
    {
        const Node& node = m_nodeManager.m_nodes[static_cast<int>(leafIdx[i])];
        LeafData* leafData = &m_leafDatasData[node.m_childIdx0];

        for (int j = 0; j < leafData->m_numAabbs; ++j)
        {
            const unsigned __int16* key = &leafData->m_aabbs[j].m_key;
            unsigned int kt = (static_cast<unsigned int>(key[4]) << 16) | key[0];
            keys.pushBack(kt);
        }
    }
}
}   // namespace f4m_141918310

// @f4 0x141918ac0
namespace f4m_141918ac0 {
struct hkAabb16 {
    uint16_t m_min[3];
    uint16_t m_key;
    uint16_t m_max[3];
    uint16_t m_key1;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator DAT_14382a4d0;

struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return DAT_14382a4d0;
    }
};

template <class T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    void pushBack(T e) {
        if (m_size == (m_capacityAndFlags & CAPACITY_MASK)) {
            hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(this), this, sizeof(T));
        }
        m_data[m_size] = e;
        ++m_size;
    }

    T popBack() {
        T val = m_data[m_size - 1];
        --m_size;
        return val;
    }

    int getSize() const {
        return m_size;
    }

    bool isEmpty() const {
        return m_size == 0;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    hkArray() {}
    ~hkArray() {
        this->m_size = 0;
        int cap = this->m_capacityAndFlags;
        if ((cap & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0) {
            hkContainerHeapAllocator::get(this).bufFree(this->m_data, (cap & hkArrayBase<T>::CAPACITY_MASK) * static_cast<int>(sizeof(T)));
        }
    }
};

template <class T, int N, class Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    hkInplaceArray() {
        this->m_data = m_storage;
        this->m_size = 0;
        this->m_capacityAndFlags = N | hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    T m_storage[N];
};

template <class KeyType, class DataType, class AabbType>
class hknpHybridAabbTree {
public:
    struct Node {
        AabbType m_aabb;
        unsigned int m_children[2];
        uint64_t m_data;

        bool isLeaf() const {
            return m_children[1] == 0x7fffffffu;
        }
    };

    struct NodeManager {
        Node* m_nodes;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
    };

    const Node& getNode(int idx) const {
        return m_nodeManager.m_nodes[idx];
    }

    static void collectNodes(
        unsigned int rootIdx,
        const hknpHybridAabbTree<KeyType, DataType, AabbType>* tree,
        hkArray<unsigned int, hkContainerHeapAllocator>* internals,
        hkArray<unsigned int, hkContainerHeapAllocator>* leaves);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    hkArray<uint64_t, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PC_PDB_2019 0x141918ac0
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectNodes(
    unsigned int rootIdx,
    const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>* tree,
    hkArray<unsigned int, hkContainerHeapAllocator>* internals,
    hkArray<unsigned int, hkContainerHeapAllocator>* leaves) {
    if (rootIdx == 0x7fffffffu) {
        return;
    }

    hkInplaceArray<unsigned int, 128> stack;
    stack.pushBack(rootIdx);

    do {
        unsigned int nodeIdx = stack.popBack();
        const Node& node = tree->getNode(static_cast<int>(nodeIdx));
        if (node.isLeaf()) {
            if (leaves) {
                leaves->pushBack(nodeIdx);
            }
        } else {
            stack.pushBack(node.m_children[0]);
            stack.pushBack(node.m_children[1]);
            if (internals) {
                internals->pushBack(nodeIdx);
            }
        }
    } while (!stack.isEmpty());
}
}   // namespace f4m_141918ac0

// @f4 0x141918cb0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141918cb0 {
#define HK_MASKTOCMP_F DAT_142eac0c0

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_max[3];
};

template <typename NodeIdx, typename LeafIdx, typename Aabb>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        Aabb m_aabb;
        unsigned int m_pad;
        int m_children[2];
        unsigned int m_pad2[2];
        bool isLeaf() const { return m_children[1] == 0x7fffffff; }
    };

    struct NodeManager
    {
        Node* m_nodes;
        unsigned int m_rest[6];
        Node* getNode(int i) const { return m_nodes + i; }
    };

    static void collectNodes(const Node* root, const hknpHybridAabbTree* tree,
                             hkArray<const Node*, hkContainerHeapAllocator>* internals,
                             hkArray<const Node*, hkContainerHeapAllocator>* leaves);

    NodeManager m_nodeManager;
};

// src: PC_PDB_2019 0x141918cb0
template <>
void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::collectNodes(
    const Node* root, const hknpHybridAabbTree* tree,
    hkArray<const Node*, hkContainerHeapAllocator>* internals,
    hkArray<const Node*, hkContainerHeapAllocator>* leaves)
{
    if (!root)
        return;
    hkInplaceArray<const Node*, 128> stack;
    stack.pushBackUnchecked(root);
    do
    {
        const Node* node = stack.back();
        stack.popBack();
        if (node->isLeaf())
        {
            if (leaves)
                leaves->pushBack(node);
        }
        else
        {
            stack.pushBack(tree->m_nodeManager.getNode(node->m_children[0]));
            stack.pushBack(tree->m_nodeManager.getNode(node->m_children[1]));
            if (internals)
                internals->pushBack(node);
        }
    } while (stack.getSize());
}
}   // namespace f4m_141918cb0
#pragma pop_macro("HK_MASKTOCMP_F")
