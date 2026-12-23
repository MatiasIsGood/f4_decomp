// src/f4staging/f4blk_1424b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include "MemoryManager.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1424bc260
namespace f4m_1424bc260 {
struct Entry {
  unsigned short key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(unsigned short v) : key(v) {}
  operator unsigned short() const { return key; }
};
struct TreeNode {
  Entry keys[10];
  TreeNode *children[11];
  unsigned size;
  void FUN_1424c1a50(unsigned, unsigned);
  void FUN_1424c0100(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void FUN_1424bf080(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
// src: PDB specialization of BSTBTreePolicy::InsertEntry for
// BSTScrapSet<unsigned short>.
struct ScrapTree {
  TreeNode *FUN_1424c0190();
  bool FUN_1424bc260(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::FUN_1424bc260(TreeNode *node, unsigned &split,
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
        FUN_1424bc260(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.key = key;
    split = 1;
  }
  if (size < 10) {
    node->FUN_1424c1a50(hi, size);
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  TreeNode *right = FUN_1424c0190();
  if (hi < 5) {
    result.FUN_1424bf080(node, 4);
    unsigned n = 4 - hi;
    if (n) {
      size_t bytes = n * sizeof(unsigned short);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(node->children + hi + 2, bytes, node->children + hi + 1, bytes);
    }
    new (node->keys + hi) Entry(incoming.key);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, 10, node->keys + 5, 10);
    memcpy_s(right->children + 1, 40, node->children + 6, 40);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 5;
    if (shift) {
      result.FUN_1424bf080(node, 5);
      unsigned prefix = shift - 1;
      right->FUN_1424c0100(0, node, 6, prefix);
      new (right->keys + prefix) Entry(incoming.key);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.key.key = incoming.key.key;
      result.right = incoming.right;
    }
    if (dest < 5)
      right->FUN_1424c0100(dest, node, 5 + dest, 5 - dest);
  }
  node->size = 5;
  right->size = 5;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_1424bc260

// @f4 0x1424bc540
namespace f4m_1424bc540 {
struct BSTObjectArenaScrapAlloc {
    void* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool FUN_1424bc260(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned short const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *FUN_141b138a0(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UShortTree;
template <>
class BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned short>::Entry Entry;
    struct Node {
        Entry keys[10];
        Node *children[11];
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
    bool InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x1424bc540
bool UShortTree::InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *oldRoot = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = FUN_1424bc260(this, oldRoot, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(FUN_141b138a0(this, 128));
            uiAllocatedSize += 10;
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
}   // namespace f4m_1424bc540

// @f4 0x1424bc620
namespace f4m_1424bc620 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_1424bc540(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_1424bc620 {
    char pad_a[0x18];
    PoolNode_1424bc620 *next;
    char pad_b[0x50];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_1424bc620 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_1424bc620 *slot;
    PoolNode_1424bc620 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_1424bc620(SlotPool_1424bc620 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_1424bc620 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_1424bc620 *)FUN_141b138a0(pool, 0x80);
            pool->node_count += 0xa;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_1424bc540(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_1424bc620

// @f4 0x1424bc6c0
namespace f4m_1424bc6c0 {
struct SearchData
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool FUN_1424bc6c0(SearchData* object, uint16_t* value)
{
    uint32_t count = object->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (object->entries[position] == *value)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_1424bc6c0

// @f4 0x1424bc720
namespace f4m_1424bc720 {
struct SearchData
{
    uint8_t unknown000[0x8];
    uint16_t* entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool FUN_1424bc720(SearchData* object, uint16_t* value)
{
    uint32_t count = object->count;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (object->entries[position] == *value)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace f4m_1424bc720

// @f4 0x1424bc780
namespace f4m_1424bc780 {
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
void FUN_1424bc780(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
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
}   // namespace f4m_1424bc780

// @f4 0x1424bc840
namespace f4m_1424bc840 {
struct ScatterEntry
{
    uint32_t key;    // 00
    uint32_t value;  // 04
    ScatterEntry* next;  // 08
};

struct ScatterTable
{
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    uint32_t freeOffset;     // 0C
    uint64_t unk10;          // 10
    void* allocator;         // 18
    ScatterEntry* entries;   // 20
};

typedef void (*ScatterEntryFunc)(ScatterEntry* entry, uint32_t* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1424bc840(ScatterTable* table, ScatterEntryFunc func, bool release)
{
    ScatterEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count--) {
            if (entry->next) {
                func(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (release) {
            FUN_141b14580(table->allocator, table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeOffset = table->capacity;
}
}   // namespace f4m_1424bc840

// @f4 0x1424bc8e0
namespace f4m_1424bc8e0 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int DAT_1438cce00;            // its initialisation state (2 once set up)
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager_1424bc8e0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class RefObject_1424bc8e0
{
public:
	virtual ~RefObject_1424bc8e0();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct RefPointer_1424bc8e0
{
	RefObject_1424bc8e0* m_object;

	~RefPointer_1424bc8e0()
	{
		if (m_object)
			m_object->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct HashMapEntry_1424bc8e0
{
	void* m_key;                        // 00
	RefPointer_1424bc8e0 m_value;       // 08
	HashMapEntry_1424bc8e0* m_next;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap_1424bc8e0
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	HashMapEntry_1424bc8e0* m_entries;  // 20

	void FUN_1424bc8e0(void (*a_visit)(HashMapEntry_1424bc8e0*, RefPointer_1424bc8e0*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap_1424bc8e0::FUN_1424bc8e0(void (*a_visit)(HashMapEntry_1424bc8e0*, RefPointer_1424bc8e0*), bool a_freeEntries)
{
	if (m_entries)
	{
		HashMapEntry_1424bc8e0* entry = m_entries;
		for (uint32_t count = m_capacity; count; ++entry)
		{
			--count;
			if (entry->m_next)
			{
				a_visit(entry, &entry->m_value);
				RefObject_1424bc8e0* object = entry->m_value.m_object;
				entry->m_next = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (a_freeEntries)
		{
			HashMapEntry_1424bc8e0* entries = m_entries;
			GetMemoryManager_1424bc8e0().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace f4m_1424bc8e0

// @f4 0x1424bc9e0
namespace f4m_1424bc9e0 {
extern "C" void FUN_140748de0(void* self, uint32_t count);
extern "C" void FUN_1425100e0(void* item, void* src);

struct Cls_1424bc9e0 {
    void** vtable;
};

struct Arr_1424bc9e0 {
    void* data;
    uint32_t size;
};

extern "C" bool FUN_1424bc9e0(Cls_1424bc9e0* self, Arr_1424bc9e0* arr)
{
    uint32_t count;
    void (*fn)(Cls_1424bc9e0*, uint32_t*) = reinterpret_cast<void (*)(Cls_1424bc9e0*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    FUN_140748de0(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arr->data) + (static_cast<uint64_t>(i) << 4);
            FUN_1425100e0(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bc9e0

// @f4 0x1424bca60
namespace f4m_1424bca60 {
extern "C" void FUN_1407491c0(void* self, uint32_t count);
extern "C" void FUN_1424f9ee0(void* item, void* arg);

struct Cls_1424bca60 {
    void** vtable;
};

extern "C" bool FUN_1424bca60(Cls_1424bca60* self, void* list)
{
    uint32_t count;
    void** vtable = self->vtable;
    typedef void (*GetCountFn)(Cls_1424bca60*, uint32_t*);
    reinterpret_cast<GetCountFn>(vtable[4])(self, &count);
    FUN_1407491c0(list, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = *reinterpret_cast<void***>(list);
            FUN_1424f9ee0(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_1424bca60

// @f4 0x1424bcae0
namespace f4m_1424bcae0 {

// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,
//   BSTObjectArenaScrapAlloc,128,0>::Search<NoOpFunctor>
// src: PC_PDB_2019 0x1424bcae0  (bscore/bstbtree.h)
//
// Stand-in for the policy class. Layout taken from the game's code:
// ushort keys at +0x00 (key[i] -> [node + i*2]), child pointers at +0x18
// (child[i] -> [node + i*8 + 0x18]), key count dword at +0x70.

struct BSTBTreePolicy_ush
{
	struct Node
	{
		unsigned short mKeys[12];       // 0x00
		Node *         mChildren[10];   // 0x18
		uint32_t       mFlags;          // 0x68
		uint8_t        pad0[4];         // 0x6c
		uint32_t       mCount;          // 0x70
		uint8_t        pad1[12];        // 0x74
	};

	struct NoOpFunctor
	{
		inline bool operator()(unsigned short &aKey, unsigned short &aData) { return true; }
	};

	static bool FUN_1424bcae0(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor);
};

bool BSTBTreePolicy_ush::FUN_1424bcae0(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor)
{
	for (;;)
	{
		uint32_t uiLow = 0;							// 973
		const uint32_t uiCount = apNode->mCount;	// 972
		uint32_t uiHigh = uiCount;					// 974
		while (apNode->mCount)						// 976
		{
			const uint32_t uiMid = (uiHigh + uiLow) >> 1;	// 978
			if (arKey <= apNode->mKeys[uiMid])				// 979
				uiHigh = uiMid;								// 981
			else
				uiLow = uiMid + 1;							// 985
			if (uiLow >= uiHigh)							// 976
				break;
		}
		const unsigned short usKey = arKey;
		if ((uiHigh < uiCount) && (apNode->mKeys[uiHigh] == usKey))	// 988
			return true;
		apNode = apNode->mChildren[uiHigh];					// 995
		if (apNode == nullptr)								// 997
			return false;									// 998
	}
}
}   // namespace f4m_1424bcae0

// @f4 0x1424bcb60
namespace f4m_1424bcb60 {
struct ScatterEntry_1424bcb60 {
    uint16_t key;
    ScatterEntry_1424bcb60* next;
    ScatterEntry_1424bcb60(const uint16_t& newKey, ScatterEntry_1424bcb60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1424bcb60;
extern ScatterEntry_1424bcb60* FUN_1424bfd90(ScatterTable_1424bcb60* table, ScatterEntry_1424bcb60* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1424bcb60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424bcb60* sentinel;
    bool SetAt(ScatterEntry_1424bcb60* entries, uint32_t hash, const uint16_t* key);
};

// src: PC_PDB_2019 0x1424bcb60
bool ScatterTable_1424bcb60::SetAt(ScatterEntry_1424bcb60* entries, uint32_t hash, const uint16_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424bcb60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1424bcb60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424bcb60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1424bcb60* freeEntry = FUN_1424bfd90(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1424bcb60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1424bcb60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424bcb60), entry, sizeof(ScatterEntry_1424bcb60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1424bcb60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424bcb60

// @f4 0x1424bcca0
namespace f4m_1424bcca0 {
struct ScatterEntry_1424bcca0 {
    uint16_t key;
    uint32_t value;
    ScatterEntry_1424bcca0* next;

    void Set(const uint16_t& newKey, const uint32_t& newValue, ScatterEntry_1424bcca0* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_1424bcca0;
extern ScatterEntry_1424bcca0* FUN_1424bfde0(ScatterTable_1424bcca0* table, ScatterEntry_1424bcca0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable_1424bcca0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1424bcca0* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry_1424bcca0* entries, uint32_t hash, const uint16_t* key, const uint32_t* value);
};

bool ScatterTable_1424bcca0::InsertEntry(ScatterEntry_1424bcca0* entries, uint32_t hash, const uint16_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1424bcca0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1424bcca0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_1424bcca0* freeEntry = FUN_1424bfde0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1424bcca0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1424bcca0), entry, sizeof(ScatterEntry_1424bcca0));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1424bcca0

// @f4 0x1424bce20
namespace f4m_1424bce20 {
struct Arg;
void FUN_1424bc620(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1424bce20(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1424bc620(a, b, c, d, false);
}
}   // namespace f4m_1424bce20

// @f4 0x1424bce40
namespace f4m_1424bce40 {
struct Table_1424bce40
{
    char pad0[0x20];
    void* entries;      // 0x20
};

void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
bool FUN_1424bcb60(Table_1424bce40* table, void* entries, uint32_t hash, uint16_t* key, void* a, void* b);
void FUN_1424c09c0(Table_1424bce40* table);

bool FUN_1424bce40(Table_1424bce40* table, uint16_t* key, void* a, void* b)
{
    uint32_t hashValue;
    FUN_141b107a0(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    bool found = FUN_1424bcb60(table, table->entries, hash, key, a, b);
    while (!found)
    {
        FUN_1424c09c0(table);
        found = FUN_1424bcb60(table, table->entries, hash, key, a, b);
    }
    return found;
}
}   // namespace f4m_1424bce40

// @f4 0x1424bced0
namespace f4m_1424bced0 {
struct ShortKeyEntry
{
    uint16_t key;  // 00
    uint32_t value;  // 04
    ShortKeyEntry* next;  // 08
};

struct ShortKeyInsertHint
{
};

void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);

// A scatter table keyed by a 16-bit value, allocated from the scrap heap.
struct ShortKeyScrapScatterTable1424c0ad0
{
    uint32_t unk00;  // 00
    uint32_t capacity;  // 04
    uint32_t freeCount;  // 08
    uint32_t freeOffset;  // 0C
    ShortKeyEntry* sentinel;  // 10
    void* allocator;  // 18
    ShortKeyEntry* entries;  // 20

    bool FUN_1424bcca0(ShortKeyEntry* table, uint32_t hash, const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
    void FUN_1424bced0(const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
};

void GrowShortKeyScrapScatterTable_1424c0ad0(ShortKeyScrapScatterTable1424c0ad0* table);

// Inserts (or replaces) the value for key, growing the table until the insert succeeds.
void ShortKeyScrapScatterTable1424c0ad0::FUN_1424bced0(const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint)
{
    uint32_t crc;
    FUN_141b107a0(crc, key, 0);
    uint32_t hash = crc;
    while (!FUN_1424bcca0(entries, hash, key, value, hint))
        GrowShortKeyScrapScatterTable_1424c0ad0(this);
}
}   // namespace f4m_1424bced0

// @f4 0x1424bcf60
namespace f4m_1424bcf60 {
extern "C" void FUN_14255b060(void* elem, void* dst);

uint8_t FUN_1424bcf60(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14255b060(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcf60

// @f4 0x1424bcfc0
namespace f4m_1424bcfc0 {
extern "C" void FUN_14250fc20(void* elem, void* dst);

uint8_t FUN_1424bcfc0(void* dst, uint8_t* arr)
{
    uint32_t count = *reinterpret_cast<uint32_t*>(arr + 16);
    typedef void (*ReserveFn)(void*, uint32_t);
    (*reinterpret_cast<ReserveFn**>(dst))[32 / 8](dst, count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            FUN_14250fc20(*reinterpret_cast<uint8_t**>(arr) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace f4m_1424bcfc0
