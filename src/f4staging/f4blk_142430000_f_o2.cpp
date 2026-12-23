// src/f4staging/f4blk_142430000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14243f060
namespace f4m_14243f060 {
extern "C" void FUN_14243f060(void* self, uint64_t* out);

struct Node_14243f060 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" void FUN_14243f060(void* self, uint64_t* out)
{
    Node_14243f060* node = static_cast<Node_14243f060*>(self);
    if (node == nullptr) {
        return;
    }
    do {
        *out += node->unk48;
        FUN_14243f060(node->unk18, out);
        node = reinterpret_cast<Node_14243f060*>(node->unk20);
    } while (node != nullptr);
}
}   // namespace f4m_14243f060

// @f4 0x14243f0b0
namespace f4m_14243f0b0 {
namespace Scaleform
{

class MemoryHeap
{
public:
    virtual void Unused00();
    virtual void Unused01();
    virtual void Unused02();
    virtual void Unused03();
    virtual void Unused04();
    virtual void Unused05();
    virtual void Unused06();
    virtual void Unused07();
    virtual void Unused08();
    virtual void Unused09();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Free(void* pAddress);
};

// Node of the alloc-address radix tree.  // src: reasoned
struct AllocAddrNode
{
    AllocAddrNode* pPrev;
    AllocAddrNode* pNext;
    AllocAddrNode* pSizeChild;      // not used here
    AllocAddrNode* pAddrChild[2];
};

// Intrusive doubly linked list with an embedded root sentinel.  // src: reasoned
template <class T>
class List
{
public:
    struct Node
    {
        T* pPrev;
        T* pNext;
    };

    Node Root;

    List()
    {
        Root.pPrev = (T*)&Root;
        Root.pNext = (T*)&Root;
    }

    bool IsEmpty() const
    {
        return Root.pNext == (T*)&Root;
    }

    T* GetFirst() const
    {
        return Root.pNext;
    }

    void PushBack(T* pNode)
    {
        pNode->pPrev = Root.pPrev;
        pNode->pNext = (T*)&Root;
        Root.pPrev->pNext = pNode;
        Root.pPrev = pNode;
    }

    static void Remove(T* pNode)
    {
        pNode->pPrev->pNext = pNode->pNext;
        pNode->pNext->pPrev = pNode->pPrev;
    }
};

// Binary radix tree over its root node.  // src: reasoned
struct RadixTree
{
    AllocAddrNode* Root;
};

static void FUN_14243f170(AllocAddrNode* pNode, List<AllocAddrNode>* pList)
{
    if (pNode != nullptr)
    {
        FUN_14243f170(pNode->pAddrChild[0], pList);
        switch ((uintptr_t)pNode & 15)
        {
            case 0: pList->PushBack(pNode); break;
            case 1: pList->PushBack(pNode); break;
            case 2: pList->PushBack(pNode); break;
            case 3: pList->PushBack(pNode); break;
            case 4: pList->PushBack(pNode); break;
            case 5: pList->PushBack(pNode); break;
            case 6: pList->PushBack(pNode); break;
            case 7: pList->PushBack(pNode); break;
            case 8: pList->PushBack(pNode); break;
            case 9: pList->PushBack(pNode); break;
            case 10: pList->PushBack(pNode); break;
            case 11: pList->PushBack(pNode); break;
            case 12: pList->PushBack(pNode); break;
            case 13: pList->PushBack(pNode); break;
            case 14: pList->PushBack(pNode); break;
            default: pList->PushBack(pNode); break;
        }
        FUN_14243f170(pNode->pAddrChild[1], pList);
    }
}

class AllocAddr
{
public:
    void destroyAll();

private:
    MemoryHeap* pNodeHeap;
    RadixTree SizeTree;
    RadixTree AddrTree;
};

// src: PC_PDB_2019 0x14243f0b0
void AllocAddr::destroyAll()
{
    List<AllocAddrNode> nodes;

    AllocAddrNode* pRoot = AddrTree.Root;
    if (pRoot != nullptr)
    {
        FUN_14243f170(pRoot->pAddrChild[0], &nodes);
        nodes.PushBack(pRoot);
        FUN_14243f170(pRoot->pAddrChild[1], &nodes);
    }
    AddrTree.Root = nullptr;
    SizeTree.Root = nullptr;

    while (!nodes.IsEmpty())
    {
        AllocAddrNode* pNode = nodes.GetFirst();
        List<AllocAddrNode>::Remove(pNode);
        pNodeHeap->Free(pNode);
    }
}

} // namespace Scaleform
}   // namespace f4m_14243f0b0

