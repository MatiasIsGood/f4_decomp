// src/f4staging/f4blk_1401b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1401b4270
namespace f4m_1401b4270 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern char DAT_1458d4ad8[];
unsigned int FUN_141b42a90(void*);
unsigned __int64 FUN_141b42900(void*);
void FUN_141b0ecc0(Object*, unsigned __int64, unsigned int);
extern "C" __declspec(dllimport) int __cdecl strcpy_s(char*, size_t, const char*);

Object* FUN_1401b4270(Object* apThis)
{
	unsigned int r0 = FUN_141b42a90(DAT_1458d4ad8);
	unsigned int v0 = (unsigned int)r0 + 1;
	unsigned __int64 r1 = FUN_141b42900(DAT_1458d4ad8);
	FUN_141b0ecc0(apThis, v0, 8);
	unsigned __int64 v1 = apThis->u0;
	apThis->u8 = 0;
	strcpy_s((char*)v1, v0, (const char*)r1);
	return apThis;
}
}   // namespace f4m_1401b4270

// @f4 0x1401b42e0
namespace f4m_1401b42e0 {
extern "C" void FUN_141b0ecc0(void* self, int a, int b);
extern "C" __declspec(dllimport) int __stdcall strcpy_s(char* dest, size_t size, const char* src);
extern "C" char DAT_142c4bb83;

struct Cls_1401b42e0 {
    char* str;
    uint64_t unk08;
};

extern "C" Cls_1401b42e0* FUN_1401b42e0(Cls_1401b42e0* self)
{
    FUN_141b0ecc0(self, 1, 8);
    self->unk08 = 0;
    strcpy_s(self->str, 1, &DAT_142c4bb83);
    return self;
}
}   // namespace f4m_1401b42e0

// @f4 0x1401b45e0
namespace f4m_1401b45e0 {
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);

extern const char* DAT_1436d4b40;
extern const char* DAT_1436d9520;

// Writes "<root>/<name without extension>_<middle><last>" into the buffer, optionally under Data/.
void FUN_1401b45e0(char* buffer, uint32_t size, const char* fileName, const char* last, const char* middle, bool underData)
{
    char baseName[0x104];
    if (!middle)
        middle = DAT_1436d4b40;
    const char* dot = strrchr(fileName, '.');
    const char* name = fileName;
    if (dot)
    {
        size_t length = dot - fileName;
        strncpy_s(baseName, length + 1, fileName, length);
        baseName[length] = 0;
        name = baseName;
    }
    if (underData)
        FUN_1400431d0(buffer, size, "Data/%s/%s_%s%s", DAT_1436d9520, name, middle, last);
    else
        FUN_1400431d0(buffer, size, "%s/%s_%s%s", DAT_1436d9520, name, middle, last);
}
}   // namespace f4m_1401b45e0

// @f4 0x1401b46b0
namespace f4m_1401b46b0 {
struct ScrapStringBuffer
{
    char* Buffer;
    uint64_t Offset;
};

struct ScrapAllocation
{
    char* pPtr;
    uint64_t Size;
};

struct TESFile
{
    uint8_t pad[0x2b8];
    uint32_t m_actualChunkSize;
};

extern "C" void FUN_141b0ec90(char** buffer);
extern "C" void FUN_141b0ecc0(ScrapAllocation* buffer, uint64_t count, uint64_t alignment);
extern "C" void FUN_141b0ed40(ScrapAllocation* buffer);
extern "C" bool FUN_140131a50(TESFile* file, char* data);
extern "C" const char DAT_142c4bb83[];
extern "C" errno_t(__cdecl* DAT_142c17fe0)(char*, size_t, const char*);

// src: PC_PDB_2019 0x1401b46b0
ScrapStringBuffer LoadTextFromTESFile(TESFile& arFile)
{
    ScrapStringBuffer result;
    unsigned int chunkSize = arFile.m_actualChunkSize;
    ScrapAllocation temp;

    FUN_141b0ec90(&result.Buffer);
    size_t zero = 0;
    result.Offset = zero;

    if (chunkSize != 0)
    {
        FUN_141b0ecc0(&temp, chunkSize, zero + 8);
        char* pPtr = temp.pPtr;
        temp.Size = zero;
        temp.pPtr = result.Buffer;
        result.Buffer = pPtr;
        result.Offset = zero;
        FUN_141b0ed40(&temp);
        FUN_140131a50(&arFile, result.Buffer);
    }
    else
    {
        FUN_141b0ecc0(&temp, 1, zero + 8);
        temp.Size = zero;
        DAT_142c17fe0(temp.pPtr, 1, DAT_142c4bb83);
        char** bufferSlot = &result.Buffer;
        uint64_t* offsetSlot = &result.Offset;
        char* pPtr = temp.pPtr;
        temp.pPtr = *bufferSlot;
        *bufferSlot = pPtr;
        *offsetSlot = temp.Size;
        FUN_141b0ed40(&temp);
    }
    return result;
}
}   // namespace f4m_1401b46b0

