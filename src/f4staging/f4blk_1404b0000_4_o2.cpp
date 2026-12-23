// src/f4staging/f4blk_1404b0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x1404b4050
namespace f4m_1404b4050 {
class MemoryManager;
class BGSMaterialType;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSMaterialType* FUN_1404b2e30(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSMaterialType* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSMaterialType* ConcreteFormFactory<BGSMaterialType, static_cast<ENUM_FORM_ID>(102)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x80;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return FUN_1404b2e30(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404b4050

// @f4 0x1404b40a0
namespace f4m_1404b40a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1404b40a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404b40a0

// @f4 0x1404b4100
namespace f4m_1404b4100 {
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

    TableEntry* FUN_1404b4100(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1404b4100(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1404b4100

// @f4 0x1404b4160
namespace f4m_1404b4160 {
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
bool FUN_1404b4160(HashTable* table, const uint32_t* key, uint64_t* out)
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
}   // namespace f4m_1404b4160

// @f4 0x1404b41f0
namespace f4m_1404b41f0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMaterialTypeFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x66);
}
}   // namespace f4m_1404b41f0

// @f4 0x1404b4200
namespace f4m_1404b4200 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b4200(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4200

// @f4 0x1404b4210
namespace f4m_1404b4210 {
// BSTScatterTableEntry<uint, BGSMaterialType*>: one slot of the hash table.
struct UintBGSMaterialTypeEntry {
    uint32_t key;
    void* value;
    UintBGSMaterialTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSMaterialType*: the counts of a hash table.
struct UintBGSMaterialTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSMaterialTypeEntry* FUN_1404b4210(UintBGSMaterialTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSMaterialTypeEntry* UintBGSMaterialTypeEntryKernel::FUN_1404b4210(UintBGSMaterialTypeEntry* entries)
{
    UintBGSMaterialTypeEntry* entry = nullptr;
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
}   // namespace f4m_1404b4210

// @f4 0x1404b4270
namespace f4m_1404b4270 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMaterialType factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMaterialTypeFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404b4270

// @f4 0x1404b4280
namespace f4m_1404b4280 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b4280(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4280

// @f4 0x1404b4290
namespace f4m_1404b4290 {
class BGSMaterialType;

template <class Form, unsigned FormType, unsigned ObjectType, unsigned ObjectCategory>
class ConcreteObjectFormFactory;

template <>
class ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6> {
public:
    virtual unsigned FUN_1404b4290() const;
};

unsigned ConcreteObjectFormFactory<BGSMaterialType, 102, 75, 6>::FUN_1404b4290() const
{
    return 75;
}
}   // namespace f4m_1404b4290

// @f4 0x1404b42a0
namespace f4m_1404b42a0 {
// 0x18-stride element.
struct Elem150 {
    uint64_t a;
    uint64_t b;
    uint64_t c;
};

// Table descriptor: capacity-1 mask source at +4.
struct Cap150 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04 capacity
};

void* FUN_1404b42a0(Cap150* p1, void* table, uint32_t key)
{
    Elem150* t = (Elem150*)table;
    return &t[(p1->f04 - 1) & key];
}
}   // namespace f4m_1404b42a0

// @f4 0x1404b42c0
namespace f4m_1404b42c0 {
extern "C" uint64_t FUN_1404b42c0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404b42c0

// @f4 0x1404b42e0
namespace f4m_1404b42e0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1404b42e0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404b42e0

// @f4 0x1404b42f0
namespace f4m_1404b42f0 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1404b42f0(ArrayObject* obj, void** data)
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
}   // namespace f4m_1404b42f0

// @f4 0x1404b4310
namespace f4m_1404b4310 {
void FUN_1404b4310()
{
}
}   // namespace f4m_1404b4310

// @f4 0x1404b4320
namespace f4m_1404b4320 {
struct Record_1404b4320
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    unsigned int unk70;
    unsigned int unk74;
    unsigned int unk78;
    unsigned int unk7c;
};
unsigned int FUN_1404b4320(const Record_1404b4320* record)
{
    return record->unk7c & 0x1u;
}
}   // namespace f4m_1404b4320

// @f4 0x1404b4330
namespace f4m_1404b4330 {
// Returns the object itself.
void* FUN_1404b4330(void* self) { return self; }
}   // namespace f4m_1404b4330

// @f4 0x1404b4340
namespace f4m_1404b4340 {
// Returns the object itself.
void* FUN_1404b4340(void* self) { return self; }
}   // namespace f4m_1404b4340

// @f4 0x1404b4350
namespace f4m_1404b4350 {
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
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint32_t unk68;
    uint8_t unk6C;
};

void* FUN_1404b4350(UnkObject* self) {
    return &self->unk6C;
}
}   // namespace f4m_1404b4350

// @f4 0x1404b4360
namespace f4m_1404b4360 {
// src: reasoned name

extern unsigned char DAT_1436ef378[];

void* FUN_1404b4360()
{
    return DAT_1436ef378;
}
}   // namespace f4m_1404b4360

// @f4 0x1404b4370
namespace f4m_1404b4370 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404b4370(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404b4370

// @f4 0x1404b4380
namespace f4m_1404b4380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404b4380(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404b4380

// @f4 0x1404b4390
namespace f4m_1404b4390 {
struct MemoryManager;
extern "C" void  FUN_141b0f450(MemoryManager* manager, uint32_t* state);
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern "C" void  FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
extern "C" void  FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

extern "C" MemoryManager DAT_1438cc980;
extern "C" uint32_t      DAT_1438cce00;

struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, 8-byte value> (24-byte entry)  // src: modding community
struct ScatterTableEntry {
    uint32_t           key;
    uint64_t           value;
    ScatterTableEntry* next;
};

struct BSTScatterTable;
extern "C" void FUN_1404b4570(
    BSTScatterTable*   table,
    ScatterTableEntry* entries,
    uint32_t           hash,
    ScatterTableEntry* sourceEntry);

struct BSTScatterTable {
    uint32_t                 tableFlags;
    uint32_t                 capacity;
    uint32_t                 freeCount;
    uint32_t                 lastFree;
    const ScatterTableEntry* sentinel;
    uint64_t                 allocatorTag;
    ScatterTableEntry*       entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_1404b4390();
};

void BSTScatterTable::FUN_1404b4390() {
    uint32_t           oldCapacity = capacity;
    ScatterTableEntry* oldEntries  = entries;
    uint32_t           newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterTableEntry* newEntries = static_cast<ScatterTableEntry*>(FUN_141b0efd0(
        MemoryManager::GetSingleton(),
        static_cast<size_t>(newCapacity) * sizeof(ScatterTableEntry),
        0,
        false));
    capacity  = newCapacity;
    freeCount = newCapacity;
    entries   = newEntries;
    lastFree  = newCapacity;

    if (newEntries) {
        ScatterTableEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterTableEntry* entry     = oldEntries;
        uint32_t           remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_1404b4570(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1404b4390

// @f4 0x1404b44a0
namespace f4m_1404b44a0 {
struct UnkMap_1404b44a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1404b44a0
{
    uint64_t unk00;
    UnkMap_1404b44a0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_1404b3730(UnkMap_1404b44a0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1404b44a0(UnkOwner_1404b44a0* a_this, const uint32_t* a_key)
{
    UnkMap_1404b44a0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_1404b3730(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1404b44a0

// @f4 0x1404b44f0
namespace f4m_1404b44f0 {
uintptr_t FUN_1404b3730(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1404b44f0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1404b3730(self, a, b, c, scratch);
}
}   // namespace f4m_1404b44f0

// @f4 0x1404b4510
namespace f4m_1404b4510 {
struct UnkMap_1404b4510
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_1404b3730(UnkMap_1404b4510* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1404b4510(UnkMap_1404b4510* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_1404b3730(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1404b4510

// @f4 0x1404b4570
namespace f4m_1404b4570 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1404b4210(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1404b4570(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1404b4210(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1404b4570

// @f4 0x1404b46c0
namespace f4m_1404b46c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404b46c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1404b3930(HashMap_1404b46c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1404b4390(HashMap_1404b46c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1404b46c0(HashMap_1404b46c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1404b3930(map, map->entries, hash, key, value, &existed))
    {
        FUN_1404b4390(map);
    }
}
}   // namespace f4m_1404b46c0

// @f4 0x1404b4780
namespace f4m_1404b4780 {
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_14015aed0(void* self);
extern "C" void FUN_140152130(void* self);
extern "C" void* DAT_142c90528;
extern "C" void* DAT_142c90788;

struct BGSMenuIcon_1404b4780 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    void* vtable20;
};

extern "C" BGSMenuIcon_1404b4780* FUN_1404b4780(BGSMenuIcon_1404b4780* self)
{
    FUN_140151e30(self);
    FUN_14015aed0(&self->vtable20);
    self->vtable = &DAT_142c90528;
    self->vtable20 = &DAT_142c90788;
    FUN_140152130(self);
    self->unk1a = 0x0A;
    return self;
}
}   // namespace f4m_1404b4780

// @f4 0x1404b47d0
namespace f4m_1404b47d0 {
struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
};
extern void* DAT_142c90528[];
extern void* DAT_142c90788[];
void FUN_140152220(Object* apThis);
void FUN_1401690c0(void* apThis);
void FUN_140152030(Object* apThis);

void FUN_1404b47d0(Object* apThis)
{
	apThis->pVtable = DAT_142c90528;
	apThis->pVtable20 = DAT_142c90788;
	FUN_140152220(apThis);
	FUN_1401690c0(&apThis->pVtable20);
	FUN_140152030(apThis);
}
}   // namespace f4m_1404b47d0

// @f4 0x1404b4820
namespace f4m_1404b4820 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_ICON = 0x4E4F4349,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_BNAM = 0x4D414E42,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_HNAM = 0x4D414E48,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk
    template <class T> bool GetChunkDataStructStream(T& data);

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

// src: PC_PDB_2019
class TESTexture
{
public:
    virtual ~TESTexture();
    static void LoadTextureChunk(TESTexture* texture, TESFile* file);

    const char* textureName;        // 08 (a BSFixedString)
};

// src: PC_PDB_2019
class TESIcon : public TESTexture
{
};

// src: PC_PDB_2019
class BGSMenuIcon : public TESForm, public TESIcon
{
public:
    virtual bool Load(TESFile* file);
};

// src: PC_PDB_2019 (BGSMenuIcon::Load)
bool BGSMenuIcon::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    if (file->FUN_1401312a0() != 0xa) {
        outer.Restore();
        return false;
    }
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_ICON:
            TESTexture::LoadTextureChunk(static_cast<TESIcon*>(this), file);
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_1404b4820

// @f4 0x1404b4a00
namespace f4m_1404b4a00 {
class TESForm;
class BGSMenuIcon;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMenuIcon, 10>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(10, this);
}
}   // namespace f4m_1404b4a00

// @f4 0x1404b4a70
namespace f4m_1404b4a70 {
class TESForm;
class BGSMenuIcon;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory()
{
    FUN_140151c30(10);
    FUN_140151af0(this);
}
}   // namespace f4m_1404b4a70

// @f4 0x1404b4ae0
namespace f4m_1404b4ae0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_140151c30(uint8_t formType);
void FUN_140151af0(void* factory);
void FUN_141b0f450(void* mgr, uint32_t* initFlag);
void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

class BGSMenuIcon {  // src: RTTI
};

template <typename FormT, int FormType>
class ConcreteFormFactory {  // src: RTTI
public:
    virtual ~ConcreteFormFactory() {
        FUN_140151c30(static_cast<uint8_t>(FormType));
        FUN_140151af0(this);
    }

    static void FreeMemory(void* ptr) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }
};

ConcreteFormFactory<BGSMenuIcon, 10>* FUN_1404b4ae0(
    ConcreteFormFactory<BGSMenuIcon, 10>* self,
    uint32_t flags) {  // src: RTTI
    self->ConcreteFormFactory<BGSMenuIcon, 10>::~ConcreteFormFactory();
    if (flags & 1) {
        ConcreteFormFactory<BGSMenuIcon, 10>::FreeMemory(self);
    }
    return self;
}
}   // namespace f4m_1404b4ae0

// @f4 0x1404b4b50
namespace f4m_1404b4b50 {
void FUN_140151c30(uint8_t formType);
extern const void* const DAT_142c907e8[];
void FUN_140151af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfBGSMenuIcon; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfBGSMenuIcon(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c907e8;
    FUN_140151c30(10);
    FUN_140151af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404b4b50

// @f4 0x1404b4bc0
namespace f4m_1404b4bc0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c90528[];
extern unsigned char DAT_142c90788[];
extern unsigned char DAT_1438cc980[];
void* FUN_140152030(void*);
void* FUN_140152220(Object*, int);
void* FUN_1401690c0(void*);
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_1404b4bc0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c90528;
    apArg1->m20 = DAT_142c90788;
    FUN_140152220(apArg1, apArg2);
    FUN_1401690c0(&apArg1->m20);
    FUN_140152030(apArg1);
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
}   // namespace f4m_1404b4bc0

// @f4 0x1404b4c50
namespace f4m_1404b4c50 {
extern "C" void FUN_141b0f450(void* self, void* src);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_14015aed0(void* self);
extern "C" void FUN_140152130(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;
extern "C" uint8_t DAT_142c90528;
extern "C" uint8_t DAT_142c90788;

struct Cls_1404b4c50 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

extern "C" Cls_1404b4c50* FUN_1404b4c50()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Cls_1404b4c50* obj = static_cast<Cls_1404b4c50*>(FUN_141b0efd0(&DAT_1438cc980, 0x30, 0, false));
    if (obj != nullptr) {
        FUN_140151e30(obj);
        FUN_14015aed0(reinterpret_cast<uint8_t*>(obj) + 0x20);
        *reinterpret_cast<void**>(obj) = &DAT_142c90528;
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x20) = &DAT_142c90788;
        FUN_140152130(obj);
        obj->unk1a = 0xa;
        return obj;
    }
    return nullptr;
}
}   // namespace f4m_1404b4c50

// @f4 0x1404b4ce0
namespace f4m_1404b4ce0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSMenuIconFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0xa);
}
}   // namespace f4m_1404b4ce0

// @f4 0x1404b4cf0
namespace f4m_1404b4cf0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b4cf0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4cf0

// @f4 0x1404b4d00
namespace f4m_1404b4d00 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSMenuIconFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x9);
}
}   // namespace f4m_1404b4d00

// @f4 0x1404b4d10
namespace f4m_1404b4d10 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404b4d10(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404b4d10

// @f4 0x1404b4d20
namespace f4m_1404b4d20 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: BGSMenuIcon factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetBGSMenuIconFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x25);
}
}   // namespace f4m_1404b4d20

// @f4 0x1404b4d30
namespace f4m_1404b4d30 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1404b4d30(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1404b4d30

// @f4 0x1404b4d50
namespace f4m_1404b4d50 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_1404b4d50(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1404b4d50

// @f4 0x1404b4db0
namespace f4m_1404b4db0 {
// FUN_1404b4db0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_1404b4db0;

class Checker_1404b4db0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_1404b4db0* a_item);  // 20
};

struct Callback_1404b4db0 {
    bool*              result;   // 00
    Checker_1404b4db0* checker;  // 08

    uint32_t FUN_1404b4db0(void* a_key, Item_1404b4db0* a_item);
};

uint32_t Callback_1404b4db0::FUN_1404b4db0(void* a_key, Item_1404b4db0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_1404b4db0

// @f4 0x1404b4df0
namespace f4m_1404b4df0 {
// src: PC_PDB_2019 0x1404b4df0
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_1401b2cf0(void* self);
extern "C" void FUN_14014fa00(void* self);
extern "C" void FUN_141b426a0(void* self);
extern uint8_t DAT_142c4c1b8[];
extern uint8_t DAT_142c90898[];
extern uint8_t DAT_142c90af8[];
extern uint8_t DAT_142c90b48[];
struct Msg {
    void* vtable;
    char pad[0x18]; void* p1;
    char pad2[0x24]; void* p2;
    char pad3[0x10]; void* p3;
    char pad4[0xc]; unsigned char b1;
    char pad5[1]; unsigned int flags;
    unsigned int displayTime;
    Msg();
};
Msg::Msg() {
    uint64_t* tail58 = (uint64_t*)((char*)this + 0x58);
    FUN_140151e30(this);
    *(void**)((char*)this + 0x20) = DAT_142c4c1b8;
    FUN_1401b2cf0((char*)this + 0x28);
    FUN_14014fa00((char*)this + 0x30);
    *(void**)this = DAT_142c90898;
    *(void**)((char*)this + 0x20) = DAT_142c90af8;
    *(void**)((char*)this + 0x30) = DAT_142c90b48;
    *tail58 = 0;
    *(uint64_t*)((char*)this + 0x60) = 0;
    FUN_141b426a0((char*)this + 0x68);
    FUN_1401b2cf0((char*)this + 0x70);
    *(uint64_t*)((char*)this + 0x48) = 0;
    *(unsigned int*)((char*)this + 0x78) = 0;
    *(uint64_t*)((char*)this + 0x50) = 0;
    *(unsigned char*)((char*)this + 0x1a) = 0x6c;
    *(unsigned int*)((char*)this + 0x7c) = 2;
}
}   // namespace f4m_1404b4df0

// @f4 0x1404b4e90
namespace f4m_1404b4e90 {
// BGSMessage (src: RTTI)
struct BGSMessage {
    const void* const* vtable;
    char unknown08[0x18];
    const void* const* vtableTESFullName;
    char member28[8];
    const void* const* vtableTESDescription;
    char unknown38[0x20];
    char member58[8];
    char unknown60[0x08];
    char member68[8];
    char member70[8];
};

// src: RTTI vtable ??_7BaseFormComponent@@6B@
extern const void* const DAT_142c4bf38[];
// src: RTTI vtable ??_7BGSMessage@@6B@
extern const void* const DAT_142c90898[];
// src: RTTI vtable ??_7BGSMessage@@6BTESFullName@@@
extern const void* const DAT_142c90af8[];
// src: RTTI vtable ??_7BGSMessage@@6BTESDescription@@@
extern const void* const DAT_142c90b48[];
void FUN_140152030(void* object);
void FUN_1404b5410(void* object);
void FUN_1404b6020(void* object);
void FUN_141b427e0(void* object);

// src: RTTI (destructor of BGSMessage; the scalar deleting destructor in vtable slot 0 calls it)
void BGSMessage_Destructor(BGSMessage* object)
{
    object->vtable = DAT_142c90898;
    object->vtableTESFullName = DAT_142c90af8;
    object->vtableTESDescription = DAT_142c90b48;
    FUN_1404b5410(object);
    FUN_141b427e0(object->member70);
    FUN_141b427e0(object->member68);
    FUN_1404b6020(object->member58);
    object->vtableTESDescription = DAT_142c4bf38;
    FUN_141b427e0(object->member28);
    object->vtableTESFullName = DAT_142c4bf38;
    FUN_140152030(object);
}
}   // namespace f4m_1404b4e90

// @f4 0x1404b4f10
namespace f4m_1404b4f10 {
// src: RTTI (BGSMessage). Loads a message record from the plugin file:
// reads every chunk, including the list of buttons with their conditions.

struct TESFile
{
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t unk2b2;
    uint32_t unk2b4;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct ScrapBuffer
{
    char* data;
};

class MessageFormPart
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13(); virtual void V14();
    virtual void V15(); virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23(); virtual void V24();
    virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34();
    virtual void V35(); virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40(); virtual void V41(); virtual void V42(); virtual void LoadBounds(TESFile* file); virtual void V44();
    virtual void LoadPattern(TESFile* file); virtual void V46(); virtual void V47(); virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53(); virtual void V54();
    virtual void V55(); virtual void V56(); virtual void V57(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void V60(); virtual void V61(); virtual void V62(); virtual void V63(); virtual void V64();
    virtual void V65(); virtual void V66(); virtual void V67(); virtual void* GetObjectTemplate();

    uint64_t unk08[3];
};

class MessageFullName
{
public:
    virtual void Unk00();
    uint64_t name;
};

class MessageDescription
{
public:
    virtual void Unk00();
    uint64_t unk08[2];
};

struct MessageButton
{
    uint64_t text;               // +0x00
    uint64_t conditions;         // +0x08
};

class BGSMessage : public MessageFormPart, public MessageFullName, public MessageDescription
{
public:
    bool FUN_1404b4f10(TESFile* file);

    uint64_t icon;               // +0x48  INAM
    uint64_t quest;              // +0x50  QNAM
    uint64_t unk58[2];
    uint64_t shortName;          // +0x68  SNAM
    uint64_t swfFile;            // +0x70  NNAM
    uint32_t flags;              // +0x78  DNAM
    uint32_t displayTime;        // +0x7c  TNAM
};

void    FUN_140154520(BGSMessage* form, TESFile* file);
void    FUN_140153d70(BGSMessage* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_14014fc20(MessageDescription* description, TESFile* file);
void    FUN_140154230(BGSMessage* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_1401b30b0(void* text, TESFile* file);
void    FUN_140159870(MessageFullName* fullName, TESFile* file);
void    FUN_14072aa30(uint64_t* conditions, TESFile* file);
void    FUN_141b427f0(uint64_t* text, const char* value);
void    FUN_141b0f450(void* heap, uint32_t* state);
void    FUN_1401b2cf0(void* text);
void    FUN_14072aa00(uint64_t* conditions);
void    FUN_1404b55b0(BGSMessage* form, MessageButton* button);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401544d0(BGSMessage* form, TESFile* file);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

bool BGSMessage::FUN_1404b4f10(TESFile* file)
{
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    MessageButton* button = 0;
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        {
            switch (chunk) {
            case 'DIDE':
                {
                    ContextSave context(0x62);
                    ScrapBuffer buffer;
                    FUN_141b0ecc0(&buffer, file->chunkSize, 8);
                    char* text = buffer.data;
                    FUN_1401317f0(file, text, file->chunkSize);
                    SetFormEditorID(text);
                    FUN_141b0ed40(&buffer);
                    context.Restore();
                }
                break;
            case 'DAMV':
                FUN_140154230(this, file);
                break;
            case 'CSED':
                FUN_14014fc20(static_cast<MessageDescription*>(this), file);
                break;
            case 'ADTC':
                if (button)
                    FUN_14072aa30(&button->conditions, file);
                break;
            case 'DNBO':
                LoadBounds(file);
                break;
            case 'LLUF':
                FUN_140159870(static_cast<MessageFullName*>(this), file);
                break;
            case 'MAND':
                FUN_1401317f0(file, &flags, 4);
                break;
            case 'MANI':
                {
                    uint32_t value = 0;
                    FUN_1401317f0(file, &value, 4);
                    icon = value;
                }
                break;
            case 'MANT':
                FUN_1401317f0(file, &displayTime, 4);
                break;
            case 'MANS':
                {
                    char text[0x104];
                    FUN_1401317f0(file, text, 0x104);
                    FUN_141b427f0(&shortName, text);
                }
                break;
            case 'MANQ':
                {
                    uint32_t value = 0;
                    FUN_1401317f0(file, &value, 4);
                    quest = value;
                }
                break;
            case 'MANN':
                FUN_1401b30b0(&swfFile, file);
                break;
            case 'NRTP':
                LoadPattern(file);
                break;
            case 'TXTI':
                {
                    ContextSave context(0x57);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    MessageButton* created = (MessageButton*)DAT_1438cc980.Allocate(0x10, 0, false);
                    if (created) {
                        FUN_1401b2cf0(&created->text);
                        FUN_14072aa00(&created->conditions);
                    } else {
                        created = 0;
                    }
                    button = created;
                    FUN_1401b30b0(button, file);
                    FUN_1404b55b0(this, button);
                    context.Restore();
                }
                break;
            case 'ETBO':
            case 'LMBO':
            case 'TLBO':
                {
                    void* objectTemplate = GetObjectTemplate();
                    if (objectTemplate)
                        FUN_140051400(objectTemplate, file);
                }
                break;
            case 'PCTS':
                FUN_1401544d0(this, file);
                break;
            }
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }
    return true;
}
}   // namespace f4m_1404b4f10
