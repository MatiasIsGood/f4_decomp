// src/f4staging/f4blk_140c30000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <atomic>
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x140c34020
namespace f4m_140c34020 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_140c34020(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_140c34020(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_140c34020(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_140c34020

// @f4 0x140c34100
namespace f4m_140c34100 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c33930(void* context, void* item);

void FUN_140c34100(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c33930(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c34100

// @f4 0x140c34170
namespace f4m_140c34170 {
class BGSPerk;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                       BSTScrapSet<BGSPerk const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BGSPerkScrapTree;

template <>
class BSTBTreePolicy<BGSPerk const *, BGSPerk const *,
                     BSTScrapSet<BGSPerk const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BGSPerk const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_140c34f20(unsigned, unsigned);
    void FUN_140c34be0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_140c34ae0(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_140c34c60();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BGSPerk const * scrap set.
template <>
bool BGSPerkScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->FUN_140c34f20(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_140c34c60();
  if (hi < Half) {
    result.FUN_140c34ae0(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.FUN_140c34ae0(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_140c34be0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_140c34be0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140c34170

// @f4 0x140c34450
namespace f4m_140c34450 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140c34450 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140c34450* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140c34450 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140c34450* f18;   // +0x18
};

struct A140c34450 {
    void* f0;
    void* f8;
};

struct S140c34450 {
    uint64_t f0;
    int f8;
};

extern bool FUN_140c34170(Cls140c34450*, Node140c34450*, int*, A140c34450*, void*, void*, S140c34450*, bool);
extern void* FUN_141b138a0(Cls140c34450*, int);

bool FUN_140c34450(Cls140c34450* self, Node140c34450** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140c34450* cur = *pp;
    A140c34450 a;
    a.f8 = 0;
    int status = 0;
    S140c34450 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_140c34170(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140c34450* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140c34450*)FUN_141b138a0(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace f4m_140c34450

// @f4 0x140c34530
namespace f4m_140c34530 {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* FUN_141b138a0(Pool* pool, uint32_t size);
bool FUN_140c34450(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_140c34530(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = FUN_141b138a0(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return FUN_140c34450(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140c34530

// @f4 0x140c345d0
namespace f4m_140c345d0 {
// addr: 0x140063c60
// src: reasoned from disassembly
class TESObjectREFR;

struct NoOpSearchFunctor_140063c60
{
};

// Node of the b-tree: up to 6 keys and 7 child pointers, the key count at the end.
struct BTreeSearchNode_140063c60
{
    TESObjectREFR * m_keys[6];
    BTreeSearchNode_140063c60 * m_children[7];
    unsigned int m_uiCount;
};

// Descends the tree from apNode following the key arKey refers to, binary
// searching each level; true if a key compares equal, false at a null child.
bool FUN_140c345d0(BTreeSearchNode_140063c60 const * apNode, TESObjectREFR * const & arKey, NoOpSearchFunctor_140063c60 & arFunctor)
{
    BTreeSearchNode_140063c60 const * pNode = apNode;
    bool bResult = false;
    for (;;)
    {
        unsigned int uiCount = pNode->m_uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        if (uiCount)
        {
            TESObjectREFR * pKey = arKey;
            while (uiLow < uiHigh)
            {
                unsigned int uiMid = (uiLow + uiHigh) >> 1;
                if (pKey <= pNode->m_keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->m_keys[uiHigh] == pKey)
            {
                bResult = true;
                break;
            }
        }
        pNode = pNode->m_children[uiHigh];
        if (!pNode)
            break;
    }
    return bResult;
}
}   // namespace f4m_140c345d0

// @f4 0x140c34650
namespace f4m_140c34650 {
struct Arg;
void FUN_140c34530(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_140c34650(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_140c34530(a, b, c, d, false);
}
}   // namespace f4m_140c34650

// @f4 0x140c34670
namespace f4m_140c34670 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_140c34670(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34670

// @f4 0x140c346c0
namespace f4m_140c346c0 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_140c346c0(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c346c0

// @f4 0x140c34710
namespace f4m_140c34710 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_140c34710(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34710

// @f4 0x140c34760
namespace f4m_140c34760 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void FUN_141b13830(BlockTree* tree);
TreeBlock* FUN_141b138a0(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* FUN_140c34760(BlockTree* tree)
{
	FUN_141b13830(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = FUN_141b138a0(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace f4m_140c34760

// @f4 0x140c34800
namespace f4m_140c34800 {
struct Node_140c34800 {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node_140c34800* next;
    };
    uint32_t count;
};

struct Tree_140c34800;
extern "C" void FUN_140c34020(Tree_140c34800* self, void** child, void* scratch, bool flag);
extern "C" void FUN_141b138c0(Tree_140c34800* self, void* node);
extern "C" void FUN_141b13890(Tree_140c34800* self);

struct Tree_140c34800 {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node_140c34800* root;
    Node_140c34800* freeList;

    void FUN_140c34800();
};

void Tree_140c34800::FUN_140c34800() {
    Node_140c34800* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                FUN_140c34020(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            FUN_140c34020(this, p, &scratch, true);
        }
        FUN_141b138c0(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node_140c34800* cur = freeList; cur != nullptr; ) {
        Node_140c34800* p = cur;
        cur = cur->next;
        FUN_141b138c0(this, p);
    }
    size = 0;
    FUN_141b13890(this);
}
}   // namespace f4m_140c34800

// @f4 0x140c34974
namespace f4m_140c34974 {
// src: PC_PDB_2019 0x140c05010
class PipboyThrottleManager;
class PipboyValue;
struct PipboyValueChangedEvent;

// src: RTTI, primary base of PipboyPerksData
class PipboyDataGroup
{
public:
    PipboyDataGroup(PipboyThrottleManager&, PipboyValue&);
    virtual ~PipboyDataGroup();

private:
    // src: reasoned from the constructor dependencies and event sink offset
    PipboyThrottleManager& throttleManager;
    PipboyValue& root;
    CRITICAL_SECTION lock;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
};

namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
}

// src: RTTI, PipboyPerksData and its perk event sink
// src: PC_PDB_2019 0x140c34974
class PipboyPerksData : public PipboyDataGroup,
                        public BSTEventSink<PerkValueEvents::PerkValueChangedEvent>
{
public:
    virtual ~PipboyPerksData();
};

PipboyPerksData::~PipboyPerksData()
{
}
}   // namespace f4m_140c34974

// @f4 0x140c34980
namespace f4m_140c34980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140c34980(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_140c34980

// @f4 0x140c349d0
namespace f4m_140c349d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyPerksData;

void FUN_140c089c0(PipboyPerksData* object);  // PipboyPerksData's destructor

// src: RTTI (slot 0 of PipboyPerksData's vtable, .?AVPipboyPerksData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPerksData* object, unsigned int flags)
{
    FUN_140c089c0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c349d0

// @f4 0x140c34a30
namespace f4m_140c34a30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c34a30(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c34a30

// @f4 0x140c34aa0
namespace f4m_140c34aa0 {
struct BGSPerk;  // BGSPerk

// BSTArray<BGSPerk*, BSTArrayHeapAllocator>
struct BGSPerkPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSPerkPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSPerk*));
}
}   // namespace f4m_140c34aa0

// @f4 0x140c34ae0
namespace f4m_140c34ae0 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void FUN_140c34ae0(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace f4m_140c34ae0

// @f4 0x140c34b30
namespace f4m_140c34b30 {
struct TreeNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    TreeNode* next;
};

// A visitor that does nothing with the nodes it is shown.
struct IgnoreNodes {
    IgnoreNodes() {}
};

struct Tree {
    void FUN_140c34020(TreeNode** root, const IgnoreNodes& visitor, bool releaseNodes);
    void FUN_141b138c0(TreeNode* node);
    void FUN_140c34b30(bool releaseNodes);

    uint64_t unk00;
    uint32_t count;
    TreeNode* root;
    TreeNode* spareNodes;
};

// Empties the tree. When asked to release the nodes, the chain of spare nodes is released as well.
void Tree::FUN_140c34b30(bool releaseNodes)
{
    FUN_140c34020(&root, IgnoreNodes(), releaseNodes);
    if (releaseNodes) {
        TreeNode* node = spareNodes;
        while (node) {
            TreeNode* current = node;
            node = node->next;
            FUN_141b138c0(current);
        }
    }
    count = 0;
}
}   // namespace f4m_140c34b30

// @f4 0x140c34b90
namespace f4m_140c34b90 {
void FUN_141b138c0(void);

void FUN_140c34b90(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        FUN_141b138c0();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace f4m_140c34b90

// @f4 0x140c34be0
namespace f4m_140c34be0 {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void FUN_140c34be0(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace f4m_140c34be0

// @f4 0x140c34c60
namespace f4m_140c34c60 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_140c34c60(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140c34c60

// @f4 0x140c34cc0
namespace f4m_140c34cc0 {
struct BTreeNode
{
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTreeSet
{
    uint64_t unk00;
    uint64_t unk08;
    BTreeNode* root;
};
bool FUN_140c34cc0(BTreeSet* set, const uint64_t& key)
{
    if (set->root)
    {
        bool found = false;
        BTreeNode* node = set->root;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->keys[mid])
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->keys[hi] == key)
            {
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace f4m_140c34cc0

// @f4 0x140c34db0
namespace f4m_140c34db0 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_140c34170(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_140c34db0(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_140c34170(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_140c34db0

// @f4 0x140c34f20
namespace f4m_140c34f20 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_140c34f20(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_140c34f20
