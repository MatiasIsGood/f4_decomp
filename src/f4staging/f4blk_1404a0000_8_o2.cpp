// src/f4staging/f4blk_1404a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>

// @f4 0x1404a8020
namespace f4m_1404a8020 {
class MemoryManager;
class BGSCollisionLayer;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, int* state);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCollisionLayer* FUN_1404a6c00(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCollisionLayer* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCollisionLayer* ConcreteFormFactory<BGSCollisionLayer, static_cast<ENUM_FORM_ID>(136)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x68;
    void* storage = FUN_141b0efd0(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return FUN_1404a6c00(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404a8020

// @f4 0x1404a8070
namespace f4m_1404a8070 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1404a8070(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1404a8070

// @f4 0x1404a80f0
namespace f4m_1404a80f0 {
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

    TableEntry* FUN_1404a80f0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1404a80f0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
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
}   // namespace f4m_1404a80f0

// @f4 0x1404a8150
namespace f4m_1404a8150 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_1404a8150
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_1404a8150* next;
};

struct HashMap_1404a8150
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_1404a8150* sentinel;
    uint64_t unk18;
    HashMapEntry_1404a8150* entries;
};

bool FUN_1404a8150(const HashMap_1404a8150* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_1404a8150* found = 0;
    if (a_map->entries) {
        const HashMapEntry_1404a8150* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_1404a8150

// @f4 0x1404a81e0
namespace f4m_1404a81e0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCollisionLayerFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x88);
}
}   // namespace f4m_1404a81e0

// @f4 0x1404a81f0
namespace f4m_1404a81f0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a81f0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a81f0

// @f4 0x1404a8200
namespace f4m_1404a8200 {
// BSTScatterTableEntry<uint, BGSCollisionLayer*>: one slot of the hash table.
struct UintBGSCollisionLayerEntry {
    uint32_t key;
    void* value;
    UintBGSCollisionLayerEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCollisionLayer*: the counts of a hash table.
struct UintBGSCollisionLayerEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCollisionLayerEntry* FUN_1404a8200(UintBGSCollisionLayerEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCollisionLayerEntry* UintBGSCollisionLayerEntryKernel::FUN_1404a8200(UintBGSCollisionLayerEntry* entries)
{
    UintBGSCollisionLayerEntry* entry = nullptr;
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
}   // namespace f4m_1404a8200

// @f4 0x1404a8260
namespace f4m_1404a8260 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCollisionLayer factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCollisionLayerFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404a8260

// @f4 0x1404a8270
namespace f4m_1404a8270 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a8270(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a8270

// @f4 0x1404a8280
namespace f4m_1404a8280 {
class CollisionLayerFormFactory
{
public:
    unsigned int FUN_1404a8280() const;
};

// The factory's registered object type for BGSCollisionLayer.
unsigned int CollisionLayerFormFactory::FUN_1404a8280() const
{
    return 99;
}
}   // namespace f4m_1404a8280

// @f4 0x1404a8290
namespace f4m_1404a8290 {
extern "C" uint64_t FUN_1404a8290(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404a8290

// @f4 0x1404a82b0
namespace f4m_1404a82b0 {
extern "C" uint64_t FUN_1404a82b0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1404a82b0

// @f4 0x1404a82d0
namespace f4m_1404a82d0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1404a82d0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1404a82d0

// @f4 0x1404a82e0
namespace f4m_1404a82e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray1404a82e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_1404a82e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray1404a82e0::FUN_1404a82e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_1404a82e0

// @f4 0x1404a8340
namespace f4m_1404a8340 {
void FUN_1404a8340()
{
}
}   // namespace f4m_1404a8340

// @f4 0x1404a8350
namespace f4m_1404a8350 {
// Returns the object itself.
void* FUN_1404a8350(void* self) { return self; }
}   // namespace f4m_1404a8350

// @f4 0x1404a8360
namespace f4m_1404a8360 {
// Returns the object itself.
void* FUN_1404a8360(void* self) { return self; }
}   // namespace f4m_1404a8360

// @f4 0x1404a8370
namespace f4m_1404a8370 {
// src: reasoned name

extern unsigned char DAT_1436ebae8[];

void* FUN_1404a8370()
{
    return DAT_1436ebae8;
}
}   // namespace f4m_1404a8370

// @f4 0x1404a8380
namespace f4m_1404a8380 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404a8380(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404a8380

// @f4 0x1404a8390
namespace f4m_1404a8390 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_1404a8390(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1404a8390

// @f4 0x1404a83a0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1404a83a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1404a84c0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_1404a83a0(unsigned char* table)
{
    typedef ScatterGrowSlot<uint32_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, slot->key, 0);
                FUN_1404a84c0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1404a83a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1404a84c0
namespace f4m_1404a84c0 {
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

extern ScatterEntry* FUN_1404a8200(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1404a84c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1404a8200(table, entries);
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
}   // namespace f4m_1404a84c0

// @f4 0x1404a8610
namespace f4m_1404a8610 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1404a8610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1404a7600(HashMap_1404a8610* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1404a83a0(HashMap_1404a8610* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1404a8610(HashMap_1404a8610* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1404a7600(map, map->entries, hash, key, value, &existed))
    {
        FUN_1404a83a0(map);
    }
}
}   // namespace f4m_1404a8610

// @f4 0x1404a86a0
namespace f4m_1404a86a0 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1404a86a0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1404a86a0(PointerArray_1404a86a0* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1404a86a0

// @f4 0x1404a87b0
namespace f4m_1404a87b0 {
struct Member28
{
	char data[0x8];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x12];
	unsigned char u1a;
	char pad1b[0x5];
	void** pVtable20;
	Member28 k28;
	unsigned int u30;
	char pad34[0x4];
	Member38 k38;
	unsigned int u40;
};
void FUN_140151e30(Object* apThis);
extern void* DAT_142c4c1b8[];
void FUN_1401b2cf0(void* apThis);
extern void* DAT_142c8c068[];
extern void* DAT_142c8c2c8[];
void FUN_14072aa00(void* apThis);

Object* FUN_1404a87b0(Object* apThis)
{
	FUN_140151e30(apThis);
	apThis->pVtable20 = DAT_142c4c1b8;
	FUN_1401b2cf0(&apThis->k28);
	apThis->pVtable = DAT_142c8c068;
	apThis->pVtable20 = DAT_142c8c2c8;
	FUN_14072aa00(&apThis->k38);
	apThis->u30 = 0;
	apThis->u40 = 0;
	apThis->u1a = 0x89;
	return apThis;
}
}   // namespace f4m_1404a87b0

// @f4 0x1404a8810
namespace f4m_1404a8810 {
// src: REASONED initializes the selected object fields to their observed default values.
void InitializeFields30And40(uint8_t* fields) {
    *reinterpret_cast<uint32_t*>(fields + 48) = 0;
    *reinterpret_cast<uint32_t*>(fields + 64) = 0;
}
}   // namespace f4m_1404a8810

// @f4 0x1404a8820
namespace f4m_1404a8820 {
struct Object;

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x30];
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
	unsigned int u40;
};

void FUN_14072aec0(void*);

void FUN_1404a8820(Object* apThis)
{
	apThis->u30 = 0;
	apThis->u40 = 0;
	FUN_14072aec0(&apThis->k38);
}
}   // namespace f4m_1404a8820

// @f4 0x1404a8840
namespace f4m_1404a8840 {
extern "C" void FUN_14072aae0(void* self, void* arg);
extern "C" void FUN_140153d70(void* self, uint8_t flag);

extern "C" void FUN_1404a8840(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint32_t flags = *reinterpret_cast<uint32_t*>(p + 0x10);
    uint8_t bit = static_cast<uint8_t>(flags >> 3);
    if ((bit & 1) != 0) {
        return;
    }
    FUN_14072aae0(p + 0x38, self);
    FUN_140153d70(self, 1);
}
}   // namespace f4m_1404a8840

// @f4 0x1404a8880
namespace f4m_1404a8880 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_DATA = 0x41544144,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_MODL = 0x4C444F4D,
    CHUNK_MODT = 0x54444F4D,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_DNAM = 0x4D414E44,
    CHUNK_FULL = 0x4C4C5546,
    CHUNK_CNAM = 0x4D414E43,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_CTDA = 0x41445443,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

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

class TESModel
{
public:
    virtual ~TESModel();
    void FUN_1401600f0(TESFile* file);                            // loads MODL/MODT

    uint8_t pad08[0x30 - 0x08];
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)

    const char* m_data;
};

class TESTexture
{
public:
    virtual ~TESTexture();
    void FUN_140169570(TESFile* file);                            // loads a texture path

    BSFixedString m_textureName;    // 08
};

class TESFullName
{
public:
    virtual ~TESFullName();
    virtual void fn01();
    virtual void fn02();
    virtual void fn03();
    virtual void fn04();
    virtual void fn05();
    virtual void fn06();
    virtual void fn07();
    virtual const char* GetFullName();                           // slot 8
    void FUN_140159870(TESFile* file);                            // loads FULL

    uint8_t pad08[0x10 - 0x08];
};


// src: symbol map (TESCondition::Load)
class TESCondition
{
public:
    void Load(TESFile* file);

    void* m_head;       // 00
};

// src: RTTI (BGSColorForm)
class BGSColorForm : public TESForm, public TESFullName
{
public:
    virtual bool Load(TESFile* file);

    uint32_t m_color;               // 30 CNAM
    TESCondition m_conditions;      // 38 CTDA
    uint32_t m_flags;               // 40 FNAM
};

// src: symbol map (BGSColorForm::Load)
bool BGSColorForm::Load(TESFile* file)
{
    if (file->FUN_1401312a0() != 0x89)
        return false;
    FUN_140154520(file);
    FUN_140153d70(false);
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
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_FULL:
            static_cast<TESFullName*>(this)->FUN_140159870(file);
            break;
        case CHUNK_CNAM:
            file->FUN_1401317f0(&m_color, sizeof(m_color));
            break;
        case CHUNK_FNAM:
            file->FUN_1401317f0(&m_flags, sizeof(m_flags));
            break;
        case CHUNK_CTDA:
            m_conditions.Load(file);
            break;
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
    return true;
}
}   // namespace f4m_1404a8880

// @f4 0x1404a8ac0
namespace f4m_1404a8ac0 {
class TESForm;
class BGSColorForm;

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
ConcreteFormFactory<BGSColorForm, 137>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(137, this);
}
}   // namespace f4m_1404a8ac0

// @f4 0x1404a8b30
namespace f4m_1404a8b30 {
class TESForm;
class BGSColorForm;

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
ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory()
{
    FUN_140151c30(137);
    FUN_140151af0(this);
}
}   // namespace f4m_1404a8b30

// @f4 0x1404a8b90
namespace f4m_1404a8b90 {
struct Member28
{
	char data[0x10];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	void** pVtable20;
	Member28 k28;
	Member38 k38;
};
void FUN_14072aa20(void* apThis);
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140152030(Object* apThis);

void FUN_1404a8b90(Object* apThis)
{
	FUN_14072aa20(&apThis->k38);
	FUN_141b427e0(&apThis->k28);
	apThis->pVtable20 = DAT_142c4bf38;
	FUN_140152030(apThis);
}
}   // namespace f4m_1404a8b90

// @f4 0x1404a8bd0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a8bd0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSColorForm;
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

ConcreteFormFactory<BGSColorForm, 137>* FUN_1404a8bd0(ConcreteFormFactory<BGSColorForm, 137>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a8bd0
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a8c40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a8c40 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140151c30(uint8_t formType);
extern void FUN_140151af0(void* factory);

class BGSColorForm;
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

ConcreteFormFactory<BGSColorForm, 137>* FUN_1404a8c40(ConcreteFormFactory<BGSColorForm, 137>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSColorForm, 137>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a8c40
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a8cb0
namespace f4m_1404a8cb0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x10];
};

struct Member38
{
	char data[0x8];
};

struct Object
{
	char pad00[0x20];
	void** pVtable20;
	Member28 k28;
	Member38 k38;
};
void FUN_14072aa20(void* apThis);
void FUN_141b427e0(void* apThis);
extern void* DAT_142c4bf38[];
void FUN_140152030(Object* apThis);

Object* FUN_1404a8cb0(Object* apThis, unsigned int auiFlags)
{
	FUN_14072aa20(&apThis->k38);
	FUN_141b427e0(&apThis->k28);
	apThis->pVtable20 = DAT_142c4bf38;
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1404a8cb0

// @f4 0x1404a8d30
namespace f4m_1404a8d30 {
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
    unsigned formFlags, formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
struct BGSLocalizedString;
extern void FUN_1401b2cf0(BGSLocalizedString*) throw();
struct BGSLocalizedString {
    const char* text;
    BGSLocalizedString() { FUN_1401b2cf0(this); }
};
class TESFullName {
public:
    virtual ~TESFullName();
    BGSLocalizedString strFullName;
};
struct TESCondition;
extern void FUN_14072aa00(TESCondition*) throw();
struct TESConditionItem;
struct TESCondition {
    TESConditionItem* pHead;
    TESCondition() { FUN_14072aa00(this); }
};
class BGSColorForm : public TESForm, public TESFullName {
    union {
        unsigned uiColor;
        float fRemappingIndex;
    };
    TESCondition Conditions;
    unsigned uiFlags;
public:
    BGSColorForm() {
        uiColor = 0;
        uiFlags = 0;
        formType = 137;
    }
    virtual ~BGSColorForm();
};
class IFormFactory {
public:
    virtual TESForm* Create() = 0;
};
template<class T, int FormID> class ConcreteFormFactory : public IFormFactory {
    const char* pName;
public:
    virtual TESForm* Create();
};
template<>
// src: PC_PDB_2019 0x1404a8d30
TESForm* ConcreteFormFactory<BGSColorForm, 137>::Create()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* storage = FUN_141b0efd0(&DAT_1438cc980, sizeof(BGSColorForm), 0, false);
    return new (storage) BGSColorForm;
}
}   // namespace f4m_1404a8d30

// @f4 0x1404a8dd0
namespace f4m_1404a8dd0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSColorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSColorFormFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x89);
}
}   // namespace f4m_1404a8dd0

// @f4 0x1404a8de0
namespace f4m_1404a8de0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a8de0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a8de0

// @f4 0x1404a8df0
namespace f4m_1404a8df0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSColorForm factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSColorFormFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x4);
}
}   // namespace f4m_1404a8df0

