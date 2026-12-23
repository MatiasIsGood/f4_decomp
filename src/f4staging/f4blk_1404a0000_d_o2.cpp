// src/f4staging/f4blk_1404a0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x1404ad1c0
namespace f4m_1404ad1c0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1404ad1c0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404ad1c0

// @f4 0x1404ad240
namespace f4m_1404ad240 {
struct HandleOwner1404ad240 {
    char header[0x200];
    char handleTable[8];
};

extern HandleOwner1404ad240* DAT_1438ccfd8;
extern void FUN_140006840(void* table, void* object, uint32_t handle);

// src: reasoned name (visitor: adds each non-null object to the owner's table under its handle, keeps iterating)
bool RegisterHandleVisitor1404ad240(const uint32_t* handle, void** object)
{
    if (*object) {
        FUN_140006840(DAT_1438ccfd8->handleTable, *object, *handle);
    }
    return false;
}
}   // namespace f4m_1404ad240

// @f4 0x1404ad2d0
namespace f4m_1404ad2d0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_1404ad2d0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404ad2d0

// @f4 0x1404ad320
namespace f4m_1404ad320 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1404ad320(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1404ad320

// @f4 0x1404ad3a0
namespace f4m_1404ad3a0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1404ad3a0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1404ad3a0

// @f4 0x1404ad3c0
namespace f4m_1404ad3c0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1404ad3c0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1404ad3c0

// @f4 0x1404ad3f0
namespace f4m_1404ad3f0 {
extern void FUN_1404ad4b0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1404ad3f0(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1404ad4b0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404ad3f0

// @f4 0x1404ad450
namespace f4m_1404ad450 {
extern void FUN_1404ad590(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1404ad450(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_1404ad590(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1404ad450

// @f4 0x1404ad4b0
namespace f4m_1404ad4b0 {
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
void FUN_1404ad4b0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_1404ad4b0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_1404ad4b0(owner, child, context, release);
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
}   // namespace f4m_1404ad4b0

// @f4 0x1404ad590
namespace f4m_1404ad590 {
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
void FUN_1404ad590(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_1404ad590(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_1404ad590(owner, child, context, release);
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
}   // namespace f4m_1404ad590

// @f4 0x1404ad670
namespace f4m_1404ad670 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_1404aec70(void* context, void* item);

void FUN_1404ad670(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_1404aec70(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_1404ad670

// @f4 0x1404ad6e0
namespace f4m_1404ad6e0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1404ad6e0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1404ad6e0

// @f4 0x1404ad750
namespace f4m_1404ad750 {
struct BGSImpactData;
namespace ImpactDataSet {
typedef BGSImpactData *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void FUN_1404b0130(unsigned, unsigned);
  void FUN_1404af860(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1404af190(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_1404af960();
  bool FUN_1404ad750(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1404ad750(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        FUN_1404ad750(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->FUN_1404b0130(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1404af960();
  if (hi < 3) {
    result.FUN_1404af190(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.FUN_1404af190(node, 3);
      unsigned prefix = shift - 1;
      right->FUN_1404af860(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->FUN_1404af860(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace ImpactDataSet
}   // namespace f4m_1404ad750

// @f4 0x1404ada30
namespace f4m_1404ada30 {
struct BGSTextureSet;
namespace TextureScrapSet {
typedef BGSTextureSet *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void FUN_1404b01a0(unsigned, unsigned);
  void FUN_1404af8e0(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1404af1e0(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_1404af9b0();
  bool FUN_1404ada30(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1404ada30(TreeNode *node, unsigned &split,
                              Promotion &result, const Entry &key, void *value,
                              ExistingValue &existing, bool unique) {
  unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (key.key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi] == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  Promotion incoming;
  incoming.right = 0;
  TreeNode *child = node->children[hi];
  if (child) {
    bool ok =
        FUN_1404ada30(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->FUN_1404b01a0(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1404af9b0();
  if (hi < 3) {
    result.FUN_1404af1e0(node, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 3, node->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, node->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      result.FUN_1404af1e0(node, 3);
      unsigned prefix = shift - 1;
      right->FUN_1404af8e0(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->FUN_1404af8e0(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace TextureScrapSet
}   // namespace f4m_1404ada30

// @f4 0x1404add10
namespace f4m_1404add10 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1404add10 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1404add10* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1404add10 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1404add10* f18;   // +0x18
};

struct A1404add10 {
    void* f0;
    void* f8;
};

struct S1404add10 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1404ad750(Cls1404add10*, Node1404add10*, int*, A1404add10*, void*, void*, S1404add10*, bool);
extern void* FUN_141b138a0(Cls1404add10*, int);

bool FUN_1404add10(Cls1404add10* self, Node1404add10** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1404add10* cur = *pp;
    A1404add10 a;
    a.f8 = 0;
    int status = 0;
    S1404add10 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1404ad750(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1404add10* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1404add10*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_1404add10

// @f4 0x1404addf0
namespace f4m_1404addf0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1404addf0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1404addf0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1404addf0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1404addf0* f18;   // +0x18
};

struct A1404addf0 {
    void* f0;
    void* f8;
};

struct S1404addf0 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1404ada30(Cls1404addf0*, Node1404addf0*, int*, A1404addf0*, void*, void*, S1404addf0*, bool);
extern void* FUN_141b138a0(Cls1404addf0*, int);

bool FUN_1404addf0(Cls1404addf0* self, Node1404addf0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1404addf0* cur = *pp;
    A1404addf0 a;
    a.f8 = 0;
    int status = 0;
    S1404addf0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1404ada30(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1404addf0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1404addf0*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_1404addf0

// @f4 0x1404aded0
namespace f4m_1404aded0 {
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
bool FUN_1404add10(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1404aded0(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_1404add10(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1404aded0

// @f4 0x1404adf70
namespace f4m_1404adf70 {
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
bool FUN_1404addf0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1404adf70(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_1404addf0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1404adf70
