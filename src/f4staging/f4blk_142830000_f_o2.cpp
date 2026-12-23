// src/f4staging/f4blk_142830000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x14283f230
namespace f4m_14283f230 {
class BSTriShape;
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

typedef BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                       BSTScrapSet<BSTriShape const *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSTriShapeScrapTree;

template <>
class BSTBTreePolicy<BSTriShape const *, BSTriShape const *,
                     BSTScrapSet<BSTriShape const *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSTriShape const *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_1428414d0(unsigned, unsigned);
    void FUN_142840f40(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_142840b10(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_142841060();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSTriShape const * scrap set.
template <>
bool BSTriShapeScrapTree::InsertEntry(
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
    node->FUN_1428414d0(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_142841060();
  if (hi < Half) {
    result.FUN_142840b10(node, Half - 1);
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
      result.FUN_142840b10(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_142840f40(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_142840f40(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_14283f230

// @f4 0x14283f510
namespace f4m_14283f510 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node14283f510 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node14283f510* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls14283f510 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node14283f510* f18;   // +0x18
};

struct A14283f510 {
    void* f0;
    void* f8;
};

struct S14283f510 {
    uint64_t f0;
    int f8;
};

extern bool FUN_14283f230(Cls14283f510*, Node14283f510*, int*, A14283f510*, void*, void*, S14283f510*, bool);
extern void* FUN_141b138a0(Cls14283f510*, int);

bool FUN_14283f510(Cls14283f510* self, Node14283f510** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node14283f510* cur = *pp;
    A14283f510 a;
    a.f8 = 0;
    int status = 0;
    S14283f510 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_14283f230(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node14283f510* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node14283f510*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_14283f510

// @f4 0x14283f5f0
namespace f4m_14283f5f0 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_14283ede0(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_14283f5f0 {
    char pad_a[0x40];
    PoolNode_14283f5f0 *next;
    char pad_b[0x20];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_14283f5f0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_14283f5f0 *slot;
    PoolNode_14283f5f0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_14283f5f0(SlotPool_14283f5f0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_14283f5f0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_14283f5f0 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 0x4;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_14283ede0(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_14283f5f0

// @f4 0x14283f690
namespace f4m_14283f690 {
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
bool FUN_14283f510(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_14283f690(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_14283f510(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_14283f690

// @f4 0x14283f730
namespace f4m_14283f730 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14283f730(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14283f730

// @f4 0x14283f7f0
namespace f4m_14283f7f0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_14283f7f0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14283f7f0

// @f4 0x14283f8b0
namespace f4m_14283f8b0 {
void FUN_14283f5f0(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_14283f8b0(void* first, void* second, void* third, void* fourth)
{
    FUN_14283f5f0(first, second, third, fourth, 1);
}
}   // namespace f4m_14283f8b0

// @f4 0x14283f8d0
namespace f4m_14283f8d0 {
void FUN_14283f690(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void FUN_14283f8d0(void* first, void* second, void* third, void* fourth)
{
    FUN_14283f690(first, second, third, fourth, 1);
}
}   // namespace f4m_14283f8d0

// @f4 0x14283f8f0
namespace f4m_14283f8f0 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_14283e780(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_14283f8f0(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_14283e780(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_14283f8f0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14283f8f0

// @f4 0x14283f9c0
namespace f4m_14283f9c0 {
struct Node_14283f9c0;
struct Leaf_14283f9c0;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class Object_14283f9c0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual Node_14283f9c0* AsNode();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual Leaf_14283f9c0* AsLeaf();
};

struct Node_14283f9c0 {
    uint8_t unk00[0x128];
    Object_14283f9c0** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int FUN_14283e890(void* visitor, Leaf_14283f9c0* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int FUN_14283f9c0(Object_14283f9c0* object, void* visitor)
{
    int result = 0;
    if (object) {
        if (Leaf_14283f9c0* leaf = object->AsLeaf()) {
            result = FUN_14283e890(visitor, leaf);
        } else if (Node_14283f9c0* node = object->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                Object_14283f9c0* child = node->children[i];
                result = FUN_14283f9c0(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace f4m_14283f9c0

// @f4 0x14283fa90
namespace f4m_14283fa90 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14283fa90: construct the array allocator and base, then return it.
void* FUN_14283fa90(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283fa90

// @f4 0x14283fab0
namespace f4m_14283fab0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14283fab0: construct the array allocator and base, then return it.
void* FUN_14283fab0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14283fab0

// @f4 0x14283fb10
namespace f4m_14283fb10 {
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
BlockTree* FUN_14283fb10(BlockTree* tree)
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
}   // namespace f4m_14283fb10

// @f4 0x14283fb60
namespace f4m_14283fb60 {
// Base initializer: stores the resolved base pointer at offset 0 of the object.
extern "C" void FUN_141b13830(void* self);

// Allocates a block of the given byte size through the object's base allocator.
extern "C" void* FUN_141b138a0(void* self, unsigned int size);

// Layout of the object this routine constructs.
struct Self {
    void* field00;
    int field08;
    int field0C;
    void* field10;
    void* field18;
};

// Stand-in layout of the allocated block, with named fields at the two offsets
// this routine initializes.
struct AllocBlock {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* field40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    int field68;
};

Self* FUN_14283fb60(Self* self) {
    FUN_141b13830(self);
    self->field0C = 4;
    self->field08 = 0;
    self->field10 = nullptr;
    self->field18 = nullptr;
    AllocBlock* block = (AllocBlock*)FUN_141b138a0(self, 0x80);
    block->field68 = 0;
    block->field40 = nullptr;
    self->field10 = block;
    return self;
}
}   // namespace f4m_14283fb60

// @f4 0x14283fbb0
namespace f4m_14283fbb0 {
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
BlockTree* FUN_14283fbb0(BlockTree* tree)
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
}   // namespace f4m_14283fbb0

// @f4 0x14283fc00
namespace f4m_14283fc00 {
struct Node_14283fc00 {
    char pad0[0x40];
    void* f40;
    char pad1[0x20];
    int f68;
};

struct Table_14283fc00 {
    void FUN_141b13830() throw();
    Node_14283fc00* FUN_141b138a0(uint32_t size) throw();
    char pad[8];
    int f8;
    int fc;
    Node_14283fc00* f10;
    void* f18;
};

Table_14283fc00* FUN_14283fc00(Table_14283fc00* self) {
    self->FUN_141b13830();
    self->fc = 4;
    self->f8 = 0;
    self->f10 = 0;
    self->f18 = 0;
    Node_14283fc00* n = self->FUN_141b138a0(0x80);
    n->f68 = 0;
    n->f40 = 0;
    self->f10 = n;
    return self;
}
}   // namespace f4m_14283fc00

// @f4 0x14283fd10
namespace f4m_14283fd10 {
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
BlockTree* FUN_14283fd10(BlockTree* tree)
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
}   // namespace f4m_14283fd10

// @f4 0x14283fd60
namespace f4m_14283fd60 {
struct Result
{
    uint8_t unknown000[0x40];
    void* unknown040;
    uint8_t unknown048[0x20];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void FUN_141b13830(Object* object);
Result* FUN_141b138a0(Object* object, uint32_t size);

Object* FUN_14283fd60(Object* object)
{
    FUN_141b13830(object);
    object->unknown00c = 4;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = FUN_141b138a0(object, 0x80);
    result->unknown068 = 0;
    result->unknown040 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace f4m_14283fd60

// @f4 0x14283feb0
namespace f4m_14283feb0 {
struct PoolBlockHeader
{
    char pad00[0x30];
    void* next;
    char pad38[0x30];
    int used;
};

struct BlockPool
{
    void* vtable;
    int count;
    int kind;
    PoolBlockHeader* head;
    void* tail;
};

void FUN_141b13830(BlockPool* pool);
PoolBlockHeader* FUN_141b138a0(BlockPool* pool, int size);

// src: reasoned name (initializes pool fields then allocates the first block)
BlockPool* InitBlockPoolWithFirstBlock(BlockPool* pool)
{
    FUN_141b13830(pool);
    pool->kind = 6;
    pool->count = 0;
    pool->head = 0;
    pool->tail = 0;
    PoolBlockHeader* block = FUN_141b138a0(pool, 0x80);
    block->used = 0;
    block->next = 0;
    pool->head = block;
    return pool;
}
}   // namespace f4m_14283feb0

// @f4 0x14283ff20
namespace f4m_14283ff20 {
void* FUN_14285a090(uint32_t id);

// Stores the object FUN_14285a090 finds for the id.
void** FUN_14283ff20(void** result, uint32_t id)
{
    *result = FUN_14285a090(id);
    return result;
}
}   // namespace f4m_14283ff20

// @f4 0x14283ff40
namespace f4m_14283ff40 {
// src: PC_PDB_2019 0x14283ff40
void FUN_141b10fd0(void* allocator);
void FUN_141b10d00(void* base);

extern BSFixedString DAT_146723180;
extern unsigned int DAT_1438c92c0;
extern unsigned int DAT_1438c92c4;

class NiExtraData
{
public:
    NiExtraData(const BSFixedString& kName);
    virtual void unused();
    char pad08[0x10];
};

struct ScatterTable_14283ff40
{
    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    void* pSentinel;
    void* pAllocator;
    void* pEntries;
    ScatterTable_14283ff40(void* apSentinel) : uiCapacity(0), uiFree(0), uiGood(0), pSentinel(apSentinel), pEntries(0) {}
};

struct Array_14283ff40
{
    void* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;
    Array_14283ff40()
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(&uiSize);
    }
};

struct PtrPair
{
    void* p90;
    void* p98;
    PtrPair() : p90(nullptr), p98(nullptr) {}
};

struct FlagByte
{
    bool b;
    FlagByte() : b(true) {}
};

class BSPackedCombinedGeomDataExtra : public NiExtraData
{
public:
    BSPackedCombinedGeomDataExtra();
    ScatterTable_14283ff40 kTableA;
    ScatterTable_14283ff40 kTableB;
    Array_14283ff40 kArray;
    PtrPair kPtrPair;
    void* pFieldA0;
    FlagByte kFlag;
};

BSPackedCombinedGeomDataExtra::BSPackedCombinedGeomDataExtra()
    : NiExtraData(DAT_146723180), kTableA(&DAT_1438c92c0), kTableB(&DAT_1438c92c4)
{
    pFieldA0 = nullptr;
}
}   // namespace f4m_14283ff40

// @f4 0x14283ffe0
namespace f4m_14283ffe0 {
// src: PC_PDB_2019 0x14283ffe0
void FUN_141b10d00(void* self);
void FUN_141b10fd0(void* self);
struct Alloc { uint64_t x; };
struct ArrayBase { uint64_t x; };
struct Elem { Alloc alloc; uint64_t pad; ArrayBase base; };
struct DescEntry {
    uint64_t uldesc;
    Elem shapes[3];
    uint32_t uiNumVerts;
    float fExtra[2];
    bool bHasExtra;
    DescEntry();
};
DescEntry::DescEntry()
{
    uldesc = 0;
    Elem* p = shapes;
    for (int i = 2; i >= 0; --i) {
        FUN_141b10fd0(&p->alloc);
        FUN_141b10d00(&p->base);
        ++p;
    }
    uiNumVerts = 0;
    bHasExtra = false;
    fExtra[0] = 0;
    fExtra[1] = 0;
}
}   // namespace f4m_14283ffe0
