// src/f4staging/f4blk_1400a0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include <new>
#include <string.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1400a6020
namespace f4m_1400a6020 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a5ce0(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a6020(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a5ce0(collection, &context);
}
}   // namespace f4m_1400a6020

// @f4 0x1400a6050
namespace f4m_1400a6050 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a58c0(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a6050(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a58c0(collection, &context);
}
}   // namespace f4m_1400a6050

// @f4 0x1400a6080
namespace f4m_1400a6080 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a5c10(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a6080(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a5c10(collection, &context);
}
}   // namespace f4m_1400a6080

// @f4 0x1400a60b0
namespace f4m_1400a60b0 {
struct Entry_1400a60b0
{
    void* first;
    void* second;
};

struct Group_1400a60b0
{
    char pad00[0x18];
    uint32_t flags;                 // 0x18
    uint32_t pad1c;
    union { Entry_1400a60b0 inlineEntries[1]; Entry_1400a60b0* heapEntries; char storage[0x10]; };   // 0x20
    uint32_t count;                 // 0x30

    Entry_1400a60b0* data() { return (flags & 0x80000000) ? inlineEntries : heapEntries; }
    Entry_1400a60b0* begin() { return count == 0 ? 0 : data(); }
    Entry_1400a60b0* end() { return count == 0 ? 0 : data() + count; }

    void FUN_1400a60b0(void** target, bool flag);
};

void* FUN_1400ba4a0(Group_1400a60b0* group, Entry_1400a60b0* entry, bool flag);
void FUN_14008e0d0(void* a, void* b, void* c, bool d);

void Group_1400a60b0::FUN_1400a60b0(void** target, bool flag)
{
    Entry_1400a60b0* it = begin();
    Entry_1400a60b0* last = end();
    for (; it != last; ++it)
    {
        void* resolved = FUN_1400ba4a0(this, it, flag);
        FUN_14008e0d0(*target, resolved, it->first, false);
    }
}
}   // namespace f4m_1400a60b0

// @f4 0x1400a6170
namespace f4m_1400a6170 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a5db0(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a6170(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a5db0(collection, &context);
}
}   // namespace f4m_1400a6170

// @f4 0x1400a61a0
namespace f4m_1400a61a0 {
struct TraversalOwner;
struct TraversalCollection;
struct TraversalContext {
    void* target;
    TraversalOwner* owner;
    bool* state;
};
extern void FUN_1400a5a80(TraversalCollection* collection, TraversalContext* context);

void FUN_1400a61a0(TraversalOwner* owner, void* target, bool state)
{
    TraversalContext context = {target, owner, &state};
    TraversalCollection* collection = reinterpret_cast<TraversalCollection*>(reinterpret_cast<uint8_t*>(owner) + 0x18);
    FUN_1400a5a80(collection, &context);
}
}   // namespace f4m_1400a61a0

// @f4 0x1400a6390
namespace f4m_1400a6390 {
extern "C" bool FUN_1400a6430(void** data, unsigned int& id, void* owner);
// src: PC_PDB_2019 0x1400a6390
bool FUN_1400a6390(void** data, unsigned int& id, void* owner) { return FUN_1400a6430(data, id, owner); }
}   // namespace f4m_1400a6390

