// src/f4staging/f4blk_142120000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421220b0
namespace f4m_1421220b0 {
// src: PC_PDB_2019 0x1421220b0 (declaration types; members are read and written at byte offsets)

void FUN_142121ff0(uint8_t*, uint8_t*);

void FUN_1421220b0(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    t0 = *(uint64_t*)(a1);
    if ((t0 != (uint64_t)a1)) {
        t1 = *(uint64_t*)(a1 + 0x8);
        *(uint64_t*)((uint8_t*)(uint8_t*)t1) = t0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = t1;
        t2 = *(uint64_t*)(a1 + 0x10);
        if ((t2 != (uint64_t)0)) {
            if (((uint64_t)a1 == *(uint64_t*)(a0))) {
                *(uint64_t*)(a0) = t0;
                v0 = t1;
            } else {
                t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x18);
                *(uint64_t*)(((uint8_t*)(uint8_t*)t2 + (t3 != (uint64_t)a1) * 8) + 0x18) = t0;
                v0 = (uint64_t)(t3 != (uint64_t)a1);
            }
            *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10) = t2;
            t4 = *(uint64_t*)(a1 + 0x18);
            if ((t4 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x18) = t4;
                *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x10) = t0;
                v1 = t4;
            } else {
                v1 = (uint64_t)0;
            }
            t5 = *(uint64_t*)(a1 + 0x20);
            if ((t5 != (uint64_t)0)) {
                *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = t5;
                *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = t0;
                v2 = t5;
            } else {
                v2 = (uint64_t)0;
            }
            v3 = v2;
        } else {
            v3 = t1;
        }
        *(uint64_t*)(a1 + 0x20) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x18) = (uint64_t)0;
        *(uint64_t*)(a1 + 0x10) = (uint64_t)0;
        return;
    } else {
        FUN_142121ff0(a0, a1);
        return;
    }
}
}   // namespace f4m_1421220b0

// @f4 0x142122120
namespace f4m_142122120 {
struct SlotOwner
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned long long slots[1];
};

void FUN_142122120(SlotOwner* owner, unsigned long long index, unsigned long long value)
{
    owner->slots[index] = value;
}
}   // namespace f4m_142122120

// @f4 0x142122130
namespace f4m_142122130 {
namespace Scaleform { namespace HeapPT {
struct DualTNode { unsigned __int64 prefix[3]; DualTNode* children[2]; };
class AllocLite { public: class SizeAccessor { public: static void SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c); }; };
// src: PC_PDB_2019 0x142122130
void AllocLite::SizeAccessor::SetChild(DualTNode* n, unsigned __int64 i, DualTNode* c) { n->children[i] = c; }
} }
}   // namespace f4m_142122130

// @f4 0x142122140
namespace f4m_142122140 {
struct Obj_142122140
{
    char pad[40];
    __int64 f;
};

void FUN_142122140(Obj_142122140* p, __int64 v)
{
    p->f = v;
}
}   // namespace f4m_142122140

// @f4 0x142122150
namespace f4m_142122150 {
// src: PC_PDB_2019 0x142122150
struct DualTNode
{
    void* pPrev;
    void* pNext;
    DualTNode* Parent;
};

void FUN_142122150(DualTNode* n, DualTNode* p)
{
    n->Parent = p;
}
}   // namespace f4m_142122150

// @f4 0x142122160
namespace f4m_142122160 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

struct TreeSeg
{
    TreeSeg* AddrParent;            // 0x00
    TreeSeg* AddrChild[2];          // 0x08
    void* Headers;                  // 0x18
    unsigned char* Buffer;          // 0x20
    unsigned __int64 Size;          // 0x28
    unsigned __int64 UseCount;      // 0x30
    unsigned long AlignShift;       // 0x38
    unsigned long HeadBytes;        // 0x3c
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindLeEq(unsigned __int64 value) const;

    T* Root;
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    bool TrimAt(TreeSeg* seg, unsigned char* ptrAt);
private:
    void pullNode(DualTNode* node);
    void pushNode(DualTNode* node, TreeSeg* seg, unsigned __int64 blocks);
public:

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    void* SizeTree;                 // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122160
bool AllocLite::TrimAt(TreeSeg* seg, unsigned char* ptrAt)
{
    DualTNode* node = (DualTNode*)AddrTree.FindLeEq((unsigned __int64)ptrAt);
    if (node && node->ParentSeg == seg && ptrAt >= (unsigned char*)node
        && ptrAt < (unsigned char*)node + (node->Size << MinShift))
    {
        pullNode(node);
        unsigned __int64 trimSize = (node->Size << MinShift) - (unsigned __int64)ptrAt + (unsigned __int64)node;
        if ((unsigned char*)node < ptrAt)
        {
            pushNode(node, seg, (ptrAt - (unsigned char*)node) >> MinShift);
            DualTNode* tail = (DualTNode*)ptrAt;
            tail->ParentSeg = seg;
            tail->Size = trimSize >> MinShift;
        }
        seg->Size -= trimSize;
        return true;
    }
    return false;
}

}
}
}   // namespace f4m_142122160

// @f4 0x142122230
namespace f4m_142122230 {
namespace Scaleform
{
    typedef size_t UPInt;

    template<class T>
    struct ListNode
    {
        T* pPrev;
        T* pNext;
    };

