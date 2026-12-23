// src/f4staging/f4blk_140150000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x140156080
namespace f4m_140156080 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140156080: hash a 64-bit value with the supplied seed.
uint32_t FUN_140156080(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140156080

// @f4 0x1401560a0
namespace f4m_1401560a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1401560a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1401560a0

// @f4 0x140156210
namespace f4m_140156210 {
struct ScatterTableEntry140156210
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry140156210* next;
};

struct ScatterTable140156210
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140156210* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140156210(ScatterTable140156210* table, ScatterTableEntry140156210* entries, uint32_t hash, const uint32_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140156210* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140156210* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140156210* next = entry->next;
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
}   // namespace f4m_140156210

// @f4 0x1401562e0
namespace f4m_1401562e0 {
struct ScatterTableEntry1401562e0
{
    uint32_t key;
    ScatterTableEntry1401562e0* next;
};

struct ScatterTable1401562e0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1401562e0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove_1401562e0(ScatterTable1401562e0* table, ScatterTableEntry1401562e0* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1401562e0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1401562e0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1401562e0* next = entry->next;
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
}   // namespace f4m_1401562e0

// @f4 0x1401563d0
namespace f4m_1401563d0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401563d0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool FUN_141b10f40(BSTArrayBase* base, Unknown1401563d0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown1401563d0Iterator {
public:
    explicit Unknown1401563d0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown1401563d0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1401563d0Iterator& other) const { return item != other.item; }

    T* item;
};

// An item of the array: a pointer and a 32-bit value.
struct Unknown1401563d0Item {
    Unknown1401563d0Item(const Unknown1401563d0Item& other) : unk00(other.unk00), unk08(other.unk08) {}
    Unknown1401563d0Item& operator=(const Unknown1401563d0Item& other)
    {
        if (&other != this) {
            unk00 = other.unk00;
            unk08 = other.unk08;
        }
        return *this;
    }

    void* unk00;
    uint32_t unk08;
};

// A BSTArray of 16-byte items on the heap allocator.
class Unknown1401563d0 {
public:
    Unknown1401563d0Iterator<const Unknown1401563d0Item> begin() const
    {
        const Unknown1401563d0Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown1401563d0Iterator<const Unknown1401563d0Item>(first);
    }
    Unknown1401563d0Iterator<const Unknown1401563d0Item> end() const
    {
        const Unknown1401563d0Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown1401563d0Iterator<const Unknown1401563d0Item>(last);
    }

    Unknown1401563d0Item* Data() const { return static_cast<Unknown1401563d0Item*>(allocator.data); }
    Unknown1401563d0Item& operator[](uint32_t index) const { return Data()[index]; }

    void FUN_1401594c0(uint32_t count);

    void Push(const Unknown1401563d0Item& item)
    {
        Unknown1401563d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 16);
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            new (Data() + index) Unknown1401563d0Item(item);
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies source into dest, reusing dest's items and growing its block first when it is too small; false when the
// block could not grow.
bool FUN_1401563d0(const Unknown1401563d0& source, Unknown1401563d0& dest)
{
    if (dest.base.size >= source.base.size) {
        uint32_t i = 0;
        for (auto& item : source) {
            dest[i++] = item;
        }
        dest.FUN_1401594c0(source.base.size);
        return true;
    }
    if (dest.allocator.capacity < source.base.size) {
        Unknown1401563d0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &dest.allocator;
        bool grown = FUN_141b10f40(&dest.base, functor, dest.allocator.capacity, source.base.size, 16);
        functor.vtable = DAT_142c496c8;
        if (!grown) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = dest.base.size;
    for (auto& item : source) {
        if (i < count) {
            dest[i++] = item;
        } else {
            dest.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_1401563d0

// @f4 0x140156560
namespace f4m_140156560 {
extern "C" void* DAT_145a73360;
extern "C" void FUN_140cde0b0(void* g, uint32_t key);
struct _140156560_Entry {
    uint32_t key;
    uint32_t pad04;
    _140156560_Entry* next;
};

struct _140156560_Iter {
    _140156560_Entry* cur;
    _140156560_Entry* end;

    _140156560_Iter(_140156560_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140156560_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140156560_Entry* entries;

    _140156560_Iter Begin() const {
        return _140156560_Iter(entries, cap);
    }

    _140156560_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156560
void _140156560_TraverseEntries(_140156560_Table* table) {
    _140156560_Iter it = table->Begin();
    _140156560_Entry* end = table->End();
    while (it.cur != end) {
        FUN_140cde0b0(DAT_145a73360, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_140156560

// @f4 0x140156600
namespace f4m_140156600 {
extern "C" void FUN_140d09a20(void* ctx, uint32_t key, uint32_t flag);
struct _140156600_Entry {
    uint32_t key;
    uint32_t pad04;
    _140156600_Entry* next;
};

struct _140156600_Iter {
    _140156600_Entry* cur;
    _140156600_Entry* end;

    _140156600_Iter(_140156600_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _140156600_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _140156600_Entry* entries;

    _140156600_Iter Begin() const {
        return _140156600_Iter(entries, cap);
    }

    _140156600_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x140156600
void _140156600_TraverseEntries(_140156600_Table* table, void*** ctx) {
    _140156600_Iter it = table->Begin();
    _140156600_Entry* end = table->End();
    while (it.cur != end) {
        FUN_140d09a20(**ctx, it.cur->key, 0);
        it.Advance();
    }
}
}   // namespace f4m_140156600

// @f4 0x1401566a0
namespace f4m_1401566a0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// The save and load manager.  src: RTTI
class BGSSaveLoadGame {
public:
    // BGSSaveLoadGame::ClearFormID  // src: modding community (Buffout 4 PDB)
    void FUN_140cde0b0(uint32_t formID);
};

// The save and load manager.  src: reasoned
extern BGSSaveLoadGame* DAT_145a73360;

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1401566a0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_882847157124622d861aca2587af5b98_>: clears each form id from the save manager
// (the lambda's type has no name in C++).
struct ClearFormIDs88284715 {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        DAT_145a73360->FUN_140cde0b0(formID);
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::FUN_1401566a0<ClearFormIDs88284715>(ClearFormIDs88284715& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1401566a0

// @f4 0x140156740
namespace f4m_140156740 {
// src: PC_PDB_2019 0x140156740
// Shared/FormComponents/TESForm.cpp
// Visits the used slots of a scatter table and saves each key as a form ID.

class BGSSaveGameBuffer
{
public:
    void SaveFormID(unsigned int aFormID, unsigned int aUnk);
};

struct BSTScatterTableEntry
{
    unsigned int key;                 // +0x00
    unsigned int value;               // +0x04
    BSTScatterTableEntry* next;       // +0x08
};

// A functor that saves each visited form ID. The owning buffer is held by
// reference to the caller's pointer variable.
struct FormIDSaveFunctor
{
    BGSSaveGameBuffer** m_ppBuffer; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        (*m_ppBuffer)->SaveFormID(aEntry.key, 0);
    }
};

// The set's ForEach wrapper: it keeps the caller's functor by reference and
// forwards each entry to it.
struct FormIDSetForEachShim
{
    const FormIDSaveFunctor& m_Functor; // +0x00

    void operator()(const BSTScatterTableEntry& aEntry) const
    {
        m_Functor(aEntry);
    }
};

// Moves the cursor to the next used slot; false when the table is exhausted.
static __forceinline bool AdvanceToUsed(const BSTScatterTableEntry*& apEntry,
                                        const BSTScatterTableEntry* apEnd)
{
    if (apEntry >= apEnd)
        return false;
    if (apEntry->next)
        return false;
    ++apEntry;
    return true;
}

class BSTScatterTableBase
{
public:
    void ForEachImpl(const FormIDSetForEachShim& aFunctor) const;

private:
    uint32_t m_unk00;                     // +0x00
    uint32_t m_uiCapacity;                // +0x04
    uint32_t m_unk08;                     // +0x08
    uint32_t m_unk0C;                     // +0x0C
    uint32_t m_unk10;                     // +0x10
    uint32_t m_unk14;                     // +0x14
    uint32_t m_unk18;                     // +0x18
    uint32_t m_unk1C;                     // +0x1C
    const BSTScatterTableEntry* m_pTable; // +0x20
};

void BSTScatterTableBase::ForEachImpl(const FormIDSetForEachShim& aFunctor) const
{
    const BSTScatterTableEntry* pEntry = nullptr;
    const BSTScatterTableEntry* pEnd = nullptr;
    if (m_pTable)
    {
        pEntry = m_pTable;
        pEnd = m_pTable + m_uiCapacity;
        while (AdvanceToUsed(pEntry, pEnd))
        {
        }
    }
    const BSTScatterTableEntry* pEnd2 = nullptr;
    if (m_pTable)
        pEnd2 = m_pTable + m_uiCapacity;
    while (pEntry != pEnd2)
    {
        aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->next);
    }
}
}   // namespace f4m_140156740

// @f4 0x140156840
namespace f4m_140156840 {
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

    bool FUN_140156840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_140156840(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_140156840

// @f4 0x140156910
namespace f4m_140156910 {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b41e60(Slot* slot);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void FUN_140156910(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    FUN_141b41e60(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140156910

// @f4 0x1401569d0
namespace f4m_1401569d0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140158530(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1401569d0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140158530(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1401569d0

// @f4 0x140156b40
namespace f4m_140156b40 {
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

extern "C" ScatterTableEntry* FUN_140158590(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140156b40(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140156b40(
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
                ScatterTableEntry* freeEntry = FUN_140158590(this, entries);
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
}   // namespace f4m_140156b40

// @f4 0x140156cb0
namespace f4m_140156cb0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1401569d0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_140158960(Object* object);

// Retries an operation until it succeeds.
void FUN_140156cb0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1401569d0(object, object->field_20, value, id, arg, extra))
        FUN_140158960(object);
}
}   // namespace f4m_140156cb0

// @f4 0x140156d40
namespace f4m_140156d40 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140158a70(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140156b40(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140156d40(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140156b40(table, table->entries, keyHash, key, value, extra)) {
        FUN_140158a70(table);
    }
}
}   // namespace f4m_140156d40

// @f4 0x140156dd0
namespace f4m_140156dd0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

void FUN_140044040(Object*, unsigned __int64, unsigned int);

Object* FUN_140156dd0(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	FUN_140044040(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_140156dd0

// @f4 0x140156e00
namespace f4m_140156e00 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140156e00(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140156e00

// @f4 0x140156e50
namespace f4m_140156e50 {
void FUN_140156f90(void* apThis);

void* FUN_140156e50(void* apThis)
{
	FUN_140156f90(apThis);
	return apThis;
}
}   // namespace f4m_140156e50

// @f4 0x140156e70
namespace f4m_140156e70 {
void FUN_140157070(void* apThis);

void* FUN_140156e70(void* apThis)
{
	FUN_140157070(apThis);
	return apThis;
}
}   // namespace f4m_140156e70

// @f4 0x140156e90
namespace f4m_140156e90 {
void FUN_140156f90(void*);

void* FUN_140156e90(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140156f90(ptr);
    return apArg1;
}
}   // namespace f4m_140156e90

// @f4 0x140156eb0
namespace f4m_140156eb0 {
void FUN_140157070(void*);

void* FUN_140156eb0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140157070(ptr);
    return apArg1;
}
}   // namespace f4m_140156eb0

// @f4 0x140156ed0
namespace f4m_140156ed0 {
void FUN_140156f90(void*);

void* FUN_140156ed0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140156f90(ptr);
    return apArg1;
}
}   // namespace f4m_140156ed0

// @f4 0x140156ef0
namespace f4m_140156ef0 {
void FUN_140157070(void*);

void* FUN_140156ef0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_140157070(ptr);
    return apArg1;
}
}   // namespace f4m_140156ef0

// @f4 0x140156f30
namespace f4m_140156f30 {
void FUN_140156f90(void* apThis);

void* FUN_140156f30(void* apThis)
{
	FUN_140156f90(apThis);
	return apThis;
}
}   // namespace f4m_140156f30

// @f4 0x140156f50
namespace f4m_140156f50 {
void FUN_140157070(void* apThis);

void* FUN_140156f50(void* apThis)
{
	FUN_140157070(apThis);
	return apThis;
}
}   // namespace f4m_140156f50

// @f4 0x140156f90
namespace f4m_140156f90 {
extern char DAT_1436d776c;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_140156f90(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436d776c;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_140156f90
