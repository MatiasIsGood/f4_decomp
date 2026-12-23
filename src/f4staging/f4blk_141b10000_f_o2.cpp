// src/f4staging/f4blk_141b10000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

// @f4 0x141b1f110
namespace f4m_141b1f110 {
class HeapBlock {
public:
    unsigned __int64 GetSize() const { return uiHeader & 0x1fffffffffffffffull; }
    bool IsFree() const { return (uiHeader >> 62) & 1; }

    unsigned __int64 uiHeader;
    HeapBlock* pPrev;
    HeapBlock* pNext;
    void* pUnk18;
};

struct HeapBlockFreeHead;

struct BSCriticalSection {
    char data[40];
};

class IMemoryHeap {
public:
    virtual ~IMemoryHeap();
    virtual void Vfn01();  virtual void Vfn02();  virtual void Vfn03();
    virtual void Vfn04();  virtual void Vfn05();  virtual void Vfn06();  virtual void Vfn07();
    virtual void Vfn08();  virtual void Vfn09();  virtual void Vfn10();  virtual void Vfn11();
    virtual void Vfn12();  virtual void Vfn13();  virtual void Vfn14();  virtual void Vfn15();
    virtual void Vfn16();  virtual void Vfn17();
    virtual unsigned __int64 Vfn18(char* apBase, unsigned __int64 auiCurrentSize, unsigned __int64 auiAmount);
};

class AbstractHeap : public IMemoryHeap {
protected:
    void RemoveBlockFromFreeList(HeapBlock* apBlock);
    void CleanEnd();

    BSCriticalSection CriticalSectionO;
    const char* pName;
    unsigned __int64 MinFreeBlockSize;
    unsigned int iPageSize;
    unsigned int iPageSizeFlag;
    unsigned __int64 MemHeapSize;
    unsigned __int64 iInitialSize;
    unsigned __int64 iCurrentSize;
    unsigned __int64 iWastedMemory;
    unsigned __int64 iMemAllocated;
    unsigned __int64 iMemAllocatedHigh;
    unsigned __int64 iBlockMemAllocated;
    char* pMemHeap;
    int iNumBlocks;
    HeapBlock* pBlockHead;
    HeapBlock* pBlockTail;
    int iNumFreeBlocks;
    bool bAllowDecommits;
    bool bSupportsSwapping;
    HeapBlock* SmallFreeListsA[32];
    HeapBlockFreeHead* LargeFreeTreeA[32];
};

// src: PC_PDB_2019 0x141b1f110
void AbstractHeap::CleanEnd()
{
    char* pEnd = pMemHeap + iMemAllocated;
    HeapBlock* pBlock = pBlockTail;
    HeapBlock* pFirst = pBlockHead;
    while (pBlock) {
        if (!pBlock->IsFree() || (char*)(pBlock + 1) + pBlock->GetSize() != pEnd)
            break;
        RemoveBlockFromFreeList(pBlock);
        pEnd -= sizeof(HeapBlock) + ((pBlock->GetSize() + 15) & ~15ull);
        --iNumBlocks;
        if (pFirst == pBlock) {
            pBlock = 0;
            pBlockHead = 0;
            break;
        }
        pBlock = pBlock->pPrev;
    }
    pBlockTail = pBlock;
    iMemAllocated = pEnd - pMemHeap;

    if (iPageSize) {
        unsigned __int64 uiExcess = iCurrentSize - iMemAllocated;
        if (iCurrentSize - uiExcess < iInitialSize)
            uiExcess = iCurrentSize - iInitialSize;
        if (uiExcess >= iPageSize && bAllowDecommits)
            iCurrentSize -= Vfn18(pMemHeap, iCurrentSize, uiExcess);
    }
}
}   // namespace f4m_141b1f110

// @f4 0x141b1f270
namespace f4m_141b1f270 {
class HeapBlock
{
public:
    unsigned __int64 uiMemSize;     // 0x00
    HeapBlock* pPrevious;           // 0x08
    union
    {
        HeapBlock* pPrevFree;
    } FreeOrUsed;                   // 0x10
    HeapBlock* pNextFree;           // 0x18