    namespace Heap
    {
        class MemVisitor
        {
        public:
            enum Category
            {
                Segment_Free = 0
            };

            virtual ~MemVisitor();
        };

        struct HeapSegment : public ListNode<HeapSegment>
        {
            UPInt  SelfSize;
            UPInt  Alignment;
            UPInt  UseCount;
            void*  pHeap;
            UPInt  DataSize;
            void*  pData;
        };
    }

    namespace HeapPT
    {
        struct DualTNode;
        struct AllocAddr;

        template<class T, class Accessor>
        struct RadixTreeMulti
        {
            T* Root;
        };

        template<class T, class Accessor>
        struct RadixTree
        {
            T* Root;
        };

        struct TreeSizeAccessor;
        struct TreeAddrAccessor;

        class AllocLite
        {
        public:
            void VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

        private:
            void visitTree(const DualTNode* root, Heap::HeapSegment* seg, Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const;

            UPInt                                       MinShift;
            UPInt                                       MinSize;
            UPInt                                       MinMask;
            RadixTreeMulti<DualTNode, TreeSizeAccessor> SizeTree;
            RadixTree<DualTNode, TreeAddrAccessor>      AddrTree;
            UPInt                                       FreeBlocks;
        };

        // Reports the free blocks as one pseudo segment.
        // src: PC_PDB_2019 0x142122230
        void AllocLite::VisitMem(Heap::MemVisitor* visitor, Heap::MemVisitor::Category cat) const
        {
            Heap::HeapSegment seg;
            seg.SelfSize  = 0;
            seg.Alignment = 16;
            seg.UseCount  = 0;
            seg.pHeap     = 0;
            seg.DataSize  = 0;
            seg.pData     = 0;
            visitTree(SizeTree.Root, &seg, visitor, cat);
        }
    }
}
}   // namespace f4m_142122230

// @f4 0x142122270
namespace f4m_142122270 {
// src: PC_PDB_2019 0x142122270
//
// Scaleform::HeapPT::AllocLite::VisitUnused: the allocator hands its size tree's
// root node to the walk that reports the unused blocks to the visitor.

namespace Scaleform
{
namespace Heap
{
class SegVisitor;
}

namespace HeapPT
{
struct DualTNode;

class AllocLite
{
public:
	void VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const;

private:
	void visitUnusedInTree(const DualTNode* proot, Heap::SegVisitor* pvisitor, unsigned int cat) const;

	unsigned __int64 MinShift;    // +0
	unsigned __int64 MinSize;     // +8
	unsigned __int64 MinMask;     // +0x10
	DualTNode* SizeTree;          // +0x18: root of the size tree
	DualTNode* AddrTree;          // +0x20: root of the address tree
	unsigned __int64 FreeBlocks;  // +0x28
};

void AllocLite::VisitUnused(Heap::SegVisitor* visitor, unsigned int cat) const
{
	visitUnusedInTree(SizeTree, visitor, cat);
}
}
}
}   // namespace f4m_142122270

// @f4 0x142122450
namespace f4m_142122450 {
namespace Scaleform {

namespace HeapPT {

struct TreeSeg;

template <class T>
struct ListNode_;

struct DualTNode
{
    DualTNode* pNext;               // 0x00
    DualTNode* pPrev;               // 0x08
    DualTNode* Parent;              // 0x10
    DualTNode* Child[2];            // 0x18
    DualTNode* AddrParent;          // 0x28
    DualTNode* AddrChild[2];        // 0x30
    TreeSeg* ParentSeg;             // 0x40
    unsigned __int64 Size;          // 0x48
};

class AllocLite;

}

template <class T, class Accessor>
class RadixTree
{
public:
    const T* FindGrEq(unsigned __int64 value) const;
    void Remove(T* node);

    T* Root;
};

template <class T, class Accessor>
class RadixTreeMulti : public RadixTree<T, Accessor>
{
public:
    void FUN_1421220b0(T* node);       // removes node from its size list
};

namespace HeapPT {

class AllocLite
{
public:
    struct SizeAccessor {};
    struct AddrAccessor {};

    DualTNode* pullBest(unsigned __int64 blocks);

