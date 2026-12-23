// src/f4staging/f4blk_1405e0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1405eb430
namespace f4m_1405eb430 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x98];
    Entry* entries;
    uint8_t unknown0a0[0x8];
    uint32_t count;
};

uint32_t FUN_1405f0680(void* context, Entry* entry);

void FUN_1405eb430(Object* object, void* context)
{
    uint32_t count = object->count;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = object->entries;
        result = FUN_1405f0680(context, &entries[index]);
    }
}
}   // namespace f4m_1405eb430

// @f4 0x1405eb4a0
namespace f4m_1405eb4a0 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Object
{
    uint8_t unknown000[0x98];
    Entry* entries;
    uint8_t unknown0a0[0x8];
    uint32_t count;
};

uint32_t FUN_1405f0740(void* context, Entry* entry);

void FUN_1405eb4a0(Object* object, void* context)
{
    uint32_t count = object->count;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = object->entries;
        result = FUN_1405f0740(context, &entries[index]);
    }
}
}   // namespace f4m_1405eb4a0

// @f4 0x1405eb510
namespace f4m_1405eb510 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_1405eb510(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_1405eb510

// @f4 0x1405eb580
namespace f4m_1405eb580 {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool FUN_1405eb580(HashTable* table, HashEntry* buckets, uint32_t hash, void** key, void** out)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *out = found->value;
    return ok;
}
}   // namespace f4m_1405eb580

// @f4 0x1405eb5f0
namespace f4m_1405eb5f0 {
struct FUN_1405eb5f0_Entry {
    uint64_t key;
    uint64_t value;
    FUN_1405eb5f0_Entry* next;
};

struct FUN_1405eb5f0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_1405eb5f0_Entry* sentinel;
};

// Looks the key up in its hash chain and copies the found value to the output; false when absent.
bool FUN_1405eb5f0(FUN_1405eb5f0_Table* table, FUN_1405eb5f0_Entry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    FUN_1405eb5f0_Entry* result = 0;
    if (entries) {
        FUN_1405eb5f0_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}
}   // namespace f4m_1405eb5f0

// @f4 0x1405eb660
namespace f4m_1405eb660 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1405eb660
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1405eb660(HashTableHeader_1405eb660* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_1405eb660

// @f4 0x1405eb6f0
namespace f4m_1405eb6f0 {
struct TESQuest;
namespace QuestScrapSet {
typedef const TESQuest *Key;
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
  void FUN_1405f80a0(unsigned, unsigned);
  void FUN_1405f4d20(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1405f21c0(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_1405f4da0();
  bool FUN_1405eb6f0(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1405eb6f0(TreeNode *node, unsigned &split,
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
        FUN_1405eb6f0(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 6) {
    node->FUN_1405f80a0(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1405f4da0();
  if (hi < 3) {
    result.FUN_1405f21c0(node, 2);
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
      result.FUN_1405f21c0(node, 3);
      unsigned prefix = shift - 1;
      right->FUN_1405f4d20(0, node, 4, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 3)
      right->FUN_1405f4d20(dest, node, 3 + dest, 3 - dest);
  }
  node->size = 3;
  right->size = 3;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace QuestScrapSet
}   // namespace f4m_1405eb6f0

// @f4 0x1405eb9d0
namespace f4m_1405eb9d0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node1405eb9d0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node1405eb9d0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls1405eb9d0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node1405eb9d0* f18;   // +0x18
};

struct A1405eb9d0 {
    void* f0;
    void* f8;
};

struct S1405eb9d0 {
    uint64_t f0;
    int f8;
};

extern bool FUN_1405eb6f0(Cls1405eb9d0*, Node1405eb9d0*, int*, A1405eb9d0*, void*, void*, S1405eb9d0*, bool);
extern void* FUN_141b138a0(Cls1405eb9d0*, int);

bool FUN_1405eb9d0(Cls1405eb9d0* self, Node1405eb9d0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node1405eb9d0* cur = *pp;
    A1405eb9d0 a;
    a.f8 = 0;
    int status = 0;
    S1405eb9d0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_1405eb6f0(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node1405eb9d0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node1405eb9d0*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_1405eb9d0

// @f4 0x1405ebab0
namespace f4m_1405ebab0 {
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
bool FUN_1405eb9d0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_1405ebab0(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_1405eb9d0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_1405ebab0

// @f4 0x1405ebb50
namespace f4m_1405ebb50 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebb50(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebb50

// @f4 0x1405ebbb0
namespace f4m_1405ebbb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebbb0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebbb0

// @f4 0x1405ebc10
namespace f4m_1405ebc10 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebc10(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebc10

// @f4 0x1405ebc70
namespace f4m_1405ebc70 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebc70(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebc70

// @f4 0x1405ebcd0
namespace f4m_1405ebcd0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebcd0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebcd0

// @f4 0x1405ebd30
namespace f4m_1405ebd30 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebd30(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebd30

// @f4 0x1405ebd90
namespace f4m_1405ebd90 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_1405ebd90 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_1405ebd90(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_1405ebd90::FUN_1405ebd90(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebd90

// @f4 0x1405ebdf0
namespace f4m_1405ebdf0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebdf0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebdf0

// @f4 0x1405ebe50
namespace f4m_1405ebe50 {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder_1405ebe50 {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool FUN_1405ebe50(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder_1405ebe50::FUN_1405ebe50(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebe50

// @f4 0x1405ebeb0
namespace f4m_1405ebeb0 {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool FUN_1405ebeb0(PointerArray* array, void** key) {
    int index = -1;
    for (uint32_t i = 0; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace f4m_1405ebeb0

// @f4 0x1405ebf10
namespace f4m_1405ebf10 {
struct EntryKey
{
    uint64_t objectId;
    uint32_t type;
};

bool FUN_140568480(const EntryKey* entry, const EntryKey& key);

struct EntryArray
{
    EntryKey* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool FUN_1405ebf10(const EntryKey& key) const;
};

bool EntryArray::FUN_1405ebf10(const EntryKey& key) const
{
    const uint32_t end = count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = 0; index < end && found == missing; ++index)
    {
        if (FUN_140568480(&entries[index], key))
            found = index;
    }
    return found != missing;
}
}   // namespace f4m_1405ebf10

// @f4 0x1405ebf90
namespace f4m_1405ebf90 {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool FUN_140568480(const Entry* entry, const void* target);

bool FUN_1405ebf90(SearchArray* array, const void* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (FUN_140568480(&array->entries[index], target))
            found = index;
    }
    return found != -1;
}
}   // namespace f4m_1405ebf90
