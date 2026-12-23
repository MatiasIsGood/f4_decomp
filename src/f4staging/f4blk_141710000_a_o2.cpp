// src/f4staging/f4blk_141710000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14171a040
namespace f4m_14171a040 {
struct Object;

struct Member18_Object
{
	char data[0x30];
};

struct Member48_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	Member18_Object k18;
	Member48_Object k48;
};

extern unsigned __int64 DAT_145b05778;
unsigned __int64 FUN_141719090(void*);
unsigned __int64 FUN_141719150(void*);

void FUN_14171a040(Object* apThis)
{
	unsigned __int64 r0 = FUN_141719090(&apThis->k48);
	unsigned __int64 v0 = r0;
	unsigned __int64 r1 = FUN_141719150(&apThis->k18);
	unsigned __int64 v1 = r1;
	DAT_145b05778 = 0;
}
}   // namespace f4m_14171a040

// @f4 0x14171a090
namespace f4m_14171a090 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T> (data pointer at +8).  src: reasoned
struct hkRefPtrArray_14171a090 {
    void* unk00;
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start, as their destructors do)
void DestructReferences_14171a090(hkRefPtrArray_14171a090* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
    }
}
}   // namespace f4m_14171a090

// @f4 0x14171a140
namespace f4m_14171a140 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14171a140(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14171a140(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14171a140

// @f4 0x14171a1a0
namespace f4m_14171a1a0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_14171a1a0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14171a1a0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14171a1a0

// @f4 0x14171a200
namespace f4m_14171a200 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_14171a200(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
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
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_14171a200

// @f4 0x14171a2a0
namespace f4m_14171a2a0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14171a2a0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14171a2a0

// @f4 0x14171a340
namespace f4m_14171a340 {
// Returns the string "DeferredDeleter:hkbBehaviorGraph".  src: STRING "DeferredDeleter:hkbBehaviorGraph"
const char* GetDeferredDeleterHkbBehaviorGraphName()
{
    return "DeferredDeleter:hkbBehaviorGraph";
}
}   // namespace f4m_14171a340

// @f4 0x14171a350
namespace f4m_14171a350 {
// BSTScatterTableEntry<hkbBehaviorGraph*, hkbBehaviorGraph*>: one slot of the hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntry {
    void* key;
    void* value;
    HkbBehaviorGraphHkbBehaviorGraphEntry* next;
};

// BSTScatterTableKernel for keys hkbBehaviorGraph* and values hkbBehaviorGraph*: the counts of a hash table.
struct HkbBehaviorGraphHkbBehaviorGraphEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    HkbBehaviorGraphHkbBehaviorGraphEntry* GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
HkbBehaviorGraphHkbBehaviorGraphEntry* HkbBehaviorGraphHkbBehaviorGraphEntryKernel::GetNewEntry(HkbBehaviorGraphHkbBehaviorGraphEntry* entries)
{
    HkbBehaviorGraphHkbBehaviorGraphEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14171a350

// @f4 0x14171a3b0
namespace f4m_14171a3b0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_14171a3b0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_14171a3b0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_14171a3b0

// @f4 0x14171a940
namespace f4m_14171a940 {
// CleanupQueue<BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::HasItems
// src: PDB 1.10.155
struct BehaviorGraphCleanupQueue {
    unsigned char ignored[0x680];
    unsigned int uiQueueStart;                // 0x680  src: PDB 1.10.155
    unsigned char ignored684[0x780 - 0x684];
    unsigned int uiQueueEnd;                  // 0x780  src: PDB 1.10.155
    unsigned char ignored784[0xeb8 - 0x784];
    unsigned int overflowSize;                // 0xeb8  src: PDB 1.10.155

    bool HasItems();  // src: PDB 1.10.155
};

bool BehaviorGraphCleanupQueue::HasItems() {
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { uiQueueEnd, uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    signed int count;
    if (end >= start)
        count = end - start;
    else
        count = end - start + 128;
    const bool hasItems = count > 0;
    if (!hasItems) {
        const bool hasOverflow = overflowSize != 0;
        if (!hasOverflow)
            return hasItems != hasOverflow;
    }
    return true;
}
}   // namespace f4m_14171a940

// @f4 0x14171a980
namespace f4m_14171a980 {
// Always false (a trivial override).
bool FUN_14171a980()
{
    return false;
}
}   // namespace f4m_14171a980

// @f4 0x14171a990
namespace f4m_14171a990 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38_14171a990(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace f4m_14171a990

// @f4 0x14171a9d0
namespace f4m_14171a9d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14171a9d0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14171a9d0

// @f4 0x14171aa90
namespace f4m_14171aa90 {
extern unsigned char DAT_145b05800[];
extern void* DAT_145b05780;
void* FUN_141718a60(void*);

void FUN_14171aa90()
{
    if (DAT_145b05780 == 0)
    {
        DAT_145b05780 = FUN_141718a60(DAT_145b05800);
    }
}
}   // namespace f4m_14171aa90

// @f4 0x14171aad0
namespace f4m_14171aad0 {
extern unsigned char DAT_145b05800[];
extern void* DAT_145b05780;
void* FUN_141718a60(void*);

void FUN_14171aad0()
{
    if (DAT_145b05780 == 0)
    {
        DAT_145b05780 = FUN_141718a60(DAT_145b05800);
    }
}
}   // namespace f4m_14171aad0

// @f4 0x14171ab00
namespace f4m_14171ab00 {
union SingletonState
{
    volatile uint64_t whole;
    struct
    {
        volatile uint32_t low;
        volatile uint32_t high;
    } parts;
};

extern void* DAT_145b05778;
extern unsigned char DAT_145b05790[];
extern SingletonState DAT_145b05794;
extern volatile uint32_t DAT_145b05798;
extern void* DAT_145b057ac;
extern void* DAT_145b057b8;
extern uint32_t DAT_145b057b4;
extern void* DAT_145b057c8;
extern void* DAT_145b057dc;
extern uint32_t DAT_145b057e4;
extern void* DAT_145b057e8;
extern void* DAT_145b057f8;
extern unsigned char DAT_14382eaf0[];
extern unsigned char DAT_14382eaf4[];

void FUN_14171ab00(void)
{
    if (DAT_145b05778 != 0)
        return;

    void* instance = &DAT_145b05790;
    DAT_145b05778 = instance;
    DAT_145b05794.parts.low = 0;
    DAT_145b05798 = 0;
    uint64_t dead = DAT_145b05794.whole;
    (void)dead;
    uint64_t firstTable = (uint64_t)&DAT_14382eaf0;
    DAT_145b057ac = 0;
    DAT_145b057b8 = (void*)firstTable;
    uint64_t secondTable = (uint64_t)&DAT_14382eaf4;
    DAT_145b057b4 = 0;
    DAT_145b057c8 = 0;
    DAT_145b057dc = 0;
    DAT_145b057e4 = 0;
    DAT_145b057e8 = (void*)secondTable;
    DAT_145b057f8 = 0;
    DAT_145b05778 = instance;
}
}   // namespace f4m_14171ab00

// @f4 0x14171ab80
namespace f4m_14171ab80 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14171ab80 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14171ab80(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14171ab80::FUN_14171ab80(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14171ab80

// @f4 0x14171ac00
namespace f4m_14171ac00 {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int FUN_14171ac00() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::FUN_14171ac00() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_14171ac00

// @f4 0x14171ac30
namespace f4m_14171ac30 {
// src: reasoned; a stub that reports no value.
int FUN_14171ac30()
{
    return 0;
}
}   // namespace f4m_14171ac30

// @f4 0x14171ac40
namespace f4m_14171ac40 {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int FUN_14171ac40() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::FUN_14171ac40() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace f4m_14171ac40

// @f4 0x14171ac70
namespace f4m_14171ac70 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145b05780;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void FUN_14171ac70() {
    if (DAT_145b05780) {
        DAT_145b05780->Destroy(false);
        DAT_145b05780 = nullptr;
    }
}
}   // namespace f4m_14171ac70

// @f4 0x14171aca0
namespace f4m_14171aca0 {
// A managed array block owned by the global registry.  The two release
// routines clear the slot count, the entry data and the backing store.
struct ManagedArray {
    uint32_t field00;
    uint32_t count;
    uint8_t  field08[0x18];
    void*    data;
    uint8_t  field28[8];
};

// The global registry holds two such blocks, reached at +0x18 and +0x48.
struct GlobalRegistry {
    uint8_t      field00[0x18];
    ManagedArray entries;
    ManagedArray misc;
};

extern GlobalRegistry* DAT_145b05778;

void FUN_141719090(ManagedArray* block);
void FUN_141719150(ManagedArray* block);

// Drops the two managed blocks of the global registry and clears the pointer.
// src: reasoned name (global teardown / reset)
void FUN_14171aca0()
{
    GlobalRegistry* registry = DAT_145b05778;
    if (registry) {
        FUN_141719090(&registry->misc);
        FUN_141719150(&registry->entries);
        DAT_145b05778 = nullptr;
    }
}
}   // namespace f4m_14171aca0

// @f4 0x14171ace0
namespace f4m_14171ace0 {
// CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* g_145b05780;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BehaviorGraphQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (g_145b05780) {
        g_145b05780->~CleanupQueueAnonymous_namespace_BehaviorGraphQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        g_145b05780 = nullptr;
    }
}
}   // namespace f4m_14171ace0

// @f4 0x14171ad10
namespace f4m_14171ad10 {
struct Manager_145b05778 {
    char unk00[0x18];
    char first[0x30];   // 18
    char second[8];     // 48
};

extern Manager_145b05778* DAT_145b05778;

void FUN_141719090(void* part);
void FUN_141719150(void* part);

// src: reasoned; tears down the global manager two parts and clears the global. Name unknown.
void FUN_14171ad10()
{
    Manager_145b05778* manager = DAT_145b05778;
    if (manager) {
        FUN_141719090(manager->second);
        FUN_141719150(manager->first);
        DAT_145b05778 = 0;
    }
}
}   // namespace f4m_14171ad10

// @f4 0x14171ad50
namespace f4m_14171ad50 {
// Lock-free bounded ring queue: claim a slot at the head index with a CAS,
// detach the entry, then advance the reclaim index while released slots are empty.
// src: reasoned name
struct RingQueue_14171ad50 {
    void* slots[128];
    volatile long head;
    char pad1[124];
    volatile long reclaim;
    char pad2[124];
    volatile long tail;
};

void* RingQueuePop_14171ad50(RingQueue_14171ad50* q)
{
    long head = q->head;
    long tail = q->tail;
    for (;;) {
        if (head == tail)
            return nullptr;
        if (_InterlockedCompareExchange(&q->head, head + 1, head) == head)
            break;
        head = q->head;
        tail = q->tail;
    }

    void** slot = q->slots + ((unsigned long)head & 0x7f);
    void* item = *slot;
    *slot = nullptr;

    long n = q->reclaim;
    for (;;) {
        if (q->slots[q->reclaim & 0x7f] != nullptr)
            break;
        if (q->reclaim == q->head)
            break;
        if (_InterlockedCompareExchange(&q->reclaim, n + 1, n) != n)
            break;
        n = q->reclaim;
    }
    return item;
}
}   // namespace f4m_14171ad50

// @f4 0x14171ae00
namespace f4m_14171ae00 {
// Does nothing (an empty override or callback).
void FUN_14171ae00()
{
}
}   // namespace f4m_14171ae00

// @f4 0x14171ae10
namespace f4m_14171ae10 {
// Does nothing (an empty override or callback).
void FUN_14171ae10()
{
}
}   // namespace f4m_14171ae10

// @f4 0x14171ae20
namespace f4m_14171ae20 {
struct Obj { char m_pad[1]; };
Obj* FUN_14171ae20(Obj* self) { return (Obj*)((char*)self + 0x800); }
}   // namespace f4m_14171ae20

// @f4 0x14171ae30
namespace f4m_14171ae30 {
// Always false (a trivial override).
bool FUN_14171ae30()
{
    return false;
}
}   // namespace f4m_14171ae30

// @f4 0x14171ae40
namespace f4m_14171ae40 {
class hkbBehaviorGraph : public hkReferencedObject {
};

struct BSTSmartPointerHavokRefCount {
    static void Acquire(hkbBehaviorGraph *p) throw() { p->addReference(); }
    static void Release(hkbBehaviorGraph *p) throw() {
        if (p) p->removeReference();
    }
};

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() throw() { RefCount::Release(_ptr); }
    const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) throw();
    BSTSmartPointer &operator=(T *apRhs) throw() {
        if (_ptr != apRhs) {
            T *old = _ptr;
            if (apRhs) RefCount::Acquire(apRhs);
            _ptr = apRhs;
            RefCount::Release(old);
        }
        return *this;
    }
    T *_ptr;
};

typedef BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> GraphPtr;

class BSTObjectArenaHeapAlloc {
public:
    void Deallocate(void *apBlock) const throw();
};

template <class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        T items[N];
        Page *next;
    };
    Page *head;
    Page **nextLink;
    Page *tail;
    Page *freePages;
    T *pEnd;
    T *pBegin;
    unsigned size;
    char pad[0x78 - 0x34];

    __forceinline void PopFront() throw() {
        pBegin->~T();
        ++pBegin;
        if (pBegin >= head->items + N) {
            Page *n = head->next;
            if (head == tail) {
                pEnd = 0;
                pBegin = 0;
                nextLink = &head;
                tail = 0;
            } else {
                pBegin = reinterpret_cast<T *>(n);
            }
            this->Deallocate(head);
            head = n;
        }
        --size;
    }
};

namespace BSTLocklessQueue {
template <class T, unsigned N, unsigned M>
class PtrMultiProdCons {
public:
    T *Next() throw();
    void Add(T *apElement) throw();
    char storage[0x600];
};

template <class T, unsigned N, unsigned M>
class ObjMultiProdCons {
public:
    char items[N * sizeof(T)];
    PtrMultiProdCons<T, N * 2, M> Queue;
    PtrMultiProdCons<T, N * 2, M> FreeQueue;

    __forceinline bool Pop(T &arItem) throw() {
        T *p = Queue.Next();
        if (p) {
            arItem = *p;
            *p = 0;
            FreeQueue.Add(p);
            return true;
        }
        return false;
    }
};
}

template <class T, unsigned N>
class QueueWithOverflow {
public:
    BSTLocklessQueue::ObjMultiProdCons<T, N, 0> ItemQueue;
    BSSpinLock OverflowLock;
    BSTObjectArena<T, BSTObjectArenaHeapAlloc, 256> OverflowA;

    bool Pop(T &arItem) throw();
};

// src: PC_PDB_2019 0x14171ae40
template <>
bool QueueWithOverflow<GraphPtr, 64>::Pop(GraphPtr &arItem) throw() {
    bool popped = false;
    if (ItemQueue.Pop(arItem)) {
        popped = true;
    } else {
        BSAutoLock<BSSpinLock> guard(OverflowLock);
        if (OverflowA.size) {
            arItem = *OverflowA.pBegin;
            OverflowA.PopFront();
            popped = true;
        }
    }
    return popped;
}
}   // namespace f4m_14171ae40

// @f4 0x14171aff0
namespace f4m_14171aff0 {
extern __declspec(thread) volatile int DAT_146a8c9c0;

// src: reasoned; touches the thread-local value (reads it and writes it back), a second copy. Name unknown.
void FUN_14171aff0()
{
    DAT_146a8c9c0 = DAT_146a8c9c0;
}
}   // namespace f4m_14171aff0