    unsigned __int64 MinShift;      // 0x00
    unsigned __int64 MinSize;       // 0x08
    unsigned __int64 MinMask;       // 0x10
    RadixTreeMulti<DualTNode, SizeAccessor> SizeTree;   // 0x18
    RadixTree<DualTNode, AddrAccessor> AddrTree;        // 0x20
    unsigned __int64 FreeBlocks;    // 0x28
};

// src: PC_PDB_2019 0x142122450
DualTNode* AllocLite::pullBest(unsigned __int64 blocks)
{
    DualTNode* node = (DualTNode*)SizeTree.FindGrEq(blocks);
    if (node)
    {
        node = node->pPrev;
        SizeTree.FUN_1421220b0(node);
        if (node)
        {
            AddrTree.Remove(node);
            FreeBlocks -= node->Size;
        }
    }
    return node;
}

}
}
}   // namespace f4m_142122450

// @f4 0x1421224b0
namespace f4m_1421224b0 {
void FUN_1421220b0(void* self);
void FUN_142121ed0(void* self, void* arg);

struct Source_1421224b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

struct Target_1421224b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

void FUN_1421224b0(Target_1421224b0* self, Source_1421224b0* source)
{
    uint64_t delta = source->unk48;
    self->unk28 -= delta;
    FUN_1421220b0(&self->unk18);
    FUN_142121ed0(&self->unk20, source);
}
}   // namespace f4m_1421224b0

// @f4 0x1421224f0
namespace f4m_1421224f0 {
// src: Scaleform GFx 4.3.28, Src/Kernel/HeapPT/HeapPT_AllocLite.cpp, AllocLite::pushNode
// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RadixTree.h, RadixTree::Insert and RadixTreeMulti::Insert
// src: PC_PDB_2019 0x1421224f0
namespace Scaleform {

typedef unsigned __int64 UPInt;

template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
};

namespace HeapPT {

struct TreeSeg;
struct DualTNode;
extern "C" void FUN_142121c20(void* tree, DualTNode* node);

struct DualTNode : ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg*   ParentSeg;
    UPInt      Size;
};

template<class T, class Accessor> class RadixTree
{
    enum { KeyBits  = 8*sizeof(UPInt) };

public:
    RadixTree() : Root(0) {}

    // Insert node. Returns NULL on success, or the pointer to the
    // node if the node with the same key already exists in the tree.
    T* Insert(T* node)
    {
        T** root = &Root;

        Accessor::ClearLinks(node);

        if (Root == 0)
        {
            *root = node;
            Accessor::SetParent(node, (T*)root);
        }
        else
        {
            UPInt key  = Accessor::GetKey(node);
            UPInt bits = key;
            T*    head = *root;
            for (;;)
            {
                if (Accessor::GetKey(head) == key)
                {
                    return head;
                }
                T** link = Accessor::GetChildPtr(head, (bits >> (KeyBits-1)) & 1);
                bits <<= 1;

                if (*link != 0)
                {
                    head = *link;
                }
                else
                {
                    *link = node;
                    Accessor::SetParent(node, head);
                    break;
                }
            }
        }
        return 0;
    }

private:
    T*  Root;
};

template<class T, class Accessor> class RadixTreeMulti
{
public:
    void Insert(T* node)
    {
        node->pPrev = node;
        node->pNext = node;
        T* head = Tree.Insert(node);
        if (head)
        {
            node->pNext = head->pNext;
            node->pPrev = head;
            head->pNext = node;
            node->pNext->pPrev = node;
        }
    }

private:
    RadixTree<T, Accessor> Tree;
};

class AllocLite
{
    typedef DualTNode FreeNode;
    struct SizeAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  n->Size;     }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->Child[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->Child[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->Child[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->Parent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->Parent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->Parent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->Child[i] = c; }
        static void ClearLinks(FreeNode* n) { n->Parent = n->Child[0] = n->Child[1] = 0; }
    };
    struct AddrAccessor
    {
        static       UPInt      GetKey     (const FreeNode* n)          { return  UPInt(n); }
        static       FreeNode*  GetChild   (      FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static const FreeNode*  GetChild   (const FreeNode* n, UPInt i) { return  n->AddrChild[i]; }
        static       FreeNode** GetChildPtr(      FreeNode* n, UPInt i) { return &n->AddrChild[i]; }
        static       FreeNode*  GetParent  (      FreeNode* n)          { return n->AddrParent; }
        static const FreeNode*  GetParent  (const FreeNode* n)          { return n->AddrParent; }
        static void SetParent (FreeNode* n, FreeNode* p)                { n->AddrParent   = p; }
        static void SetChild  (FreeNode* n, UPInt i, FreeNode* c)       { n->AddrChild[i] = c; }
        static void ClearLinks(FreeNode* n) { n->AddrParent = n->AddrChild[0] = n->AddrChild[1] = 0; }
    };
    typedef RadixTreeMulti<FreeNode, SizeAccessor>   SizeTreeType;
    typedef RadixTree     <FreeNode, AddrAccessor>   AddrTreeType;

public:
    void pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks);

private:
    UPInt           MinShift;
    UPInt           MinSize;
    UPInt           MinMask;
    SizeTreeType    SizeTree;
    AddrTreeType    AddrTree;
    UPInt           FreeBlocks;
};

void AllocLite::pushNode(FreeNode* node, TreeSeg* seg, UPInt blocks)
{
    node->Size = blocks;
    node->ParentSeg = seg;
    FUN_142121c20(&SizeTree, node);
    AddrTree.Insert(node);
    FreeBlocks += blocks;
}

}}
}   // namespace f4m_1421224f0

// @f4 0x142122580
namespace f4m_142122580 {
struct Context_142122580
{
    uint64_t shift;                      
};

struct Info_142122580
{
    uint64_t unk00;                      
    uint64_t unk08;                      
    uint64_t unk10;                      
    uint64_t unk18;                      
    uint64_t unk20;                      
    uint64_t unk28;                      
    uint64_t unk30;                      
    uint64_t unk38;                      
    uint64_t unk40;                      
    uint64_t unk48;                      
};

void FUN_1421224f0(Context_142122580* context, void* location, uint64_t data, uint64_t count);

void FUN_142122580(Context_142122580* context, Info_142122580* info, uintptr_t start, uintptr_t length)
{
    uint64_t capacity = info->unk48;
    uint64_t data = info->unk40;
    uint64_t shift = context->shift;
    uintptr_t infoAddress = reinterpret_cast<uintptr_t>(info);

    uintptr_t offset = start - infoAddress;
    uintptr_t tail = (capacity << shift) - start - length + infoAddress;

    if (offset != 0)
    {
        FUN_1421224f0(context, info, data, offset >> shift);
    }

    if (tail != 0)
    {
        FUN_1421224f0(context, reinterpret_cast<void*>(start + length), data, tail >> context->shift);
    }
}
}   // namespace f4m_142122580

