// src/f4staging/f4blk_1402e0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1402e0050
namespace f4m_1402e0050 {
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

// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>>
struct BSFixedStringBGSSoundDescriptorFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402e0050(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSSoundDescriptorFormEntryAllocator::FUN_1402e0050(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBGSSoundDescriptorFormEntry), 0, false);
}
}   // namespace f4m_1402e0050

// @f4 0x1402e0110
namespace f4m_1402e0110 {
struct FixedString
{
    const char* entry;
};

struct Callback;
struct EventSource;
struct EventBinding
{
    FixedString name;
    Callback* callback;
    EventSource* source;
};

FixedString* FUN_141b41d70(FixedString* destination, const FixedString& source);

void FUN_1402e0110(EventBinding* binding, EventSource* source,
                   const FixedString& name, Callback* const& callback)
{
    if (binding)
    {
        FUN_141b41d70(&binding->name, name);
        binding->callback = callback;
        binding->source = source;
    }
}
}   // namespace f4m_1402e0110

// @f4 0x1402e0160
namespace f4m_1402e0160 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager*, int*);
extern void* FUN_141b0efd0(MemoryManager*, size_t, unsigned, bool);

class TESForm;
extern void FUN_140151e30(TESForm*) throw();

class __declspec(novtable) TESForm {
public:
    TESForm() { FUN_140151e30(this); }
    virtual ~TESForm();
    void* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};

class BSFixedString;
class BGSSoundDescriptorForm;
extern char DAT_1436e1180;

template<class Key, class Value>
class BSTHashMap {
    struct Entry;
    unsigned char policyData[12];
    unsigned capacity, free, good;
    const void* sentinel;
    struct Allocator {
        void* policy;
        Entry* entries;
        Allocator() : entries(0) {}
    } allocator;
public:
    BSTHashMap() : capacity(0), free(0), good(0), sentinel(&DAT_1436e1180) {}
};

class BGSSoundTagSet : public TESForm {
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm*> soundTags;
public:
    BGSSoundTagSet() { formType = 153; }
    virtual ~BGSSoundTagSet();
};

class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};

template<class Form, int FormID>
class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};

template<class Form, int FormID>
// src: PC_PDB_2019 0x1402e0160
TESForm* ConcreteFormFactory<Form, FormID>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(Form), 0, false);
    return new (storage) Form;
}

template TESForm* ConcreteFormFactory<BGSSoundTagSet, 153>::Create();
}   // namespace f4m_1402e0160

// @f4 0x1402e01e0
namespace f4m_1402e01e0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1402e01e0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1402e01e0

// @f4 0x1402e0270
namespace f4m_1402e0270 {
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

    TableEntry* FUN_1402e0270(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1402e0270(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_1402e0270

// @f4 0x1402e02d0
namespace f4m_1402e02d0 {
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

bool FUN_1402e02d0(HashTable *table, const void **key, uint64_t *out)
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
}   // namespace f4m_1402e02d0

// @f4 0x1402e0370
namespace f4m_1402e0370 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSSoundTagSetFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x99);
}
}   // namespace f4m_1402e0370

