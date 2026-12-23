// src/f4staging/f4blk_1422f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422f30e0
namespace f4m_1422f30e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x1ff];
    void* m208; // +0x208
    unsigned char m210; // +0x210
    uint8_t pad211[0x1ff];
    void* m410; // +0x410
    unsigned char m418; // +0x418
    uint8_t pad419[0x1ff];
    void* m618; // +0x618
};

void FUN_142936d38(void*, int, int);

void FUN_1422f30e0(Object* apArg1)
{
    apArg1->m0 = 0;
    FUN_142936d38(&apArg1->m8, 0, 0x200);
    apArg1->m208 = 0;
    FUN_142936d38(&apArg1->m210, 0, 0x200);
    apArg1->m410 = 0;
    FUN_142936d38(&apArg1->m418, 0, 0x200);
    apArg1->m618 = 0;
}
}   // namespace f4m_1422f30e0

// @f4 0x1422f31f0
namespace f4m_1422f31f0 {
namespace Scaleform {

namespace Heap {
class SegVisitor;
class MemVisitor
{
public:
    enum Category { Category_Heap };
    virtual void v0();
    virtual void Visit(const SegVisitor* seg, unsigned __int64 start, unsigned __int64 size, Category cat);
};
}

namespace HeapPT {

struct BinLNode
{
    char pad00[8];
    BinLNode* pNext;                    // 0x08
    const Heap::SegVisitor* pSegment;   // 0x10
    uint32_t Size;                      // 0x18
    uint32_t pad1c;
    unsigned __int64 BigSize;           // 0x20
};

struct BinTNode;

struct ListBin
{
    unsigned __int64 Mask;
    BinLNode* Roots[64];
};

struct TreeBin
{
    unsigned __int64 Mask;
    BinTNode* Roots[64];
};

class FreeBin
{
public:
    void VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const;
private:
    void visitTree(const BinTNode* root, Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const;

    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    unsigned __int64 FreeBlocks;
};

// src: PC_PDB_2019 0x1422f31f0
void FreeBin::VisitMem(Heap::MemVisitor* visitor, unsigned __int64 shift, Heap::MemVisitor::Category cat) const
{
    for (unsigned i = 0; i < 64; ++i)
    {
        const BinLNode* root = ListBin1.Roots[i];
        const BinLNode* node = root;
        if (node)
        {
            do
            {
                visitor->Visit(node->pSegment, (unsigned __int64)node, (unsigned __int64)node->Size << shift, cat);
                node = node->pNext;
            } while (node != root);
        }
        root = ListBin2.Roots[i];
        node = root;
        if (node)
        {
            do
            {
                unsigned __int64 size = node->Size;
                if (size >= 0x41)
                    size = node->BigSize;
                visitor->Visit(node->pSegment, (unsigned __int64)node, size << shift, cat);
                node = node->pNext;
            } while (node != root);
        }
        visitTree(TreeBin1.Roots[i], visitor, shift, cat);
    }
}

}
}
}   // namespace f4m_1422f31f0

// @f4 0x1422f32f0
namespace f4m_1422f32f0 {
// src: PC_PDB_2019 (Scaleform HeapPT free bins)
namespace Scaleform {

typedef unsigned __int64 UPInt;

enum { Heap_PageShift = 12, Heap_PageSize = 1 << Heap_PageShift, Heap_PageMask = Heap_PageSize - 1 };

class MemoryHeap;

namespace Heap {
class SegVisitor
{
public:
    virtual ~SegVisitor() {}
    virtual void Visit(unsigned cat, MemoryHeap* heap, UPInt addr, UPInt size) = 0;
};
}

template<class T> struct ListNode
{
    T* pPrev;
    T* pNext;
};

namespace HeapPT {

struct HeapSegment
{
    char Header[0x28];
    MemoryHeap* pHeap;          // 28
};

struct BinLNode : public ListNode<BinLNode>
{
    HeapSegment* pSegment;      // 10
    unsigned ShortSize;         // 18
    unsigned Filler;            // 1C
    UPInt Size;                 // 20
};

struct BinTNode;

struct ListBin
{
    UPInt Mask;
    BinLNode* Roots[64];
};

struct TreeBin
{
    UPInt Mask;
    BinTNode* Roots[64];
};

class FreeBin
{
public:
    enum { BinSize = 64 };

