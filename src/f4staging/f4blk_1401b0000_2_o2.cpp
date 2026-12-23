// src/f4staging/f4blk_1401b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>
#include "BSFixedString.h"
#include <new>
#include <string.h>

// @f4 0x1401b2030
namespace f4m_1401b2030 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned char u18;
	char pad19[0x7];
	unsigned __int64 u20;
	unsigned int u28;
	unsigned short u2c;
};

extern char DAT_146542bd8[];
extern void* DAT_142c5cd88[];
void FUN_141b96610(Object*, void*);

Object* FUN_1401b2030(Object* apThis)
{
	FUN_141b96610(apThis, DAT_146542bd8);
	apThis->u18 = 1;
	apThis->pVtable = DAT_142c5cd88;
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u2c = 0;
	return apThis;
}
}   // namespace f4m_1401b2030

// @f4 0x1401b2070
namespace f4m_1401b2070 {
void FUN_141b10d00(BSTArrayBase* base); // constructor

class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : allocator(NULL), data(NULL), capacity(0) {}

    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct Object_1401b2070
{
    Object_1401b2070* FUN_1401b2070(void* second, void* first);

    BSScrapArrayAllocator allocator; // 0x00
    BSTArrayBase          base;      // 0x18
    void*                 first;     // 0x20
    void*                 second;    // 0x28
};

// Constructor: an empty scrap array and the two values.
Object_1401b2070* Object_1401b2070::FUN_1401b2070(void* second, void* first)
{
    allocator.BSScrapArrayAllocator::BSScrapArrayAllocator();
    FUN_141b10d00(&base);
    this->first = first;
    this->second = second;
    return this;
}
}   // namespace f4m_1401b2070

// @f4 0x1401b2100
namespace f4m_1401b2100 {
struct InternedName
{
    const void* entry;
};

struct TableEntryValue;

struct TableEntry
{
    InternedName name;
    TableEntryValue* value;
    void* attachment;
};

struct EntryTable
{
    uint32_t unidentified00;
    uint32_t count;
    uint32_t capacity;
    uint32_t allocationCount;
    uint64_t unidentified10;
    uint64_t unidentified18;
    TableEntry* entries;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1401b2860(TableEntry* entry, TableEntryValue** value);
void FUN_141b41e60(InternedName* name);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* storage, bool aligned);

inline void DestroyEntry(TableEntry* entry)
{
    if (entry->attachment)
    {
        FUN_1401b2860(entry, &entry->value);
        entry->attachment = 0;
        FUN_141b41e60(&entry->name);
    }
}

void FUN_1401b2100(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->count;
        while (remaining)
        {
            --remaining;
            DestroyEntry(entry);
            ++entry;
        }
        TableEntry* storage = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, storage, false);
        table->count = 0;
        table->capacity = 0;
        table->entries = 0;
        table->allocationCount = 0;
    }
    else
    {
        table->count = 0;
        table->capacity = 0;
        table->allocationCount = 0;
    }
}
}   // namespace f4m_1401b2100

// @f4 0x1401b2210
namespace f4m_1401b2210 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_1401b2210_Struct
{
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1401b2210(FUN_1401b2210_Struct** self)
{
    FUN_1401b2210_Struct* obj = *self;
    if (obj != nullptr)
    {
        if (_InterlockedDecrement(&obj->refCount) == 0)
        {
            FUN_141b41e60((uint8_t*)obj + 0x10);
            FUN_141b41e60((uint8_t*)obj + 0x8);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, obj, false);
        }
    }
}
}   // namespace f4m_1401b2210

// @f4 0x1401b2290
namespace f4m_1401b2290 {
uint64_t FUN_141b96670(uint64_t);
class DispatchInterface1401b2290_2b {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char DAT_142c5cd88[];

uint64_t FUN_1401b2290(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c5cd88);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value1 != 0) {
        return FUN_141b96670(arg1);
    }
    if (value3 == 0) {
        return FUN_141b96670(arg1);
    }
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value3 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return FUN_141b96670(arg1);
    }
    reinterpret_cast<DispatchInterface1401b2290_2b*>(value3)->Invoke();
    return FUN_141b96670(arg1);
}
}   // namespace f4m_1401b2290

// @f4 0x1401b22d0
namespace f4m_1401b22d0 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b114b0(void* self);
extern void FUN_141b10fc0(void* base);

void FUN_1401b22d0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        FUN_141b114b0(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    FUN_141b10fc0(base + 0x18);
}
}   // namespace f4m_1401b22d0