    unsigned __int64 GetSize() const { return uiMemSize & 0x1fffffffffffffffull; }
};

class HeapBlockFreeHead
{
public:
    static void TreeInsert(HeapBlockFreeHead*& arpRoot, HeapBlock* apBlock);
};

class AbstractHeap
{
public:
    void* vtable;                           // 0x00 (IMemoryHeap)
    char CriticalSectionO[0x28];            // 0x08
    const char* pName;                      // 0x30
    unsigned __int64 MinFreeBlockSize;      // 0x38
    unsigned int iPageSize;                 // 0x40
    unsigned int iPageSizeFlag;             // 0x44
    unsigned __int64 MemHeapSize;           // 0x48
    unsigned __int64 iInitialSize;          // 0x50
    unsigned __int64 iCurrentSize;          // 0x58
    unsigned __int64 iWastedMemory;         // 0x60
    unsigned __int64 iMemAllocated;         // 0x68
    unsigned __int64 iMemAllocatedHigh;     // 0x70
    unsigned __int64 iBlockMemAllocated;    // 0x78
    char* pMemHeap;                         // 0x80
    int iNumBlocks;                         // 0x88
    HeapBlock* pBlockHead;                  // 0x90
    HeapBlock* pBlockTail;                  // 0x98
    int iNumFreeBlocks;                     // 0xA0
    bool bAllowDecommits;                   // 0xA4
    bool bSupportsSwapping;                 // 0xA5
    HeapBlock* SmallFreeListsA[32];         // 0xA8
    HeapBlockFreeHead* LargeFreeTreeA[32];  // 0x1A8

protected:
    void AddBlockToFreeList(HeapBlock* apBlock);
};

// src: PC_PDB_2019 0x141b1f270
void AbstractHeap::AddBlockToFreeList(HeapBlock* apBlock)
{
    apBlock->uiMemSize |= 0x4000000000000000ull;
    unsigned __int64 size = apBlock->GetSize();
    apBlock->pNextFree = 0;
    apBlock->FreeOrUsed.pPrevFree = 0;
    unsigned __int64 units = (size + 0xf) >> 4;
    unsigned __int64 index = (units > 1 ? units : 1) - 1;
    if (index < 32)
    {
        HeapBlock* pHead = SmallFreeListsA[index];
        if (pHead)
        {
            apBlock->pNextFree = pHead;
            HeapBlock* pPrev = pHead->FreeOrUsed.pPrevFree;
            apBlock->FreeOrUsed.pPrevFree = pPrev;
            if (pPrev)
                pPrev->pNextFree = apBlock;
            pHead->FreeOrUsed.pPrevFree = apBlock;
        }
        SmallFreeListsA[index] = apBlock;
    }
    else
    {
        unsigned long bit = 0;
        _BitScanReverse64(&bit, (size + 0x3ff) >> 10);
        HeapBlockFreeHead::TreeInsert(LargeFreeTreeA[bit], apBlock);
    }
    ++iNumFreeBlocks;
}
}   // namespace f4m_141b1f270

// @f4 0x141b1f330
namespace f4m_141b1f330 {
extern "C" void FUN_141b1f780(void* node);

struct Cls_141b1f330 {
    uint8_t unk00[0xa0];
    uint32_t count;
    uint8_t unk_a4[4];
    void* buckets[0x20];
};

struct Node_141b1f330 {
    uint64_t flags;
    uint8_t unk08[8];
    Node_141b1f330* prev;
    Node_141b1f330* next;
};

extern "C" void FUN_141b1f330(Cls_141b1f330* self, Node_141b1f330* node)
{
    uint64_t rax = node->flags;
    uint64_t rcx = 0x1fffffffffffffffULL;
    rax &= rcx;
    rcx = 1;
    if (((rax + 0xf) >> 4) > rcx) {
        rcx = (rax + 0xf) >> 4;
    }
    --rcx;
    if (rcx < 0x20) {
        if (self->buckets[rcx] == node) {
            self->buckets[rcx] = node->next;
        }
        Node_141b1f330* prev = node->prev;
        Node_141b1f330* next = node->next;
        if (prev != nullptr) {
            prev->next = next;
        }
        if (next != nullptr) {
            next->prev = prev;
        }
        node->prev = nullptr;
        node->next = nullptr;
    } else {
        FUN_141b1f780(node);
    }
    node->flags &= 0xbfffffffffffffffULL;
    --self->count;
}
}   // namespace f4m_141b1f330

// @f4 0x141b1f3e0
namespace f4m_141b1f3e0 {
// src: reasoned; the index of the highest set bit of the size in KB (rounded up), a size class. Name unknown.
unsigned long FUN_141b1f3e0(unsigned long long size)
{
    unsigned long index = 0;
    _BitScanReverse64(&index, (size + 0x3ff) >> 10);
    return index;
}
}   // namespace f4m_141b1f3e0