    static UPInt GetSize(const void* node)
    {
        UPInt size = ((const BinLNode*)node)->ShortSize;
        if (size >= BinSize + 1)
            size = ((const BinLNode*)node)->Size;
        return size;
    }

    void VisitUnused(Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const;

private:
    void visitUnusedNode(const BinLNode* root, Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const
    {
        const BinLNode* node = root;
        if (node && (GetSize(node) << shift) >= Heap_PageSize)
        {
            do
            {
                UPInt start = (UPInt(node) + Heap_PageMask) & ~UPInt(Heap_PageMask);
                UPInt end   = (UPInt(node) + (GetSize(node) << shift)) & ~UPInt(Heap_PageMask);
                if (start + Heap_PageSize <= end)
                    visitor->Visit(cat, node->pSegment->pHeap, start, end - start);
                node = node->pNext;
            }
            while (node != root);
        }
    }

    void visitUnusedInTree(const BinTNode* root, Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const;

    ListBin ListBin1;
    ListBin ListBin2;
    TreeBin TreeBin1;
    UPInt FreeBlocks;
};

// src: PC_PDB_2019 0x1422f32f0
void FreeBin::VisitUnused(Heap::SegVisitor* visitor, UPInt shift, unsigned cat) const
{
    for (UPInt i = 0; i < BinSize; ++i)
    {
        visitUnusedNode(ListBin1.Roots[i], visitor, shift, cat);
        visitUnusedNode(ListBin2.Roots[i], visitor, shift, cat);
        visitUnusedInTree(TreeBin1.Roots[i], visitor, shift, cat);
    }
}

}
}
}   // namespace f4m_1422f32f0

// @f4 0x1422f3500
namespace f4m_1422f3500 {
namespace Scaleform {

namespace Heap {
struct HeapSegment;
class MemVisitor {
public:
    enum Category {
        Cat_General = 0
    };
    virtual ~MemVisitor() {}
    virtual void Visit(const HeapSegment* seg, size_t ptr, size_t size, Category cat) = 0;
};
} // namespace Heap

namespace HeapPT {

struct BinLNode {
    BinLNode* pPrev;
    BinLNode* pNext;
    Heap::HeapSegment* pSegment;
    size_t ShortSize;
};

struct BinTNode : public BinLNode {
    size_t Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    size_t Index;
};

class FreeBin {
    uint8_t data[1568];

