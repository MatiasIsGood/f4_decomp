// src/f4staging/f4blk_1409f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1409fc040
namespace f4m_1409fc040 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fc040(ManagedObject* const& object)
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
}   // namespace f4m_1409fc040

// @f4 0x1409fc0a0
namespace f4m_1409fc0a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fc0a0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fc0a0

// @f4 0x1409fc0f0
namespace f4m_1409fc0f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fc0f0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fc0f0

// @f4 0x1409fc150
namespace f4m_1409fc150 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1409fc150(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1409fc150

// @f4 0x1409fc170
namespace f4m_1409fc170 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fc170(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1409fc170

// @f4 0x1409fc1a0
namespace f4m_1409fc1a0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1409fc1a0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1409fc1a0

// @f4 0x1409fc1c0
namespace f4m_1409fc1c0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fc1c0(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1409fc1c0

// @f4 0x1409fc210
namespace f4m_1409fc210 {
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

bool FUN_1409fc210(HashMapCtl* map, BucketNode** table, unsigned int want,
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
}   // namespace f4m_1409fc210

// @f4 0x1409fc280
namespace f4m_1409fc280 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1409fc280 { uint64_t key; void* value; ScatterEntry_1409fc280* next; };

struct ScatterTable_1409fc280 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1409fc280* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1409fc280* entries;

    __forceinline ScatterEntry_1409fc280* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1409fc280* result = 0;
        if (entries) {
            ScatterEntry_1409fc280* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1409fc280 {
    uint8_t pad0[0x20];
    ScatterTable_1409fc280 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1409fc280(Owner_1409fc280* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_1409fc280* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1409fc280

// @f4 0x1409fc310
namespace f4m_1409fc310 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_1409fc310 { uint64_t key; void* value; ScatterEntry_1409fc310* next; };

struct ScatterTable_1409fc310 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_1409fc310* sentinel;
    uint8_t pad18[8];
    ScatterEntry_1409fc310* entries;

    __forceinline ScatterEntry_1409fc310* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_1409fc310* result = 0;
        if (entries) {
            ScatterEntry_1409fc310* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_1409fc310 {
    uint8_t pad0[0x20];
    ScatterTable_1409fc310 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1409fc310(Owner_1409fc310* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_1409fc310* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1409fc310

// @f4 0x1409fc3d0
namespace f4m_1409fc3d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fc3d0(void* apArg1, int apArg2)
{
    FUN_1409f9540(apArg1, apArg2);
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
}   // namespace f4m_1409fc3d0

// @f4 0x1409fc440
namespace f4m_1409fc440 {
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

    TableEntry* FUN_1409fc440(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1409fc440(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1409fc440

// @f4 0x1409fc4a0
namespace f4m_1409fc4a0 {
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

bool FUN_1409fc4a0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_1409fc4a0

// @f4 0x1409fc640
namespace f4m_1409fc640 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fc640(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fc640

// @f4 0x1409fc690
namespace f4m_1409fc690 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fc690(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fc690

// @f4 0x1409fc6e0
namespace f4m_1409fc6e0 {
struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};
extern void* DAT_142d12e18[];
void FUN_1409f9510(Object* apThis);

Object* FUN_1409fc6e0(Object* apThis)
{
	FUN_1409f9510(apThis);
	apThis->pVtable = DAT_142d12e18;
	apThis->u28 = 0;
	apThis->u30 = 0;
	return apThis;
}
}   // namespace f4m_1409fc6e0

// @f4 0x1409fc710
namespace f4m_1409fc710 {
uint64_t FUN_14148b470(uint64_t, uint32_t);
uint64_t FUN_141491070(uint64_t);

uint64_t FUN_1409fc710(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14148b470(arg2, 0);
    const uint64_t callResult2 = FUN_141491070(callResult1);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = static_cast<uint32_t>(callResult2);
    const uint64_t callResult3 = FUN_14148b470(arg2, 1);
    const uint64_t callResult4 = FUN_141491070(callResult3);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = static_cast<uint32_t>(callResult4);
    const uint64_t callResult5 = FUN_14148b470(arg2, 2);
    const uint64_t callResult6 = FUN_141491070(callResult5);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = static_cast<uint32_t>(callResult6);
    return callResult6;
}
}   // namespace f4m_1409fc710

// @f4 0x1409fc780
namespace f4m_1409fc780 {
struct MemoryManager_1409fc780;
extern MemoryManager_1409fc780 DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager_1409fc780* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager_1409fc780* manager, size_t size, uint32_t alignment, bool aligned);

struct CountTable_1409fc780;
struct Entry_1409fc780;

struct Request_1409fc780 {
    uint8_t unk00[8];
    uint32_t id;               
    uint8_t unk0c[0x1c];
    uint32_t formId;           
    uint32_t required;         
    uint32_t expected;         
};

extern uint8_t* DAT_1458d0af0;
extern CountTable_1409fc780* DAT_1458d4980;

uint32_t FUN_140c0c330(void* source);
bool FUN_1401a3730(uint32_t* formId);
Entry_1409fc780* FUN_1401a3650(CountTable_1409fc780* table, uint32_t* formId);
uint32_t FUN_1401a7c40(Entry_1409fc780* entry);
void* FUN_1409f99a0(void* object, uint32_t id, bool satisfied, uint32_t flags);

static __forceinline bool IsSatisfied_1409fc780(Request_1409fc780* request)
{
    bool satisfied = request->expected == FUN_140c0c330(DAT_1458d0af0 + 0x358);
    if (satisfied) {
        if (FUN_1401a3730(&request->formId)) {
            Entry_1409fc780* entry = FUN_1401a3650(DAT_1458d4980, &request->formId);
            satisfied = FUN_1401a7c40(entry) > request->required;
        } else {
            satisfied = false;
        }
    }
    return satisfied;
}

void* FUN_1409fc780(Request_1409fc780* request)
{
    bool satisfied = IsSatisfied_1409fc780(request);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return FUN_1409f99a0(memory, request->id, satisfied, 0);
    return 0;
}
}   // namespace f4m_1409fc780

// @f4 0x1409fc840
namespace f4m_1409fc840 {
struct BSFixedString
{
    const char* data;
    bool operator==(const BSFixedString& other) const { return data == other.data; }
};

struct TESForm
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// Pooled heap used for small game objects.
struct HeapManager;
extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(HeapManager* heap, int* state);
void* FUN_141b0efd0(HeapManager* heap, size_t size, uint32_t alignment, bool aligned);

struct FormLookup
{
    TESForm* FUN_1401a3740(const uint32_t* id);
};
extern FormLookup* DAT_1458d4980;

struct MenuState
{
    int32_t GetUnk1a8() const { return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + 0x1a8); }
    bool GetUnk1c6() const { return *(reinterpret_cast<const char*>(this) + 0x1c6) != 0; }
    bool GetUnk1c7() const { return *(reinterpret_cast<const char*>(this) + 0x1c7) != 0; }
    bool FUN_140c1ffd0();
    void FUN_140c1f010(const BSFixedString& menuName);
};
extern MenuState* DAT_1459d9dd0;

struct ActiveFormManager
{
    TESForm*& Unka40() { return *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(this) + 0xa40); }
    bool FUN_1409cc980();
    bool FUN_140eb99d0(bool value);
    void FUN_140eb9b50(bool value);
    void FUN_140eb9cd0(bool value);
    void FUN_140eb9a30(bool value);
};
extern ActiveFormManager* DAT_145aa4388;

const BSFixedString& FUN_140158810();
const BSFixedString& FUN_14204bd30();
const BSFixedString& FUN_14056ea90(TESForm* form);
void* FUN_14056eb10(TESForm* form);
void FUN_140b8f220(uint32_t id, uint32_t extra, bool* first, bool* second);

struct Message
{
    Message* FUN_1409f99a0(uint32_t value, bool flag, bool extra);
};

struct Request
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    Message* FUN_1409fc840();
};

Message* Request::FUN_1409fc840()
{
    bool first = false;
    bool second = false;
    MenuState* menus = DAT_1459d9dd0;
    if (!menus->GetUnk1c6() && !menus->GetUnk1c7() && menus->GetUnk1a8() == 0)
    {
        bool handled = false;
        TESForm* form = DAT_1458d4980->FUN_1401a3740(&unk28);
        if (form && form->formType == 0x32)
        {
            const BSFixedString& empty = FUN_140158810();
            if (FUN_14056ea90(form) == empty && !FUN_14056eb10(form))
            {
                if (DAT_145aa4388->FUN_1409cc980() || DAT_145aa4388->Unka40() == form)
                {
                    if (DAT_145aa4388->Unka40() == form && DAT_145aa4388->FUN_140eb99d0(false))
                    {
                        DAT_145aa4388->FUN_140eb9b50(false);
                    }
                    else
                    {
                        if (DAT_145aa4388->Unka40())
                            DAT_145aa4388->FUN_140eb9cd0(false);
                        DAT_145aa4388->Unka40() = form;
                        DAT_145aa4388->FUN_140eb9a30(false);
                    }
                    handled = true;
                }
            }
            else if (!DAT_1459d9dd0->FUN_140c1ffd0())
            {
                MenuState* state = DAT_1459d9dd0;
                state->FUN_140c1f010(FUN_14204bd30());
            }
        }
        if (!handled)
            FUN_140b8f220(unk28, unk2c, &first, &second);
    }
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0x10, 0, false);
    if (memory)
        return static_cast<Message*>(memory)->FUN_1409f99a0(unk08, first, false);
    return 0;
}
}   // namespace f4m_1409fc840

// @f4 0x1409fca10
namespace f4m_1409fca10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void FUN_140006840(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fca10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006840(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fca10

// @f4 0x1409fca90
namespace f4m_1409fca90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void FUN_140006a20(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fca90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_140006a20(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fca90

// @f4 0x1409fcb10
namespace f4m_1409fcb10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fcb10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcb10

// @f4 0x1409fcb90
namespace f4m_1409fcb90 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458d0800;  // the host singleton

void FUN_14010d0b0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fcb90(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010d0b0(DAT_1458d0800->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcb90

// @f4 0x1409fcc10
namespace f4m_1409fcc10 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cf070;  // the host singleton

void FUN_14010ced0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409fcc10(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14010ced0(DAT_1458cf070->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409fcc10

// @f4 0x1409fcca0
namespace f4m_1409fcca0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1409fcca0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1409fcca0

// @f4 0x1409fccc0
namespace f4m_1409fccc0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fccc0(void* object) {
    FUN_140004050(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_1409fccc0

// @f4 0x1409fcd10
namespace f4m_1409fcd10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fcd10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1409fcd10

// @f4 0x1409fcd60
namespace f4m_1409fcd60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fcd60(ManagedObject* const& object)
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
}   // namespace f4m_1409fcd60

// @f4 0x1409fcdc0
namespace f4m_1409fcdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fcdc0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fcdc0

// @f4 0x1409fce10
namespace f4m_1409fce10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409fce10(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409fce10

// @f4 0x1409fce70
namespace f4m_1409fce70 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1409fce70(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1409fce70

// @f4 0x1409fce90
namespace f4m_1409fce90 {
extern void* DAT_1458d0800;
void FUN_1400ee6d0(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fce90(void* object) {
    FUN_1400ee6d0(DAT_1458d0800, object);
    return true;
}
}   // namespace f4m_1409fce90

// @f4 0x1409fcec0
namespace f4m_1409fcec0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1409fcec0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1409fcec0

// @f4 0x1409fcee0
namespace f4m_1409fcee0 {
extern void* DAT_1458cf070;
void FUN_140109b50(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool FUN_1409fcee0(void* object) {
    FUN_140109b50(DAT_1458cf070, object);
    return true;
}
}   // namespace f4m_1409fcee0

// @f4 0x1409fcf20
namespace f4m_1409fcf20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409f9540(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409fcf20(void* apArg1, int apArg2)
{
    FUN_1409f9540(apArg1, apArg2);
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
}   // namespace f4m_1409fcf20
