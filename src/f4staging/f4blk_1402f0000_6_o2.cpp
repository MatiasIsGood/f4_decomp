// src/f4staging/f4blk_1402f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <typeinfo>
#include <stdint.h>

// @f4 0x1402f6010
namespace f4m_1402f6010 {
// The allocator a scratch array takes its blocks from: block, count and capacity, then two more words.
class BSScrapArrayAllocator
{
public:
    void* data;         // 0x00
    uint32_t count;     // 0x08
    uint32_t unk0C;     // 0x0C
    uint32_t capacity;  // 0x10
    uint32_t unk14;     // 0x14
};

// An array of 8-byte items grown on demand; the element count lives in its base.
class ItemArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;  // 0x18
};

// Adds one uninitialised element and returns its index.
uint32_t FUN_1402f6010(ItemArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->base.AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1402f6010

// @f4 0x1402f6050
namespace f4m_1402f6050 {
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

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>>
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402f6050(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryAllocator::FUN_1402f6050(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry), 0, false);
}
}   // namespace f4m_1402f6050

// @f4 0x1402f60a0
namespace f4m_1402f60a0 {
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

// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>>
struct BGSMod_Attachment_ModTESObjectMISCEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402f60a0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BGSMod_Attachment_ModTESObjectMISCEntryAllocator::FUN_1402f60a0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BGSMod_Attachment_ModTESObjectMISCEntry), 0, false);
}
}   // namespace f4m_1402f60a0

// @f4 0x1402f6130
namespace f4m_1402f6130 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1402f6130(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6130

// @f4 0x1402f6190
namespace f4m_1402f6190 {
struct Object
{
    void* link;
    uint32_t unknown008;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_141b0f450(unsigned char* manager, int* counter);
void FUN_141b0f2e0(unsigned char* manager, void* link, void* context);

void FUN_1402f6190(Object* object)
{
    void* link = object->link;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, link, NULL);
    object->link = NULL;
    object->unknown008 = 0;
}
}   // namespace f4m_1402f6190

// @f4 0x1402f6260
namespace f4m_1402f6260 {
class MemoryManager;
namespace BGSMod {
namespace Attachment {
class Mod;
}
}
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMod::Attachment::Mod* FUN_1402f1850(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMod::Attachment::Mod* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMod::Attachment::Mod* ConcreteFormFactory<BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(144)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0xc8;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1402f1850(storage);
    }
    return nullptr;
}
}   // namespace f4m_1402f6260

// @f4 0x1402f62b0
namespace f4m_1402f62b0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402f62b0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402f62b0

// @f4 0x1402f62f0
namespace f4m_1402f62f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402f62f0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402f62f0

// @f4 0x1402f6350
namespace f4m_1402f6350 {
extern "C" void* FUN_140569070(int type, uint16_t id);

struct Cls_1402f6350 {
    uint16_t* data;
    uint32_t size;
};

extern "C" uint32_t FUN_1402f6350(Cls_1402f6350* self, void* target)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->size > i) {
        do {
            uint16_t id = self->data[i];
            if (FUN_140569070(2, id) == target) {
                idx = i;
                i = self->size;
            }
            ++i;
        } while (i < self->size);
    }
    return idx;
}
}   // namespace f4m_1402f6350