// @f4 0x142122610
namespace f4m_142122610 {
// src: PC_PDB_2019 0x142122610
//
// Scaleform::HeapPT::AllocLite::visitTree: walks the size tree recursively and
// reports every block of the circular sibling list through the memory visitor.

class TreeSeg;
class HeapSegment;
class MemVisitor;

struct ListNodeBase {
    void* m_pPrev;
    void* m_pNext;
};

struct DualTNode : ListNodeBase {
    DualTNode* Parent;         // 0x10
    DualTNode* Child[2];       // 0x18
    DualTNode* AddrParent;     // 0x28
    DualTNode* AddrChild[2];   // 0x30
    TreeSeg* ParentSeg;        // 0x40
    unsigned long long Size;   // 0x48
};

class TreeSeg {
public:
    char m_pad[0x20];
    unsigned long long m_data;  // 0x20
    unsigned long long m_used;  // 0x28
};

class MemVisitor {
public:
    enum Category {
        CATEGORY_DEFAULT = 0
    };

    virtual void unused();
    virtual void visit(HeapSegment* pSegment, DualTNode const* pNode, unsigned long long size, Category cat);
};

class HeapSegment {
public:
    char m_pad0[0x10];              // 0x00
    unsigned long long SelfSize;    // 0x10
    unsigned long SegType;          // 0x18
    unsigned long Alignment;        // 0x1c
    unsigned long long UseCount;    // 0x20
    void* pHeap;                    // 0x28
    unsigned long long DataSize;    // 0x30
    unsigned char* pData;           // 0x38
};

class AllocLite {
public:
    unsigned long long MinShift;  // 0x00
};

void FUN_142122610(AllocLite const* self, DualTNode const* root, HeapSegment* seg, MemVisitor* visitor, MemVisitor::Category cat)
{
    if (!root)
        return;

    do {
        FUN_142122610(self, root->Child[0], seg, visitor, cat);

        DualTNode const* pNode = root;
        do {
            seg->DataSize = pNode->ParentSeg->m_used;
            seg->pData = (unsigned char*)pNode->ParentSeg->m_data;
            visitor->visit(seg, pNode, pNode->Size << self->MinShift, cat);
            pNode = (DualTNode const*)pNode->m_pNext;
        } while (pNode != root);

        root = root->Child[1];
    } while (root);
}
}   // namespace f4m_142122610

// @f4 0x1421226d0
namespace f4m_1421226d0 {
// src: PC_PDB_2019 0x1421226d0
namespace Scaleform {

typedef unsigned __int64 UPInt;

enum { Heap_PageShift = 12, Heap_PageSize = 1 << Heap_PageShift, Heap_PageMask = Heap_PageSize - 1 };

namespace Heap {
class HeapSegment;
class SegVisitor
{
public:
    virtual ~SegVisitor() {}
    virtual void Visit(unsigned cat, HeapSegment* heap, UPInt addr, UPInt size) = 0;
};
}

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace HeapPT {

class TreeSeg;

struct DualTNode : public ListNode<DualTNode>
{
    DualTNode* Parent;
    DualTNode* Child[2];
    DualTNode* AddrParent;
    DualTNode* AddrChild[2];
    TreeSeg* ParentSeg;
    UPInt Size;
};

class AllocLite
{
    void visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const;

    UPInt MinShift;
    UPInt MinSize;
    UPInt MinMask;
};

void AllocLite::visitUnusedInTree(const DualTNode* root, Heap::SegVisitor* visitor, unsigned cat) const
{
    if (root)
    {
        visitUnusedInTree(root->Child[0], visitor, cat);
        const DualTNode* node = root;
        do
        {
            UPInt start = (UPInt(node) + Heap_PageMask) & ~UPInt(Heap_PageMask);
            UPInt end   = (UPInt(node) + (node->Size << MinShift)) & ~UPInt(Heap_PageMask);
            if (start + Heap_PageSize <= end)
                visitor->Visit(cat, 0, start, end - start);
            node = node->pNext;
        }
        while (node != root);
        visitUnusedInTree(root->Child[1], visitor, cat);
    }
}

}
}
}   // namespace f4m_1421226d0

// @f4 0x1421227a0
namespace f4m_1421227a0 {
struct ShiftArg_1421227a0 {
    uint64_t shiftCount;                 
};

struct RangeSource_1421227a0 {
    uint8_t unk00[0x48];                 
    uint64_t elementCount;               
};

struct RangeTarget_1421227a0 {
    virtual void unk00() = 0;
    virtual void unk08(uint32_t first, uint32_t second, void* begin, uint64_t length) = 0;
};

void FUN_1421227a0(ShiftArg_1421227a0* shiftArg, RangeSource_1421227a0* source, RangeTarget_1421227a0* target, uint32_t first)
{
    uint64_t shift = shiftArg->shiftCount;
    uint64_t base = (uint64_t)source;
    uint64_t byteCount = source->elementCount << shift;
    uint64_t begin = (base + 0xfff) & ~0xfffULL;
    uint64_t end = (base + byteCount) & ~0xfffULL;
    if (begin + 0x1000 > end)
        return;
    target->unk08(first, 0, (void*)begin, end - begin);
}
}   // namespace f4m_1421227a0

