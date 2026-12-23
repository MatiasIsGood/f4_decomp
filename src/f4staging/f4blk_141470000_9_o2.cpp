// src/f4staging/f4blk_141470000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x141479040
namespace f4m_141479040 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141479040(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141479040

// @f4 0x141479080
namespace f4m_141479080 {
extern "C" {
    void FUN_1414797b0(void* param);
    void FUN_141b41e60(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    void* unk_field_8;
    uint64_t unk_field_10;
};

void FUN_141479080(BSFixedStringTarget* self) {
    self->unk_field_10 = 0;
    
    void* arg_rcx = self->unk_field_8;
    FUN_1414797b0(arg_rcx);

    FUN_141b41e60(self);
}
}   // namespace f4m_141479080

// @f4 0x1414790b0
namespace f4m_1414790b0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
int FUN_1426ed210(void* block);
void FUN_1426ebfa0(void* block);

struct Entry_1414790b0 {
    void* block;
    void* extra;
};

struct Table_1414790b0 {
    Entry_1414790b0* entries;
};

void FUN_1414790b0(Table_1414790b0* table, uint32_t start, uint32_t count)
{
    Entry_1414790b0* e = table->entries + start;
    for (uint32_t i = 0; i < count; ++i, ++e) {
            void* block = e->block;
            if (block && !FUN_1426ed210(block)) {
                FUN_1426ebfa0(block);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                ((MemoryManager*)&DAT_1438cc980)->Deallocate(block, false);
            }
    }
}
}   // namespace f4m_1414790b0

// @f4 0x1414791a0
namespace f4m_1414791a0 {
struct FixedString
{
    const char* entry;
};

struct RegistryEntry;
struct RegisteredValue;

struct ValueHandle
{
    RegisteredValue* value;
};

struct RegistryMap
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    RegistryEntry* endOfChain;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    const void* dispatch;
    RegistryMap map;
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
bool FUN_141477230(RegistryMap* map, RegistryEntry* entries, uint32_t hash,
                   const FixedString& key, ValueHandle& result);

bool FUN_1414791a0(Registry* registry, const FixedString& key, ValueHandle& result)
{
    RegistryMap& map = registry->map;
    uint32_t hash;
    FUN_141b10830(&hash, key.entry, 0);
    return FUN_141477230(&map, map.entries, hash, key, result);
}
}   // namespace f4m_1414791a0

// @f4 0x141479200
namespace f4m_141479200 {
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

    TableEntry* FUN_141479200(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141479200(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141479200

// @f4 0x141479260
namespace f4m_141479260 {
// FUN_141479260: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141479260
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141477230(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void FUN_141479260(void* const& a_key, void* a_value);
};

void Table_141479260::FUN_141479260(void* const& a_key, void* a_value)
{
	Table_141479260* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	t->FUN_141477230(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_141479260

// @f4 0x1414792c0
namespace f4m_1414792c0 {
struct BSFixedString_1414792c0 {
    const char* data;
    bool operator==(const BSFixedString_1414792c0& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_1414792c0 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142db5c58[];
    void FUN_142b57d10();
    int atexit(void (*fn)());
    BSFixedString_1414792c0* FUN_141b41d40(BSFixedString_1414792c0* self, const char* s);
    void FUN_140550b00(void* buf, const char* fmt, const char* arg);
    BSFixedString_1414792c0* FUN_141b41e70(BSFixedString_1414792c0* self, const char* s);
    BSFixedString_1414792c0* FUN_141b41ed0(BSFixedString_1414792c0* self, const BSFixedString_1414792c0& rhs);
}

struct BSStringT_1414792c0 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_1414792c0() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_1414792c0 {
    void* vtbl;
    const char** pStr;
    BSFixedString_1414792c0 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x1414792c0
    void GetErrorMsg(BSFixedString_1414792c0* arMessage) const;
};

void CachedErrorMessageImpl_1414792c0::GetErrorMsg(BSFixedString_1414792c0* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        atexit(FUN_142b57d10);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_1414792c0 b;
            FUN_140550b00(&b, DAT_142db5c58, s);
            const char* c = b.CStr();
            FUN_141b41e70(const_cast<BSFixedString_1414792c0*>(&cachedMsg), c);
        }
    }
    FUN_141b41ed0(arMessage, cachedMsg);
}
}   // namespace f4m_1414792c0

// @f4 0x141479390
namespace f4m_141479390 {
// src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual function slot 1.

extern "C" int DAT_1458d4178;
extern "C" BSFixedString DAT_1458d4170;
extern "C" const char DAT_142c4bb83[];
extern "C" char DAT_142b57d10[];
extern "C" const char DAT_142db5bd0[];

extern "C" void FUN_141b41d40(BSFixedString* self, const char* text);
extern "C" void FUN_141b41e70(BSFixedString* self, const char* text);
extern "C" void FUN_140550b00(void* message, const char* format, void* value);
extern "C" void FUN_142936bcc(void* cleanup);
extern "C" void FUN_141b41ed0(void* out, BSFixedString* message);

struct FormattedMessage {
    char buffer[0x400];
    const char* text;
    unsigned short length;
    unsigned short capacity;
};

class CachedErrorMessage {
    void* unk00;
    void*** unk08;
    BSFixedString cachedMessage;

public:
    void GetCachedMessage(void* out);  // src: RTTI CachedErrorMessageImpl@Internal@BSScript, virtual slot 1
};

void CachedErrorMessage::GetCachedMessage(void* out) {
    int guard = DAT_1458d4178;
    const char* defaultText = DAT_142c4bb83;
    if (!(guard & 1)) {
        DAT_1458d4178 = guard | 1;
        FUN_141b41d40(&DAT_1458d4170, defaultText);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (this->cachedMessage.pData == DAT_1458d4170.pData) {
        FormattedMessage message;
        message.text = nullptr;
        message.length = 0;
        message.capacity = 0;
        FUN_140550b00(&message, DAT_142db5bd0, **this->unk08);
        const char* formatted = message.text;
        FUN_141b41e70(&this->cachedMessage, formatted ? formatted : defaultText);
    }
    FUN_141b41ed0(out, &this->cachedMessage);
}
}   // namespace f4m_141479390

// @f4 0x141479460
namespace f4m_141479460 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_141475c70(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_141479460(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_141475c70(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_141479460

// @f4 0x1414794f0
namespace f4m_1414794f0 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<GameScript::Internal::StatsEventList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerGameScript_Internal_StatsEventListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_1414794f0

// @f4 0x1414795e0
namespace f4m_1414795e0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10_1414795e0(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1414795e0

// @f4 0x141479610
namespace f4m_141479610 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_141479610()
{
}
}   // namespace f4m_141479610

// @f4 0x1414796a0
namespace f4m_1414796a0 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_141479db0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1414796a0(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_141479db0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1414796a0

// @f4 0x1414797b0
namespace f4m_1414797b0 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

struct SharedList;
void FUN_141478f00(BSTArrayHeapAllocator* array, bool freeMemory);

struct SharedList {
    volatile long refCount;
    uint32_t unk04;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Drops a reference to the shared list, destroying and freeing it on the last one.
void FUN_1414797b0(SharedList* list) {
    if (list && _InterlockedDecrement(&list->refCount) == 0) {
        FUN_141478f00(&list->allocator, true);
        FUN_141b10fc0(&list->base);
        FUN_141b11250(&list->allocator);
        GetMemoryManager().Deallocate(list, false);
    }
}
}   // namespace f4m_1414797b0

// @f4 0x141479820
namespace f4m_141479820 {
struct Entry { void* ptr; void* value; };
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void*, void*);
int FUN_1426ed210(void*);
void FUN_1426ebfa0(void*);
void FUN_1414790b0(Array*, uint32_t, uint32_t);
void FUN_141479820(Array* array, uint32_t start, uint32_t count)
{
    if (count == array->base.size) {
        Entry* items = static_cast<Entry*>(array->allocator.data);
        if (items) {
            if (array->base.size) {
                uint64_t remaining = array->base.size;
                do {
                void* item = items->ptr;
                if (item && FUN_1426ed210(item) == 0) {
                    FUN_1426ebfa0(item);
                    if (DAT_1438cce00 != 2) FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    DAT_1438cc980.Deallocate(item, false);
                }
                ++items;
                } while (--remaining);
            }
            array->base.size = 0;
        }
    } else {
        FUN_1414790b0(array, start, count);
        array->base.MoveItems(array->allocator.data, start, start + count, array->base.size - start - count, sizeof(Entry));
        array->base.size -= count;
    }
}
}   // namespace f4m_141479820

// @f4 0x141479900
namespace f4m_141479900 {
struct UnkTable_141479900
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_141479900
{
    uint64_t unk00;
    UnkTable_141479900 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141476c20(UnkTable_141479900* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_141479900(UnkOwner_141479900* owner, uint64_t* key)
{
    UnkTable_141479900* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_141476c20(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_141479900

// @f4 0x141479950
namespace f4m_141479950 {
uintptr_t FUN_141476c20(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_141479950(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_141476c20(self, a, b, c, scratch);
}
}   // namespace f4m_141479950

// @f4 0x141479970
namespace f4m_141479970 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_141479970(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_141479820(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_141479970(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_141479820(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141479970

// @f4 0x1414799e0
namespace f4m_1414799e0 {
// src: PC_PDB_2019 0x1414799e0
// BSTScatterTableBase<...>::RemoveAtImpl - erase the entry an iterator points at,
// then move the iterator forward over following empty slots.

struct Entry
{
    void* key;      // 0x00  BSFixedString data pointer
    void* value;    // 0x08  intrusive smart pointer target
    Entry* next;    // 0x10  next entry in the hash chain, null when the slot is empty
};

struct Iterator
{
    Entry* first;   // 0x00  entry the iterator points at
    Entry* second;  // 0x08  one past the end of the table
};

// A cursor over the slot array that knows whether the slot it sits on is empty.
struct Cursor
{
    Entry* cur;
    Entry* end;

    bool AtEmpty() const { return cur < end && cur->next == 0; }
};

struct Table
{
    unsigned int unk00;     // 0x00
    unsigned int capacity;  // 0x04  slot count, a power of two
    unsigned int freeCount; // 0x08
    unsigned int unk0c;     // 0x0c
    Entry* chainEnd;        // 0x10  value a hash chain's last entry points at
    unsigned __int64 unk18; // 0x18
    Entry* table;           // 0x20  slot array

    Iterator FUN_1414799e0(const Iterator& where);
};

void FUN_1414787b0(Entry* dst, const Entry* src);
void FUN_1414797b0(void* value);
void FUN_141b10830(unsigned int& crc, unsigned __int64 data, unsigned int length);
void FUN_141b41e60(void* key);

Iterator Table::FUN_1414799e0(const Iterator& where)
{
    Entry* entry = where.first;
    if (entry)
    {
        Entry* next = entry->next;
        if (next)
        {
            Entry* removed;
            if (next == chainEnd)
            {
                unsigned int crc;
                FUN_141b10830(crc, (unsigned __int64)entry->key, 0);
                Entry* slot = table + ((unsigned __int64)crc & (unsigned __int64)(capacity - 1));
                if (slot != entry)
                {
                    Entry* prev = slot;
                    while (prev->next != entry)
                        prev = prev->next;
                    prev->next = chainEnd;
                }
                removed = entry;
                entry += 1;
            }
            else
            {
                FUN_1414787b0(entry, next);
                if (next < entry)
                    entry += 1;
                removed = next;
            }

            void* value = removed->value;
            removed->next = 0;
            FUN_1414797b0(value);
            FUN_141b41e60(removed);
            freeCount += 1;
        }

        Cursor cursor;
        cursor.cur = entry;
        cursor.end = where.second;
        while (cursor.AtEmpty())
            cursor.cur += 1;
        entry = cursor.cur;
    }

    Iterator result;
    result.first = entry;
    result.second = where.second;
    return result;
}
}   // namespace f4m_1414799e0

// @f4 0x141479ae0
namespace f4m_141479ae0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_141479ae0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_141479b50(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_141479ae0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_141479b50(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_141479ae0

// @f4 0x141479b50
namespace f4m_141479b50 {
// Stand-in for the array owner (Q5 flagged until include/ has the class).
class Array141479b50 {
public:
    void* items;         // +0x00
    uint64_t unk08;      // +0x08
    BSTArrayBase base;   // +0x10

    void FUN_141479b50(int a2, int a3);
};

extern void FUN_1414790b0(Array141479b50*, int, int);

void Array141479b50::FUN_141479b50(int a2, int a3)
{
    uint32_t t = base.size;
    uint32_t n = (uint32_t)a3;
    t = t - (uint32_t)a2 - (uint32_t)a3;
    if (t < (uint32_t)a3) {
        n = t;
    }
    FUN_1414790b0(this, a2, a3);
    base.MoveItems(items, a2, base.size - n, n, 0x10);
    base.size -= a3;
}
}   // namespace f4m_141479b50

// @f4 0x141479bd0
namespace f4m_141479bd0 {
struct HashMap_141479bd0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_141476c20(HashMap_141479bd0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_141479bd0(HashMap_141479bd0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_141476c20(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_141479bd0

// @f4 0x141479c30
namespace f4m_141479c30 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

__forceinline void* AllocateBuckets(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct Bucket
{
    uint64_t key;
    uint64_t value;
    Bucket* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Bucket* sentinel;
    void* allocator;
    Bucket* buckets;
};

void FUN_141479c30(HashTable* table, uint32_t requested)
{
    if (requested && !table->buckets && !table->capacity)
    {
        uint32_t capacity = 1;
        uint32_t doublings = 31;
        while (capacity < requested && doublings--)
            capacity *= 2;

        Bucket* buckets = static_cast<Bucket*>(AllocateBuckets(capacity * sizeof(Bucket)));
        table->buckets = buckets;
        if (buckets)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            for (Bucket* bucket = buckets; capacity; ++bucket, --capacity)
                bucket->next = 0;
        }
    }
}
}   // namespace f4m_141479c30

// @f4 0x141479d20
namespace f4m_141479d20 {
struct Counted_141479d20 {
    volatile long refCount;  // 00
};

void FUN_141b41ed0(void* target, void* source);
void FUN_1414797b0(void* member);

struct Object_141479d20 {
    void* unk00;                  // 00
    Counted_141479d20* object;    // 08
};

// src: reasoned; copies the base part (FUN_141b41ed0), then the +8 reference. Name unknown.
void FUN_141479d20(Object_141479d20* target, Object_141479d20* source)
{
    FUN_141b41ed0(target, source);
    Counted_141479d20* incoming = source->object;
    Counted_141479d20* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        FUN_1414797b0(old);
    }
}
}   // namespace f4m_141479d20

// @f4 0x141479d60
namespace f4m_141479d60 {
struct Counted_141479d60 {
    volatile long refCount;  // 00
};

void FUN_141b41ed0(void* target, void* source);
void FUN_1414797b0(void* member);

struct Object_141479d60 {
    void* unk00;                  // 00
    Counted_141479d60* object;    // 08
};

// src: reasoned; copies the base part (FUN_141b41ed0), then takes the third argument reference into +8. Name unknown.
void FUN_141479d60(Object_141479d60* target, void* source, Counted_141479d60* const* reference)
{
    FUN_141b41ed0(target, source);
    Counted_141479d60* incoming = *reference;
    Counted_141479d60* old = target->object;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        target->object = incoming;
        FUN_1414797b0(old);
    }
}
}   // namespace f4m_141479d60

// @f4 0x141479db0
namespace f4m_141479db0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1414794f0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141479db0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1414794f0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141479db0

// @f4 0x141479f00
namespace f4m_141479f00 {
struct HashMap_141479f00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141477ca0(HashMap_141479f00* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1414796a0(HashMap_141479f00* map);

void FUN_141479f00(HashMap_141479f00* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141477ca0(map, map->entries, keyHash, key, value, &result))
        FUN_1414796a0(map);
}
}   // namespace f4m_141479f00
