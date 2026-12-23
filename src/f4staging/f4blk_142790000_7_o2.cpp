// src/f4staging/f4blk_142790000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1427971b0
namespace f4m_1427971b0 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_142796a40(void* context, Slot* slot);
int FUN_1427971b0(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_142796a40(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_1427971b0

// @f4 0x142797250
namespace f4m_142797250 {
// One slot in the object scatter table. A null pNext marks an empty slot.
struct ScriptObjectSetEntry {
    void* value;
    ScriptObjectSetEntry* pNext;
};

// Header of the set's scatter table.
struct ScriptObjectSet {
    char pad0[0xc];
    uint32_t uiSize;
    char pad1[0x18];
    ScriptObjectSetEntry* pTable;
};

int FUN_142796430(void* functor, ScriptObjectSetEntry* element);

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
void FUN_142797250(ScriptObjectSet* aSet, void* aFunctor) {
    ScriptObjectSetEntry* pTable = aSet->pTable;
    ScriptObjectSetEntry* last = nullptr;
    ScriptObjectSetEntry* it = nullptr;
    ScriptObjectSetEntry* end = nullptr;
    if (pTable != nullptr) {
        it = aSet->pTable;
        end = &pTable[aSet->uiSize];
        while (it < end ? it->pNext == nullptr : false)
            ++it;
    }
    if (aSet->pTable != nullptr)
        last = &pTable[aSet->uiSize];
    int keepGoing = 1;
    while (it != last) {
        if (keepGoing != 1)
            break;
        keepGoing = FUN_142796430(aFunctor, it);
        do
            ++it;
        while (it < end && it->pNext == nullptr);
    }
}
}   // namespace f4m_142797250

// @f4 0x142797310
namespace f4m_142797310 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int FUN_142798300(void* context, Slot* slot);
int FUN_142797310(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = FUN_142798300(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace f4m_142797310

// @f4 0x1427973b0
namespace f4m_1427973b0 {
int FUN_142796910(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1427973b0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_142796910(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1427973b0

// @f4 0x142797450
namespace f4m_142797450 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_142796a40(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_142797450(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_142796a40(*context, iterator.current);
    }
}
}   // namespace f4m_142797450

// @f4 0x1427974f0
namespace f4m_1427974f0 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_142796430(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_1427974f0(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_142796430(*context, iterator.current);
    }
}
}   // namespace f4m_1427974f0

// @f4 0x142797590
namespace f4m_142797590 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int FUN_142798300(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void FUN_142797590(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = FUN_142798300(*context, iterator.current);
    }
}
}   // namespace f4m_142797590

// @f4 0x142797630
namespace f4m_142797630 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* sink;  // +0x00
};

extern "C" void FUN_14270e710(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish_142797630(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        FUN_14270e710(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace f4m_142797630

// @f4 0x1427976e0
namespace f4m_1427976e0 {
int FUN_142796100(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_1427976e0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_142796100(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_1427976e0

// @f4 0x142797780
namespace f4m_142797780 {
struct Value { void* object; };
void FUN_1427980e0(Value* destination, Value* source);

struct Entry
{
    const void* key;
    Value value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* sentinel;

    Entry* Find(Entry* entries, uint32_t hash, const void* const& key) const
    {
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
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
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool FUN_142797780(Entry* entries, uint32_t hash, const void* const& key, Value* result);
};

bool ScatterTable::FUN_142797780(Entry* entries, uint32_t hash, const void* const& key, Value* result)
{
    Entry* entry = Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        FUN_1427980e0(result, &entry->value);
    return found;
}
}   // namespace f4m_142797780

// @f4 0x1427977f0
namespace f4m_1427977f0 {
extern char DAT_143082868;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_1427977f0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_143082868;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_1427977f0

// @f4 0x142797870
namespace f4m_142797870 {
struct FixedStr_14133c5b0 {
    void* pData;
};

struct RefObj_14133c5b0 {
    volatile long refCount;
};

struct SmartPtr_14133c5b0 {
    RefObj_14133c5b0* ptr;
    __forceinline SmartPtr_14133c5b0(const SmartPtr_14133c5b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void FUN_141b41d70(FixedStr_14133c5b0* dst, const FixedStr_14133c5b0* src);
void FUN_1427980e0(SmartPtr_14133c5b0* dst, const SmartPtr_14133c5b0* src);
}

struct ScatterEntry_14133c5b0;
extern "C" void FUN_142798540(ScatterEntry_14133c5b0* dst, ScatterEntry_14133c5b0* next, const FixedStr_14133c5b0* key, const SmartPtr_14133c5b0* value);

struct ScatterEntry_14133c5b0 {
    FixedStr_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntry_14133c5b0* next;

    __forceinline ScatterEntry_14133c5b0(ScatterEntry_14133c5b0* nextEntry, const FixedStr_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : value(newValue) {
        FUN_141b41d70(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_14133c5b0 {
    void* pData;
    __forceinline FixedStrWrap_14133c5b0(const FixedStrWrap_14133c5b0& o) {
        FUN_141b41d70((FixedStr_14133c5b0*)this, (const FixedStr_14133c5b0*)&o);
    }
};

struct ScatterEntryB_14133c5b0 {
    FixedStrWrap_14133c5b0 key;
    SmartPtr_14133c5b0 value;
    ScatterEntryB_14133c5b0* next;

    __forceinline ScatterEntryB_14133c5b0(ScatterEntryB_14133c5b0* nextEntry, const FixedStrWrap_14133c5b0& newKey, const SmartPtr_14133c5b0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_14133c5b0;
extern ScatterEntryB_14133c5b0* FUN_142798780(ScatterTable_14133c5b0* table, ScatterEntryB_14133c5b0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_14133c5b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_14133c5b0* sentinel;
    bool FUN_142797870(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable_14133c5b0::FUN_142797870(ScatterEntryB_14133c5b0* entries, uint32_t hash, const FixedStrWrap_14133c5b0* key, const SmartPtr_14133c5b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_14133c5b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_14133c5b0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_14133c5b0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1427980e0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_14133c5b0* freeEntry = FUN_142798780(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_14133c5b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_142798540((ScatterEntry_14133c5b0*)freeEntry, (ScatterEntry_14133c5b0*)entry->next, (const FixedStr_14133c5b0*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_14133c5b0), entry, sizeof(ScatterEntryB_14133c5b0));
                        home->next = freeEntry;
                        FUN_142798540((ScatterEntry_14133c5b0*)entry, (ScatterEntry_14133c5b0*)sentinel, (const FixedStr_14133c5b0*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142797870

// @f4 0x1427979f0
namespace f4m_1427979f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142798880(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_142797870(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1427979f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142797870(table, table->entries, keyHash, key, value, extra)) {
        FUN_142798880(table);
    }
}
}   // namespace f4m_1427979f0

// @f4 0x142797bb0
namespace f4m_142797bb0 {
void FUN_142797c30(void* apThis);

void* FUN_142797bb0(void* apThis)
{
	FUN_142797c30(apThis);
	return apThis;
}
}   // namespace f4m_142797bb0

// @f4 0x142797bd0
namespace f4m_142797bd0 {
void FUN_142797c30(void*);

void* FUN_142797bd0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142797c30(ptr);
    return apArg1;
}
}   // namespace f4m_142797bd0

// @f4 0x142797bf0
namespace f4m_142797bf0 {
void FUN_142797c30(void*);

void* FUN_142797bf0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_142797c30(ptr);
    return apArg1;
}
}   // namespace f4m_142797bf0

// @f4 0x142797c10
namespace f4m_142797c10 {
void FUN_142797c30(void* apThis);

void* FUN_142797c10(void* apThis)
{
	FUN_142797c30(apThis);
	return apThis;
}
}   // namespace f4m_142797c10

// @f4 0x142797c30
namespace f4m_142797c30 {
extern char DAT_1438bec98;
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
Table* FUN_142797c30(Table* table, uint32_t requested)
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
    table->field_10 = &DAT_1438bec98;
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
}   // namespace f4m_142797c30

// @f4 0x142797d10
namespace f4m_142797d10 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* FUN_142797d10(TargetObject* object, void* context, void** source)
{
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace f4m_142797d10

// @f4 0x142797d50
namespace f4m_142797d50 {
void FUN_141b41d70(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_142797d50(char* arg0, char* arg1, char* arg2, char* arg3)
{
    FUN_141b41d70(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace f4m_142797d50

// @f4 0x142797e50
namespace f4m_142797e50 {
extern void* DAT_143082868[];
void FUN_14270a120(void* apThis);
void FUN_141b41ca0(void* apMember);

void** FUN_142797e50(void** apThis, void* apValue)
{
	FUN_14270a120(apThis);
	apThis[1] = apValue;
	*apThis = DAT_143082868;
	FUN_141b41ca0(apThis + 2);
	return apThis;
}
}   // namespace f4m_142797e50

// @f4 0x142797f70
namespace f4m_142797f70 {
void FUN_1426ed160(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* FUN_142797f70(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        FUN_1426ed160(rhs->pointee);
    return self;
}
}   // namespace f4m_142797f70

// @f4 0x142797ff0
namespace f4m_142797ff0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_142797ff0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_142797ff0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_142797ff0