// @f4 0x142122800
namespace f4m_142122800 {
extern uint64_t DAT_14657d378;
extern uint32_t DAT_14657d380;
extern double DAT_142c68f10;

uint64_t FUN_142122850();

double FUN_142122800()
{
    if ((DAT_14657d380 & 1) == 0)
    {
        DAT_14657d380 |= 1;
        DAT_14657d378 = FUN_142122850();
    }
    uint64_t elapsed = FUN_142122850() - DAT_14657d378;
    return (double)elapsed * DAT_142c68f10;
}
}   // namespace f4m_142122800

// @f4 0x142122850
namespace f4m_142122850 {
struct CounterTarget_142122930;

struct TimerProvider_142122850
{
    virtual void unk00();
    virtual void unk08();
    virtual uint64_t unk10(uint64_t counter);   
    virtual uint64_t unk18(uint64_t frequency); 
};

extern CounterTarget_142122930* DAT_14657d370;
extern uint64_t DAT_14657d388;

uint64_t FUN_142122850()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    TimerProvider_142122850* provider = (*reinterpret_cast<TimerProvider_142122850**>(&DAT_14657d370));
    uint64_t ticks;
    if (provider != 0)
    {
        ticks = provider->unk10(counter.QuadPart);
        provider = (*reinterpret_cast<TimerProvider_142122850**>(&DAT_14657d370));
    }
    else
    {
        ticks = counter.QuadPart;
    }

    uint64_t frequency = DAT_14657d388;
    if (frequency == 0)
    {
        LARGE_INTEGER freq;
        QueryPerformanceFrequency(&freq);
        frequency = freq.QuadPart;
        provider = (*reinterpret_cast<TimerProvider_142122850**>(&DAT_14657d370));
        DAT_14657d388 = frequency;
    }

    if (provider != 0)
        frequency = provider->unk18(frequency);

    return ticks * 1000000 / frequency;
}
}   // namespace f4m_142122850

// @f4 0x1421228e0
namespace f4m_1421228e0 {
struct LARGE_INTEGER_1421228e0
{
    int64_t QuadPart;
};
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceFrequency(LARGE_INTEGER_1421228e0* lpFrequency);

namespace Scaleform
{
class Timer
{
public:
    class TimerOverride
    {
    public:
        virtual void Slot0();
        virtual void Slot1();
        virtual void Slot2();
        virtual uint64_t GetRawFrequency(uint64_t frequency);
    };

    static uint64_t GetRawFrequency();
};
}

extern Scaleform::Timer::TimerOverride* DAT_14657d370;
extern uint64_t DAT_14657d388;

// src: PC_PDB_2019 0x1421228e0
uint64_t Scaleform::Timer::GetRawFrequency()
{
    LARGE_INTEGER_1421228e0 freq;
    if (!DAT_14657d388)
    {
        QueryPerformanceFrequency(&freq);
        DAT_14657d388 = freq.QuadPart;
    }
    if (DAT_14657d370)
        return DAT_14657d370->GetRawFrequency(DAT_14657d388);
    return DAT_14657d388;
}
}   // namespace f4m_1421228e0

// @f4 0x142122930
namespace f4m_142122930 {
struct CounterTarget_142122930
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual uint64_t unk10(uint64_t counter) = 0;
};

extern CounterTarget_142122930* DAT_14657d370;

uint64_t FUN_142122930()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);

    CounterTarget_142122930* target = DAT_14657d370;
    if (target != 0)
        return target->unk10(counter.QuadPart);

    return counter.QuadPart;
}
}   // namespace f4m_142122930

// @f4 0x142122970
namespace f4m_142122970 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64(void);

namespace Scaleform
{

class Timer
{
public:
    static unsigned __int64 GetTicks();
};

// src: PC_PDB_2019 0x142122970
unsigned __int64 Timer::GetTicks()
{
    return GetTickCount64() * 1000;
}

}
}   // namespace f4m_142122970

// @f4 0x142122990
namespace f4m_142122990 {
extern void (*DAT_142c17510)(void);

void FUN_142122990(void)
{
    DAT_142c17510();
    return;
}
}   // namespace f4m_142122990

// @f4 0x1421229a0
namespace f4m_1421229a0 {
extern void* DAT_14657d370;

void* FUN_1421229a0()
{
    return DAT_14657d370;
}
}   // namespace f4m_1421229a0

// @f4 0x1421229b0
namespace f4m_1421229b0 {
extern void* DAT_14657d370;

void FUN_1421229b0(void* apArg1)
{
    DAT_14657d370 = apArg1;
}
}   // namespace f4m_1421229b0

// @f4 0x1421229c0
namespace f4m_1421229c0 {
// src: PC_PDB_2019 0x1421229c0
// Scaleform::Timer::TicksToSeconds

namespace Scaleform {

class Timer
{
public:
    static double TicksToSeconds(unsigned __int64 ticks);
};

double Timer::TicksToSeconds(unsigned __int64 ticks)
{
    return static_cast<double>(ticks) * 1.0e-6;
}

} // namespace Scaleform
}   // namespace f4m_1421229c0