// @f4 0x14243f170
namespace f4m_14243f170 {
// One node of the tree: the forward link, the back link, the first child and
// the next sibling.  src: reasoned name
struct Node {
    Node* m_pNext0;      // +0x00
    void* m_pPrev8;      // +0x08
    uint8_t m_pad10[0x08];
    Node* m_pChild18;    // +0x18
    Node* m_pSibling20;  // +0x20
};

// The list the nodes are relinked into.  src: reasoned name
struct NodeList {
    Node* m_pHead;   // +0x00
};

// Flattens the tree into the list, children before their parent.
// src: reasoned name
extern "C" void FUN_14243f170(Node* pNode, NodeList* pList)
{
    if (pNode == NULL)
        return;

    do
    {
        FUN_14243f170(pNode->m_pChild18, pList);

        pNode->m_pNext0 = pList->m_pHead;
        pNode->m_pPrev8 = pList;
        pList->m_pHead->m_pPrev8 = pNode;
        pList->m_pHead = pNode;
        pNode = pNode->m_pSibling20;
    } while (pNode != NULL);
}
}   // namespace f4m_14243f170

// @f4 0x14243f1d0
namespace f4m_14243f1d0 {
// src: PC_PDB_2019 0x14243f1d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter names, layouts, base classes, template arguments, virtual slots, helper names)
namespace Scaleform
{
    struct AllocInfo;
    class SysAllocPaged;

    // src: PDB 1.10.155 (virtual slots up to Free)
    class MemoryHeap
    {
    public:
        struct HeapDesc;
        class LimitHandler;

        virtual ~MemoryHeap();
        virtual void CreateArena(size_t arena, SysAllocPaged* allocator) = 0;
        virtual void DestroyArena(size_t arena) = 0;
        virtual bool ArenaIsEmpty(size_t arena) = 0;
        virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
        virtual void SetLimitHandler(LimitHandler* handler) = 0;
        virtual void SetLimit(size_t limit) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t size, const AllocInfo* info = 0) = 0;
        virtual void* Alloc(size_t size, size_t align, const AllocInfo* info = 0) = 0;
        virtual void* Realloc(void* old, size_t newSize) = 0;
        virtual void Free(void* memory) = 0;
    };

    // src: PDB 1.10.155 (members)
    struct AllocAddrNode
    {
        uint8_t unknown000[0x40];
        unsigned __int64 Addr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (Remove)
    template <class NodeT, class KeyT>
    class RadixTree
    {
    public:
        void Remove(NodeT* item);

        NodeT* Root;
    };

    // src: PDB 1.10.155 (Remove)
    template <class NodeT, class KeyT>
    class RadixTreeMulti
    {
    public:
        void Remove(NodeT* item);

        NodeT* Root;
    };

    // src: PDB 1.10.155 (members, SizeAccessor, AddrAccessor, mergeNodes, pushNode, pullNode)
    class AllocAddr
    {
    public:
        struct SizeAccessor;
        struct AddrAccessor;

        unsigned __int64 mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size);

    private:
        void pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size);

        // a free block leaves both trees
        void pullNode(AllocAddrNode* block)
        {
            SizeTree.Remove(block);
            AddrTree.Remove(block);
        }

        MemoryHeap* pNodeHeap;
        RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
        RadixTree<AllocAddrNode, AddrAccessor> AddrTree;
    };

    unsigned __int64 AllocAddr::mergeNodes(AllocAddrNode* prev, AllocAddrNode* next, unsigned __int64 addr, unsigned __int64 size)
    {
        // the freed range joins whichever free neighbours touch it; the result is the size of the joined block
        unsigned __int64 total;
        if (prev && next)
        {
            total = prev->Size + size + next->Size;
            pullNode(prev);
            pullNode(next);
            pushNode(prev, prev->Addr, total);
            pNodeHeap->Free(next);
        }
        else if (prev)
        {
            total = prev->Size + size;
            pullNode(prev);
            pushNode(prev, prev->Addr, total);
        }
        else if (next)
        {
            total = next->Size + size;
            pullNode(next);
            pushNode(next, addr, total);
        }
        else
        {
            total = size;
            next = static_cast<AllocAddrNode*>(pNodeHeap->Alloc(sizeof(AllocAddrNode)));
            pushNode(next, addr, size);
        }
        return total;
    }
}
}   // namespace f4m_14243f1d0

// @f4 0x14243f320
namespace f4m_14243f320 {
struct Object;
struct Result0;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
};

struct Result0
{
	char pad00[0x8];
	unsigned __int64 u8;
};

Result0* FUN_14243e7f0(void*);
void FUN_14243ef30(void*, unsigned __int64);
void FUN_14243ed50(void*, unsigned __int64);

unsigned __int64 FUN_14243f320(Object* apThis)
{
	Result0* r0 = FUN_14243e7f0(&apThis->k8);
	unsigned __int64 v1;
	v1 = (unsigned __int64)r0;
	if (r0)
	{
	unsigned __int64 v0 = r0->u8;
	FUN_14243ef30(&apThis->k8, v0);
	if (v0)
	{
	FUN_14243ed50(&apThis->k10, v0);
	}
	v1 = v0;
	}
	return v1;
}
}   // namespace f4m_14243f320

// @f4 0x14243f380
namespace f4m_14243f380 {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	Member10_Object k10;
};

void FUN_14243ef30(void*);
void FUN_14243ed50(void*, unsigned __int64);

