// src/f4staging/f4blk_140f90000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140f9d070
namespace f4m_140f9d070 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140f9d070(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f9d070

// @f4 0x140f9d100
namespace f4m_140f9d100 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140f9d100 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140f9d100 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140f9d100* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140f9d100* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140f9d100(void* context, Entry140f9d100** item)
{
    EntryManager140f9d100* manager = DAT_1438ccfd0;
    Entry140f9d100* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140f9d100

// @f4 0x140f9d150
namespace f4m_140f9d150 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140f9d150(ManagedObject* const& object)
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
}   // namespace f4m_140f9d150

// @f4 0x140f9d1d0
namespace f4m_140f9d1d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140f9d1d0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f9d1d0

// @f4 0x140f9d1f0
namespace f4m_140f9d1f0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_140f9d1f0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f9d1f0

// @f4 0x140f9d220
namespace f4m_140f9d220 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140f9d220: hash a 64-bit value with the supplied seed.
uint32_t FUN_140f9d220(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140f9d220

// @f4 0x140f9d240
namespace f4m_140f9d240 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_140f9d240(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_140f9d240

// @f4 0x140f9d260
namespace f4m_140f9d260 {
extern void FUN_140f9d2c0(void* self, void* a2, void* arg, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140f9d260(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    FUN_140f9d2c0(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140f9d260

// @f4 0x140f9d2c0
namespace f4m_140f9d2c0 {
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
void FUN_140f9d2c0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_140f9d2c0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_140f9d2c0(owner, child, context, release);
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
}   // namespace f4m_140f9d2c0

// @f4 0x140f9d7b0
namespace f4m_140f9d7b0 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int FUN_140f9de30(void* object, void** value);
int FUN_140f9ceb0(void* value, void* object);

void FUN_140f9d7b0(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (FUN_140f9de30(*slot, &value) != 1) {
                        return;
                    }
                }
                if (FUN_140f9ceb0(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                FUN_140f9de30(*slot, &value);
            }
        }
    }
}
}   // namespace f4m_140f9d7b0

// @f4 0x140f9d840
namespace f4m_140f9d840 {
void FUN_140f9d880(void* self, void** value);

void FUN_140f9d840(void* self, void* value)
{
    void* saved = value;
    FUN_140f9d880((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140f9d840

// @f4 0x140f9d880
namespace f4m_140f9d880 {
// src: reasoned names for the table iterator and the body lookup callback
struct hknpBodyId
{
    uint32_t value;
};

class bhkPhysicsSystem
{
public:
    bool ContainsBodyId(hknpBodyId bodyId) const;
};

struct PhysicsSystemEntry
{
    bhkPhysicsSystem* system;
    const PhysicsSystemEntry* next;
};

struct PhysicsSystemTableIterator
{
    const PhysicsSystemEntry* entry;
    const PhysicsSystemEntry* end;

    void Advance()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
    }
};

struct PhysicsSystemTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeEntryHint;
    const PhysicsSystemEntry* sentinel;
    uint8_t allocatorState;
    const PhysicsSystemEntry* pTable;

    PhysicsSystemTableIterator Begin() const
    {
        PhysicsSystemTableIterator iterator = {nullptr, nullptr};
        if (pTable) {
            iterator.entry = pTable;
            iterator.end = pTable + capacity;
            while (iterator.entry < iterator.end ? iterator.entry->next == nullptr : false) {
                ++iterator.entry;
            }
        }
        return iterator;
    }

    PhysicsSystemTableIterator End() const
    {
        const PhysicsSystemEntry* end = pTable ? pTable + capacity : nullptr;
        PhysicsSystemTableIterator iterator = {end, end};
        return iterator;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindPhysicsBody
{
    bool* found;
    hknpBodyId bodyId;

    ForEachResult operator()(bhkPhysicsSystem* const& system) const
    {
        *found = system->ContainsBodyId(bodyId);
        return *found ? kStop : kContinue;
    }
};

struct FindPhysicsBodyShim
{
    const FindPhysicsBody& callback;

    ForEachResult operator()(const PhysicsSystemEntry& entry) const
    {
        return callback(entry.system);
    }
};

// src: PC_PDB_2019 0x140f9d880
void FUN_140f9d880(const PhysicsSystemTable* table, const FindPhysicsBodyShim& aFunctor)
{
    PhysicsSystemTableIterator iterator = table->Begin();
    const PhysicsSystemTableIterator end = table->End();
    ForEachResult result = kContinue;
    for (; iterator.entry != end.entry && result == kContinue; iterator.Advance()) {
        result = aFunctor(*iterator.entry);
    }
}
}   // namespace f4m_140f9d880

// @f4 0x140f9d940
namespace f4m_140f9d940 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class NiObject : public NiRefObject {};
class bhkPhysicsSystem : public NiObject {};

template <class T> class NiPointer {
public:
    bool operator==(const NiPointer& other) const { return object == other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* replacement = other.object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

template <class K, class V> struct BSTSetKeyValuePolicy {
    K key;
    const V& GetValue() const { return key; }
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableKernel : public Traits, public Traits::Hash {
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, Out& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->GetValue();
        return found;
    }
};

typedef NiPointer<bhkPhysicsSystem> PhysicsSystemPtr;
typedef BSTScatterTableEntry<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy> PhysicsSystemEntry;
typedef BSTScatterTableTraits<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<PhysicsSystemPtr>,
                              BSTScatterTableHeapAllocator<PhysicsSystemEntry>, 8> PhysicsSystemTraits;

// src: PC_PDB_2019 0x140f9d940
template bool BSTScatterTableKernel<PhysicsSystemTraits>::GetAt<PhysicsSystemPtr>(
    const PhysicsSystemEntry*, unsigned int, const PhysicsSystemPtr&, PhysicsSystemPtr&) const;
}   // namespace f4m_140f9d940

// @f4 0x140f9d9d0
namespace f4m_140f9d9d0 {
class bhkPhysicsSystem;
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

typedef BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                       BSTScrapSet<bhkPhysicsSystem *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    bhkPhysicsSystemScrapTree;

template <>
class BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                     BSTScrapSet<bhkPhysicsSystem *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef bhkPhysicsSystem *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void FUN_140fa0820(unsigned, unsigned);
    void FUN_140f9fdf0(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void FUN_140f9f6f0(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *FUN_140f9fe70();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the bhkPhysicsSystem * scrap set.
template <>
bool bhkPhysicsSystemScrapTree::InsertEntry(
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
    node->FUN_140fa0820(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = FUN_140f9fe70();
  if (hi < Half) {
    result.FUN_140f9f6f0(node, Half - 1);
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
      result.FUN_140f9f6f0(node, Half);
      const unsigned prefix = shift - 1;
      right->FUN_140f9fdf0(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->FUN_140f9fdf0(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace f4m_140f9d9d0

// @f4 0x140f9dcb0
namespace f4m_140f9dcb0 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node140f9dcb0 {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node140f9dcb0* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls140f9dcb0 {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node140f9dcb0* f18;   // +0x18
};

struct A140f9dcb0 {
    void* f0;
    void* f8;
};

struct S140f9dcb0 {
    uint64_t f0;
    int f8;
};

extern bool FUN_140f9d9d0(Cls140f9dcb0*, Node140f9dcb0*, int*, A140f9dcb0*, void*, void*, S140f9dcb0*, bool);
extern void* FUN_141b138a0(Cls140f9dcb0*, int);

bool FUN_140f9dcb0(Cls140f9dcb0* self, Node140f9dcb0** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node140f9dcb0* cur = *pp;
    A140f9dcb0 a;
    a.f8 = 0;
    int status = 0;
    S140f9dcb0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = FUN_140f9d9d0(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node140f9dcb0* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node140f9dcb0*)FUN_141b138a0(self, 0x80);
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
}   // namespace f4m_140f9dcb0

// @f4 0x140f9dd90
namespace f4m_140f9dd90 {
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
bool FUN_140f9dcb0(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool FUN_140f9dd90(Pool* pool, void* first, void* second, void* third, bool flag)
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
    return FUN_140f9dcb0(pool, &pool->root, first, second, third, flag);
}
}   // namespace f4m_140f9dd90

// @f4 0x140f9de30
namespace f4m_140f9de30 {
int FUN_140f9ceb0(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int FUN_140f9de30(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = FUN_140f9de30(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = FUN_140f9ceb0(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = FUN_140f9de30(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace f4m_140f9de30

// @f4 0x140f9dec0
namespace f4m_140f9dec0 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool aligned);

struct RefObj_140f9dec0 {
    virtual void v0();
    virtual void Destroy();
    int refs;
};

struct Entry_140f9dec0 {
    RefObj_140f9dec0* ref;
    void* key;
};

struct Table_140f9dec0 {
    char pad0[4];
    uint32_t size;
    uint32_t capacity;
    uint32_t free;
    char pad1[0x10];
    Entry_140f9dec0* entries;

    void FUN_140f9dec0(void (*callback)(Entry_140f9dec0*, Entry_140f9dec0*), bool freeMemory);
};

void Table_140f9dec0::FUN_140f9dec0(void (*callback)(Entry_140f9dec0*, Entry_140f9dec0*), bool freeMemory)
{
    Entry_140f9dec0* e = entries;
    if (e) {
        uint32_t n = size;
        if (n) {
            do {
                --n;
                if (e->key) {
                    callback(e, e);
                    RefObj_140f9dec0* r = e->ref;
                    e->key = 0;
                    if (r && AtomicDecrement((long*)&r->refs) == 0)
                        r->Destroy();
                }
                ++e;
            } while (n != 0);
        }
        if (freeMemory) {
            Entry_140f9dec0* block = entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            size = 0;
            entries = 0;
        }
    } else {
        size = 0;
    }
    capacity = size;
    free = size;
}
}   // namespace f4m_140f9dec0

// @f4 0x140f9df90
namespace f4m_140f9df90 {
struct NiObj_140f9df90 {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr_140f9df90 {
    NiObj_140f9df90* ptr;
    NiPtr_140f9df90(const NiPtr_140f9df90& other) : ptr(other.ptr) {
        NiObj_140f9df90* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_140f9df90 {
    NiPtr_140f9df90 key;
    ScatterEntry_140f9df90* next;
    ScatterEntry_140f9df90(const NiPtr_140f9df90& newKey, ScatterEntry_140f9df90* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140f9df90;
extern ScatterEntry_140f9df90* FUN_140f9fc50(ScatterTable_140f9df90* table, ScatterEntry_140f9df90* entries);
extern void FUN_141b10830(uint32_t* outHash, NiObj_140f9df90* key, uint32_t seed);

struct ScatterTable_140f9df90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140f9df90* sentinel;
    int SetAtIfNotPresent(ScatterEntry_140f9df90* entries, uint32_t hash, const NiPtr_140f9df90* key);
};

// src: PC_PDB_2019 0x140f9df90
int ScatterTable_140f9df90::SetAtIfNotPresent(ScatterEntry_140f9df90* entries, uint32_t hash, const NiPtr_140f9df90* key) {
    int result = 0;
    if (entries) {
        ScatterEntry_140f9df90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140f9df90(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_140f9df90* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140f9df90* freeEntry = FUN_140f9fc50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.ptr, 0);
                    ScatterEntry_140f9df90* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140f9df90(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140f9df90), entry, sizeof(ScatterEntry_140f9df90));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140f9df90(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140f9df90
