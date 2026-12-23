// src/f4staging/f4blk_141ad0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141ad8090
namespace f4m_141ad8090 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void FUN_141adf4f0(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool FUN_141ad8090(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        FUN_141adf4f0(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8090

// @f4 0x141ad8100
namespace f4m_141ad8100 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void FUN_141adf560(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool FUN_141ad8100(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        FUN_141adf560(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8100

// @f4 0x141ad8170
namespace f4m_141ad8170 {
// Hash table lookup: finds a_key in the bucket chain for a_hash and, when found, copies the entry's value to a_value.
// Returns whether the key was found.

struct Value
{
	void FUN_141adf640(const uint64_t* a_source);
};

struct HashEntry
{
	uint64_t key;     // 00
	uint64_t value;   // 08
	HashEntry* next;  // 10
};

struct HashTable
{
	bool FUN_141ad8170(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value);

	uint32_t unk00;     // 00
	uint32_t capacity;  // 04
	uint64_t unk08;     // 08
	HashEntry* sentinel;  // 10
};

bool HashTable::FUN_141ad8170(HashEntry* a_entries, uint32_t a_hash, const uint64_t* a_key, Value* a_value)
{
	HashEntry* found = 0;
	if (a_entries) {
		HashEntry* entry = &a_entries[a_hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == *a_key) {
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != sentinel);
		}
	}
	bool result = found != 0;
	if (result)
		a_value->FUN_141adf640(&found->value);
	return result;
}
}   // namespace f4m_141ad8170

// @f4 0x141ad81e0
namespace f4m_141ad81e0 {
struct RefObject_141ad81e0 {
    long refCount;
};

struct Object_141ad81e0 {
    uint32_t key;
    uint32_t unk04;
    RefObject_141ad81e0* value;
    Object_141ad81e0* next;
};

struct HashTable_141ad81e0 {
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    Object_141ad81e0* end;
    uint64_t unk18;
    Object_141ad81e0* buckets;
};
void FUN_141ae1100(void*,int);

bool FUN_141ad81e0(HashTable_141ad81e0* table, Object_141ad81e0* buckets, uint32_t hash, const uint32_t* key, RefObject_141ad81e0** slot)
{
    Object_141ad81e0* found = 0;
    if (buckets != 0)
    {
        uint64_t index = (uint64_t)(table->bucketMask - 1) & hash;
        Object_141ad81e0* node = &buckets[index];
        if (node != 0 && node->next != 0)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }

    bool any = found != 0;
    if (any)
    {
        RefObject_141ad81e0* incoming = found->value;
        RefObject_141ad81e0* previous = *slot;
        if (incoming != previous)
        {
            if (incoming != 0)
                _InterlockedIncrement(&incoming->refCount);
            *slot = incoming;
            if (previous != 0)
            {
                if (!_InterlockedDecrement(&previous->refCount))
                    FUN_141ae1100((void*)previous, 1);
            }
        }
    }
    return any;
}
}   // namespace f4m_141ad81e0

// @f4 0x141ad8280
namespace f4m_141ad8280 {
struct Entry {
    int key;
    int pad_a;
    uint64_t value;
    Entry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    Entry* end;
};

extern void FUN_141adf7c0(void* destination, uint64_t* source);

// Looks up a key in a chained hash table and copies the value out when found.
bool FUN_141ad8280(Table* table, Entry* entries, unsigned int hash, const int* key, void* destination)
{
    Entry* found = 0;
    if (entries) {
        Entry* entry = &entries[(table->size - 1) & hash];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        FUN_141adf7c0(destination, &found->value);
    }
    return result;
}
}   // namespace f4m_141ad8280

// @f4 0x141ad82f0
namespace f4m_141ad82f0 {
struct Object_141ad82f0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_141ad82f0 {
    uint32_t key;             
    uint32_t unk04;           
    Object_141ad82f0* value;  
    HashEntry_141ad82f0* next;          
};

struct HashTable_141ad82f0 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_141ad82f0* end;           
    uint64_t unk18;           
    HashEntry_141ad82f0* buckets;       
};

bool FUN_141ad82f0(HashTable_141ad82f0* table, HashEntry_141ad82f0* buckets, uint32_t hash, const uint32_t* key, Object_141ad82f0** out)
{
    HashEntry_141ad82f0* found = 0;
    if (buckets) {
        HashEntry_141ad82f0* entry = &buckets[(table->mask - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        Object_141ad82f0* incoming = found->value;
        Object_141ad82f0* current = *out;
        if (current != incoming) {
            if (incoming)
                _InterlockedIncrement((long*)&incoming->field08);
            *out = incoming;
            if (current && _InterlockedDecrement((long*)&current->field08) == 0)
                current->unk08();
        }
    }

    return result;
}
}   // namespace f4m_141ad82f0

// @f4 0x141ad8400
namespace f4m_141ad8400 {
class BSGameSound;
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

typedef BSTBTreePolicy<BSGameSound *, BSGameSound *,
                       BSTScrapSet<BSGameSound *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    BSGameSoundScrapTree;

template <>
class BSTBTreePolicy<BSGameSound *, BSGameSound *,
                     BSTScrapSet<BSGameSound *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef BSGameSound *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_141aeb2c0(unsigned, unsigned);
    void FUN_141ae56b0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_141ae1700(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_141ae5730();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the BSGameSound * scrap set.
template <>
bool BSGameSoundScrapTree::InsertEntry(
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
    node->FUN_141aeb2c0(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_141ae5730();
  if (hi < Half) {
    result.FUN_141ae1700(node, Half - 1);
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
      result.FUN_141ae1700(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_141ae56b0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_141ae56b0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_141ad8400

// @f4 0x141ad86e0
namespace f4m_141ad86e0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node141ad86e0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node141ad86e0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls141ad86e0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node141ad86e0* f18;   // +0x18
};

struct A141ad86e0 {
    void* f0;
    void* f8;
};

struct S141ad86e0 {
    uint64_t f0;
    int f8;
};

extern bool FUN_141ad8400(Cls141ad86e0*, Node141ad86e0*, int*, A141ad86e0*, void*, void*, S141ad86e0*, bool);
extern void* FUN_141b138a0(Cls141ad86e0*, int);

bool FUN_141ad86e0(Cls141ad86e0* self, Node141ad86e0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node141ad86e0* cur = *pp;
    A141ad86e0 a;
    a.f8 = 0;
    int status = 0;
    S141ad86e0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_141ad8400(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node141ad86e0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node141ad86e0*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_141ad86e0

// @f4 0x141ad87c0
namespace f4m_141ad87c0 {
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
bool FUN_141ad86e0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_141ad87c0(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_141ad86e0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_141ad87c0

// @f4 0x141ad8860
namespace f4m_141ad8860 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor {
    bool operator()(const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* a, const BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key, BSTEventSinkBSAudioUtil_MasterVolumeChangedEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ad8860

// @f4 0x141ad88c0
namespace f4m_141ad88c0 {
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent;  // BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>

// BSTArray<BSTEventSink<BSAudioUtil::MasterVolumeChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSAudioUtil_MasterVolumeChangedEventPtrArray& array, BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSAudioUtil_MasterVolumeChangedEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_141ad88c0

// @f4 0x141ad8920
namespace f4m_141ad8920 {
namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};
}

class BSGameSound
{
public:
	void SetVolume(float afVolume);

	float VolumeAt0xA4() const { return *(const float*)((const char*)this + 0xa4); }
};

class BSTObjectArenaScrapAlloc;

template <class T> class BSTScrapSet
{
public:
	struct Entry
	{
		T Key;
	};

	template <class F> struct SetForEachConstShimFunctor
	{
		F& rFunctor;

		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			rFunctor(arEntry.Key);
			return BSContainer::Continue;
		}
	};
};

template <class Key, class Value, class Entry, class Alloc, int NodeSize, int Unused> class BSTBTreePolicy
{
public:
	enum
	{
		MAX_KEYS = 6
	};

	struct Node
	{
		Entry Keys[MAX_KEYS];
		Node* Children[MAX_KEYS + 1];
		unsigned int uiCount;
	};

	// src: PC_PDB_2019 0x141ad8920
	template <class F> static BSContainer::ForEachResult IterateNode(const Node* apNode, const F& arFunctor)
	{
		const unsigned int count = apNode->uiCount;
		if (count)
		{
			Node* const* ppChild = apNode->Children;
			const Entry* pKey = apNode->Keys;
			unsigned int i = count;
			do
			{
				if (*ppChild)
				{
					const BSContainer::ForEachResult result = IterateNode(*ppChild, arFunctor);
					if (result != BSContainer::Continue)
						return result;
				}
				const BSContainer::ForEachResult result = arFunctor(*pKey);
				if (result != BSContainer::Continue)
					return result;
				++ppChild;
				++pKey;
			} while (--i);
			return *ppChild ? IterateNode(*ppChild, arFunctor) : BSContainer::Continue;
		}
		return BSContainer::Continue;
	}
};

// Brings each playing sound's volume up to date.
struct RefreshSoundVolume
{
	void operator()(BSGameSound* apSound) const { apSound->SetVolume(apSound->VolumeAt0xA4()); }
};

typedef BSTBTreePolicy<BSGameSound*, BSGameSound*, BSTScrapSet<BSGameSound*>::Entry, BSTObjectArenaScrapAlloc, 128, 0> SoundSetPolicy;
template BSContainer::ForEachResult SoundSetPolicy::IterateNode<BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume> >(
    const SoundSetPolicy::Node* apNode, const BSTScrapSet<BSGameSound*>::SetForEachConstShimFunctor<const RefreshSoundVolume>& arFunctor);
}   // namespace f4m_141ad8920

// @f4 0x141ad89c0
namespace f4m_141ad89c0 {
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

void FUN_141ad89c0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad89c0

// @f4 0x141ad8a80
namespace f4m_141ad8a80 {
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

void FUN_141ad8a80(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad8a80

// @f4 0x141ad8b40
namespace f4m_141ad8b40 {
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

void FUN_141ad8b40(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_141ad8b40

// @f4 0x141ad8c00
namespace f4m_141ad8c00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void FUN_141ad8c00(uint8_t* self, void (*fn)(void*, void*), bool freeTable) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 24) != nullptr) {
                fn(table, table + 8);
                *reinterpret_cast<void**>(table + 24) = nullptr;
            }
            table += 32;
        }
        if (freeTable) {
            HeapFree(*reinterpret_cast<void**>(self + 0x20));
            *reinterpret_cast<uint32_t*>(self + 4) = 0;
            *reinterpret_cast<void**>(self + 0x20) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(self + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
    *reinterpret_cast<uint32_t*>(self + 8) = cap;
    *reinterpret_cast<uint32_t*>(self + 0xc) = cap;
}
}   // namespace f4m_141ad8c00

// @f4 0x141ad8cc0
namespace f4m_141ad8cc0 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141ad8cc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_141ad8cc0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_141ad8cc0 {
    volatile long refCount;
};

extern "C" void FUN_141ad8cc0(Cls_141ad8cc0* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_141ad8cc0* entry = static_cast<Entry_141ad8cc0*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_141ad8cc0*>(ref)->refCount) == 0) {
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_141ad8cc0*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_141ad8cc0

// @f4 0x141ad8f10
namespace f4m_141ad8f10 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980[];

struct Cls_141ad8cc0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

struct Entry_141ad8cc0 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

struct RefCounted_141ad8cc0 {
    volatile long refCount;
};

extern "C" void FUN_141ad8f10(Cls_141ad8cc0* self, void (*callback)(void*, void*), uint8_t flag)
{
    Entry_141ad8cc0* entry = static_cast<Entry_141ad8cc0*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ref = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ref != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_141ad8cc0*>(ref)->refCount) == 0) {
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, ref, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_141ad8cc0*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_141ad8f10