    // src: PC_PDB_2019 0x1422f3500
    void visitTree(
        const BinTNode* root,
        Heap::MemVisitor* visitor,
        unsigned __int64 shift,
        Heap::MemVisitor::Category cat) const;
};

void FreeBin::visitTree(
    const BinTNode* root,
    Heap::MemVisitor* visitor,
    unsigned __int64 shift,
    Heap::MemVisitor::Category cat) const {
    if (root) {
        visitTree(root->Child[0], visitor, shift, cat);
        const BinTNode* node = root;
        do {
            visitor->Visit(node->pSegment, reinterpret_cast<size_t>(node), node->Size << shift, cat);
            node = static_cast<const BinTNode*>(node->pNext);
        } while (node != root);
        visitTree(root->Child[1], visitor, shift, cat);
    }
}

} // namespace HeapPT
} // namespace Scaleform
}   // namespace f4m_1422f3500

// @f4 0x1422f35a0
namespace f4m_1422f35a0 {
namespace Scaleform { namespace Heap {
class SegVisitor
{
public:
    virtual void v00();
    virtual void Visit(unsigned int cat, void* pSeg, unsigned long long addr, unsigned long long size);
};
}
namespace HeapPT {
struct BinSeg { char unk00[0x28]; void* pData; };
struct BinLNode
{
    BinLNode* pPrev;
    BinLNode* pNext;
    BinSeg* pSegment;
    unsigned int sizeSmall;
};
struct BinTNode : BinLNode
{
    unsigned long long Size;
    BinTNode* Parent;
    BinTNode* Child[2];
    unsigned long long Index;
};
class FreeBin
{
public:
    char unk00[0x610];
    void FUN_1422f35a0(const BinTNode* root, Heap::SegVisitor* visitor, unsigned long long shift, unsigned int cat) const;
};
// src: PC_PDB_2019 0x1422f35a0
void FreeBin::FUN_1422f35a0(const BinTNode* root, Heap::SegVisitor* visitor, unsigned long long shift, unsigned int cat) const
{
    while (root)
    {
        FUN_1422f35a0(root->Child[0], visitor, shift, cat);
        const BinLNode* n = root;
        do
        {
            unsigned long long start = ((unsigned long long)n + 0xfff) & ~0xfffULL;
            unsigned long long size = n->sizeSmall;
            if (size >= 0x41)
                size = ((const BinTNode*)n)->Size;
            unsigned long long end = ((size << shift) + (unsigned long long)n) & ~0xfffULL;
            if (start + 0x1000 <= end)
                visitor->Visit(cat, n->pSegment->pData, start, end - start);
            n = n->pNext;
        } while (n != root);
        root = root->Child[1];
    }
}
}}
}   // namespace f4m_1422f35a0

// @f4 0x1422f36e0
namespace f4m_1422f36e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x168];
    unsigned char m168; // +0x168
    uint8_t pad169[0xc7];
    unsigned char m230; // +0x230
    uint8_t pad231[0x657];
    unsigned char m888; // +0x888
    uint8_t pad889[0x27];
    void* m8b0; // +0x8b0
    void* m8b8; // +0x8b8
};

struct Object2
{
    void* m0; // +0x0
};

extern Object2* DAT_1465819f0;
extern void* DAT_146591a08;
void FUN_14211e2e0(void*, int);
void FUN_1422f37e0(void*);
void FUN_14241d520(void*, void*, int, int);
void FUN_14241e510(void*, void*, int);

void* FUN_1422f36e0(Object* apArg1)
{
    FUN_1422f37e0(apArg1);
    FUN_14241d520(&apArg1->m168, apArg1, 0x8000, 0x2000);
    FUN_14241e510(&apArg1->m230, apArg1, 0x8000);
    FUN_14211e2e0(&apArg1->m888, 0);
    apArg1->m8b0 = 0;
    apArg1->m8b8 = 0;
    DAT_1465819f0->m0 = &apArg1->m168;
    DAT_146591a08 = apArg1;
    return apArg1;
}
}   // namespace f4m_1422f36e0

// @f4 0x1422f3770
namespace f4m_1422f3770 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
    void* m28; // +0x28
    void* m30; // +0x30
};

extern unsigned char DAT_142ee8c30[];
void FUN_1422f4500(Object*);

void* FUN_1422f3770(Object* apArg1)
{
    apArg1->m0 = DAT_142ee8c30;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = 0;
    FUN_1422f4500(apArg1);
    return apArg1;
}
}   // namespace f4m_1422f3770

// @f4 0x1422f38e0
namespace f4m_1422f38e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    uint8_t pad10[0x878];
    unsigned char m888; // +0x888
};

extern unsigned char DAT_142c54c78[];
void FUN_14211e360(void*);

void* FUN_1422f38e0(Object* apArg1)
{
    FUN_14211e360(&apArg1->m888);
    apArg1->m8 = DAT_142c54c78;
    apArg1->m0 = DAT_142c54c78;
    return DAT_142c54c78;
}
}   // namespace f4m_1422f38e0

// @f4 0x1422f3930
namespace f4m_1422f3930 {
void FUN_140003110(void *object);

extern void *DAT_142c54c78;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *FUN_1422f3930(UnkObject *object, unsigned char flags)
{
    object->vftable = &DAT_142c54c78;
    if (flags & 1)
        FUN_140003110(object);
    return object;
}
}   // namespace f4m_1422f3930