// @f4 0x1401b47c0
namespace f4m_1401b47c0 {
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

bool FUN_1401b47c0(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_1401b47c0

// @f4 0x1401b4830
namespace f4m_1401b4830 {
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

    bool FUN_1401b4830(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_1401b4830(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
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
}   // namespace f4m_1401b4830

// @f4 0x1401b48a0
namespace f4m_1401b48a0 {
struct HashEntry
{
    uint32_t key;
    uint8_t unknown004[0x4];
    uint8_t unknown008[0x8];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint8_t unknown008[0x8];
    HashEntry* endEntry;
};

void FUN_141b42850(void* context, void* value);

bool FUN_1401b48a0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, void* context)
{
    HashEntry* found = NULL;
    if (entries != NULL)
    {
        uint32_t index = (table->capacity - 1) & hash;
        HashEntry* entry = &entries[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint32_t wanted = *key;
            HashEntry* current = entry;
            do
            {
                if (current->key == wanted)
                {
                    found = current;
                    break;
                }
                current = current->next;
            } while (current != NULL && current != table->endEntry);
        }
    }

    bool result = (found != NULL);
    if (result)
        FUN_141b42850(context, &found->unknown008);
    return result;
}
}   // namespace f4m_1401b48a0

// @f4 0x1401b4910
namespace f4m_1401b4910 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

struct HashMapValue_1401b4910 {
    uint64_t data;
};

void FUN_141b427e0(HashMapValue_1401b4910* value);

struct HashMapEntry_1401b4910 {
    uint64_t key;
    HashMapValue_1401b4910 value;
    HashMapEntry_1401b4910* next;
};

struct HashMap_1401b4910 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    uint64_t unk10;
    HashMapEntry_1401b4910* sentinel;
    HashMapEntry_1401b4910* entries;
};

typedef void (*HashMapEntryVisitor)(HashMapEntry_1401b4910* entry, HashMapValue_1401b4910* value);

void FUN_1401b4910(HashMap_1401b4910* map, HashMapEntryVisitor visitor, bool freeEntries)
{
    HashMapEntry_1401b4910* entries = map->entries;
    if (entries) {
        uint32_t count = map->capacity;
        while (count != 0) {
            --count;
            if (entries->next) {
                visitor(entries, &entries->value);
                entries->next = 0;
                FUN_141b427e0(&entries->value);
            }
            ++entries;
        }
        if (freeEntries) {
            HashMapEntry_1401b4910* block = map->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(block, false);
            map->capacity = 0;
            map->entries = 0;
        }
    } else {
        map->capacity = 0;
    }
    map->freeCount = map->capacity;
    map->freeOffset = map->capacity;
}
}   // namespace f4m_1401b4910

// @f4 0x1401b49f0
namespace f4m_1401b49f0 {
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
void FUN_1401b49f0(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_1401b49f0

// @f4 0x1401b4ab0
namespace f4m_1401b4ab0 {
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
void FUN_1401b4ab0(Container* container, void (*callback)(Slot*, void**), bool release)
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
}   // namespace f4m_1401b4ab0

// @f4 0x1401b4b70
namespace f4m_1401b4b70 {
struct RefSlot;
struct HouseRefEntry;
struct HouseRefObject;

void FUN_1401b6270(void*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);
void FUN_141b41e60(RefSlot*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct HouseRefTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    HouseRefEntry* entries;
};

struct HouseRefEntry {
    void* slot;
    HouseRefObject* object;
    int64_t unk10;
};

struct HouseRefObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

int FUN_1401b4b70(HouseRefTable* self, void* unused, bool freeAll)
{
    HouseRefEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                HouseRefObject* object = entry->object;
                if (object != nullptr)
                {
                    FUN_141b41e60((RefSlot*)&object->unk30);
                    FUN_1401b6270(&object->unk08);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                }
                entry->unk10 = 0;
                FUN_141b41e60((RefSlot*)&entry->slot);
            }
            ++entry;
        }
        if (freeAll)
        {
            HouseRefEntry* released = self->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_1401b4b70

// @f4 0x1401b4c80
namespace f4m_1401b4c80 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* a_manager, int* a_state);

class BSFixedString
{
public:
    ~BSFixedString();

    void* data;
};

struct EntryData;
void FUN_1401b65e0(EntryData* a_data);

inline void HeapFree(void* a_ptr)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(a_ptr, false);
}

// A named slot; the slot is in use while unk10 is set.
struct Entry
{
    BSFixedString name;
    EntryData* data;
    uint64_t unk10;
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    Entry* entries;
};

void FUN_1401b4c80(EntryTable* a_this, void* a_unused, bool a_freeMemory)
{
    Entry* entry = a_this->entries;
    if (entry) {
        for (uint32_t remaining = a_this->count; remaining; ) {
            --remaining;
            if (entry->unk10) {
                EntryData* data = entry->data;
                if (data) {
                    FUN_1401b65e0(data);
                    HeapFree(data);
                }
                entry->unk10 = 0;
                entry->name.~BSFixedString();
            }
            ++entry;
        }
        if (a_freeMemory) {
            HeapFree(a_this->entries);
            a_this->count = 0;
            a_this->entries = 0;
        }
    } else {
        a_this->count = 0;
    }
    a_this->unk08 = a_this->count;
    a_this->unk0C = a_this->count;
}
}   // namespace f4m_1401b4c80

// @f4 0x1401b4d80
namespace f4m_1401b4d80 {
struct FixedStr_1401b4d80 { void* pData; };
extern "C" {
void FUN_141b42770(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
void FUN_141b42850(FixedStr_1401b4d80* dst, const FixedStr_1401b4d80* src);
}

struct ScatterEntry_1401b4d80;
extern "C" void FUN_1401b6b50(ScatterEntry_1401b4d80* dst, ScatterEntry_1401b4d80* next, const uint32_t* key, const FixedStr_1401b4d80* value);

struct ScatterEntry_1401b4d80 {
    uint32_t key;
    FixedStr_1401b4d80 value;
    ScatterEntry_1401b4d80* next;
    __forceinline ScatterEntry_1401b4d80(ScatterEntry_1401b4d80* nextEntry, const uint32_t& newKey, const FixedStr_1401b4d80& newValue) {
        key = newKey;
        FUN_141b42770(&value, &newValue);
        next = nextEntry;
    }
};

struct ScatterTable_1401b4d80;
extern ScatterEntry_1401b4d80* FUN_1401b7140(ScatterTable_1401b4d80* table, ScatterEntry_1401b4d80* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_1401b4d80 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1401b4d80* sentinel;
    bool SetAt(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value);
};

// src: PC_PDB_2019 0x1401b4d80
bool ScatterTable_1401b4d80::SetAt(ScatterEntry_1401b4d80* entries, uint32_t hash, const uint32_t* key, const FixedStr_1401b4d80* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1401b4d80* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1401b4d80(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1401b4d80* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141b42850(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1401b4d80* freeEntry = FUN_1401b7140(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_1401b4d80* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1401b6b50(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4d80), entry, sizeof(ScatterEntry_1401b4d80));
                        home->next = freeEntry;
                        FUN_1401b6b50(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1401b4d80

// @f4 0x1401b4ef0
namespace f4m_1401b4ef0 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_1401b4ef0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_1401b4ef0* m_next;     // 10

	ScatterEntry_1401b4ef0(const BSFixedString& a_key, void* const& a_value, ScatterEntry_1401b4ef0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_1401b6b90(ScatterEntry_1401b4ef0* a_entry, ScatterEntry_1401b4ef0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_1401b4ef0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_1401b4ef0* m_eolPtr;   // 10

	ScatterEntry_1401b4ef0* FUN_1401b71a0(ScatterEntry_1401b4ef0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_1401b4ef0* Find(ScatterEntry_1401b4ef0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_1401b4ef0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_1401b4ef0(ScatterEntry_1401b4ef0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_1401b4ef0::FUN_1401b4ef0(ScatterEntry_1401b4ef0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_1401b4ef0* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_1401b4ef0(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_1401b4ef0* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_1401b4ef0* freeEntry = FUN_1401b71a0(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_1401b4ef0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_1401b6b90(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_1401b4ef0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_1401b4ef0), entry, sizeof(ScatterEntry_1401b4ef0));
						prev->m_next = freeEntry;
						FUN_1401b6b90(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_1401b4ef0