// @f4 0x1421229e0
namespace f4m_1421229e0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421229e0() {
}
}   // namespace f4m_1421229e0

// @f4 0x1421229f0
namespace f4m_1421229f0 {
// Empty stub: returns immediately without touching any state.
void FUN_1421229f0() {
}
}   // namespace f4m_1421229f0

// @f4 0x142122a00
namespace f4m_142122a00 {
struct Obj_142122a00
{
    void* FUN_142122a00();
};

void* Obj_142122a00::FUN_142122a00()
{
    return this;
}
}   // namespace f4m_142122a00

// @f4 0x142122a10
namespace f4m_142122a10 {
namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(uint64_t size, uint64_t flags);   // 0x50
};

struct StringData
{
    uint64_t Size;          // 0x00
    volatile int32_t RefCount;   // 0x08
    char Data[1];           // 0x0c
};

extern StringData DAT_143867c98;
extern long DAT_143867ca0;
extern MemoryHeap* DAT_146577eb0;

class String
{
public:
    struct InitStruct
    {
        virtual void Slot0() const;
        virtual void InitString(char* buffer, uint64_t size) const = 0;
    };

    String(const InitStruct& src, uint64_t size);

    uintptr_t HeapTypeBits;     // 0x00
};

// src: PC_PDB_2019 0x142122a10
String::String(const InitStruct& src, uint64_t size)
{
    StringData* data;
    if (size == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        data = &DAT_143867c98;
    }
    else
    {
        data = (StringData*)DAT_146577eb0->Alloc(size + 0x10, 0);
        data->Data[size] = 0;
        data->RefCount = 1;
        data->Size = size;
    }
    HeapTypeBits = (uintptr_t)data;
    src.InitString(((StringData*)(HeapTypeBits & ~(uintptr_t)3))->Data, size);
}
}
}   // namespace f4m_142122a10

// @f4 0x142122aa0
namespace f4m_142122aa0 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void vf00() = 0;
    virtual void vf01() = 0;
    virtual void vf02() = 0;
    virtual void vf03() = 0;
    virtual void vf04() = 0;
    virtual void vf05() = 0;
    virtual void vf06() = 0;
    virtual void vf07() = 0;
    virtual void vf08() = 0;
    virtual void vf09() = 0;
    virtual void vf10() = 0;
    virtual void vf11() = 0;
    virtual void vf12() = 0;
    virtual void vf13() = 0;
    virtual void vf14() = 0;
    virtual MemoryHeap* GetHeapByAddress(void const* p) = 0;
};
extern MemoryHeap* DAT_146577eb0;

class String
{
protected:
    enum { Flag_LengthIsSizeShift = 63 };

    struct DataDesc
    {
        unsigned __int64 Size;
        volatile long RefCount;
        char Data[1];

        void AddRef() { _InterlockedExchangeAdd(&RefCount, 1); }
        unsigned __int64 GetSize() const { return Size & 0x7fffffffffffffffULL; }
        unsigned __int64 GetLengthFlag() const { return Size & 0x8000000000000000ULL; }
    };

    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };

    union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    };
    typedef union {
        DataDesc* pData;
        unsigned __int64 HeapTypeBits;
    } DataDescUnion;

    HeapType GetHeapType() const { return (HeapType)(HeapTypeBits & HT_Mask); }

    DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(unsigned __int64)HT_Mask);
        return u.pData;
    }

    DataDesc* AllocDataCopy1(MemoryHeap* pheap, unsigned __int64 size,
                             unsigned __int64 lengthIsSize, char const* pdata,
                             unsigned __int64 copySize);

public:
    String(String const& src);
};

class StringDH : public String
{
public:
    MemoryHeap* pHeap;
    MemoryHeap* GetHeap() const { return pHeap; }
};

// src: PC_PDB_2019 0x142122aa0
String::String(String const& src)
{
    DataDesc* pdata = src.GetData();

    MemoryHeap* pheap = 0;
    switch (src.GetHeapType())
    {
    case HT_Global:
        pheap = DAT_146577eb0;
        break;
    case HT_Local:
        pheap = DAT_146577eb0->GetHeapByAddress(&src);
        break;
    case HT_Dynamic:
        pheap = ((StringDH const*)&src)->GetHeap();
        break;
    default:
        break;
    }

    if (pheap == DAT_146577eb0)
    {
        pData = pdata;
        pData->AddRef();
    }
    else
    {
        unsigned __int64 size = pdata->GetSize();
        pData = AllocDataCopy1(DAT_146577eb0, size, pdata->GetLengthFlag(),
                               pdata->Data, size);
    }
}

} // namespace Scaleform
}   // namespace f4m_142122aa0

