// src/f4staging/f4blk_1415e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1415e14a0
namespace f4m_1415e14a0 {
namespace hkcdDynamicTree
{
    typedef unsigned __int64 Index;

    struct __declspec(align(16)) Node
    {
        float m_aabbMin[4];   // 0x00
        float m_aabbMax[4];   // 0x10
        Index m_parent;       // 0x20
        Index m_children[2];  // 0x28

        bool isLeaf() const { return static_cast<unsigned int>(m_children[0]) == 0; }
    };

    struct DynamicStoragePtr
    {
        Node* m_nodes;         // 0x00
        int m_nodeCount;       // 0x08
        int m_nodeCapacity;    // 0x0c
        Index m_firstFree;     // 0x10

        const Node& getNode(Index index) const { return m_nodes[index]; }
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        unsigned int m_numLeaves;  // 0x18
        unsigned int m_path;       // 0x1c
        Index m_root;              // 0x20

        int countLeaves(Index node) const;

        // Next node of a depth-first walk under root after leaving the leaf at node.
        Index nextAfterLeaf(Index node, Index root) const
        {
            Index child = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && this->getNode(parent).m_children[1] == child)
            {
                child = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? this->getNode(parent).m_children[1] : child;
            if (parent == root && next == child)
                return 0;
            return next;
        }
    };

    // src: PC_PDB_2019 0x1415e14a0
    template <>
    int Tree<DynamicStoragePtr>::countLeaves(Index node) const
    {
        int numLeaves = 0;
        if (node != 0)
        {
            if (!getNode(node).isLeaf())
            {
            Index current = getNode(node).m_children[0];
            while (current)
            {
                const Node& currentNode = getNode(current);
                numLeaves += currentNode.isLeaf();
                current = !currentNode.isLeaf() ? currentNode.m_children[0] : nextAfterLeaf(current, node);
            }
            }
            else
            {
                return 1;
            }
        }
        return numLeaves;
    }
}
}   // namespace f4m_1415e14a0

// @f4 0x1415e1570
namespace f4m_1415e1570 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*, int);
};

extern unsigned char DAT_14382a4d0[];

void FUN_1415e1570(Object* apArg1)
{
    apArg1->m10 = 0;
    int value = (&apArg1->mc)[0];
    apArg1->m8 = 0;
    if (value >= 0)
    {
        ((Object2*)DAT_14382a4d0)->vf4(apArg1->m0, (value & 0x3fffffff) * 4);
        apArg1->m0 = 0;
        apArg1->mc = 0x80000000;
        return;
    }
    apArg1->m0 = 0;
    apArg1->mc = 0x80000000;
}
}   // namespace f4m_1415e1570

// @f4 0x1415e15e0
namespace f4m_1415e15e0 {
class hkMemoryAllocator
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern void* DAT_14382a4d0[];

struct hkContainerHeapAllocator
{
};

template <class Element>
class hkArrayBase
{
public:
    void clearAndDeallocate()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            int cap = (m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(Element));
            reinterpret_cast<hkMemoryAllocator*>(DAT_14382a4d0)->bufFree(m_data, cap);
        }
        m_data = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000);
    }

protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
};

template <class Storage>
class hkBitFieldStorage
{
public:
    void deallocate();

    Storage m_words;
    int m_numBits;
};

// src: PC_PDB_2019 0x1415e15e0
template <>
void hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> >::deallocate()
{
    m_numBits = 0;
    m_words.clearAndDeallocate();
}
}   // namespace f4m_1415e15e0