void FUN_14243f380(Object* apThis, unsigned __int64 auiArg1)
{
	FUN_14243ef30(&apThis->k8);
	FUN_14243ed50(&apThis->k10, auiArg1);
}
}   // namespace f4m_14243f380

// @f4 0x14243f3b0
namespace f4m_14243f3b0 {
// src: PC_PDB_2019 0x14243f3b0 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member, method and template names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    class MemoryHeap;

    // src: PDB 1.10.155 (class template, its two links)
    template <class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    // src: PDB 1.10.155 (struct, base, members): a free block, linked by address and by size
    struct AllocAddrNode : public ListNode<AllocAddrNode>
    {
        AllocAddrNode* AddrParent;
        AllocAddrNode* AddrChild[2];
        AllocAddrNode* SizeParent;
        AllocAddrNode* SizeChild[2];
        unsigned __int64 Addr;
        unsigned __int64 Size;
    };

    // src: PDB 1.10.155 (class template, member Root, Insert): a binary tree keyed on the bits of a word, high bit first
    template <class Item, class Access>
    class RadixTree
    {
    public:
        // links the node in; a node already there with the same key is left alone
        Item* Insert(Item* node)
        {
            Item** rootLink = &Root;

            Access::ClearLinks(node);

            if (Root == 0)
            {
                *rootLink = node;
                Access::SetParent(node, reinterpret_cast<Item*>(rootLink));
            }
            else
            {
                unsigned __int64 nodeKey = Access::GetKey(node);
                unsigned __int64 remaining = nodeKey;
                Item* current = *rootLink;
                for (;;)
                {
                    if (Access::GetKey(current) == nodeKey)
                    {
                        return current;
                    }
                    Item** slot = Access::GetChildPtr(current, (remaining >> 63) & 1);
                    remaining <<= 1;

                    if (*slot != 0)
                    {
                        current = *slot;
                    }
                    else
                    {
                        *slot = node;
                        Access::SetParent(node, current);
                        break;
                    }
                }
            }
            return 0;
        }

        Item* Root;
    };

    // src: PDB 1.10.155 (class template, Insert)
    template <class Item, class Access>
    class RadixTreeMulti
    {
    public:
        void Insert(Item* node);

        unsigned char unknown000[8];
    };

    // src: PDB 1.10.155 (class, members pNodeHeap, SizeTree and AddrTree, the nested accessors, pushNode)
    class AllocAddr
    {
    public:
        struct SizeAccessor
        {
        };

        // src: PDB 1.10.155 (struct, GetKey, GetChildPtr, SetParent, ClearLinks): the address tree's links
        struct AddrAccessor
        {
            static unsigned __int64 GetKey(const AllocAddrNode* node) { return node->Addr; }
            static AllocAddrNode** GetChildPtr(AllocAddrNode* node, unsigned __int64 i) { return &node->AddrChild[i]; }
            static void SetParent(AllocAddrNode* node, AllocAddrNode* parent) { node->AddrParent = parent; }
            static void ClearLinks(AllocAddrNode* node) { node->AddrParent = node->AddrChild[0] = node->AddrChild[1] = 0; }
        };

        MemoryHeap* pNodeHeap;
        RadixTreeMulti<AllocAddrNode, SizeAccessor> SizeTree;
        RadixTree<AllocAddrNode, AddrAccessor> AddrTree;

    private:
        void pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size);
    };

    void AllocAddr::pushNode(AllocAddrNode* node, unsigned __int64 addr, unsigned __int64 size)
    {
        node->Addr = addr;
        node->Size = size;
        SizeTree.Insert(node);
        AddrTree.Insert(node);
    }
}
}   // namespace f4m_14243f3b0

// @f4 0x14243f450
namespace f4m_14243f450 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09();
    virtual void* Alloc(size_t size, size_t flags);     // 0x50
    virtual void v11();
    virtual void Free(void* ptr);                       // 0x60
};

struct AllocAddrNode
{
    char pad00[0x40];
    uint64_t Addr;      // 0x40
    uint64_t Size;      // 0x48
};

class AllocAddr
{
public:
    void splitNode(AllocAddrNode* node, uint64_t addr, uint64_t size);

    MemoryHeap* pNodeHeap;      // 0x00
private:
    void pushNode(AllocAddrNode* node, uint64_t addr, uint64_t size);
};

// src: PC_PDB_2019 0x14243f450
void AllocAddr::splitNode(AllocAddrNode* node, uint64_t addr, uint64_t size)
{
    uint64_t freeBytesBefore = addr - node->Addr;
    uint64_t freeBytesAfter = node->Addr + node->Size - addr - size;
    if (freeBytesBefore)
    {
        pushNode(node, node->Addr, freeBytesBefore);
        if (freeBytesAfter)
        {
            AllocAddrNode* newNode = (AllocAddrNode*)pNodeHeap->Alloc(sizeof(AllocAddrNode), 0);
            pushNode(newNode, addr + size, freeBytesAfter);
        }
    }
    else
    {
        if (freeBytesAfter)
            pushNode(node, addr + size, freeBytesAfter);
        else
            pNodeHeap->Free(node);
    }
}

}
}   // namespace f4m_14243f450