// @f4 0x141b1f400
namespace f4m_141b1f400 {
// Allocates an aligned block from the heap.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (IMemoryStore, IMemoryHeap); slots 00-09 after CommonLibF4 MemoryManager.h
class IMemoryHeap
{
public:
    virtual ~IMemoryHeap();
    virtual size_t Size(const void* block) const;
    virtual void GetMemoryStats(void* stats);
    virtual bool ContainsBlockImpl(const void* block) const;
    virtual void* AllocateAlignImpl(size_t size, uint32_t alignment);
    virtual void DeallocateAlignImpl(void*& block);
    virtual void* TryAllocateImpl(size_t size, uint32_t alignment);
    virtual const char* GetName() const;
    virtual void* Allocate(size_t size, uint32_t alignment);
    virtual void Deallocate(void* memory, uint32_t);
};

// src: RTTI (AbstractHeap)
class AbstractHeap : public IMemoryHeap
{
public:
    void* FUN_141b1f400(size_t size, uint32_t alignment);   // AbstractHeap's AllocateAlignImpl (slot 04)
    void* FUN_141b1e630(size_t size, size_t alignment, bool);   // the heap's own allocation
};

void* AbstractHeap::FUN_141b1f400(size_t size, uint32_t alignment)
{
    return FUN_141b1e630(size, alignment, true);
}
}   // namespace f4m_141b1f400

// @f4 0x141b1f420
namespace f4m_141b1f420 {
void* FUN_141b1e630(void* heap, void* memory, unsigned long long size, bool flag);

// src: reasoned; FUN_141b1e630 with the 32-bit size widened and the flag clear. Name unknown.
void* FUN_141b1f420(void* heap, void* memory, unsigned int size)
{
    return FUN_141b1e630(heap, memory, size, false);
}
}   // namespace f4m_141b1f420

// @f4 0x141b1f430
namespace f4m_141b1f430 {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
};

extern int DAT_1438cce00;
extern unsigned char DAT_142e0b498[];
extern unsigned char DAT_1438cc980[];
extern "C" __declspec(dllimport) void* __stdcall DeleteCriticalSection(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b1e0b0(void*);

void* FUN_141b1f430(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142e0b498;
    DeleteCriticalSection(&apArg1->m8);
    FUN_141b1e0b0(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141b1f430

// @f4 0x141b1f5f0
namespace f4m_141b1f5f0 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt0And10And18And8(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 0) = value;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
}
}   // namespace f4m_141b1f5f0

// @f4 0x141b1f610
namespace f4m_141b1f610 {
class Slot {
public:
    uint64_t tag;
    uint64_t first;
    uint64_t second;
    uint64_t third;
};

void FUN_141b1f610(Slot* obj, uint64_t value)
{
    obj->tag = value | 0x4000000000000000ULL;
    obj->second = 0;
    obj->third = 0;
    obj->first = 0;
}
}   // namespace f4m_141b1f610

// @f4 0x141b1f640
namespace f4m_141b1f640 {
// Returns zero.
int FUN_141b1f640()
{
    return 0;
}
}   // namespace f4m_141b1f640

// @f4 0x141b1f650
namespace f4m_141b1f650 {
class HeapBlock {
public:
    uint64_t uiMemSize;
    HeapBlock* pPrevious;
    union {
        HeapBlock* previousFree; // inferred from the equal-size list
    } FreeOrUsed;
    HeapBlock* pNextFree;
};

struct TaggedRBNode_141b1ffe0;
struct TaggedRBNode_141b20130;
bool FixupTaggedRBInsertLeft_141b1ffe0(TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*&,
    TaggedRBNode_141b1ffe0*&, TaggedRBNode_141b1ffe0*);
bool FixupTaggedRBInsertRight_141b20130(TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*&,
    TaggedRBNode_141b20130*&, TaggedRBNode_141b20130*);

class HeapBlockFreeHead : public HeapBlock {
public:
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead* pLeftChild;
    HeapBlockFreeHead* pRightChild;
    HeapBlockFreeHead** ppRoot;

    static void TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock);
};

// src: PC_PDB_2019 0x141b1f650
void HeapBlockFreeHead::TreeInsert(HeapBlockFreeHead*& arpTreeRoot, HeapBlock* apInsertBlock)
{
    const uint64_t headBit = 1ULL << 63;
    const uint64_t sizeMask = (1ULL << 61) - 1;
    HeapBlockFreeHead* pcurrent = arpTreeRoot;
    if (!pcurrent) {
        HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
        head->uiParentPtrAndBlackBit = 1;
        head->ppRoot = &arpTreeRoot;
        head->uiMemSize |= headBit;
        head->pLeftChild = 0;
        head->pRightChild = 0;
        arpTreeRoot = head;
        return;
    }

    const uint64_t size = apInsertBlock->uiMemSize & sizeMask;
    HeapBlockFreeHead* pparent;
    HeapBlockFreeHead* parentForFixup;
    bool linked = false;
    do {
        const uint64_t currentSize = pcurrent->uiMemSize & sizeMask;
        pparent = pcurrent;
        parentForFixup = pcurrent;
        if (size < currentSize)
            pcurrent = pcurrent->pLeftChild;
        else if (size > currentSize)
            pcurrent = pcurrent->pRightChild;
        else {
            apInsertBlock->FreeOrUsed.previousFree = pcurrent;
            HeapBlock* next = pcurrent->pNextFree;
            linked = true;
            apInsertBlock->pNextFree = next;
            if (apInsertBlock->pNextFree)
                apInsertBlock->pNextFree->FreeOrUsed.previousFree = apInsertBlock;
            pcurrent->pNextFree = apInsertBlock;
        }
    } while (pcurrent && !linked);
    if (linked)
        return;

    HeapBlockFreeHead* head = static_cast<HeapBlockFreeHead*>(apInsertBlock);
    HeapBlockFreeHead* headForFixup = head;
    head->uiMemSize |= headBit;
    head->pLeftChild = 0;
    head->pRightChild = 0;
    head->uiParentPtrAndBlackBit = reinterpret_cast<uint64_t>(pparent) & ~1ULL;
    headForFixup->ppRoot = &arpTreeRoot;
    if (size < (pparent->uiMemSize & sizeMask))
        pparent->pLeftChild = head;
    else
        pparent->pRightChild = head;

    if (~pparent->uiParentPtrAndBlackBit & 1) {
        for (;;) {
            HeapBlockFreeHead* grandparent = reinterpret_cast<HeapBlockFreeHead*>(pparent->uiParentPtrAndBlackBit & ~1ULL);
            bool done;
            if (pparent == grandparent->pLeftChild) {
                typedef TaggedRBNode_141b1ffe0 Node;
                done = FixupTaggedRBInsertLeft_141b1ffe0(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(grandparent));
            } else {
                typedef TaggedRBNode_141b20130 Node;
                done = FixupTaggedRBInsertRight_141b20130(reinterpret_cast<Node*&>(arpTreeRoot),
                    reinterpret_cast<Node*&>(headForFixup), reinterpret_cast<Node*&>(parentForFixup), reinterpret_cast<Node*>(grandparent));
            }
            if (done)
                break;
            pparent = parentForFixup;
        }
    }
}
}   // namespace f4m_141b1f650