// @f4 0x1400a63b0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")
namespace f4m_1400a63b0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSGodRays_DEFINED
#define F4_FORM_REFERENCE_BGSGodRays_DEFINED
class BGSGodRays : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400a63b0(FormReference<BGSGodRays>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSGodRays*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400a63b0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSGodRays_DEFINED")

// @f4 0x1400a6430
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectREFR_DEFINED")
namespace f4m_1400a6430 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectREFR_DEFINED
#define F4_FORM_REFERENCE_TESObjectREFR_DEFINED
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400a6430(FormReference<TESObjectREFR>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESObjectREFR*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400a6430
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectREFR_DEFINED")

// @f4 0x1400a64b0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")
namespace f4m_1400a64b0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESWorldSpace_DEFINED
#define F4_FORM_REFERENCE_TESWorldSpace_DEFINED
class TESWorldSpace : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1400a64b0(FormReference<TESWorldSpace>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<TESWorldSpace*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1400a64b0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESWorldSpace_DEFINED")

// @f4 0x1400a6530
namespace f4m_1400a6530 {
namespace ReferenceHandleSet {
typedef unsigned Key;
struct Entry {
  Key key;
  Entry() : key(0) {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[8];
  TreeNode *children[9];
  unsigned size;
  void FUN_1400b68f0(unsigned, unsigned);
  void FUN_1400b36b0(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1400b1670(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *FUN_1400b3740();
  bool FUN_1400a6530(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1400a6530(TreeNode *node, unsigned &split,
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
        FUN_1400a6530(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 8) {
    node->FUN_1400b68f0(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1400b3740();
  if (hi < 4) {
    result.FUN_1400b1670(node, 3);
    unsigned n = 3 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, sizeof(Key) * 4, node->keys + 4, sizeof(Key) * 4);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 4, node->children + 5,
             sizeof(TreeNode *) * 4);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 4;
    if (shift) {
      result.FUN_1400b1670(node, 4);
      unsigned prefix = shift - 1;
      right->FUN_1400b36b0(0, node, 5, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 4)
      right->FUN_1400b36b0(dest, node, 4 + dest, 4 - dest);
  }
  node->size = 4;
  right->size = 4;
  right->children[0] = result.right;
  result.right = right;
  return true;
}

} // namespace ReferenceHandleSet
}   // namespace f4m_1400a6530

// @f4 0x1400a6810
namespace f4m_1400a6810 {
class TESObjectREFR;
template<unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
private:
    unsigned handle;
};
template<class T, class Untyped> class BSPointerHandle : public Untyped {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool FUN_1400a6530(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, RefHandle const &arKey, RefHandle const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<RefHandle, RefHandle, BSTScrapSet<RefHandle>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> HandleTree;
template <>
class BSTBTreePolicy<RefHandle, RefHandle, BSTScrapSet<RefHandle>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<RefHandle>::Entry Entry;
    struct Node {
        Entry keys[8];
        Node *children[9];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const RefHandle &arKey, const RefHandle &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x1400a6810
bool HandleTree::InsertEntry(Node *&arpNode, const RefHandle &arKey, const RefHandle &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_1400a6530(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 8;
        }
        root->size = 1;
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace f4m_1400a6810

// @f4 0x1400a68f0
namespace f4m_1400a68f0 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_1400a6810(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_1400a68f0 {
    char pad_00[0x20];
    PoolNode_1400a68f0 *next;
    char pad_28[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_1400a68f0 {
    char pad_00[0xc];
    unsigned int node_count;
    PoolNode_1400a68f0 *slot;
    PoolNode_1400a68f0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_1400a68f0(SlotPool_1400a68f0 *pool, unsigned long long a2,
                                      unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_1400a68f0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_1400a68f0 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_1400a6810(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_1400a68f0

// @f4 0x1400a6990
namespace f4m_1400a6990 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BGSKeyword*, BGSKeyword*>: tells whether two items are the same.
struct BGSKeywordEqualFunctor {
    bool operator()(const BGSKeyword* a, const BGSKeyword* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1400a6990(BGSKeywordPtrArray& array, BGSKeyword*& key, BGSKeywordEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BGSKeyword**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400a6990

// @f4 0x1400a69f0
namespace f4m_1400a69f0 {
struct BGSKeyword;  // BGSKeyword

// BSTArray<BGSKeyword*, BSTArrayHeapAllocator>
struct BGSKeywordPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool FUN_1400a69f0(BGSKeywordPtrArray& array, BGSKeyword*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BGSKeyword**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1400a69f0

// @f4 0x1400a6a50
namespace f4m_1400a6a50 {
bool FUN_1400a6a50(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 0x18ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1400a6a50

// @f4 0x1400a6ab0
namespace f4m_1400a6ab0 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride8(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 2 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace f4m_1400a6ab0

// @f4 0x1400a6b10
namespace f4m_1400a6b10 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1400a6b10(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1400a6b10

// @f4 0x1400a6bd0
namespace f4m_1400a6bd0 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1400a6bd0(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1400a6bd0

// @f4 0x1400a6c90
namespace f4m_1400a6c90 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void FUN_1400a6c90(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1400a6c90

// @f4 0x1400a6d50
namespace f4m_1400a6d50 {
struct RefSlot;
struct MapEntry_1400a6d50;
struct MapEntryObject_1400a6d50;
void FUN_141b0f2e0(void*,void*,bool);
void FUN_141b0f450(void*,int*);
void FUN_141b41e60(RefSlot*);

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

struct MapTable_1400a6d50 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    MapEntry_1400a6d50* entries;
};

struct MapEntry_1400a6d50 {
    void* slot;
    MapEntryObject_1400a6d50* object;
    int64_t unk10;
};

struct MapEntryObject_1400a6d50 {
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int FUN_1400a6d50(MapTable_1400a6d50* self, void (*callback)(MapEntry_1400a6d50*, void*), bool freeAll)
{
    MapEntry_1400a6d50* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                callback(entry, &entry->object);
                MapEntryObject_1400a6d50* object = entry->object;
                entry->unk10 = 0;
                if (object != nullptr)
                {
                    if (_InterlockedDecrement(&object->refCount) == 0)
                    {
                        FUN_141b41e60((RefSlot*)&object->unk08);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0((void*)&DAT_1438cc980, object, 0);
                    }
                }
                FUN_141b41e60((RefSlot*)&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            MapEntry_1400a6d50* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450((void*)&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0((void*)&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1400a6d50

// @f4 0x1400a6e70
namespace f4m_1400a6e70 {
struct HashSlot
{
    const char* key;
    uint64_t value[2];
    HashSlot* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashSlot* endOfChain;
    void* allocator;
    HashSlot* slots;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

inline void FreeSlots(HashSlot* slots)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, slots, false);
}

void FUN_141b41e60(const char** key);

typedef void (*ClearSlot)(const char** key, uint64_t* value);

void FUN_1400a6e70(HashTable* table, ClearSlot clear, bool releaseStorage)
{
    HashSlot* slot = table->slots;
    if (slot)
    {
        uint32_t remaining = table->capacity;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next)
            {
                clear(&slot->key, slot->value);
                slot->next = 0;
                FUN_141b41e60(&slot->key);
            }
            ++slot;
        }

        if (releaseStorage)
        {
            FreeSlots(table->slots);
            table->capacity = 0;
            table->slots = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }

    table->freeCount = table->capacity;
    table->nextFree = table->capacity;
}
}   // namespace f4m_1400a6e70

// @f4 0x1400a6f30
namespace f4m_1400a6f30 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14d8;
uint8_t FUN_1400a6f30(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d14d8, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6f30

// @f4 0x1400a6f90
namespace f4m_1400a6f90 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14b0;
uint8_t FUN_1400a6f90(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436d14b0, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6f90

// @f4 0x1400a6ff0
namespace f4m_1400a6ff0 {
extern "C" bool FUN_140d06bc0(void* self, int* out);
extern "C" void* FUN_140152c90(int x);
extern "C" void* __RTDynamicCast(void* p, long off, void* src, void* dst, int flags);
extern "C" char DAT_1436cb140;
extern "C" char DAT_1436cec70;
uint8_t FUN_1400a6ff0(void* self, void** out)
{
    int x = 0;
    bool ok = FUN_140d06bc0(self, &x);
    void* p = FUN_140152c90(x);
    void* r = __RTDynamicCast(p, 0, &DAT_1436cb140, &DAT_1436cec70, 0);
    *out = r;
    return ok;
}
}   // namespace f4m_1400a6ff0
