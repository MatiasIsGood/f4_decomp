// src/f4staging/f4blk_1403d0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include <new>
#include <string.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x1403d0000
namespace f4m_1403d0000 {
struct Reference;
struct ReferenceVisitor;
struct ReferenceHandle
{
    Reference* reference;
};

enum VisitResult
{
    Stop = 0,
    Continue = 1
};

struct SpinLock
{
    uint32_t owner;
    volatile long depth;

    void Release()
    {
        const long previousDepth = depth;
        const long remaining = previousDepth - 1;
        if (remaining == 0)
        {
            owner = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, remaining, previousDepth);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

void FUN_1400244d0(SpinLock* lock, uint32_t spinCount);
VisitResult FUN_1403d6c50(ReferenceVisitor* visitor, const ReferenceHandle& handle);

struct ReferenceArray
{
    ReferenceHandle* volatile entries;
    uint32_t capacity;
    uint32_t growth;
    int32_t count;

    const ReferenceHandle& At(uint32_t index) const { return entries[index]; }
};

struct ReferenceCollection
{
    uint8_t collectionHeader[0x70];
    ReferenceArray references;
    uint8_t collectionMetadata[0x38];
    SpinLock lock;
};

struct ReferenceLockScope
{
    SpinLock* lock;
    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_1400244d0(lock, 0);
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

VisitResult FUN_1403d0000(ReferenceCollection* collection, ReferenceVisitor* visitor)
{
    ReferenceLockScope scope;
    scope.Enter(&collection->lock);
    VisitResult result = Continue;
    for (int32_t index = collection->references.count - 1; index >= 0 && result == Continue; --index)
        result = FUN_1403d6c50(visitor, collection->references.At(index));
    scope.Leave();
    return result;
}
}   // namespace f4m_1403d0000

// @f4 0x1403d00a0
namespace f4m_1403d00a0 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
int FUN_1403d6d10(void* context, void* entry);

struct EntryOwner {
    uint8_t field_00[0x70];
    BSTArrayHeapAllocator entries;
    BSTArrayBase entryCount;
    uint8_t field_84[0x3c];
    BSSpinLock lock;
};

int FUN_1403d00a0(EntryOwner* owner, void* context)
{
    BSSpinLock* lock = &owner->lock;
    FUN_1400244d0(lock, NULL);

    int result = 1;
    for (uint32_t i = owner->entryCount.size - 1; static_cast<int>(i) >= 0 && result == 1; --i) {
        void** entries = static_cast<void**>(owner->entries.data);
        result = FUN_1403d6d10(context, &entries[i]);
    }

    if (lock) {
        uint32_t lockCount = lock->lockCount;
        if (lockCount - 1 == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
        } else {
            _InterlockedDecrement((long*)&lock->lockCount);
        }
    }
    return result;
}
}   // namespace f4m_1403d00a0

// @f4 0x1403d0320
namespace f4m_1403d0320 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_1403d0320(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1403d0320(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_1403d0320

// @f4 0x1403d0390
namespace f4m_1403d0390 {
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

bool FUN_1403d0390(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_1403d0390

// @f4 0x1403d0400
namespace f4m_1403d0400 {
struct Reference;

struct ReferenceVtable
{
    void (*destroy)(Reference* reference);
    void (*deleteThis)(Reference* reference);
};

struct Reference
{
    const ReferenceVtable* vtable;
    volatile long refCount;
};

struct ReferencePtr
{
    Reference* value;

    void Assign(Reference* next)
    {
        Reference* previous = value;
        if (previous != next)
        {
            if (next)
                _InterlockedIncrement(&next->refCount);
            value = next;
            if (previous && _InterlockedDecrement(&previous->refCount) == 0)
                previous->vtable->deleteThis(previous);
        }
    }
};

struct TableKey;
struct Entry
{
    const TableKey* key;
    ReferencePtr reference;
    Entry* next;
};

struct ReferenceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* chainEnd;

    const Entry* Find(Entry* entries, uint32_t hash, const TableKey* const& key) const
    {
        const Entry* found = 0;
        if (entries)
        {
            Entry* entry = entries + ((capacity - 1) & hash);
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return found;
    }
};

bool FUN_1403d0400(const ReferenceTable* table, Entry* entries, uint32_t hash,
                   const TableKey* const& key, ReferencePtr& output)
{
    const Entry* entry = table->Find(entries, hash, key);
    const bool found = entry ? true : false;
    if (found)
        output.Assign(entry->reference.value);
    return found;
}
}   // namespace f4m_1403d0400

// @f4 0x1403d04a0
namespace f4m_1403d04a0 {
struct Object_1403d04a0 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_1403d04a0 {
    uint32_t key;             
    uint32_t unk04;           
    Object_1403d04a0* value;  
    HashEntry_1403d04a0* next;          
};

struct HashTable_1403d04a0 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_1403d04a0* end;           
    uint64_t unk18;           
    HashEntry_1403d04a0* buckets;       
};

bool FUN_1403d04a0(HashTable_1403d04a0* table, HashEntry_1403d04a0* buckets, uint32_t hash, const uint32_t* key, Object_1403d04a0** out)
{
    HashEntry_1403d04a0* found = 0;
    if (buckets) {
        HashEntry_1403d04a0* entry = &buckets[(table->mask - 1) & hash];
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
        Object_1403d04a0* incoming = found->value;
        Object_1403d04a0* current = *out;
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
}   // namespace f4m_1403d04a0

// @f4 0x1403d0540
namespace f4m_1403d0540 {
struct Object_1403d0540 {
    virtual void unk00();
    virtual void unk08();

    uint32_t field08;
};

struct HashEntry_1403d0540 {
    uint32_t key;             
    uint32_t unk04;           
    Object_1403d0540* value;  
    HashEntry_1403d0540* next;          
};

struct HashTable_1403d0540 {
    uint32_t unk00;           
    uint32_t mask;            
    uint64_t field08;           
    HashEntry_1403d0540* end;           
    uint64_t unk18;           
    HashEntry_1403d0540* buckets;       
};

bool FUN_1403d0540(HashTable_1403d0540* table, HashEntry_1403d0540* buckets, uint32_t hash, const uint32_t* key, Object_1403d0540** out)
{
    HashEntry_1403d0540* found = 0;
    if (buckets) {
        HashEntry_1403d0540* entry = &buckets[(table->mask - 1) & hash];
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
        Object_1403d0540* incoming = found->value;
        Object_1403d0540* current = *out;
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
}   // namespace f4m_1403d0540

// @f4 0x1403d06a0
namespace f4m_1403d06a0 {
struct SubMap_1403d06a0 {
    uint64_t unk00[3];
    uint64_t lock;
};

extern "C" uint8_t DAT_1438cc980;
extern "C" uint32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(void* mgr, uint32_t* state);
extern "C" void* FUN_141b0efd0(void* mgr, size_t size, uint32_t align, bool zero);
extern "C" void FUN_141b0f2e0(void* mgr, void* ptr, bool zero);
extern "C" SubMap_1403d06a0* FUN_1401cdab0(void* ptr, uint32_t arg);
extern "C" void FUN_1401cdb60(SubMap_1403d06a0* sub);
extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_141b10c00(void* lock);
extern "C" void FUN_1403d05e0(SubMap_1403d06a0* sub, void* a2, void* a3);
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

static inline void* GetMemMgr_1403d06a0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct AutoWriteLock_1403d06a0 {
    void* lock;
    AutoWriteLock_1403d06a0(void* l) : lock(l) {
        FUN_141b109b0(l);
    }
    ~AutoWriteLock_1403d06a0() {
        if (lock) {
            FUN_141b10c00(lock);
        }
    }
};

struct AutoTag_1403d06a0 {
    uint32_t prev;
    AutoTag_1403d06a0(uint32_t v) { prev = DAT_146a8c9c0; DAT_146a8c9c0 = v; }
    ~AutoTag_1403d06a0() { DAT_146a8c9c0 = prev; }
};

struct Handler_1403d06a0 {
    uint64_t unk00[4];
    SubMap_1403d06a0* subMap;

    void Dispatch(void* a2, void* a3);
};

// Lazily initializes the sub-map under a TLS memory context and dispatches to it.
// src: reasoned name
void Handler_1403d06a0::Dispatch(void* a2, void* a3) {
    AutoTag_1403d06a0 tag(0x3c);
    if (!subMap) {
        void* mem = FUN_141b0efd0(GetMemMgr_1403d06a0(), sizeof(SubMap_1403d06a0), 0, false);
        SubMap_1403d06a0* created = mem ? FUN_1401cdab0(mem, 1) : NULL;
        if (_InterlockedCompareExchange64((long long*)&subMap, (long long)created, 0) != 0 && created) {
            {
                AutoWriteLock_1403d06a0 guard(&created->lock);
            }
            FUN_1401cdb60(created);
            FUN_141b0f2e0(GetMemMgr_1403d06a0(), created, false);
        }
    }
    FUN_1403d05e0(subMap, a2, a3);
}
}   // namespace f4m_1403d06a0

// @f4 0x1403d0810
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")
namespace f4m_1403d0810 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
#define F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED
class BGSLightingTemplate : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1403d0810(FormReference<BGSLightingTemplate>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSLightingTemplate*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1403d0810
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSLightingTemplate_DEFINED")

// @f4 0x1403d0890
namespace f4m_1403d0890 {
typedef unsigned Key;
typedef unsigned __int64 Value;
struct TreeEntry {
  Key key;
  Value value;
  TreeEntry &operator=(const TreeEntry &other) {
    key = other.key;
    value = other.value;
    return *this;
  }
  TreeEntry() : key(0), value(0) {}
  TreeEntry(const TreeEntry &rhs) : key(rhs.key), value(rhs.value) {}
};
struct Promotion;
struct TreePage {
  void putEntry(unsigned index, const Promotion &p);
  TreeEntry records[10];
  TreePage *children[11];
  unsigned count;
};
struct Tree;
struct Promotion {
  TreeEntry entry;
  TreePage *right;
  Promotion() : right(0) {}
};
struct InsertResult {
  TreeEntry *record;
  unsigned added;
};
extern void FUN_1403d8190(Promotion *, TreePage *, unsigned);
extern void FUN_1403db820(TreePage *, unsigned, TreePage *, unsigned, unsigned);
extern TreePage *FUN_1403db900(Tree *);
inline void TreePage::putEntry(unsigned index, const Promotion &p) {
  new (records + index) TreeEntry(p.entry);
  children[index + 1] = p.right;
}
extern void FUN_1403de6c0(TreePage *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool FUN_1403d0890(Tree *tree, TreePage *page, unsigned &split,
                   Promotion &promoted, const Key &key, const Value &value,
                   InsertResult &result, bool unique) {
  unsigned index = 0;
  unsigned count = page->count;
  unsigned first = 0, last = count;
  if (count) {
    do {
      unsigned mid = (first + last) / 2;
      if (key <= page->records[mid].key)
        last = mid;
      else
        first = mid + 1;
    } while (first < last);
    if (last < count && page->records[last].key == key) {
      result.added = 0;
      if (!unique) {
        page->records[last].value = value;
        return true;
      }
      return false;
    }
  }
  Promotion next;
  if (page->children[last]) {
    bool success = FUN_1403d0890(tree, page->children[last], split, next, key,
                                 value, result, unique);
    if (!split)
      return success;
  } else {
    next.entry.key = key;
    next.entry.value = value;
    split = 1;
  }
  if (count < 10) {
    FUN_1403de6c0(page, last, count);
    page->putEntry(last, next);
    page->count = count + 1;
    split = 0;
  } else {
    TreePage *right = FUN_1403db900(tree);
    if (last < 5) {
      FUN_1403d8190(&promoted, page, 4);
      unsigned move = 4 - last;
      if (move) {
        size_t bytes = move * sizeof(TreeEntry);
        memmove_s(page->records + last + 1, bytes, page->records + last, bytes);
        bytes = move * sizeof(TreePage *);
        memmove_s(page->children + 2 + last, bytes, page->children + 1 + last,
                  bytes);
      }
      page->putEntry(last, next);
      memcpy_s(right->records, 5 * sizeof(TreeEntry), page->records + 5,
               5 * sizeof(TreeEntry));
      memcpy_s(right->children + 1, 5 * sizeof(TreePage *), page->children + 6,
               5 * sizeof(TreePage *));
    } else {
      unsigned distance = last - 5;
      if (distance) {
        FUN_1403d8190(&promoted, page, 5);
        FUN_1403db820(right, 0, page, 6, distance - 1);
        right->putEntry(distance - 1, next);
        index = distance;
      } else
        promoted = next;
      if (index < 5)
        FUN_1403db820(right, index, page, 5 + index, 5 - index);
    }
    page->count = 5;
    right->count = 5;
    right->children[0] = promoted.right;
    promoted.right = right;
  }
  return true;
}
}   // namespace f4m_1403d0890

// @f4 0x1403d0bf0
namespace f4m_1403d0bf0 {
struct Node_1403d0bf0;

struct EntryAccum {
    unsigned int key;
    void *pValue;
    Node_1403d0bf0 *pNode;
};

struct PreviousValueInvokedDetect {
    void *rHandler;
    unsigned int uiUniqueKey;
};

struct Node_1403d0bf0 {
    unsigned int Entries_Key;        // +0x00
    void *Entries_pValue;           // +0x08
    char pad_0x10[0x90];            // +0x10 to +0xa0
    Node_1403d0bf0 *pNodes[2];      // +0xa0 (pNodes[0]), +0xa8 (pNodes[1])
    char pad_0xb0[0x48];            // +0xb0 to +0xf8
    unsigned int uiUsedEntries;     // +0xf8
};

struct BSTBTreePolicy_1403d0bf0 {
    char pad_0x00[0x08];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    char pad_0x10[0x04];
    Node_1403d0bf0 *pAvailNodes;
};

// Callee declarations
bool FUN_1403d0890(
    BSTBTreePolicy_1403d0bf0 *this_ptr,
    Node_1403d0bf0 *node,
    unsigned int *uiheightModified,
    EntryAccum *accum,
    unsigned int *arKey,
    void *arValue,
    PreviousValueInvokedDetect *pvhid,
    bool abRequireUnique);

void *FUN_141b138a0(BSTBTreePolicy_1403d0bf0 *this_ptr, unsigned int size);

// The target function
// PDB name: BSTBTreePolicy<unsigned int, CollectedObjectData*, ...>::InsertEntry<...::NoOpFunctor>  // src: PDB 1.10.155
int FUN_1403d0bf0(
    BSTBTreePolicy_1403d0bf0 *this_ptr,
    Node_1403d0bf0 **arpNode,
    unsigned int *arKey,
    void *arValue,
    void *arPreviousValue,
    bool abRequireUnique)
{
    Node_1403d0bf0 *node = *arpNode;

    EntryAccum accum;
    accum.key = 0;
    accum.pValue = nullptr;
    accum.pNode = nullptr;

    unsigned int uiheightModified = 0;

    PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;

    bool result = FUN_1403d0890(
        this_ptr,
        node,
        &uiheightModified,
        &accum,
        arKey,
        arValue,
        &pvhid,
        abRequireUnique);

    if (uiheightModified != 0) {
        Node_1403d0bf0 *pAvailNodes = this_ptr->pAvailNodes;
        if (pAvailNodes != nullptr) {
            this_ptr->pAvailNodes = pAvailNodes->pNodes[0];
        } else {
            pAvailNodes = (Node_1403d0bf0 *)FUN_141b138a0(this_ptr, 0x100u);
            this_ptr->uiAllocatedSize += 10;
        }
        pAvailNodes->uiUsedEntries = 1;
        pAvailNodes->pNodes[0] = node;
        pAvailNodes->Entries_Key = accum.key;
        pAvailNodes->Entries_pValue = accum.pValue;
        pAvailNodes->pNodes[1] = accum.pNode;
        *arpNode = pAvailNodes;
    }

    this_ptr->uiActiveEntry += pvhid.uiUniqueKey;
    return result;
}
}   // namespace f4m_1403d0bf0

// @f4 0x1403d0cf0
namespace f4m_1403d0cf0 {
extern "C" void *FUN_141b138a0(void *pool, unsigned int size);
extern "C" void FUN_1403d0bf0(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode_1403d0cf0 {
    char pad_a[0xa0];
    PoolNode_1403d0cf0 *next;
    char pad_b[0x50];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool_1403d0cf0 {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode_1403d0cf0 *slot;
    PoolNode_1403d0cf0 *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch_1403d0cf0(SlotPool_1403d0cf0 *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode_1403d0cf0 *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode_1403d0cf0 *)FUN_141b138a0(pool, 0x100);
            pool->node_count += 0xa;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    FUN_1403d0bf0(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace f4m_1403d0cf0

// @f4 0x1403d0db0
namespace f4m_1403d0db0 {
namespace BSContainer {
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

class NiNode;

class TESObjectCELL
{
public:
    NiNode* CombinedObjectNode() const;
};

struct BSTObjectArenaScrapAlloc
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
};

// B-tree set of form IDs (order 9).
struct FormIDSet : public BSTObjectArenaScrapAlloc
{
    struct Node
    {
        uint32_t Keys[8];
        Node* pChildren[9];
        uint32_t uiUsedEntries;
    };

    bool Contains(uint32_t auiKey) const
    {
        for (const Node* pNode = pRoot; pNode; )
        {
            const uint32_t uiCount = pNode->uiUsedEntries;
            uint32_t uiLow = 0;
            uint32_t uiHigh = uiCount;
            while (uiLow < uiHigh)
            {
                uint32_t uiMid = (uiLow + uiHigh) >> 1;
                if (auiKey <= pNode->Keys[uiMid])
                    uiHigh = uiMid;
                else
                    uiLow = uiMid + 1;
            }
            if (uiHigh < uiCount && pNode->Keys[uiHigh] == auiKey)
                return true;
            pNode = pNode->pChildren[uiHigh];
        }
        return false;
    }

    Node* pRoot;
    Node* pAvailNodes;
};

namespace {
struct CollectedObjectData;
}

struct CollectedObjectEntry
{
    uint32_t uiFormID;
    CollectedObjectData* pData;
};

// Handles one collected object that is not in the skip set.
struct ProcessCollectedObjectFunctor
{
    void operator()(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

// The inner functor's operator() is the separately compiled lambda.
struct ProcessCollectedObjectLambda
{
    void FUN_1403cae20(uint32_t auiFormID, CollectedObjectData* apData, NiNode* apCombinedNode) const;
};

struct ForEachCollectedObjectFunctor
{
    const FormIDSet* pSkipSet;
    const ProcessCollectedObjectLambda* pProcess;
    const TESObjectCELL* pCell;

    BSContainer::ForEachResult operator()(const CollectedObjectEntry& arEntry) const
    {
        const FormIDSet& rSkipSet = *pSkipSet;
        CollectedObjectData* pData = arEntry.pData;
        uint32_t uiFormID = arEntry.uiFormID;
        if (!rSkipSet.Contains(uiFormID))
        {
            if (!(uiFormID & 0x40000000))
                pProcess->FUN_1403cae20(uiFormID, pData, pCell->CombinedObjectNode());
            else
                pProcess->FUN_1403cae20(uiFormID, pData, 0);
        }
        return BSContainer::kContinue;
    }
};

struct CollectedObjectMapPolicy
{
    struct Node
    {
        CollectedObjectEntry Entries[10];
        Node* pChildren[11];
        uint32_t uiUsedEntries;
    };

    static BSContainer::ForEachResult FUN_1403d0db0(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor);
};

// src: PC_PDB_2019 0x1403d0db0
BSContainer::ForEachResult CollectedObjectMapPolicy::FUN_1403d0db0(const Node* apNode, const ForEachCollectedObjectFunctor& arFunctor)
{
    uint32_t uiCount = apNode->uiUsedEntries;
    if (uiCount)
    {
        Node* const* ppChild = apNode->pChildren;
        const CollectedObjectEntry* pEntry = apNode->Entries;
        do
        {
            if (*ppChild)
            {
                BSContainer::ForEachResult eResult = FUN_1403d0db0(*ppChild, arFunctor);
                if (eResult != BSContainer::kContinue)
                    return eResult;
            }
            arFunctor(*pEntry);
            ++pEntry;
            ++ppChild;
        } while (--uiCount);

        return *ppChild ? FUN_1403d0db0(*ppChild, arFunctor) : BSContainer::kContinue;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403d0db0

// @f4 0x1403d0ee0
namespace f4m_1403d0ee0 {
class NiNode;

// src: reasoned names for the traversal outcome and callback state.
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace {
// src: reasoned names for the cell scene and its child array.
struct CellSceneRoot {
    std::aligned_storage<0x120, 8>::type objectState;
    const void* childArrayVtable;
    NiNode* const* children;
    uint16_t capacity;
    uint16_t childEnd;
};

struct LoadedCellData {
    std::aligned_storage<0x1c0, 8>::type runtimeState;
    const CellSceneRoot* root;
};

struct CollectedObjectData;

// src: PC_PDB_2019 0x1403d0ee0
struct CollectedObjectEntry {
    enum { kUseCellChild = 1u << 30 };
    uint32_t formID;
    CollectedObjectData* data;
};

// src: reasoned name for the B-tree traversal node.
struct CollectedObjectNode {
    CollectedObjectEntry entries[10];
    const CollectedObjectNode* children[11];
    uint32_t entryCount;
};
}

// src: RTTI
class TESObjectCELL {
public:
    NiNode* CombinedObjectNode() const;

    std::aligned_storage<0xd0, 8>::type formState;
    const LoadedCellData* loadedData;
};

// src: reasoned name for the inner callable.
struct CollectedObjectCallback {
    BSContainer::ForEachResult FUN_1403cae20(uint32_t formID, CollectedObjectData* data,
                                           NiNode* node) const;
};

// src: reasoned name for the captured callback and cell.
struct CollectedObjectVisitor {
    const CollectedObjectCallback* callback;
    const TESObjectCELL* cell;

    BSContainer::ForEachResult operator()(CollectedObjectData* data, uint32_t formID) const
    {
        NiNode* sceneNode;
        if ((formID & CollectedObjectEntry::kUseCellChild) != 0) {
            const uint16_t childIndex = 9;
            const LoadedCellData* loadedData = cell->loadedData;
            const CellSceneRoot* root = loadedData ? loadedData->root : 0;
            sceneNode = root && childIndex < root->childEnd ? root->children[childIndex] : 0;
        } else {
            sceneNode = cell->CombinedObjectNode();
        }
        return callback->FUN_1403cae20(formID, data, sceneNode);
    }
};

// src: PC_PDB_2019 0x1403d0ee0
BSContainer::ForEachResult FUN_1403d0ee0(const CollectedObjectNode* apNode,
                                       const CollectedObjectVisitor& arFunctor)
{
    struct Cursor {
        const CollectedObjectEntry* entry;
        const CollectedObjectNode* const* child;
        uint32_t remaining;
    };
    Cursor cursor;
    cursor.entry = apNode->entries;
    cursor.remaining = apNode->entryCount;
    if (cursor.remaining != 0) {
        cursor.child = apNode->children;
        BSContainer::ForEachResult result;
        do {
            if (*cursor.child) {
                result = FUN_1403d0ee0(*cursor.child, arFunctor);
                if (result != BSContainer::kContinue)
                    return result;
            }

            result = arFunctor(cursor.entry->data, cursor.entry->formID);
            if (result != BSContainer::kContinue)
                return result;

            ++cursor.entry;
            ++cursor.child;
        } while (--cursor.remaining);

        if (*cursor.child)
            result = FUN_1403d0ee0(*cursor.child, arFunctor);
        return result;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1403d0ee0

// @f4 0x1403d0fe0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403d0fe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1403d0fe0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1403d0fe0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")