// @f4 0x141b1f780
namespace f4m_141b1f780 {
struct HeapBlock {
  size_t flags;
  HeapBlock *previous;
};
struct FreeListBlock : HeapBlock {
  FreeListBlock *prev, *next;
  void unlink() {
    FreeListBlock *p = prev, *n = next;
    if (p)
      p->next = n;
    if (n)
      n->prev = p;
    prev = 0;
    next = 0;
  }
};
struct FreeTreeNode : FreeListBlock {
  unsigned __int64 parentAndColor;
  FreeTreeNode *left, *right;
  FreeTreeNode **rootSlot;

  bool black() const { return (parentAndColor & 1) != 0; }
  void color(bool value) {
    if (value)
      parentAndColor |= 1;
    else
      parentAndColor &= ~1ull;
  }
  FreeTreeNode *parent() const {
    return reinterpret_cast<FreeTreeNode *>(parentAndColor & ~1ull);
  }
  void parent(FreeTreeNode *p) {
    parentAndColor &= 1;
    parentAndColor |= reinterpret_cast<unsigned __int64>(p);
  }
};
extern void FUN_141b1fa70(FreeTreeNode **, FreeTreeNode *, FreeTreeNode *);
extern bool FUN_141b1fc00(FreeTreeNode **, FreeTreeNode *&, FreeTreeNode *&);
extern bool FUN_141b1fdf0(FreeTreeNode **, FreeTreeNode *&, FreeTreeNode *&);

// src: MemoryHeap teardown removes a free block from its list or tree.
void FUN_141b1f780(FreeListBlock *entry) {
  if ((entry->flags & (3ull << 62)) != (3ull << 62)) {
    entry->unlink();
    return;
  }
  FreeTreeNode *block = static_cast<FreeTreeNode *>(entry);
  FreeTreeNode **rootSlot = block->rootSlot;
  if (block->next) {
    FUN_141b1fa70(rootSlot, block, static_cast<FreeTreeNode *>(block->next));
    block->unlink();
    return;
  }
  if (block->prev) {
    FUN_141b1fa70(rootSlot, block, static_cast<FreeTreeNode *>(block->prev));
    block->unlink();
    return;
  }
  FreeTreeNode *replacement = block;
  bool removedBlack = block->black();
  FreeTreeNode *child, *parent;
  FreeTreeNode *nextChild, *nextParent;
  FreeTreeNode *left = block->left, *right;
  if (!left)
    nextChild = child = block->right;
  else if (!(right = block->right))
    nextChild = child = left;
  else {
    replacement = right;
    while (replacement->left)
      replacement = replacement->left;
    nextChild = child = replacement->right;
  }
  if (replacement == block) {
    nextParent = parent = block->parent();
    if (child)
      child->parent(parent);
    if (parent) {
      if (block == parent->left)
        parent->left = child;
      else
        parent->right = child;
    } else
      *rootSlot = child;
  } else {
    left->parent(replacement);
    replacement->left = left;
    if (right == replacement)
      nextParent = parent = replacement;
    else {
      nextParent = parent = replacement->parent();
      if (child)
        child->parent(parent);
      parent->left = child;
      replacement->right = right;
      right->parent(replacement);
    }
    FreeTreeNode *oldParent = block->parent();
    if (oldParent) {
      if (block == oldParent->left)
        oldParent->left = replacement;
      else
        oldParent->right = replacement;
    } else
      *rootSlot = replacement;
    replacement->parent(oldParent);
    bool wasBlack = replacement->black();
    replacement->color(removedBlack);
    removedBlack = wasBlack;
  }
  block->flags &= ~(1ull << 63);
  if (removedBlack) {
    // The fixup updates both cursors. On completion only the child needs
    // recoloring.
    bool done = false;
    while (!done && child != *rootSlot && (!child || child->black())) {
      if (child == parent->left)
        done = FUN_141b1fc00(rootSlot, nextChild, nextParent);
      else
        done = FUN_141b1fdf0(rootSlot, nextChild, nextParent);
      if (done)
        child = nextChild;
      else {
        parent = nextParent;
        child = nextChild;
      }
    }
    if (child)
      child->color(true);
  }
}
}   // namespace f4m_141b1f780