// @f4 0x1401b2330
namespace f4m_1401b2330 {
// Reference slot released by the shared ref-counted release routine.
struct RefSlot
{
    void* pointer;   // +0x00
};

// Object holding two released slots at +0x08 and +0x10.
struct RefSlotHolder
{
    void*   unk00;    // +0x00
    RefSlot first;    // +0x08
    RefSlot second;   // +0x10
};

void FUN_141b41e60(RefSlot* slot);

// Releases both held references, the second one in tail position.
void FUN_1401b2330(RefSlotHolder* self)
{
    FUN_141b41e60(&self->second);
    return FUN_141b41e60(&self->first);
}
}   // namespace f4m_1401b2330

// @f4 0x1401b23b0
namespace f4m_1401b23b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1401b23b0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401b23b0

// @f4 0x1401b2490
namespace f4m_1401b2490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*);

void* FUN_1401b2490(void* apArg1, int apArg2)
{
    FUN_141b41e60((char*)apArg1 + 0x10);
    FUN_141b41e60((char*)apArg1 + 8);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401b2490

// @f4 0x1401b2510
namespace f4m_1401b2510 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>: one slot of the hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry {
    void* key;
    void* value;
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>>
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401b2510(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryAllocator::FUN_1401b2510(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry), 0, false);
}
}   // namespace f4m_1401b2510

// @f4 0x1401b2560
namespace f4m_1401b2560 {
// A keyword-handler callback. // src: PDB 1.10.155 (BGSKeywordFunc::KeywordFunctionParameters const &)
typedef void (*KeywordFunctionFn)(const class KeywordFunctionParameters& params);

// One entry of the keyword-function scatter table: the string key, the callback value and the next
// entry in the bucket's collision chain (offsets 0x00 / 0x08 / 0x10). // src: PDB 1.10.155
struct KeywordFnEntry {
    BSFixedString Key;
    KeywordFunctionFn Value;
    KeywordFnEntry* pNext;
};

// Copies an interned string handle. // src: PDB 1.10.155 (BSFixedString::BSFixedString)
void FUN_141b41d70(BSFixedString* destination, const BSFixedString* source);

// Builds one entry of the keyword-function scatter table: copies the key into the entry, stores the
// callback and links the entry into the bucket's chain. // src: PDB 1.10.155 BSTScatterTableKernel<...>::ConstructEntry
void FUN_1401b2560(KeywordFnEntry* apEntry, KeywordFnEntry* apNext, const BSFixedString* aKey,
                   const KeywordFunctionFn& aValue)
{
    if (apEntry != nullptr) {
        FUN_141b41d70(&apEntry->Key, aKey);
        KeywordFunctionFn value = *aValue;
        apEntry->pNext = apNext;
        apEntry->Value = value;
    }
}
}   // namespace f4m_1401b2560

// @f4 0x1401b25b0
namespace f4m_1401b25b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401b25b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b25b0

// @f4 0x1401b2660
namespace f4m_1401b2660 {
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