// @f4 0x1402f63b0
namespace f4m_1402f63b0 {
extern "C" void* FUN_140569070(uint32_t a, uint32_t b);

struct Cls_1402f63b0 {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" uint32_t FUN_1402f63b0(Cls_1402f63b0* self, void* target)
{
    uint32_t idx = 0xFFFFFFFFU;
    uint32_t i = 0;
    if (self->unk08 > 0) {
        do {
            uint16_t v = self->data[i];
            void* r = FUN_140569070(4, v);
            if (r == target) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx;
}
}   // namespace f4m_1402f63b0

// @f4 0x1402f6430
namespace f4m_1402f6430 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1402f6430(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6430

// @f4 0x1402f6490
namespace f4m_1402f6490 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_1402f6490(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_1402f6490

// @f4 0x1402f64f0
namespace f4m_1402f64f0 {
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

bool FUN_1402f64f0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_1402f64f0

// @f4 0x1402f6590
namespace f4m_1402f6590 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1402f6590
{
    uint64_t key;
    uint64_t value;
    HashEntry_1402f6590* next;
};

struct HashMap_1402f6590
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1402f6590* sentinel;
    uint64_t unk18;
    HashEntry_1402f6590* entries;
};

bool FUN_1402f6590(HashMap_1402f6590* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1402f6590* found = nullptr;
    if (map->entries) {
        HashEntry_1402f6590* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_1402f6590

// @f4 0x1402f6630
namespace f4m_1402f6630 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const ENUM_FORM_ID kOMOD = static_cast<ENUM_FORM_ID>(0x90);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSMod::Attachment::Mod, kOMOD>*)
{
    return kOMOD;
}
}   // namespace f4m_1402f6630

// @f4 0x1402f6640
namespace f4m_1402f6640 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f6640(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6640

// @f4 0x1402f6650
namespace f4m_1402f6650 {
struct Object;

struct Object
{
	unsigned short u0;
};

void FUN_140569070(unsigned int, unsigned int);

void FUN_1402f6650(Object* apThis)
{
	FUN_140569070(4, apThis->u0);
}
}   // namespace f4m_1402f6650

// @f4 0x1402f6660
namespace f4m_1402f6660 {
struct Object;

struct Object
{
	unsigned short u0;
};

void FUN_140569070(unsigned int, unsigned int);

void FUN_1402f6660(Object* apThis)
{
	FUN_140569070(5, apThis->u0);
}
}   // namespace f4m_1402f6660

// @f4 0x1402f6670
namespace f4m_1402f6670 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, BGSTypedKeywordValueArray<5>*>: one slot of the hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry {
    void* key;
    void* value;
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values BGSTypedKeywordValueArray<5>*: the counts of a hash table.
struct BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* FUN_1402f6670(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* BGSMod_Attachment_ModBGSTypedKeywordValueArray5EntryKernel::FUN_1402f6670(BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entries)
{
    BGSMod_Attachment_ModBGSTypedKeywordValueArray5Entry* entry = nullptr;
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
}   // namespace f4m_1402f6670

// @f4 0x1402f66d0
namespace f4m_1402f66d0 {
// BSTScatterTableEntry<BGSMod::Attachment::Mod*, TESObjectMISC*>: one slot of the hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntry {
    void* key;
    void* value;
    BGSMod_Attachment_ModTESObjectMISCEntry* next;
};

// BSTScatterTableKernel for keys BGSMod::Attachment::Mod* and values TESObjectMISC*: the counts of a hash table.
struct BGSMod_Attachment_ModTESObjectMISCEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSMod_Attachment_ModTESObjectMISCEntry* FUN_1402f66d0(BGSMod_Attachment_ModTESObjectMISCEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSMod_Attachment_ModTESObjectMISCEntry* BGSMod_Attachment_ModTESObjectMISCEntryKernel::FUN_1402f66d0(BGSMod_Attachment_ModTESObjectMISCEntry* entries)
{
    BGSMod_Attachment_ModTESObjectMISCEntry* entry = nullptr;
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
}   // namespace f4m_1402f66d0

// @f4 0x1402f6750
namespace f4m_1402f6750 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_CATEGORY_TYPE kModObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(1);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    static_cast<OBJECT_TYPE>(110), kModObjectCategory> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const ModObjectFactory*)
{
    return kModObjectCategory;
}
}   // namespace f4m_1402f6750

// @f4 0x1402f6760
namespace f4m_1402f6760 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402f6760(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402f6760

// @f4 0x1402f6770
namespace f4m_1402f6770 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
namespace BGSMod { namespace Attachment { class Mod; } }

const OBJECT_TYPE kModObjectType = static_cast<OBJECT_TYPE>(110);
typedef ConcreteObjectFormFactory<
    BGSMod::Attachment::Mod, static_cast<ENUM_FORM_ID>(0x90),
    kModObjectType, static_cast<OBJECT_CATEGORY_TYPE>(1)> ModObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const ModObjectFactory*)
{
    return kModObjectType;
}
}   // namespace f4m_1402f6770

// @f4 0x1402f6780
namespace f4m_1402f6780 {
struct Object;

struct Object
{
    uint8_t pad0[0xb0];
    unsigned char mb0; // +0xb0
};

void FUN_1402f6810(void*);

void FUN_1402f6780(Object* apArg1)
{
    FUN_1402f6810(&apArg1->mb0);
}
}   // namespace f4m_1402f6780

// @f4 0x1402f6790
namespace f4m_1402f6790 {
extern "C" void* FUN_140569070(int mode, uint16_t value);

struct Cls_1402f6790 {
    uint16_t* data;
    uint32_t unk08;
};

extern "C" bool FUN_1402f6790(Cls_1402f6790* self, void* target)
{
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = 0;
    if (self->unk08 > i) {
        do {
            uint16_t value = self->data[i];
            if (FUN_140569070(2, value) == target) {
                idx = i;
                i = self->unk08;
            }
            ++i;
        } while (i < self->unk08);
    }
    return idx != 0xFFFFFFFF;
}
}   // namespace f4m_1402f6790

// @f4 0x1402f6810
namespace f4m_1402f6810 {
struct TESForm;
TESForm* FUN_140569070(uint32_t type, uint16_t id);

struct FormIDList {
    bool FUN_1402f6810(TESForm* form);

    uint16_t* ids;
    uint32_t count;
};

// Whether the form is one of the listed type-4 forms.
bool FormIDList::FUN_1402f6810(TESForm* form) {
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count; ++i) {
        if (FUN_140569070(4, ids[i]) == form) {
            index = i;
            i = count;
        }
    }
    return index != 0xffffffff;
}
}   // namespace f4m_1402f6810

// @f4 0x1402f6890
namespace f4m_1402f6890 {
void FUN_141b10830(uint32_t& hash, void* key, uint32_t seed);

uint32_t FUN_1402f6890(void* object, void* const& key)
{
    uint32_t hash;
    FUN_141b10830(hash, key, 0);
    return hash;
}
}   // namespace f4m_1402f6890

// @f4 0x1402f69b0
namespace f4m_1402f69b0 {
extern "C" void* __cdecl __RTDynamicCast(void*, long, void*, void*, int);

class TESFile;

class TESForm {
public:
	virtual ~TESForm();
	TESFile* GetFile(int aiIndex);
	static void AddCompileIndex(unsigned int& arFormID, TESFile* apFile);
	static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BGSKeyword : public TESForm {
public:
	enum KeywordType {
		KT_NONE = 0,
		KT_COMPONENT_TECH_LEVEL = 1,
		KT_ATTACH_POINT = 2
	};
	static unsigned short GetIndexForTypedKeyword(const BGSKeyword* apKeyword, KeywordType aeType);
};

namespace BSStreamer {
class ScrapStreamer {
public:
	void* unk00;
	void* unk08;
	const char* pCurrent;
	void* unk18;

	template <class T>
	T Read()
	{
		T kValue;
		char* pDest = (char*)&kValue;
		for (unsigned int i = 0; i < sizeof(T); ++i)
			pDest[i] = *pCurrent++;
		return kValue;
	}
};
}

template <int TYPE>
class BGSTypedKeywordValue {
public:
	unsigned short KeywordIndex;

	void FUN_1402f69b0(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner);
};

// src: PC_PDB_2019 0x1402f69b0
template <>
void BGSTypedKeywordValue<2>::FUN_1402f69b0(BSStreamer::ScrapStreamer& arStream, TESForm* apOwner)
{
	unsigned int uiid = arStream.Read<unsigned int>();
	BGSKeyword* pKeyword;
	if (uiid && apOwner) {
		TESForm::AddCompileIndex(uiid, apOwner->GetFile(-1));
		pKeyword = (BGSKeyword*)__RTDynamicCast(TESForm::GetFormByNumericID(uiid), 0, (void*)&typeid(TESForm), (void*)&typeid(BGSKeyword), 0);
	} else {
		// not resolved here: keep the raw id (null when no id was saved)
		pKeyword = (BGSKeyword*)(uintptr_t)uiid;
	}
	if (pKeyword)
		KeywordIndex = BGSKeyword::GetIndexForTypedKeyword(pKeyword, BGSKeyword::KT_ATTACH_POINT);
}
}   // namespace f4m_1402f69b0

// @f4 0x1402f6a70
namespace f4m_1402f6a70 {
uint64_t FUN_1401317f0(uint64_t, uint64_t, uint32_t);
uint64_t FUN_140048f80(uint64_t, uint32_t, uint64_t);

uint64_t FUN_1402f6a70(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    outputValue1 = 0;
    FUN_1401317f0(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 4);
    const uint32_t value3 = outputValue1;
    const uint64_t callResult2 = FUN_140048f80(arg1, value3, arg3);
    return callResult2;
}
}   // namespace f4m_1402f6a70

// @f4 0x1402f6ac0
namespace f4m_1402f6ac0 {
class TESForm {
public:
    virtual void Unknown();
};

class BGSKeyword : public TESForm {
public:
    virtual void Unknown();
};

// The keyword slot table a form id is resolved through.
struct KeywordSlotArray {
    void** slots;
    uint32_t count;
};

void* FUN_140153690(KeywordSlotArray* array, int32_t index);
void FUN_1401549f0(uint32_t* id, void* entry);
void* FUN_140152c90(uint32_t formID);
uint16_t FUN_140568ff0(void* keyword, uint32_t mode);

// Resolves a form id to its keyword and stores the keyword's index in the slot array.  src: reasoned name
void LoadKeywordSlot(uint16_t* out, uint32_t formID, KeywordSlotArray* array)
{
    TESForm* form = (TESForm*)(uintptr_t)formID;      // the id is carried in the reference until it resolves
    uint32_t id = (uint32_t)(uintptr_t)form;
    if (id && array) {
        FUN_1401549f0(&id, FUN_140153690(array, -1));
        form = dynamic_cast<BGSKeyword*>((TESForm*)FUN_140152c90(id));
    }
    if (form)
        *out = FUN_140568ff0(form, 4);
}
}   // namespace f4m_1402f6ac0

// @f4 0x1402f6b40
namespace f4m_1402f6b40 {
extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cdf48[];
__int64 FUN_140152c90(int);
__int64 FUN_140153690(__int64, int);
void FUN_1401549f0(__int64, __int64);
__int64 FUN_140568ff0(__int64, int);
__int64 FUN_142936c62(__int64, int, __int64, __int64, int);

__int64 FUN_1402f6b40(__int64 a0, int a1, __int64 a2)
{
    __int64 v1002;
    __int64 v1003;
    int v_lh1;
    unsigned int v1004;
    __int64 v1005;
    __int64 v1010;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1034;
    __int64 v1039;
    __int64 v1048;
    __int64 v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1064;
    __int64 v1065;
    v1002 = (unsigned int)((unsigned int)(a1));
    v1003 = (__int64)((__int64)(a0));
    v_lh1 = (int)((unsigned int)(v1002));
    if ((unsigned int)(a1) != (unsigned int)0) {
        if ((__int64)(a2) != (__int64)0) {
            v1004 = (unsigned int)((int)(-1));
            v1005 = (__int64)((__int64)(a2));
            v1010 = (__int64)FUN_140153690((__int64)(v1005), (int)((int)(v1004)));
            v1019 = (__int64)((__int64)&v_lh1);
            v1020 = (__int64)(v1010);
            FUN_1401549f0((__int64)(v1019), (__int64)(v1020));
            v1034 = (unsigned int)(v_lh1);
            v1039 = (__int64)FUN_140152c90((int)((int)(v1034)));
            v1048 = (__int64)((__int64)DAT_1436cdf48);
            v1049 = (__int64)((__int64)DAT_1436cb140);
            v1050 = (unsigned int)((unsigned int)0);
            v1051 = (__int64)(v1039);
            v1002 = (__int64)FUN_142936c62((__int64)(v1051), (int)((int)(v1050)), (__int64)(v1049), (__int64)(v1048), (int)((int)0));
        }
    }
    if (v1002 != (__int64)0) {
        v1064 = (unsigned int)((int)5);
        v1065 = (__int64)(v1002);
        v1002 = (__int64)FUN_140568ff0((__int64)(v1065), (int)((int)(v1064)));
        *(unsigned short*)((char*)(v1003)) = (unsigned short)((unsigned short)(v1002));
    }
    return (__int64)(v1002);
}
}   // namespace f4m_1402f6b40

// @f4 0x1402f6f00
namespace f4m_1402f6f00 {
// Does nothing (an empty override or callback).
void FUN_1402f6f00()
{
}
}   // namespace f4m_1402f6f00

// @f4 0x1402f6f10
namespace f4m_1402f6f10 {
void FUN_1402f6f10()
{
}
}   // namespace f4m_1402f6f10

// @f4 0x1402f6f20
namespace f4m_1402f6f20 {
void* FUN_1402f6f20(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f20

// @f4 0x1402f6f30
namespace f4m_1402f6f30 {
void* FUN_1402f6f30(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f30

// @f4 0x1402f6f40
namespace f4m_1402f6f40 {
void* FUN_1402f6f40(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f40

// @f4 0x1402f6f50
namespace f4m_1402f6f50 {
void* FUN_1402f6f50(void* value)
{
    return value;
}
}   // namespace f4m_1402f6f50

// @f4 0x1402f6f60
namespace f4m_1402f6f60 {
struct Record_1402f6f60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned __int64 unk68;
    unsigned __int64 unk70;
    unsigned __int64 unk78;
    unsigned __int64 unk80;
    unsigned __int64 unk88;
    unsigned __int64 unk90;
    unsigned __int64 unk98;
    unsigned __int64 unka0;
    unsigned __int64 unka8;
    unsigned __int64 unkb0;
    unsigned __int64 unkb8;
    unsigned int unkc0;
    unsigned char value;
};

unsigned char FUN_1402f6f60(const Record_1402f6f60* record)
{
    return record->value;
}
}   // namespace f4m_1402f6f60

// @f4 0x1402f6f70
namespace f4m_1402f6f70 {
// An object with a byte flag at offset 0xC3.
struct Object1402f6f70 {
    uint8_t unk000[0xC3];
    bool unkC3;

    bool FUN_1402f6f70();
};

// Returns the byte flag at 0xC3.
bool Object1402f6f70::FUN_1402f6f70()
{
    return unkC3;
}
}   // namespace f4m_1402f6f70

// @f4 0x1402f6f80
namespace f4m_1402f6f80 {
struct Obj {
    char m_pad_0x0[0x330];
    void* m_value;
};

void* FUN_1402f6f80(Obj* self) { return self->m_value; }
}   // namespace f4m_1402f6f80

// @f4 0x1402f6f90
namespace f4m_1402f6f90 {
struct Obj { char m_pad[1]; };
Obj* FUN_1402f6f90(Obj* self) { return (Obj*)((char*)self + 0x338); }
}   // namespace f4m_1402f6f90

// @f4 0x1402f6fa0
namespace f4m_1402f6fa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void* FUN_1402f6fa0(UnkObject* self) {
    return self->unk48;
}
}   // namespace f4m_1402f6fa0

// @f4 0x1402f6fb0
namespace f4m_1402f6fb0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402f6fb0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402f6fb0

// @f4 0x1402f6fc0
namespace f4m_1402f6fc0 {
struct Record_1402f6fc0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1402f6fc0(const Record_1402f6fc0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402f6fc0

// @f4 0x1402f6fd0
namespace f4m_1402f6fd0 {
// src: reasoned name

extern unsigned char DAT_1436e2198[];

void* FUN_1402f6fd0()
{
    return DAT_1436e2198;
}
}   // namespace f4m_1402f6fd0

// @f4 0x1402f6fe0
namespace f4m_1402f6fe0 {
// src: reasoned name

extern unsigned char DAT_1436e219c[];

void* FUN_1402f6fe0()
{
    return DAT_1436e219c;
}
}   // namespace f4m_1402f6fe0

// @f4 0x1402f6ff0
namespace f4m_1402f6ff0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402f6ff0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402f6ff0