// @f4 0x141b1f9f0
namespace f4m_141b1f9f0 {
// A node of the free-block tree.  src: reasoned name
class HeapBlockFreeHead {
public:
    // Finds the smallest block whose key is at least `key`.  src: PC_PDB_2019 0x141b1f9f0
    static HeapBlockFreeHead* TreeSearch(HeapBlockFreeHead* node, uint64_t key);

    uint64_t m_uField0;            // +0x00
    uint8_t m_pad008[0x20];
    HeapBlockFreeHead* m_pLeft;    // +0x28
    HeapBlockFreeHead* m_pRight;   // +0x30
};

// Best-fit lookup: the smallest key at or above `key`.
HeapBlockFreeHead* HeapBlockFreeHead::TreeSearch(HeapBlockFreeHead* node, uint64_t key)
{
    HeapBlockFreeHead* found = 0;
    uint64_t best = (uint64_t)-1;

    while (node)
    {
        if (best == key)
            break;

        uint64_t k = node->m_uField0 & 0x1fffffffffffffffULL;

        if (key <= k && k < best)
        {
            found = node;
            best = k;
        }

        if (key < k)
            node = node->m_pLeft;
        else if (key > k)
            node = node->m_pRight;
    }

    return found;
}
}   // namespace f4m_141b1f9f0

// @f4 0x141b1fa50
namespace f4m_141b1fa50 {
void FUN_141b1fb90();

void FUN_141b1fa50(void)
{
    FUN_141b1fb90();
    return;
}
}   // namespace f4m_141b1fa50

// @f4 0x141b1fa60
namespace f4m_141b1fa60 {
void FUN_141b1fb20();

void FUN_141b1fa60(void)
{
    FUN_141b1fb20();
    return;
}
}   // namespace f4m_141b1fa60

// @f4 0x141b1fa70
namespace f4m_141b1fa70 {
struct Tree_141b1fa70;

struct Node_141b1fa70
{
    uint64_t header;            // 0x00: top bit = linked flag
    char pad08[0x18];
    uint64_t parentAndColor;    // 0x20
    Node_141b1fa70* left;       // 0x28
    Node_141b1fa70* right;      // 0x30
    Tree_141b1fa70* tree;       // 0x38

