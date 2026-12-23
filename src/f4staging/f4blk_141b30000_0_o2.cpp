// src/f4staging/f4blk_141b30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>

// @f4 0x141b300c0
namespace f4m_141b300c0 {
namespace BSCRC32 {
void GenerateCRC(unsigned& crc, unsigned value, unsigned seed);
}

enum INPUT_DEVICE : int;

class BSInputEventQueue {
public:
    void AddButtonEvent(INPUT_DEVICE device, int deviceIndex, int button, float value, float heldTime);
};

extern BSInputEventQueue* DAT_145a5fa60;

class BSFixedStringCS {
    const char* data;
};

class BSInputDevice {
public:
    virtual ~BSInputDevice();

protected:
    void CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed);

private:
    struct InputButton {
        BSFixedStringCS name;
        float heldTime;
        float repeatDelay;
    };

    struct ButtonMap {
        struct Entry {
            unsigned id;
            InputButton* button;
            Entry* next;
        };

        bool GetAt(unsigned id, InputButton*& button) const
        {
            unsigned crc;
            BSCRC32::GenerateCRC(crc, id, 0);
            const Entry* match = nullptr;
            Entry* entry = entries ? entries + ((capacity - 1) & crc) : nullptr;
            if (entry && entry->next) {
                do {
                    if (entry->id == id) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
            const bool found = match != nullptr;
            if (found)
                button = match->button;
            return found;
        }

        unsigned reserved;
        unsigned capacity;
        unsigned freeCount;
        unsigned lastFree;
        Entry* sentinel;
        uintptr_t allocatorState;
        Entry* entries;
    };

    INPUT_DEVICE device;
    int deviceIndex;
    uintptr_t buttonMapPolicy;
    ButtonMap buttons;
};

// src: PC_PDB_2019 0x141b300c0
void BSInputDevice::CreateButtonEvent(int buttonId, float deltaTime, bool wasPressed, bool isPressed)
{
    float heldTime = 0.0f;
    float value;
    if (!wasPressed) {
        if (!isPressed)
            return;
        value = 1.0f;
    } else {
        value = isPressed ? 1.0f : 0.0f;
    }

    InputButton* button;
    if (buttons.GetAt(buttonId, button)) {
        if (wasPressed) {
            if (isPressed) {
                heldTime = deltaTime + button->heldTime;
                button->heldTime = heldTime;
            } else {
                heldTime = button->heldTime;
                button->heldTime = 0.0f;
            }
        }
    }
    DAT_145a5fa60->AddButtonEvent(device, deviceIndex, buttonId, value, heldTime);
}
}   // namespace f4m_141b300c0

// @f4 0x141b30340
namespace f4m_141b30340 {
struct TableEntry {
    void* key;
    uint32_t value;
    TableEntry* next;
};

struct Table {
    uint32_t field_00;
    uint32_t size;
    uint64_t field_08;
    TableEntry* end;
};

// Looks up a key in a chained table and copies the found value out.
bool FUN_141b30340(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->size - 1) & hash];
        if (node && node->next) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node && node != table->end);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->value;
    }
    return hit;
}
}   // namespace f4m_141b30340

