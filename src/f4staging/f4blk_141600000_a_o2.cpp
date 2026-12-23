// src/f4staging/f4blk_141600000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14160a270
namespace f4m_14160a270 {
struct ReferencedEntry {
    void* dispatch;
    long referenceCount;
};

struct EntryReference {
    ReferencedEntry* entry;

    EntryReference(const EntryReference& source) : entry(source.entry)
    {
        if (source.entry)
            _InterlockedIncrement(&source.entry->referenceCount);
    }
};

struct SearchContext;
typedef bool (*EntryPredicate)(EntryReference entry, SearchContext* context);

struct EntryArray {
    EntryReference* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    uint32_t FUN_14160a270(SearchContext* context, uint32_t first, EntryPredicate predicate);
};

uint32_t EntryArray::FUN_14160a270(SearchContext* context, uint32_t first, EntryPredicate predicate)
{
    const uint32_t end = count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = first; index < end && found == missing; ++index)
    {
        if (predicate(entries[index], context))
            found = index;
    }
    return found;
}
}   // namespace f4m_14160a270

// @f4 0x14160a300
namespace f4m_14160a300 {
// src: REASONED searches for the key after clearing the tag bit on each stored value.
uint32_t FindUntaggedKeyAt0(const BSTArrayHeapAllocator* entries, const uintptr_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uintptr_t* data = static_cast<const uintptr_t*>(entries->data);
        if (*key == (data[static_cast<size_t>(i)] & ~uintptr_t(1))) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_14160a300

// @f4 0x14160a350
namespace f4m_14160a350 {
// An element of the dependent-manager array is an intrusive smart pointer;
// its low bit is a tag that must be cleared before comparing.
struct AnimationGraphManagerSmartPtr {
    uintptr_t pPtr;
};

// The array of dependent managers.  // src: PDB 1.10.155
struct DependentManagerArray {
    const uintptr_t* pBuffer; // 0x00
    uint64_t allocatorData;   // 0x08
    uint32_t size;            // 0x10
};

// Finds a dependent manager in the array, returning -1 when it is absent.
// Real name: BSTArray<BSAnimationGraphManager::DependentManagerSmartPtr,
// BSTArrayHeapAllocator>::Find  // src: PDB 1.10.155
int FUN_14160a350(const DependentManagerArray* arArray,
                  const AnimationGraphManagerSmartPtr* arValue)
{
    uint32_t iSize = arArray->size;
    int result = -1;
    uint32_t index = 0;

    if (iSize != 0) {
        uintptr_t byteOffset = 0;
        do {
            if (result != -1)
                break;
            uintptr_t raw = *(const uintptr_t*)((const char*)arArray->pBuffer + byteOffset);
            if (arValue->pPtr == (raw & ~(uintptr_t)1))
                result = (int)index;
            ++index;
            byteOffset += sizeof(uintptr_t);
        } while (index < iSize);
    }
    return result;
}
}   // namespace f4m_14160a350

// @f4 0x14160a3a0
namespace f4m_14160a3a0 {
struct PointerEntry
{
    const void* key;
    void* value;
    PointerEntry* next;
};

struct PointerTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    PointerEntry* chainEnd;

    PointerEntry* Find(PointerEntry* entries, uint32_t hash, const void* const& key) const
    {
        PointerEntry* found = 0;
        PointerEntry* entry = entries ? entries + (static_cast<size_t>(hash) & (capacity - 1)) : 0;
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
        return found;
    }

    bool FUN_14160a3a0(PointerEntry* entries, uint32_t hash, const void* const& key, void*& value) const;
};

bool PointerTable::FUN_14160a3a0(PointerEntry* entries, uint32_t hash, const void* const& key,
                                void*& value) const
{
    PointerEntry* entry = Find(entries, hash, key);
    const bool found = entry ? true : false;
    if (found)
    {
        value = entry->value;
    }
    return found;
}
}   // namespace f4m_14160a3a0

// @f4 0x14160a410
namespace f4m_14160a410 {
int FUN_14160a270(void* a, void* b, void* c, void* d);

// src: reasoned; true when FUN_14160a270 (with a null third argument) finds an index (not -1). Name unknown.
bool FUN_14160a410(void* a, void* b, void* d)
{
    return FUN_14160a270(a, b, 0, d) != -1;
}
}   // namespace f4m_14160a410

// @f4 0x14160a430
namespace f4m_14160a430 {
struct SlotEntry {
    void* field_0;
    char field_8[8];
    void* payload;
};

struct SlotTable {
    char field_0[4];
    uint32_t count;
    uint32_t field_8;
    uint32_t field_c;
    char field_10[200];
    SlotEntry* entries;
};

typedef void (*SlotCallback)(SlotEntry* entry, void* data);

extern void FUN_141b41e60(SlotEntry* entry);

void FUN_14160a430(SlotTable* table, SlotCallback callback, bool release)
{
    SlotEntry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                remaining--;
                if (entry->payload != 0) {
                    callback(entry, entry->field_8);
                    entry->payload = 0;
                    FUN_141b41e60(entry);
                }
                entry++;
            } while (remaining != 0);
        }
        if (release) {
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_8 = table->count;
    table->field_c = table->count;
}
}   // namespace f4m_14160a430