// @f4 0x142122b50
namespace f4m_142122b50 {
struct Object_1421275e0;

struct StringData_142122b50 {
    size_t length;                                  
    uint32_t refCount;                              
    char chars[1];                                  
};

struct Source_142122b50 {
    const char* name;                               
    size_t length;                                  
};

struct Allocator_142122b50 {
    virtual void unk00() = 0;                       
    virtual void unk08() = 0;                       
    virtual void unk10() = 0;                       
    virtual void unk18() = 0;                       
    virtual void unk20() = 0;                       
    virtual void unk28() = 0;                       
    virtual void unk30() = 0;                       
    virtual void unk38() = 0;                       
    virtual void unk40() = 0;                       
    virtual void unk48() = 0;                       
    virtual void* unk50(size_t size, uint32_t flags) = 0; 
};

extern char DAT_142c4bb83;
extern void* DAT_143867c98;
extern long DAT_143867ca0;
extern Object_1421275e0* DAT_146577eb0;

StringData_142122b50** FUN_142122b50(StringData_142122b50** out, const Source_142122b50* source)
{
    const char* name = source->name;
    size_t length = source->length;
    const char* text = name != 0 ? name : &DAT_142c4bb83;

    StringData_142122b50* data;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        data = reinterpret_cast<StringData_142122b50*>(&DAT_143867c98);
    }
    else
    {
        data = (StringData_142122b50*)(*reinterpret_cast<Allocator_142122b50**>(&DAT_146577eb0))->unk50(length + 0x10, 0);
        data->chars[length] = 0;
        data->refCount = 1;
        data->length = length;
    }

    memcpy(data->chars, text, length);
    *out = data;
    return out;
}
}   // namespace f4m_142122b50

// @f4 0x142122bf0
namespace f4m_142122bf0 {
namespace Scaleform
{
class MemoryHeap;
extern MemoryHeap* DAT_146577eb0;

class String
{
public:
    struct DataDesc
    {
        uint64_t Size;
        volatile int32_t RefCount;
        char Data[1];
    };

    String(const char* pdata1, const char* pdata2, const char* pdata3);

    DataDesc* pData;

protected:
    DataDesc* AllocDataCopy2(MemoryHeap* pheap, uint64_t size, uint64_t flags, const char* str1, uint64_t len1, const char* str2, uint64_t len2);
};

// src: PC_PDB_2019 0x142122bf0
String::String(const char* pdata1, const char* pdata2, const char* pdata3)
{
    uint64_t len1 = pdata1 ? strlen(pdata1) : 0;
    uint64_t len2 = pdata2 ? strlen(pdata2) : 0;
    uint64_t len3 = pdata3 ? strlen(pdata3) : 0;
    DataDesc* data = AllocDataCopy2(DAT_146577eb0, len1 + len2 + len3, 0, pdata1, len1, pdata2, len2);
    memcpy(data->Data + len1 + len2, pdata3, len3);
    pData = data;
}
}
}   // namespace f4m_142122bf0

// @f4 0x142122cc0
namespace f4m_142122cc0 {
struct Object_1421275e0;

struct Allocator_142122cc0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void* unk50(size_t size, uint32_t flags) = 0;
};

struct String_142122cc0
{
    size_t length;      
    uint32_t refCount;  
    char data[1];       
};

extern Object_1421275e0* DAT_146577eb0;
extern long DAT_143867ca0;
extern void* DAT_143867c98;

String_142122cc0** FUN_142122cc0(String_142122cc0** out, const char* str)
{
    size_t length;
    if (str != 0)
        length = strlen(str);
    else
        length = 0;

    String_142122cc0* result;
    if (length != 0)
    {
        result = static_cast<String_142122cc0*>((*reinterpret_cast<Allocator_142122cc0**>(&DAT_146577eb0))->unk50(length + 0x10, 0));
        result->data[length] = 0;
        result->refCount = 1;
        result->length = length;
    }
    else
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        result = reinterpret_cast<String_142122cc0*>(&DAT_143867c98);
    }

    memcpy(result->data, str, length);
    *out = result;
    return out;
}
}   // namespace f4m_142122cc0

// @f4 0x142122d60
namespace f4m_142122d60 {
struct Object_1421275e0;

struct Allocator_142122d60
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(uint64_t size, uint32_t flags);
};

struct StringObject_142122d60
{
    uint64_t length;           
    uint32_t refCount;         
    char data[1];              
};

extern Object_1421275e0* DAT_146577eb0;
extern void* DAT_143867c98;
extern long DAT_143867ca0;

StringObject_142122d60** FUN_142122d60(StringObject_142122d60** out, const void* source, uint64_t length)
{
    StringObject_142122d60* result;
    if (length == 0)
    {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        result = reinterpret_cast<StringObject_142122d60*>(&DAT_143867c98);
    }
    else
    {
        result = (StringObject_142122d60*)(*reinterpret_cast<Allocator_142122d60**>(&DAT_146577eb0))->unk50(length + 0x10, 0);
        result->data[length] = 0;
        result->refCount = 1;
        result->length = length;
    }
    memcpy(result->data, source, length);
    *out = result;
    return out;
}
}   // namespace f4m_142122d60

// @f4 0x142122df0
namespace f4m_142122df0 {
extern void *DAT_143867c98;
extern long DAT_143867ca0;

void FUN_1421239a0();

struct UnkObject_142122df0 {
    void *vftable;   
};

UnkObject_142122df0 *FUN_142122df0(UnkObject_142122df0 *object, void *tag)
{
    object->vftable = &DAT_143867c98;
    _InterlockedExchangeAdd(&DAT_143867ca0, 1);
    if (tag != 0)
        FUN_1421239a0();
    return object;
}
}   // namespace f4m_142122df0

// @f4 0x142122e30
namespace f4m_142122e30 {
struct Object_1421275e0;

struct StringView_142122e30
{
    const char* text;       
    size_t length;          
};

struct StringObject_142122e30
{
    size_t length;          
    uint32_t refCount;      
    char data[1];           
};

struct Allocator_142122e30
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, uint32_t flags);
};