    bool IsRed() const { return (parentAndColor & 1) != 0; }
    Node_141b1fa70* Parent() const { return (Node_141b1fa70*)(parentAndColor & ~(uint64_t)1); }
    void SetColor(bool red) { parentAndColor = red ? (parentAndColor | 1) : (parentAndColor & ~(uint64_t)1); }
    void SetParent(Node_141b1fa70* p) { parentAndColor = (parentAndColor & 1) | (uint64_t)p; }
};

struct Tree_141b1fa70
{
    Node_141b1fa70* root;
};

void FUN_141b1fa70(Tree_141b1fa70* tree, Node_141b1fa70* oldNode, Node_141b1fa70* newNode)
{
    newNode->header |= 0x8000000000000000ULL;
    newNode->SetColor(oldNode->IsRed());
    Node_141b1fa70* parent = oldNode->Parent();
    newNode->SetParent(parent);
    if (!parent)
        tree->root = newNode;
    else if (parent->left == oldNode)
        parent->left = newNode;
    else
        parent->right = newNode;
    newNode->left = oldNode->left;
    if (newNode->left)
        newNode->left->SetParent(newNode);
    newNode->right = oldNode->right;
    if (newNode->right)
        newNode->right->SetParent(newNode);
    newNode->tree = tree;
    oldNode->header &= 0x7fffffffffffffffULL;
}
}   // namespace f4m_141b1fa70

// @f4 0x141b1fb10
namespace f4m_141b1fb10 {
// src: REASONED exchanges the selected fields after reading both values.
void ExchangeQwordFieldsAt0And0_141b1fb10(uint64_t* a, uint64_t* b) {
    const uint64_t first = a[0];
    const uint64_t second = b[0];
    b[0] = first;
    a[0] = second;
}
}   // namespace f4m_141b1fb10

// @f4 0x141b1fb20
namespace f4m_141b1fb20 {
// src: REASONED finds the neighboring node in tree order, ignoring the tagged parent color.
const uintptr_t* FindNextTreeNodeWithParentTagAt20(const uintptr_t* node) {
    const uintptr_t* result = nullptr;
    if (node) {
        const uintptr_t* branch = reinterpret_cast<const uintptr_t*>(node[6]);
        if (branch) {
            const uintptr_t* child = reinterpret_cast<const uintptr_t*>(branch[5]);
            if (child) {
                do {
                    node = child;
                    child = reinterpret_cast<const uintptr_t*>(child[5]);
                } while (child);
                return node;
            }
            return branch;
        }
        const uintptr_t* parent = reinterpret_cast<const uintptr_t*>(node[4] & ~uintptr_t(1));
        while (parent && !result) {
            if (parent[5] == reinterpret_cast<uintptr_t>(node)) {
                result = parent;
            } else {
                node = parent;
                parent = reinterpret_cast<const uintptr_t*>(parent[4] & ~uintptr_t(1));
            }
        }
    }
    return result;
}
}   // namespace f4m_141b1fb20

// @f4 0x141b1fb90
namespace f4m_141b1fb90 {
// A node of a binary search tree. The parent link carries a flag in its lowest bit.
struct TreeNode
{
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uintptr_t parentAndFlag;
    TreeNode* left;
    TreeNode* right;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndFlag & ~static_cast<uintptr_t>(1)); }
};

// Returns the node that comes just before this one in order: the rightmost node of the left subtree, or else the
// nearest ancestor reached from its right side.
TreeNode* FUN_141b1fb90(TreeNode* node)
{
    TreeNode* result = 0;
    if (node)
    {
        TreeNode* child = node->left;
        if (child)
        {
            TreeNode* next = child->right;
            if (next)
            {
                do
                {
                    child = next;
                    next = next->right;
                } while (next);
                return child;
            }
            return child;
        }

        TreeNode* parent = node->GetParent();
        while (parent && result == 0)
        {
            if (parent->right == node)
            {
                result = parent;
            }
            else
            {
                node = parent;
                parent = parent->GetParent();
            }
        }
    }
    return result;
}
}   // namespace f4m_141b1fb90