// @f4 0x1422f3960
namespace f4m_1422f3960 {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char DAT_142c54c78[];
void FUN_140003110(Object*, unsigned char);

void* FUN_1422f3960(Object* apArg1, unsigned char apArg2)
{
    apArg1->m8 = DAT_142c54c78;
    apArg1->m0 = DAT_142c54c78;
    if ((apArg2 & 1) != 0)
    {
        FUN_140003110(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace f4m_1422f3960

// @f4 0x1422f3990
namespace f4m_1422f3990 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void FUN_14241d6e0(void*);

void FUN_1422f3990(Object* apArg1)
{
    FUN_14241d6e0(apArg1->m8);
}
}   // namespace f4m_1422f3990

// @f4 0x1422f39a0
namespace f4m_1422f39a0 {
struct Counter_1422f39a0
{
    uint8_t unk000[0x148];   
    void* listener;          
    uint8_t unk150[0x10];    
    uint64_t counter;        
};

struct Listener_1422f39a0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
};

void FUN_1422f39a0(Counter_1422f39a0* self, uint64_t amount)
{
    self->counter += amount;
    Listener_1422f39a0* listener = (Listener_1422f39a0*)self->listener;
    listener->unk20();
}
}   // namespace f4m_1422f39a0

// @f4 0x1422f3a40
namespace f4m_1422f3a40 {
struct Object_1422f3a40
{
    uint64_t unk00;          
    void** unk08;            
    uint64_t unk10;          
    uint64_t unk18;          
    uint64_t minSize;        
    uint64_t maxSize;        
    uint64_t totalAllocated; 
};

struct Inner_1422f3a40
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* ptr, uint64_t size);
};

void FUN_1422f3a40(Object_1422f3a40* allocator, uint64_t offset, uint64_t size,
                   uint64_t* outPtr, uint64_t* outSize)
{
    uint64_t minSize = size;
    uint64_t threshold = 0x1000;
    if (minSize < threshold)
        minSize = threshold;

    uint64_t clamped = size;
    if (clamped < allocator->minSize)
        clamped = allocator->minSize;
    if (clamped > allocator->maxSize)
        clamped = allocator->maxSize;

    if (clamped < minSize)
        offset += minSize;

    *outPtr = offset;
    *outSize = clamped;

    void** innerPtr = allocator->unk08;
    allocator->totalAllocated += offset;
    Inner_1422f3a40* inner = (Inner_1422f3a40*)*innerPtr;
    inner->unk20((void*)offset, clamped);
}
}   // namespace f4m_1422f3a40

// @f4 0x1422f3a90
namespace f4m_1422f3a90 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

void FUN_1422f3a90(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  int64_t value2;

  value1 = *(uint64_t *)(argument1 + 0x150);
  value2 = ((argument2 + -1 + value1) / value1) * value1;
  *(int64_t *)(argument1 + 0x160) = *(int64_t *)(argument1 + 0x160) + value2;
                     ((Callback3V)(*(uint64_t *)(**(int64_t **)(argument1 + 0x140) + 0x20)))((uint64_t)(*(int64_t **)(argument1 + 0x140)), (uint64_t)(value2), (uint64_t)(*(uint64_t *)(argument1 + 0x158)));
  return;
}
}   // namespace f4m_1422f3a90

// @f4 0x1422f3ad0
namespace f4m_1422f3ad0 {
// src: PC_PDB_2019 0x1422f3ad0

namespace Scaleform {
    namespace HeapPT {
        class Allocator {
        public:
            virtual void Method0();
            virtual void Method1();
            virtual void Method2();
            virtual void Method3();
            virtual void Method4();
            virtual void Method5();
            virtual void Method6();
            virtual void* Alloc(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);
        };

        class SysAllocWrapper {
        public:
            virtual void* AllocSysDirect(unsigned long long size, unsigned long long align,
                unsigned long long* param1, unsigned long long* param2);

        private:
            char m_pad[0x140];
            Allocator* m_allocator;
            char m_pad2[0x160 - 0x150];
            unsigned long long m_totalSize;
        };
    }
}

void* Scaleform::HeapPT::SysAllocWrapper::AllocSysDirect(unsigned long long size,
    unsigned long long align, unsigned long long* param1, unsigned long long* param2) {
    m_totalSize += size;
    return m_allocator->Alloc(size, align, param1, param2);
}
}   // namespace f4m_1422f3ad0