// @f4 0x141b303b0
namespace f4m_141b303b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_141b303b0(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_141b303b0

// @f4 0x141b30420
namespace f4m_141b30420 {
struct InternedString;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b427e0(InternedString* text);

inline void FreeTableMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

struct StringEntry
{
    uint64_t key;
    InternedString* text;
    StringEntry* next;

    void Clear()
    {
        if (next)
        {
            InternedString* storedText = text;
            if (storedText)
            {
                FUN_141b427e0(storedText);
                FreeTableMemory(storedText);
            }
            next = 0;
        }
    }
};

struct StringTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    StringEntry* sentinel;
    void* allocator;
    StringEntry* entries;
};

void FUN_141b30420(StringTable* table, const void*, bool freeStorage)
{
    StringEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        if (remaining)
        {
            do
            {
                --remaining;
                entry->Clear();
                ++entry;
            } while (remaining);
        }
        if (freeStorage)
        {
            FreeTableMemory(table->entries);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_141b30420

// @f4 0x141b30520
namespace f4m_141b30520 {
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

extern HashEntry* FUN_141b30e00(HashTable* table, HashEntry* entries);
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
bool FUN_141b30520(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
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
                HashEntry* freeEntry = FUN_141b30e00(table, entries);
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
}   // namespace f4m_141b30520

// @f4 0x141b30690
namespace f4m_141b30690 {
struct FixedStr_141b30690 {
    void* pData;
};

extern "C" {
void FUN_141b42770(FixedStr_141b30690* dst, const FixedStr_141b30690* src);
}

struct ScatterEntry_141b30690;
extern "C" void FUN_141b30bb0(ScatterEntry_141b30690* dst, ScatterEntry_141b30690* next, const FixedStr_141b30690* key, const uint32_t* value);

struct ScatterEntry_141b30690 {
    FixedStr_141b30690 key;
    uint32_t value;
    ScatterEntry_141b30690* next;

    ScatterEntry_141b30690(ScatterEntry_141b30690* nextEntry, const FixedStr_141b30690& newKey, const uint32_t& newValue) {
        FUN_141b42770(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_141b30690;
extern ScatterEntry_141b30690* FUN_141b30e60(ScatterTable_141b30690* table, ScatterEntry_141b30690* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_141b30690 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141b30690* sentinel;
    bool SetAt(ScatterEntry_141b30690* entries, uint32_t hash, const FixedStr_141b30690* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x141b30690
bool ScatterTable_141b30690::SetAt(ScatterEntry_141b30690* entries, uint32_t hash, const FixedStr_141b30690* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141b30690* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141b30690(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141b30690* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141b30690* freeEntry = FUN_141b30e60(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_141b30690* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_141b30bb0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141b30690), entry, sizeof(ScatterEntry_141b30690));
                        home->next = freeEntry;
                        FUN_141b30bb0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141b30690

// @f4 0x141b30800
namespace f4m_141b30800 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141b30520(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141b30fa0(Object* object);

// Retries an operation until it succeeds.
void FUN_141b30800(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141b30520(object, object->field_20, value, id, arg, extra))
        FUN_141b30fa0(object);
}
}   // namespace f4m_141b30800

// @f4 0x141b30890
namespace f4m_141b30890 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141b310b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141b30690(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141b30890(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141b30690(table, table->entries, keyHash, key, value, extra)) {
        FUN_141b310b0(table);
    }
}
}   // namespace f4m_141b30890

// @f4 0x141b30930
namespace f4m_141b30930 {
void FUN_141b42770(void*, void*, void*);

void* FUN_141b30930(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b42770(apArg1, apArg2, apArg3);
    int32_t value = *(int32_t*)(apArg3);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace f4m_141b30930

// @f4 0x141b30980
namespace f4m_141b30980 {
struct Arg3;
struct Object;

struct Arg3
{
	unsigned int u0;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void FUN_141b42770(Object*, unsigned __int64);

Object* FUN_141b30980(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, Arg3* apArg3)
{
	FUN_141b42770(apThis, auiArg2);
	apThis->u8 = apArg3->u0;
	apThis->u10 = auiArg1;
	return apThis;
}
}   // namespace f4m_141b30980

// @f4 0x141b309c0
namespace f4m_141b309c0 {
// Builds an interned string field in place.
void FUN_141b426a0(void* field);

// Input binding record: an interned name, a held-down time and a key code.
struct InputButton
{
    void*    unk00;   // 0x00
    uint32_t unk08;   // 0x08
    uint32_t unk0c;   // 0x0c
};

// Initialises the record and clears its two value fields.
InputButton* FUN_141b309c0(InputButton* self)
{
    FUN_141b426a0(self);
    self->unk08 = 0;
    self->unk0c = 0;
    return self;
}
}   // namespace f4m_141b309c0

// @f4 0x141b30a10
namespace f4m_141b30a10 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*);

void FUN_141b30a10(void*, void*, void* object)
{
    if (object != 0) {
        FUN_141b427e0(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
}
}   // namespace f4m_141b30a10

// @f4 0x141b30a60
namespace f4m_141b30a60 {
struct FixedString
{
    const char* text;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b427e0(FixedString* string);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

FixedString* FUN_141b30a60(FixedString* string, uint32_t deleteFlags)
{
    FUN_141b427e0(string);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, string, false);
    }
    return string;
}
}   // namespace f4m_141b30a60

// @f4 0x141b30ac0
namespace f4m_141b30ac0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b30ac0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141b30ac0

// @f4 0x141b30b10
namespace f4m_141b30b10 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141b30b10(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141b30b10

// @f4 0x141b30bb0
namespace f4m_141b30bb0 {
uint64_t FUN_141b42770(uint64_t, uint64_t);

void FUN_141b30bb0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_141b42770(arg1, arg3);
        const uint32_t value371 = *reinterpret_cast<const uint32_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = value371;
    }
}
}   // namespace f4m_141b30bb0

// @f4 0x141b30c10
namespace f4m_141b30c10 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_141b30c10(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141b30c10(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_141b30c10

// @f4 0x141b30c70
namespace f4m_141b30c70 {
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

    TableEntry* FUN_141b30c70(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141b30c70(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141b30c70

// @f4 0x141b30cd0
namespace f4m_141b30cd0 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_141b30cd0(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_141b30cd0

// @f4 0x141b30d60
namespace f4m_141b30d60 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_141b30d60(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_141b30d60

// @f4 0x141b30e00
namespace f4m_141b30e00 {
// BSTScatterTableEntry<uint, BSInputDevice::InputButton*>: one slot of the hash table.
struct UintBSInputDevice_InputButtonEntry {
    uint32_t key;
    void* value;
    UintBSInputDevice_InputButtonEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSInputDevice::InputButton*: the counts of a hash table.
struct UintBSInputDevice_InputButtonEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSInputDevice_InputButtonEntry* GetNewEntry(UintBSInputDevice_InputButtonEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSInputDevice_InputButtonEntry* UintBSInputDevice_InputButtonEntryKernel::GetNewEntry(UintBSInputDevice_InputButtonEntry* entries)
{
    UintBSInputDevice_InputButtonEntry* entry = nullptr;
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
}   // namespace f4m_141b30e00

// @f4 0x141b30e60
namespace f4m_141b30e60 {
// BSTScatterTableEntry<BSFixedStringCS, uint>: one slot of the hash table.
struct BSFixedStringCSUintEntry {
    void* key;
    uint32_t value;
    BSFixedStringCSUintEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringCS and values uint: the counts of a hash table.
struct BSFixedStringCSUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringCSUintEntry* GetNewEntry(BSFixedStringCSUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringCSUintEntry* BSFixedStringCSUintEntryKernel::GetNewEntry(BSFixedStringCSUintEntry* entries)
{
    BSFixedStringCSUintEntry* entry = nullptr;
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
}   // namespace f4m_141b30e60

// @f4 0x141b30fa0
namespace f4m_141b30fa0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_141b30fa0
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_FUN_141b30fa0* next;
};

struct Table_FUN_141b30fa0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141b30fa0* entries;
};

void FUN_141b311e0(Table_FUN_141b30fa0* table, Entry_FUN_141b30fa0* entries, unsigned int hash, Entry_FUN_141b30fa0* source);

void FUN_141b30fa0(Table_FUN_141b30fa0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141b30fa0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141b30fa0* entries = (Entry_FUN_141b30fa0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141b30fa0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141b30fa0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141b311e0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141b30fa0