    TableEntry* FUN_1401b2660(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401b2660(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1401b2660

// @f4 0x1401b26c0
namespace f4m_1401b26c0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b26c0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b26c0* next;
};

struct HashMap_1401b26c0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b26c0* sentinel;
    uint64_t unk18;
    HashEntry_1401b26c0* entries;
};

bool FUN_1401b26c0(HashMap_1401b26c0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1401b26c0* found = nullptr;
    if (map->entries) {
        HashEntry_1401b26c0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1401b26c0

// @f4 0x1401b2770
namespace f4m_1401b2770 {
// BSTScatterTableEntry<BSFixedString, void_(*)(BGSKeywordFunc::KeywordFunctionParameters&)>: one slot of the hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry {
    void* key;
    void* value;
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values void_(*)(BGSKeywordFunc::KeywordFunctionParameters&): the counts of a hash table.
struct BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* FUN_1401b2770(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntryKernel::FUN_1401b2770(BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* entries)
{
    BSFixedStringVoid_BGSKeywordFunc_KeywordFunctionParametersEntry* entry = nullptr;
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
}   // namespace f4m_1401b2770

// @f4 0x1401b27d0
namespace f4m_1401b27d0 {
class NiObject;
class NiRTTI;

extern "C" NiRTTI DAT_146542bc8;

// src: RTTI and class-name string, BSConnectPoint::ChildOrigin::GetRTTI, slot 2.
extern "C" const NiRTTI* FUN_1401b27d0(const NiObject*)
{
    return &DAT_146542bc8;
}
}   // namespace f4m_1401b27d0

// @f4 0x1401b27e0
namespace f4m_1401b27e0 {
extern "C" uint64_t FUN_1401b27e0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1401b27e0

// @f4 0x1401b2800
namespace f4m_1401b2800 {
extern "C" uint64_t FUN_1401b2800(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1401b2800

// @f4 0x1401b2820
namespace f4m_1401b2820 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1401b2820(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1401b2820

// @f4 0x1401b2830
namespace f4m_1401b2830 {
struct FUN_1401b2830_Object
{
    uint64_t      unk00;
    volatile long refCount; // 0x08
};

// Reasoned: adds a reference unless told the caller already holds one (the owner is not used).
struct FUN_1401b2830_Owner
{
    void FUN_1401b2830(FUN_1401b2830_Object* object, bool alreadyHeld);
};

void FUN_1401b2830_Owner::FUN_1401b2830(FUN_1401b2830_Object* object, bool alreadyHeld)
{
    if (!alreadyHeld && object)
        _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_1401b2830

// @f4 0x1401b2840
namespace f4m_1401b2840 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1401b2840(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_1401b2840

// @f4 0x1401b2860
namespace f4m_1401b2860 {
void FUN_1401b2860()
{
}
}   // namespace f4m_1401b2860

// @f4 0x1401b2870
namespace f4m_1401b2870 {
// Returns the object itself.
void* FUN_1401b2870(void* self) { return self; }
}   // namespace f4m_1401b2870

// @f4 0x1401b2880
namespace f4m_1401b2880 {
// Returns the object itself.
void* FUN_1401b2880(void* self) { return self; }
}   // namespace f4m_1401b2880

// @f4 0x1401b2890
namespace f4m_1401b2890 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* FUN_1401b2890(UnkObject* self) {
    return &self->unk28;
}
}   // namespace f4m_1401b2890

// @f4 0x1401b28a0
namespace f4m_1401b28a0 {
// src: reasoned name

extern unsigned char DAT_1436d94c8[];

void* FUN_1401b28a0()
{
    return DAT_1436d94c8;
}
}   // namespace f4m_1401b28a0

// @f4 0x1401b28b0
namespace f4m_1401b28b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401b28b0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b28b0

// @f4 0x1401b28c0
namespace f4m_1401b28c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1401b28c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1401b28c0

// @f4 0x1401b28d0
namespace f4m_1401b28d0 {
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
void FUN_1401b2a70(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1401b28d0(ScatterTable* table)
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
			FUN_1401b2a70(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1401b28d0

// @f4 0x1401b29e0
namespace f4m_1401b29e0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1401b29e0 {
    volatile long refCount;
    uint8_t unk04[0x4];
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_1401b29e0(Cls_1401b29e0* self)
{
    if (self == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&self->refCount) == 0) {
        FUN_141b41e60(&self->unk10);
        FUN_141b41e60(&self->unk08);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_1401b29e0

// @f4 0x1401b2a70
namespace f4m_1401b2a70 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_1401b2770(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1401b2a70(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1401b2770(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1401b2a70

// @f4 0x1401b2bc0
namespace f4m_1401b2bc0 {
struct HashMap_1401b2bc0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1401b1a00(HashMap_1401b2bc0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1401b28d0(HashMap_1401b2bc0* map);

void FUN_1401b2bc0(HashMap_1401b2bc0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1401b1a00(map, map->entries, keyHash, key, value, &result))
        FUN_1401b28d0(map);
}
}   // namespace f4m_1401b2bc0

// @f4 0x1401b2c50
namespace f4m_1401b2c50 {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface1401b2c50_3f {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void FUN_1401b2c50(uint64_t arg1, uint64_t arg2, uint8_t arg3)
{
    if (!(arg3 != 0)) {
        if (!(arg2 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(arg2)->value);
        }
    }
    const uint8_t value391 = *reinterpret_cast<const uint8_t*>(arg1 + 0x18);
    const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value391 != 0)) {
        if (!(value431 == 0)) {
            const uint32_t atomicValue541 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value431)->value));
            if (!(atomicValue541 != 0)) {
                const uint64_t value601 = *reinterpret_cast<const uint64_t*>(value431);
                reinterpret_cast<DispatchInterface1401b2c50_3f*>(value431)->Invoke();
            }
        }
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = arg2;
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(arg3));
}
}   // namespace f4m_1401b2c50

// @f4 0x1401b2cf0
namespace f4m_1401b2cf0 {
extern int DAT_1458d0688;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d0680[];
void FUN_141b42740(void*, void*);
void FUN_141b42770(void*, void*);
void FUN_142936bcc(void (*)());
void FUN_142b543f0();

void* FUN_1401b2cf0(void* apArg1)
{
    if ((DAT_1458d0688 & 1) == 0)
    {
        DAT_1458d0688 = DAT_1458d0688 | 1;
        FUN_141b42740(DAT_1458d0680, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b543f0);
    }
    FUN_141b42770(apArg1, DAT_1458d0680);
    return apArg1;
}
}   // namespace f4m_1401b2cf0

// @f4 0x1401b2d50
namespace f4m_1401b2d50 {
class BSFixedStringCS
{
public:
    void* pData;
    BSFixedStringCS() throw();
    BSFixedStringCS(const char* apString) throw();
    BSFixedStringCS& operator=(const BSFixedStringCS& arhs) throw();
    BSFixedStringCS& operator<<(const char* apString) throw();
};

extern "C" {
void FUN_142936bcc(void* arg) throw();
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b543f0;
extern BSFixedStringCS DAT_1458d0680;
extern uint32_t DAT_1458d0688;
extern __declspec(thread) unsigned int DAT_146a8c9c0;
}

class BGSLocalizedString
{
public:
    BSFixedStringCS StringData;
    BGSLocalizedString(const char* apString) throw();
};

struct ScopedFlag
{
    unsigned int savedFlag;
    ScopedFlag() : savedFlag(DAT_146a8c9c0) { DAT_146a8c9c0 = 0x61; }
    ~ScopedFlag() { DAT_146a8c9c0 = savedFlag; }
};

// src: PC_PDB_2019 0x1401b2d50
BGSLocalizedString::BGSLocalizedString(const char* apString) : StringData()
{
    ScopedFlag guard;

    if (apString && *apString) {
        StringData << apString;
    } else {
        uint32_t flags = DAT_1458d0688;
        if (!(flags & 1)) {
            DAT_1458d0688 = flags | 1;
            new (&DAT_1458d0680) BSFixedStringCS(DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b543f0);
        }
        StringData = DAT_1458d0680;
    }
}
}   // namespace f4m_1401b2d50

// @f4 0x1401b2e10
namespace f4m_1401b2e10 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
const char* FUN_141b42900(const BSFixedStringCS& text);

// src: strips the 13-character localization ID when the string starts with "<ID=".
const char* GetTextAfterLocalizationId_1401b2e10(const BSFixedStringCS& text)
{
    const char* data = FUN_141b42900(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        data += 13;
    return data;
}
}   // namespace f4m_1401b2e10

// @f4 0x1401b2e60
namespace f4m_1401b2e60 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context

void FUN_1401b4330(void* a, void* b);

void FUN_1401b2e60(void* a, void* b)
{
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x61;
    FUN_1401b4330(a, b);
    DAT_146a8c9c0 = saved;
}
}   // namespace f4m_1401b2e60

// @f4 0x1401b2eb0
namespace f4m_1401b2eb0 {
namespace detail {
    template <class CharT, bool CaseSensitive> class BSFixedString;
}
typedef detail::BSFixedString<char, true> BSFixedStringCS;
uint32_t FUN_141b42a90(const BSFixedStringCS& text);
const char* FUN_141b42900(const BSFixedStringCS& text);

// src: full-name length callers and the localized string's 13-character ID prefix.
uint32_t GetLocalizedFullNameLength(const BSFixedStringCS& text)
{
    uint32_t length = FUN_141b42a90(text);
    const char* data = FUN_141b42900(text);
    bool hasID = false;
    if (data)
        hasID = strncmp(data, "<ID=", 4) == 0;
    if (hasID)
        length -= 13;
    return length;
}
}   // namespace f4m_1401b2eb0

// @f4 0x1401b2f10
namespace f4m_1401b2f10 {
// src: PC_PDB_2019 0x1401b2f10

// Prefix of a localized-string token: "<ID=".
extern const char DAT_142c5cf58[];

class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    const char * QString() const;
};

class BGSLocalizedString
{
public:
    bool QEmpty() const;

    BSFixedStringCS StringData;     // 0x00
};

bool BGSLocalizedString::QEmpty() const
{
    unsigned int length = StringData.QLength();
    const char *pString = StringData.QString();

    // A token of the form "<ID=xxxxxxxx>" (13 characters) carries no text.
    bool isTagged = false;
    if (pString)
        isTagged = strncmp(pString, DAT_142c5cf58, 4) == 0;
    if (isTagged)
        length -= 13;
    return length == 0;
}
}   // namespace f4m_1401b2f10

// @f4 0x1401b2f70
namespace f4m_1401b2f70 {
// Pooled string handle: equal handles mean equal strings.
struct FixedString
{
    const void* data;

    const char* FUN_141b42900() const;

    bool operator==(const FixedString& rhs) const { return data == rhs.data; }
};

// Localized strings start with a 13-character "<ID=xxxxxxxx>" prefix.
inline const char* SkipLocalizationId(const FixedString& string)
{
    const char* text = string.FUN_141b42900();
    bool hasId = false;
    if (text)
        hasId = strncmp(text, "<ID=", 4) == 0;
    if (hasId)
        text += 13;
    return text;
}

// Compares two strings, ignoring any localization id prefix.
bool FUN_1401b2f70(const FixedString& lhs, const FixedString& rhs)
{
    bool equal = lhs == rhs;
    if (!equal)
        equal = strcmp(SkipLocalizationId(lhs), SkipLocalizationId(rhs)) == 0;
    return equal;
}
}   // namespace f4m_1401b2f70