// @f4 0x1404a8e00
namespace f4m_1404a8e00 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_1404a8e00(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a8e00

// @f4 0x1404a8e10
namespace f4m_1404a8e10 {
struct Obj_1404a8e10
{
    int FUN_1404a8e10();
};

int Obj_1404a8e10::FUN_1404a8e10()
{
    return 0x65;
}
}   // namespace f4m_1404a8e10

// @f4 0x1404a8e20
namespace f4m_1404a8e20 {
struct Object;
struct Owner;
Owner* FUN_1404a92a0(Object* object);
void FUN_1404a9b60(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404a8e20(Object* object)
{
    FUN_1404a9b60(FUN_1404a92a0(object), object);
}
}   // namespace f4m_1404a8e20

// @f4 0x1404a8e50
namespace f4m_1404a8e50 {
struct Object;
struct Owner;
Owner* FUN_1404a92a0(Object* object);
void FUN_1404a9d70(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void FUN_1404a8e50(Object* object)
{
    FUN_1404a9d70(FUN_1404a92a0(object), object);
}
}   // namespace f4m_1404a8e50

// @f4 0x1404a8e80
namespace f4m_1404a8e80 {
extern "C" void* DAT_142c8ebc8;
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_140154800(void* self, int a, uint8_t b);
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct BGSDefaultObjectManager_1404a8e80 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x5];
    uint8_t unk20[0xc50];
    uint8_t unkc70[0x18a];
};

extern "C" BGSDefaultObjectManager_1404a8e80* FUN_1404a8e80(BGSDefaultObjectManager_1404a8e80* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c8ebc8;
    self->unk1a = 0x6e;
    FUN_140154800(self, 0x31, 1);
    FUN_142936d38(self->unk20, 0, 0xc50);
    FUN_142936d38(self->unkc70, 0, 0x18a);
    return self;
}
}   // namespace f4m_1404a8e80

// @f4 0x1404a8ee0
namespace f4m_1404a8ee0 {
struct DispatchObject1404a8ee0 { const void* dispatch; };
extern const char DAT_142c8ebc8[];
void FUN_140152030(DispatchObject1404a8ee0* self);

void FUN_1404a8ee0(DispatchObject1404a8ee0* self)
{
    self->dispatch = DAT_142c8ebc8;
    FUN_140152030(self);
}
}   // namespace f4m_1404a8ee0

// @f4 0x1404a8f00
namespace f4m_1404a8f00 {
enum ChunkID
{
    CHUNK_DNAM = 0x4D414E44,
};

class ScrapHeap
{
public:
    void* FUN_141b13f70(size_t size, size_t alignment);          // Allocate
    void FUN_141b14580(void* memory);                             // Deallocate
};

class MemoryManager
{
public:
    ScrapHeap* FUN_141b0e470();                                   // GetThreadScrapHeap
};

void FUN_141b0f450(MemoryManager* apInstance, uint32_t* apState);     // UpdateInitState: creates the singleton
extern MemoryManager DAT_1438cc980;                                   // the memory manager singleton
extern uint32_t DAT_1438cce00;                                        // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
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

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

// src: modding community (CommonLibF4 DEFAULT_OBJECT_DATA)
struct DEFAULT_OBJECT_DATA
{
    const char* name;           // 00
    uint8_t type;               // 08
    uint32_t uniqueID;          // 0c
    uint32_t doType;            // 10
    const char* newObjectName;  // 18
};

extern DEFAULT_OBJECT_DATA DAT_1436ebc50[];                       // the default object table (394 entries)

const uint32_t DEFAULT_OBJECT_COUNT = 0x18a;

// One DNAM entry as stored in the file.  src: reasoned name
struct DefaultObjectEntry
{
    uint32_t uniqueID;          // 00
    uint32_t formID;            // 04
};

template <class T>
class BSTSingletonImplicit
{
};

// src: PC_PDB_2019
class BGSDefaultObjectManager : public TESForm, public BSTSingletonImplicit<BGSDefaultObjectManager>
{
public:
    virtual bool Load(TESFile* apFile);

    TESForm* pObjectArray[DEFAULT_OBJECT_COUNT];        // 20
    bool pObjectInitArray[DEFAULT_OBJECT_COUNT];        // c70
};

// src: PC_PDB_2019 (BGSDefaultObjectManager::Load)
bool BGSDefaultObjectManager::Load(TESFile* apFile)
{
    if (apFile->FUN_1401312a0() != 0x6e)
        return false;
    FUN_140154520(apFile);
    FUN_140153d70(false);
    ChunkID chunk = apFile->FUN_1401316e0();
    while (chunk) {
        if (chunk == CHUNK_DNAM) {
            const uint32_t size = apFile->m_chunkSize;
            const uint32_t count = size / sizeof(DefaultObjectEntry);
            DefaultObjectEntry* pEntries = (DefaultObjectEntry*)GetMemoryManager().FUN_141b0e470()->FUN_141b13f70(size, 8);
            apFile->FUN_1401317f0(pEntries, size);
            for (uint32_t i = 0; i < count; ++i) {
                const uint32_t key = pEntries[i].uniqueID;
                uint32_t index = i;
                if (key) {
                    if (DAT_1436ebc50[index].uniqueID != key) {
                        index = DEFAULT_OBJECT_COUNT;
            const DEFAULT_OBJECT_DATA* pData = DAT_1436ebc50;
                        uint32_t j = 0;
                        do {
                            if (index != DEFAULT_OBJECT_COUNT)
                                break;
                            if (pData->uniqueID == key)
                                index = j;
                            ++j;
                            ++pData;
                        } while (j < DEFAULT_OBJECT_COUNT);
                    }
                    if (index != DEFAULT_OBJECT_COUNT) {
                        TESForm::AddCompileIndex(pEntries[i].formID, apFile);
                        pObjectArray[index] = (TESForm*)(uintptr_t)pEntries[i].formID;
                        pObjectInitArray[index] = false;
                    }
                }
            }
            GetMemoryManager().FUN_141b0e470()->FUN_141b14580(pEntries);
        }
        if (!apFile->NextChunk())
            break;
        chunk = apFile->FUN_1401316e0();
    }
    FUN_140153d70(false);
    return true;
}
}   // namespace f4m_1404a8f00