extern Object_1421275e0* DAT_146577eb0;
extern void* DAT_143867c98;
extern long DAT_143867ca0;

StringObject_142122e30** FUN_142122e30(StringObject_142122e30** out, const StringView_142122e30* view)
{
    size_t length = view->length;
    const char* text = view->text;
    StringObject_142122e30* object;

    if (length == 0) {
        _InterlockedExchangeAdd(&DAT_143867ca0, 1);
        object = reinterpret_cast<StringObject_142122e30*>(&DAT_143867c98);
    } else {
        Allocator_142122e30* allocator = (*reinterpret_cast<Allocator_142122e30**>(&DAT_146577eb0));
        object = (StringObject_142122e30*)allocator->unk50(length + 0x10, 0);
        object->data[length] = 0;
        object->refCount = 1;
        object->length = length;
    }

    memcpy(&object->data, text, length);
    *out = object;
    return out;
}
}   // namespace f4m_142122e30

// @f4 0x142122ec0
namespace f4m_142122ec0 {
namespace Scaleform {
class String {
public:
    struct DataDesc { size_t Size; volatile long RefCount; };
    String();
    uintptr_t HeapTypeBits;
};
}
extern Scaleform::String::DataDesc DAT_143867c98;   // String::NullData
extern volatile long DAT_143867ca0;                 // String::NullData.RefCount

// src: PC_PDB_2019 0x142122ec0
Scaleform::String::String() {
    HeapTypeBits = reinterpret_cast<uintptr_t>(&DAT_143867c98);
    _InterlockedExchangeAdd(&DAT_143867ca0, 1);
}
}   // namespace f4m_142122ec0

// @f4 0x142122ee0
namespace f4m_142122ee0 {
extern char DAT_142c4bb83;

struct SourceDesc_142122ee0 {
    const char* name;     
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint8_t flag;         
};

struct Target_142122ee0 {
    uint64_t unk00;       
    uint64_t unk08;       
    uint64_t unk10;       
    uint64_t unk18;       
    uint8_t flag;         
    uint64_t unk28;       
};

void FUN_142124340(Target_142122ee0* target, const char* name, uint64_t arg);

Target_142122ee0* FUN_142122ee0(Target_142122ee0* target, SourceDesc_142122ee0* source, uint64_t arg)
{
    Target_142122ee0* self = target;
    self->unk18 = 0x200;
    self->unk28 = arg;
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->flag = 0;

    const char* name = source->name;
    uint64_t extra = source->unk08;
    const char* chosen = name != 0 ? name : &DAT_142c4bb83;
    FUN_142124340(self, chosen, extra);

    self->flag = source->flag;
    return self;
}
}   // namespace f4m_142122ee0

// @f4 0x142122f40
namespace f4m_142122f40 {
extern void FUN_142124340(uint64_t, uint64_t, uint64_t);

uint64_t * FUN_142122f40(uint64_t *argument1,uint64_t *argument2,uint64_t argument3)
{
  argument1[5] = argument3;
  argument1[3] = 0x200;
  *argument1 = 0;
  argument1[1] = 0;
  argument1[2] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  FUN_142124340((uint64_t)(argument1), (uint64_t)((int64_t)(*argument2 & 0xfffffffffffffffc) + 0xc), (uint64_t)(*(uint64_t *)(*argument2 & 0xfffffffffffffffc) & 0x7fffffffffffffff));
  return argument1;
}
}   // namespace f4m_142122f40

// @f4 0x142122f90
namespace f4m_142122f90 {
// src: PC_PDB_2019 0x142122f90 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

namespace Scaleform { class MemoryHeap; }

namespace Scaleform {
class StringBuffer
{
public:
    StringBuffer(Scaleform::MemoryHeap*);

    void* pData;   // 00 char*
    unsigned __int64 Size;   // 08
    unsigned __int64 BufferSize;   // 10
    unsigned __int64 GrowSize;   // 18
    bool LengthIsSize;   // 20
    void* pHeap;   // 28 Scaleform::MemoryHeap*
};
}


Scaleform::StringBuffer::StringBuffer(Scaleform::MemoryHeap* pheap)
    : pData(0), Size(0), BufferSize(0), GrowSize((unsigned __int64)0x200), LengthIsSize(false), pHeap((void*)pheap)
{
}
}   // namespace f4m_142122f90

// @f4 0x142122fb0
namespace f4m_142122fb0 {
namespace Scaleform
{
class MemoryHeap;

class StringBuffer
{
public:
    StringBuffer(const char* data, MemoryHeap* pheap);
    void Resize(unsigned __int64 _size);

    char* pData;
    unsigned __int64 Size;
    unsigned __int64 BufferSize;
    unsigned __int64 GrowSize;
    bool LengthIsSize;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x142122fb0
StringBuffer::StringBuffer(const char* data, MemoryHeap* pheap)
    : pData(0)
    , Size(0)
    , BufferSize(0)
    , GrowSize(512)
    , LengthIsSize(false)
    , pHeap(pheap)
{
    const char* pstr = data ? data : "";
    unsigned __int64 len = strlen(pstr);
    Resize(len);
    memcpy(pData, pstr, len);
}
}
}   // namespace f4m_142122fb0