// @f4 0x1402e0380
namespace f4m_1402e0380 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e0380(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e0380

// @f4 0x1402e0390
namespace f4m_1402e0390 {
// BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*>: one slot of the hash table.
struct BSFixedStringBGSSoundDescriptorFormEntry {
    void* key;
    void* value;
    BSFixedStringBGSSoundDescriptorFormEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSSoundDescriptorForm*: the counts of a hash table.
struct BSFixedStringBGSSoundDescriptorFormEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSSoundDescriptorFormEntry* FUN_1402e0390(BSFixedStringBGSSoundDescriptorFormEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSSoundDescriptorFormEntry* BSFixedStringBGSSoundDescriptorFormEntryKernel::FUN_1402e0390(BSFixedStringBGSSoundDescriptorFormEntry* entries)
{
    BSFixedStringBGSSoundDescriptorFormEntry* entry = nullptr;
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
}   // namespace f4m_1402e0390

// @f4 0x1402e03f0
namespace f4m_1402e03f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSSoundTagSet factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSSoundTagSetFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x8);
}
}   // namespace f4m_1402e03f0

// @f4 0x1402e0400
namespace f4m_1402e0400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1402e0400(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1402e0400

// @f4 0x1402e0410
namespace f4m_1402e0410 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSSoundTagSet factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE FUN_1402e0410(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(122);
}
}   // namespace f4m_1402e0410

// @f4 0x1402e0420
namespace f4m_1402e0420 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_1402e0420(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_1402e0420

// @f4 0x1402e0440
namespace f4m_1402e0440 {
extern "C" uint64_t FUN_1402e0440(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402e0440

// @f4 0x1402e0460
namespace f4m_1402e0460 {
extern "C" uint64_t FUN_1402e0460(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1402e0460

// @f4 0x1402e0480
namespace f4m_1402e0480 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402e0480(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402e0480

// @f4 0x1402e0490
namespace f4m_1402e0490 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_1402e0490(ArrayObject* obj, void** data)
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
}   // namespace f4m_1402e0490

// @f4 0x1402e04b0
namespace f4m_1402e04b0 {
void FUN_1402e04b0()
{
}
}   // namespace f4m_1402e04b0

// @f4 0x1402e04c0
namespace f4m_1402e04c0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_1402e04c0 {
    uint8_t unknown0[8];
    int value;
};

// Reads the value through argument 1.
int FUN_1402e04c0(Owner_1402e04c0* p) { return p->value; }
}   // namespace f4m_1402e04c0

// @f4 0x1402e04d0
namespace f4m_1402e04d0 {
// Returns the pointer it is given, unchanged.
void* FUN_1402e04d0(void* object)
{
    return object;
}
}   // namespace f4m_1402e04d0

// @f4 0x1402e04e0
namespace f4m_1402e04e0 {
// Returns the pointer it is given, unchanged.
void* FUN_1402e04e0(void* object)
{
    return object;
}
}   // namespace f4m_1402e04e0

// @f4 0x1402e04f0
namespace f4m_1402e04f0 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402e04f0(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402e04f0

// @f4 0x1402e0500
namespace f4m_1402e0500 {
struct Record_1402e0500
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1402e0500(const Record_1402e0500* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402e0500

// @f4 0x1402e0510
namespace f4m_1402e0510 {
// src: reasoned name

extern unsigned char DAT_1436e1180[];

void* FUN_1402e0510()
{
    return DAT_1436e1180;
}
}   // namespace f4m_1402e0510

// @f4 0x1402e0520
namespace f4m_1402e0520 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402e0520(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402e0520

// @f4 0x1402e0530
namespace f4m_1402e0530 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1402e0530(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1402e0530

// @f4 0x1402e0540
namespace f4m_1402e0540 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct FormPairRehashMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag> FormPairScatterTable;

// src: reasoned
extern "C" void FUN_1402e0690(
    FormPairScatterTable* table,
    FormPairScatterTable::Entry* entries,
    uint32_t hash,
    FormPairScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, FormPairRehashMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_1402e0690(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_1402e0540

// @f4 0x1402e0690
namespace f4m_1402e0690 {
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

extern HashEntry* FUN_1402e0390(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1402e0690(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_1402e0390(table, entries);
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
}   // namespace f4m_1402e0690

// @f4 0x1402e07e0
namespace f4m_1402e07e0 {
struct HashMap_1402e07e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402df6f0(HashMap_1402e07e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402e0540(HashMap_1402e07e0* map);

void FUN_1402e07e0(HashMap_1402e07e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402df6f0(map, map->entries, keyHash, key, value, &result))
        FUN_1402e0540(map);
}
}   // namespace f4m_1402e07e0

// @f4 0x1402e0990
namespace f4m_1402e0990 {
extern "C" {
extern const unsigned char DAT_142c6e028[];
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
void FUN_140151e30(void* self);   // TESForm base constructor  // src: PDB 1.10.155
void FUN_1402e0a30(void* self);   // transform setup  // src: PDB 1.10.155
}

struct BGSTransformData
{
    NiPoint3 Position;
    NiPoint3 Rotation;
    float fScale;
    float MinZoom;
    float MaxZoom;
};

struct BGSTransform
{
    const unsigned char* vftable;
    unsigned char gap[0x12];
    unsigned char cFormType;
    unsigned char gap2[5];
    BGSTransformData Data;

    BGSTransform();
};

BGSTransform::BGSTransform()   // src: PDB 1.10.155
{
    FUN_140151e30(this);
    vftable = DAT_142c6e028;
    Data.Position.x = DAT_145c08da0;
    Data.Position.y = DAT_145c08da4;
    Data.Position.z = DAT_145c08da8;
    Data.Rotation.x = DAT_145c08da0;
    Data.Rotation.y = DAT_145c08da4;
    Data.Rotation.z = DAT_145c08da8;
    float* zoom = &Data.fScale;
    zoom[0] = 1.0f;
    zoom[1] = -1.0f;
    zoom[2] = 1.0f;
    FUN_1402e0a30(this);
    cFormType = 7;
}
}   // namespace f4m_1402e0990

// @f4 0x1402e0a30
namespace f4m_1402e0a30 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Values
{
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
    float unknown010;
    float unknown014;
    float unknown018;
    float unknown01c;
    float unknown020;
};

struct Container
{
    uint8_t unknown000[0x20];
    Values unknown020;
};

void FUN_1402e0a30(Container* object)
{
    Values* values = &object->unknown020;
    if (values == nullptr)
        return;

    float* fields = &values->unknown000;
    fields[0] = DAT_145c08da0;
    fields[1] = DAT_145c08da4;
    fields[2] = DAT_145c08da8;
    fields[3] = DAT_145c08da0;
    fields[4] = DAT_145c08da4;
    fields[5] = DAT_145c08da8;
    values->unknown018 = 1.0f;
    values->unknown01c = -1.0f;
    values->unknown020 = 1.0f;
}
}   // namespace f4m_1402e0a30

// @f4 0x1402e0db0
namespace f4m_1402e0db0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_1402e0db0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402e0db0

// @f4 0x1402e0e40
namespace f4m_1402e0e40 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1402e0e40(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402e0e40

// @f4 0x1402e0e60
namespace f4m_1402e0e60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1402e0e60(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1402e0e60

// @f4 0x1402e0ea0
namespace f4m_1402e0ea0 {
class TESForm;
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(7, this);
}
}   // namespace f4m_1402e0ea0

// @f4 0x1402e0f80
namespace f4m_1402e0f80 {
class TESForm;
class BGSTransform;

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
ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory()
{
    FUN_140151c30(7);
    FUN_140151af0(this);
}
}   // namespace f4m_1402e0f80

// @f4 0x1402e0ff0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1402e0ff0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSTransform;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        FUN_140151c30(FormType);
        FUN_140151af0(this);
    }
};
#endif

ConcreteFormFactory<BGSTransform, 7>* FUN_1402e0ff0(ConcreteFormFactory<BGSTransform, 7>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSTransform, 7>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1402e0ff0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")