// @f4 0x141b1fc00
namespace f4m_141b1fc00 {
class HeapBlockFreeHead_141b1fc00 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fc00* pLeftChild;
    HeapBlockFreeHead_141b1fc00* pRightChild;
    HeapBlockFreeHead_141b1fc00** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fc00* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fc00*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fc00* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fc00 {
    static __forceinline HeapBlockFreeHead_141b1fc00*& Left(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fc00*& Right(HeapBlockFreeHead_141b1fc00* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fc00(HeapBlockFreeHead_141b1fc00*& arpTreeRoot, HeapBlockFreeHead_141b1fc00* apNode) {
    HeapBlockFreeHead_141b1fc00* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fc00* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fc00* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (LeftRight direction).
// src: PC_PDB_2019 0x141b1fc00
bool RebalanceAfterRemove_LeftRight_141b1fc00(
    HeapBlockFreeHead_141b1fc00*& arpTreeRoot,
    HeapBlockFreeHead_141b1fc00*& arpChild,
    HeapBlockFreeHead_141b1fc00*& arpParent) {
    HeapBlockFreeHead_141b1fc00* pSibling = LeftRight_141b1fc00::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        pSibling = LeftRight_141b1fc00::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fc00* pNear = LeftRight_141b1fc00::Left(pSibling);
    HeapBlockFreeHead_141b1fc00* pFar = LeftRight_141b1fc00::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fc00<RightLeft_141b1fc00>(arpTreeRoot, pSibling);
            pSibling = LeftRight_141b1fc00::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (LeftRight_141b1fc00::Right(pSibling)) {
            LeftRight_141b1fc00::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fc00<LeftRight_141b1fc00>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141b1fc00

// @f4 0x141b1fdf0
namespace f4m_141b1fdf0 {
class HeapBlockFreeHead_141b1fdf0 {
public:
    uint8_t pad00[0x20];
    uint64_t uiParentPtrAndBlackBit;
    HeapBlockFreeHead_141b1fdf0* pLeftChild;
    HeapBlockFreeHead_141b1fdf0* pRightChild;
    HeapBlockFreeHead_141b1fdf0** ppRoot;

    __forceinline bool IsBlack() const {
        return (uiParentPtrAndBlackBit & 1ULL) != 0;
    }

    __forceinline bool IsRed() const {
        return !(uiParentPtrAndBlackBit & 1ULL);
    }

    __forceinline void SetBlack() {
        uiParentPtrAndBlackBit |= 1ULL;
    }

    __forceinline void SetRed() {
        uiParentPtrAndBlackBit &= ~1ULL;
    }

    __forceinline void SetBlack(bool abBlack) {
        uiParentPtrAndBlackBit = abBlack
            ? (uiParentPtrAndBlackBit | 1ULL)
            : (uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline HeapBlockFreeHead_141b1fdf0* GetParent() const {
        return reinterpret_cast<HeapBlockFreeHead_141b1fdf0*>(uiParentPtrAndBlackBit & ~1ULL);
    }

    __forceinline void SetParent(HeapBlockFreeHead_141b1fdf0* apParent) {
        uiParentPtrAndBlackBit &= 1ULL;
        uiParentPtrAndBlackBit |= reinterpret_cast<uint64_t>(apParent);
    }
};

struct LeftRight_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
};

struct RightLeft_141b1fdf0 {
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Left(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pRightChild;
    }
    static __forceinline HeapBlockFreeHead_141b1fdf0*& Right(HeapBlockFreeHead_141b1fdf0* apNode) {
        return apNode->pLeftChild;
    }
};

template <typename Dir>
static __forceinline void Rotate_141b1fdf0(HeapBlockFreeHead_141b1fdf0*& arpTreeRoot, HeapBlockFreeHead_141b1fdf0* apNode) {
    HeapBlockFreeHead_141b1fdf0* pPivot = Dir::Right(apNode);
    HeapBlockFreeHead_141b1fdf0* pParent = apNode->GetParent();
    HeapBlockFreeHead_141b1fdf0* pSub = Dir::Left(pPivot);
    Dir::Left(pPivot) = apNode;
    apNode->SetParent(pPivot);
    Dir::Right(apNode) = pSub;
    if (pSub) {
        pSub->SetParent(apNode);
    }
    if (!pParent) {
        arpTreeRoot = pPivot;
    } else if (Dir::Left(pParent) == apNode) {
        Dir::Left(pParent) = pPivot;
    } else {
        Dir::Right(pParent) = pPivot;
    }
    pPivot->SetParent(pParent);
}

// Rebalances the heap block free-head red-black tree after removing a node (RightLeft direction).
// src: PC_PDB_2019 0x141b1fdf0
bool RebalanceAfterRemove_RightLeft_141b1fdf0(
    HeapBlockFreeHead_141b1fdf0*& arpTreeRoot,
    HeapBlockFreeHead_141b1fdf0*& arpChild,
    HeapBlockFreeHead_141b1fdf0*& arpParent) {
    HeapBlockFreeHead_141b1fdf0* pSibling = RightLeft_141b1fdf0::Right(arpParent);
    if (pSibling->IsRed()) {
        pSibling->SetBlack();
        arpParent->SetRed();
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        pSibling = RightLeft_141b1fdf0::Right(arpParent);
    }
    HeapBlockFreeHead_141b1fdf0* pNear = RightLeft_141b1fdf0::Left(pSibling);
    HeapBlockFreeHead_141b1fdf0* pFar = RightLeft_141b1fdf0::Right(pSibling);
    bool bDone = false;
    if ((!pNear || pNear->IsBlack()) && (!pFar || pFar->IsBlack())) {
        pSibling->SetRed();
        arpChild = arpParent;
        arpParent = arpParent->GetParent();
    } else {
        if (!pFar || pFar->IsBlack()) {
            pNear->SetBlack();
            pSibling->SetBlack(false);
            Rotate_141b1fdf0<LeftRight_141b1fdf0>(arpTreeRoot, pSibling);
            pSibling = RightLeft_141b1fdf0::Right(arpParent);
        }
        pSibling->SetBlack(arpParent->IsBlack());
        arpParent->SetBlack();
        if (RightLeft_141b1fdf0::Right(pSibling)) {
            RightLeft_141b1fdf0::Right(pSibling)->SetBlack();
        }
        Rotate_141b1fdf0<RightLeft_141b1fdf0>(arpTreeRoot, arpParent);
        bDone = true;
    }
    return bDone;
}
}   // namespace f4m_141b1fdf0

// @f4 0x141b1ffe0
namespace f4m_141b1ffe0 {
struct TaggedRBNode_141b1ffe0 {
    uint64_t entryField0;
    uint64_t entryField1;
    uint64_t entryField2;
    uint64_t entryField3;
    uintptr_t parentAndColor;
    TaggedRBNode_141b1ffe0* left;
    TaggedRBNode_141b1ffe0* right;

    TaggedRBNode_141b1ffe0* GetParent() const {
        return reinterpret_cast<TaggedRBNode_141b1ffe0*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
    void SetParent(TaggedRBNode_141b1ffe0* p) {
        parentAndColor &= static_cast<uintptr_t>(1);
        parentAndColor |= reinterpret_cast<uintptr_t>(p);
    }
    bool IsRed() const {
        return (~parentAndColor & 1) != 0;
    }
    void SetBlackMasked(bool b) {
        uintptr_t v = parentAndColor;
        if (b) {
            v |= 1;
        } else {
            v &= ~static_cast<uintptr_t>(1);
        }
        parentAndColor = v;
    }
};

static inline void RotateInner(TaggedRBNode_141b1ffe0*& root, TaggedRBNode_141b1ffe0* node) {
    TaggedRBNode_141b1ffe0* y = node->right;
    TaggedRBNode_141b1ffe0* p = node->GetParent();
    TaggedRBNode_141b1ffe0* yl = y->left;
    y->left = node;
    node->SetParent(y);
    node->right = yl;
    if (yl != 0) {
        yl->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->left == node) {
        p->left = y;
    } else {
        p->right = y;
    }
    y->SetParent(p);
}

static inline void RotateOuter(TaggedRBNode_141b1ffe0*& root, TaggedRBNode_141b1ffe0* node) {
    TaggedRBNode_141b1ffe0* y = node->left;
    TaggedRBNode_141b1ffe0* p = node->GetParent();
    TaggedRBNode_141b1ffe0* yr = y->right;
    y->right = node;
    node->SetParent(y);
    node->left = yr;
    if (yr != 0) {
        yr->SetParent(node);
    }
    if (p == 0) {
        root = y;
    } else if (p->right == node) {
        p->right = y;
    } else {
        p->left = y;
    }
    y->SetParent(p);
}

// src: reasoned name (intrusive red-black tree insert fixup, left case)
bool FixupTaggedRBInsertLeft_141b1ffe0(TaggedRBNode_141b1ffe0*& root, TaggedRBNode_141b1ffe0*& x, TaggedRBNode_141b1ffe0*& xParent, TaggedRBNode_141b1ffe0* grandParent) {
    TaggedRBNode_141b1ffe0* uncle = grandParent->right;
    if (uncle != 0 && uncle->IsRed()) {
        xParent->parentAndColor |= 1;
        uncle->parentAndColor |= 1;
        xParent = grandParent->GetParent();
        if (xParent == 0) {
            return true;
        }
        x = grandParent;
        grandParent->parentAndColor &= ~static_cast<uintptr_t>(1);
        return (xParent->parentAndColor & 1) ? true : false;
    } else {
        if (x == xParent->right) {
            RotateInner(root, xParent);
            TaggedRBNode_141b1ffe0* tmp = xParent;
            xParent = x;
            x = tmp;
        }
        xParent->parentAndColor |= 1;
        grandParent->SetBlackMasked(false);
        RotateOuter(root, grandParent);
        return true;
    }
}
}   // namespace f4m_141b1ffe0
