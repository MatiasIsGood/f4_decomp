// src/f4staging/f4blk_140d00000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x140d08080
namespace f4m_140d08080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140d08080(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d08080

// @f4 0x140d080a0
namespace f4m_140d080a0 {
extern "C" {
void FUN_140004050(void* global, void* self);
extern void* DAT_1438ccfd8;
}

// FUN_140d080a0: forward this object to the global dispatcher.
bool FUN_140d080a0(void* self)
{
    FUN_140004050(DAT_1438ccfd8, self);
    return true;
}
}   // namespace f4m_140d080a0

// @f4 0x140d080f0
namespace f4m_140d080f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d080f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d080f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d080f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry140d080f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140d080f0(void* context, Entry140d080f0** item)
{
    EntryManager140d080f0* manager = DAT_1438ccfd0;
    Entry140d080f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d080f0

// @f4 0x140d08140
namespace f4m_140d08140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140d08140(ManagedObject* const& object)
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
}   // namespace f4m_140d08140

// @f4 0x140d081c0
namespace f4m_140d081c0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140d081c0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d081c0

// @f4 0x140d08200
namespace f4m_140d08200 {
void FUN_1400115b0(void* apObject);

int FUN_140d08200(void*** apppObject)
{
	FUN_1400115b0(**apppObject);
	return 1;
}
}   // namespace f4m_140d08200

// @f4 0x140d08240
namespace f4m_140d08240 {
struct Form_140d08240
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d08240
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140d08240** form);

struct Functor_140d08240
{
    const uint8_t* formType;
    Collector_140d08240** collector;

    uint32_t operator()(Form_140d08240** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140d08240(Functor_140d08240* self, Form_140d08240** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d08240

// @f4 0x140d082b0
namespace f4m_140d082b0 {
struct ScatterTableEntry140d082b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140d082b0* next;
};

struct ScatterTable140d082b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d082b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140d082b0(ScatterTable140d082b0* table, ScatterTableEntry140d082b0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d082b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d082b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140d082b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d082b0

// @f4 0x140d08390
namespace f4m_140d08390 {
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

void FUN_140d08390(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_140d08390

// @f4 0x140d08450
namespace f4m_140d08450 {
extern char DAT_1438cc980[];          // storage of the MemoryManager singleton
extern unsigned int DAT_1438cce00;    // its init state (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

class TESForm;
class BGSLoadGameSubBuffer
{
public:
    char* pBuffer; // name is a guess
};

namespace
{
    struct QueuedSubBufferClearFunctor
    {
        void operator()(TESForm* const&, BGSLoadGameSubBuffer value) const
        {
            operator delete[](value.pBuffer);
        }
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140d08450
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        for (unsigned remaining = this->uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage> QueuedEntry;
typedef BSTScatterTableTraits<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESForm*>, BSTScatterTableHeapAllocator<QueuedEntry>, 8> QueuedTraits;
template void BSTScatterTableBase<QueuedTraits>::KillTable<QueuedSubBufferClearFunctor>(QueuedSubBufferClearFunctor&, bool);
}   // namespace f4m_140d08450

// @f4 0x140d08540
namespace f4m_140d08540 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_140d08540
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_140d08540* next;       // 0x10
};

// src: reasoned name
struct HashMap_140d08540
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_140d08540* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_140d08540;

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140d08ac0(EntryOwner_140d08540* owner, void* key, uint64_t value);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void FUN_140d08540(HashMap_140d08540* map, EntryOwner_140d08540* owner, bool freeBuckets)
{
    MapEntry_140d08540* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_140d08ac0(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140d08540

// @f4 0x140d08600
namespace f4m_140d08600 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140d08d50(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140d08600(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140d08600(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140d08d50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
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
}   // namespace f4m_140d08600

// @f4 0x140d08770
namespace f4m_140d08770 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140d08e60(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140d08600(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140d08770(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140d08600(table, table->entries, keyHash, key, value, extra)) {
        FUN_140d08e60(table);
    }
}
}   // namespace f4m_140d08770

// @f4 0x140d08970
namespace f4m_140d08970 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140d08e00(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140d08970(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140d08e00(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140d08970

// @f4 0x140d08a80
namespace f4m_140d08a80 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int32_t       DAT_1438cce00;  // its initialisation state (2 = ready)

void FUN_141b0f450(MemoryManager* manager, int32_t* state); // initialise once

// A size or count passed by value (unused here).
struct Count_140d08a80
{
    size_t value;
};

struct Allocator_140d08a80
{
    void FUN_140d08a80(Count_140d08a80 count, void* block); // free
};

void Allocator_140d08a80::FUN_140d08a80(Count_140d08a80 count, void* block)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}
}   // namespace f4m_140d08a80

// @f4 0x140d08ac0
namespace f4m_140d08ac0 {
struct BGSLoadGameSubBuffer
{
    char* pBuffer; // src: PDB 1.10.155
};

struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType; // +0x1a  // src: PDB 1.10.155
};

struct TESObjectREFR : TESForm
{
    char pad1[0xe5];
    void* spExtraList; // +0x100  // src: PDB 1.10.155
};

typedef TESObjectREFR* (__fastcall *IsReferenceFn)(TESForm* self);

extern "C" void FUN_140095ab0(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void FUN_140095c90(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void FUN_1400d94b0(BGSLoadGameSubBuffer* buffer);
extern "C" void* FUN_140405e50(TESObjectREFR* self);
extern "C" void FUN_140d07290(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void FUN_140d07330(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void FUN_140d07420(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void FUN_141b0f2e0(void* buffer, void* ptr, bool freeMem);
extern "C" void FUN_141b0f450(void* buffer, unsigned* fence);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

namespace
{
struct QueuedSubBufferLoadFunctor
{
    int eType; // +0  // src: PC_PDB_2019 0x140d08ac0
    void operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const; // src: PC_PDB_2019 0x140d08ac0
};
}

void QueuedSubBufferLoadFunctor::operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const
{
    TESObjectREFR* reference = ((IsReferenceFn*)*(void**)apForm)[0x198 / 8](apForm);
    if (reference == nullptr)
        goto loadBuffer;

    bool has3D = FUN_140405e50(reference) != nullptr;
    void* form65 = (reference->cFormType == 65) ? (void*)reference : nullptr;
    if (has3D)
        goto loadBuffer;

    switch (eType)
    {
    case 0: // QUEUED_SUB_BUFFER_ANIMATION
        if (form65 != nullptr)
            FUN_1400d94b0(&aBuffer);
        else
            FUN_140095ab0(reference->spExtraList, &aBuffer);
        return;
    case 1: // QUEUED_SUB_BUFFER_CHAR_CONTROLLER
    {
        char* pBuffer = aBuffer.pBuffer;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pBuffer, false);
        return;
    }
    case 2: // QUEUED_SUB_BUFFER_HAVOK_DATA
        FUN_140095c90(reference->spExtraList, &aBuffer);
        return;
    default:
        return;
    }

loadBuffer:
    switch (eType)
    {
    case 0:
        FUN_140d07290(&aBuffer, apForm);
        return;
    case 1:
        FUN_140d07330(&aBuffer, apForm);
        return;
    case 2:
        FUN_140d07420(&aBuffer, apForm);
        return;
    default:
        return;
    }
}
}   // namespace f4m_140d08ac0

// @f4 0x140d08c30
namespace f4m_140d08c30 {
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

void* FUN_140d08c30(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140d08c30

// @f4 0x140d08c90
namespace f4m_140d08c90 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140d08c90(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140d08c90

// @f4 0x140d08d00
namespace f4m_140d08d00 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140d08d00(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140d08d00

// @f4 0x140d08d50
namespace f4m_140d08d50 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140d08d50(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140d08d50(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d08d50

// @f4 0x140d08e00
namespace f4m_140d08e00 {
// Does nothing (an empty override or callback).
void FUN_140d08e00()
{
}
}   // namespace f4m_140d08e00

// @f4 0x140d08e10
namespace f4m_140d08e10 {
void* FUN_140d08e10(void* value)
{
    return value;
}
}   // namespace f4m_140d08e10

// @f4 0x140d08e20
namespace f4m_140d08e20 {
void* FUN_140d08e20(void* value)
{
    return value;
}
}   // namespace f4m_140d08e20

// @f4 0x140d08e30
namespace f4m_140d08e30 {
extern char DAT_14378a198;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140d08e30() const;
};

const void* BGSProcedureRangeExecState::FUN_140d08e30() const
{
    return &DAT_14378a198;
}
}   // namespace f4m_140d08e30

// @f4 0x140d08e40
namespace f4m_140d08e40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d08e40(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d08e40

// @f4 0x140d08e50
namespace f4m_140d08e50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140d08e50(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d08e50

// @f4 0x140d08e60
namespace f4m_140d08e60 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140d09090(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140d08e60();
};

void BSTScatterTable::FUN_140d08e60() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140d09090(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140d08e60

// @f4 0x140d08f70
namespace f4m_140d08f70 {
// FUN_140d08f70: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d08f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140d082b0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140d08f70
{
	void*           vtbl;   // 00
	Table_140d08f70 table;  // 08

	void FUN_140d08f70(void* const& a_key, void* a_value);
};
void Owner_140d08f70::FUN_140d08f70(void* const& a_key, void* a_value)
{
	Table_140d08f70* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140d082b0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d08f70

// @f4 0x140d08fd0
namespace f4m_140d08fd0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140d082b0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140d08fd0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140d082b0(a, b, c, d, &value);
}
}   // namespace f4m_140d08fd0
