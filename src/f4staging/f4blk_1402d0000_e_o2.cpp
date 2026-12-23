// src/f4staging/f4blk_1402d0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x1402de000
namespace f4m_1402de000 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402de000(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402de000

// @f4 0x1402de010
namespace f4m_1402de010 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1402de010(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1402de010

// @f4 0x1402de020
namespace f4m_1402de020 {
struct DispatchView1402de020 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView1402de020* view, uint32_t index, uint32_t width);

void FUN_1402de020(void* self, uint32_t index)
{
    DispatchView1402de020 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_1402de020

// @f4 0x1402de0a0
namespace f4m_1402de0a0 {
// Does nothing (an empty override or callback).
void FUN_1402de0a0()
{
}
}   // namespace f4m_1402de0a0

// @f4 0x1402de0b0
namespace f4m_1402de0b0 {
void FUN_1402de0b0()
{
}
}   // namespace f4m_1402de0b0

// @f4 0x1402de0c0
namespace f4m_1402de0c0 {
// Returns the object itself.
void* FUN_1402de0c0(void* self) { return self; }
}   // namespace f4m_1402de0c0

// @f4 0x1402de0d0
namespace f4m_1402de0d0 {
// Returns the object itself.
void* FUN_1402de0d0(void* self) { return self; }
}   // namespace f4m_1402de0d0

// @f4 0x1402de0e0
namespace f4m_1402de0e0 {
// Returns the object itself.
void* FUN_1402de0e0(void* self) { return self; }
}   // namespace f4m_1402de0e0

// @f4 0x1402de0f0
namespace f4m_1402de0f0 {
// Returns the object itself.
void* FUN_1402de0f0(void* self) { return self; }
}   // namespace f4m_1402de0f0

// @f4 0x1402de100
namespace f4m_1402de100 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402de100(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402de100

// @f4 0x1402de110
namespace f4m_1402de110 {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int FUN_1402de110(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace f4m_1402de110

// @f4 0x1402de120
namespace f4m_1402de120 {
struct Record_1402de120
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1402de120(const Record_1402de120* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402de120

// @f4 0x1402de130
namespace f4m_1402de130 {
struct Record_1402de130
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_1402de130(const Record_1402de130* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_1402de130

// @f4 0x1402de140
namespace f4m_1402de140 {
// src: reasoned name

extern unsigned char DAT_1436e108c[];

void* FUN_1402de140()
{
    return DAT_1436e108c;
}
}   // namespace f4m_1402de140

// @f4 0x1402de150
namespace f4m_1402de150 {
// src: reasoned name

extern unsigned char DAT_1436e1088[];

void* FUN_1402de150()
{
    return DAT_1436e1088;
}
}   // namespace f4m_1402de150

// @f4 0x1402de160
namespace f4m_1402de160 {
struct Accessor
{
    void* unk00;
    void* unk08;
};

void** FUN_1402de160(Accessor* self)
{
    return &self->unk08;
}
}   // namespace f4m_1402de160

// @f4 0x1402de170
namespace f4m_1402de170 {
struct Object_1402de170
{
    uint8_t unk00[0x8];
    uint8_t value; // 0x08
};

// Returns the address of the member at offset 0x8.
uint8_t* FUN_1402de170(Object_1402de170* object)
{
    return &object->value;
}
}   // namespace f4m_1402de170

// @f4 0x1402de180
namespace f4m_1402de180 {
// Returns the object itself.
void* FUN_1402de180(void* self) { return self; }
}   // namespace f4m_1402de180

// @f4 0x1402de190
namespace f4m_1402de190 {
// Returns the object itself.
void* FUN_1402de190(void* self) { return self; }
}   // namespace f4m_1402de190

// @f4 0x1402de1a0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402de1a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1402de470(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1402de1a0(unsigned char* table)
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
                FUN_1402de470(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402de1a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402de2b0
namespace f4m_1402de2b0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_1402de2b0
{
    unsigned __int64 key;
    Entry_FUN_1402de2b0* next;
};

struct Table_FUN_1402de2b0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_1402de2b0* entries;
};

void FUN_1402de5c0(Table_FUN_1402de2b0* table, Entry_FUN_1402de2b0* entries, unsigned int hash, Entry_FUN_1402de2b0* source);

void FUN_1402de2b0(Table_FUN_1402de2b0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_1402de2b0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_1402de2b0* entries = (Entry_FUN_1402de2b0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_1402de2b0), 0, false);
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
        Entry_FUN_1402de2b0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_1402de5c0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1402de2b0

// @f4 0x1402de420
namespace f4m_1402de420 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_1402de420(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_1402de420(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1402de420

// @f4 0x1402de470
namespace f4m_1402de470 {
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

extern ScatterEntry* FUN_1402dde80(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1402de470(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1402dde80(table, entries);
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
}   // namespace f4m_1402de470

// @f4 0x1402de5c0
namespace f4m_1402de5c0 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_1402de5c0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_1402de5c0

// @f4 0x1402de760
namespace f4m_1402de760 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1402de760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1402dc8c0(HashMap_1402de760* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1402de1a0(HashMap_1402de760* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1402de760(HashMap_1402de760* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1402dc8c0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1402de1a0(map);
    }
}
}   // namespace f4m_1402de760

// @f4 0x1402de7f0
namespace f4m_1402de7f0 {
struct HashMap_1402de7f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1402dca30(HashMap_1402de7f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1402de2b0(HashMap_1402de7f0* map);

void FUN_1402de7f0(HashMap_1402de7f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402dca30(map, map->entries, keyHash, key, value, &result))
        FUN_1402de2b0(map);
}
}   // namespace f4m_1402de7f0

// @f4 0x1402de8e0
namespace f4m_1402de8e0 {
extern "C" void FUN_141b11260(void* dest, void* src, void* out, uint32_t itemSize);

struct FUN_1402de8e0_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void FUN_1402de8e0(FUN_1402de8e0_Struct* self, uint32_t destIndex, uint32_t srcIndex)
{
    uint8_t* base = self->data;
    void* dest = base + (static_cast<uint64_t>(destIndex) << 4);
    void* src = base + (static_cast<uint64_t>(srcIndex) << 4);
    uint8_t out[16];
    FUN_141b11260(dest, src, out, 0x10);
}
}   // namespace f4m_1402de8e0

// @f4 0x1402dea60
namespace f4m_1402dea60 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void FUN_141b11260(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void FUN_1402dea60(Arg* a, Arg* b)
{
    Scratch scratch;
    FUN_141b11260(a, b, &scratch, 16);
}
}   // namespace f4m_1402dea60

// @f4 0x1402deb70
namespace f4m_1402deb70 {
extern char DAT_1436e1180;

#pragma pack(push, 1)
// Stand-in for the base class; its constructor is FUN_140151e30.
class BGSSoundTagBase_FUN_140151e30
{
public:
    BGSSoundTagBase_FUN_140151e30() throw();
    virtual ~BGSSoundTagBase_FUN_140151e30();

    char pad08[0x1a - 0x8];
    uint8_t flags;              // 0x1a
    char pad1b[0x2c - 0x1b];
};

struct SoundTagData_1402deb70
{
    uint64_t field2c;           // 0x2c
    uint32_t field34;           // 0x34
    void* field38;              // 0x38
    char pad40[8];
    uint64_t field48;           // 0x48

    SoundTagData_1402deb70() throw() : field2c(0), field34(0), field38(&DAT_1436e1180), field48(0) {}
};

// src: RTTI (class name)
class BGSSoundTagSet : public BGSSoundTagBase_FUN_140151e30
{
public:
    BGSSoundTagSet() throw();
    virtual ~BGSSoundTagSet();

    SoundTagData_1402deb70 data;
};
#pragma pack(pop)

BGSSoundTagSet::BGSSoundTagSet() throw()
{
    flags = 0x99;
}
}   // namespace f4m_1402deb70

// @f4 0x1402debc0
namespace f4m_1402debc0 {
extern const void* const DAT_142c6dd18[];
extern void FUN_1402dfcd0(void*);
extern void FUN_140152030(void*);

// src: REASONED uses the class dispatch identified by RTTI, then destroys the member and base in order.
void DestroyBGSSoundTagSet(uint8_t* object) {
    *reinterpret_cast<const void* const**>(object) = DAT_142c6dd18;
    FUN_1402dfcd0(object + 0x28);
    FUN_140152030(object);
}
}   // namespace f4m_1402debc0

// @f4 0x1402debf0
namespace f4m_1402debf0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_1402debf0 { uint64_t key; void* value; Entry_1402debf0* next; };

struct Table_1402debf0 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_1402debf0* sentinel;
    uint8_t pad18[0x8];
    Entry_1402debf0* entries;

    __forceinline Entry_1402debf0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_1402debf0* result = 0;
        if (entries) {
            Entry_1402debf0* e = &entries[hash & (capacity - 1)];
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

struct Owner_1402debf0 {
    uint8_t pad0[0x28];
    Table_1402debf0 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_1402debf0(Owner_1402debf0* table, const uint64_t& key)
{
    void* value = 0;
    Entry_1402debf0* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_1402debf0

// @f4 0x1402dec80
namespace f4m_1402dec80 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_TNAM = 0x4D414E54,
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
    uint32_t FUN_1401312a0();                                      // form type of the current record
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
class BSFixedString
{
public:
    BSFixedString* FUN_141b41ca0();                               // constructor (empty)
    BSFixedString* FUN_141b41d70(const BSFixedString& arOther);   // copy constructor
    void FUN_141b41e60();                                         // destructor
    BSFixedString& FUN_141b41e70(const char* apString);           // operator=(const char*)

    const char* m_data;
};

namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

class BGSSoundDescriptorForm;

// src: PC_PDB_2019 (BSTScatterTableEntry<BSFixedString, BGSSoundDescriptorForm*, BSTScatterTableDefaultKVStorage>)
struct SoundTagEntry
{
    BSFixedString key;                  // 00
    BGSSoundDescriptorForm* value;      // 08
    SoundTagEntry* next;                // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of the BSTHashMap; layout from the code)
struct SoundTagTable
{
    void FUN_1402e0540();                                         // Rehash (grows the table)

    static uint32_t CalcHash(const BSFixedString& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
        return hash;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    SoundTagEntry* GetFreeEntry(SoundTagEntry* apEntries)
    {
        SoundTagEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                SoundTagEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            m_freeCount = freeCount - 1;
        }
        return free;
    }

    // BSTScatterTable insert (or assign), inlined.  src: reasoned name
    __forceinline void Insert(const BSFixedString& arKey, BGSSoundDescriptorForm* apValue)
    {
        const uint32_t hash = CalcHash(arKey);
        for (;;) {
            SoundTagEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                SoundTagEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    SoundTagEntry* sentinel = m_sentinel;
                    entry->key.FUN_141b41d70(arKey);
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                SoundTagEntry* iter = entry;
                do {
                    if (iter->key.m_data == arKey.m_data) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                SoundTagEntry* free = GetFreeEntry(entries);
                if (free) {
                    SoundTagEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        SoundTagEntry* next = entry->next;
                        free->key.FUN_141b41d70(arKey);
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        SoundTagEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(SoundTagEntry), entry, sizeof(SoundTagEntry));
                        prev->next = free;
                        SoundTagEntry* sentinel = m_sentinel;
                        entry->key.FUN_141b41d70(arKey);
                        entry->value = apValue;
                        entry->next = sentinel;
                    }
                    return;
                }
            }
            FUN_1402e0540();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    SoundTagEntry* m_sentinel;      // 10
    uint8_t pad18[0x20 - 0x18];
    SoundTagEntry* m_entries;       // 20
};

// src: PC_PDB_2019 (BSTHashMap<BSFixedString, BGSSoundDescriptorForm*, BSTDefaultScatterTable>)
struct SoundTagMap
{
    uint8_t pad00[0x08];
    SoundTagTable m_table;          // 08
};

// One TNAM chunk: the descriptor's form ID followed by the tag string.  src: reasoned name
struct SoundTagHelper
{
    BSFixedString tag;              // 00
    uint32_t uiDescriptorFormID;    // 08
};

// src: PC_PDB_2019
class BGSSoundTagSet : public TESForm
{
public:
    virtual bool Load(TESFile* file);

    SoundTagMap SoundTags;          // 20
};

// src: PC_PDB_2019 (BGSSoundTagSet::Load)
bool BGSSoundTagSet::Load(TESFile* file)
{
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
        case CHUNK_TNAM: {
            SoundTagHelper helper;
            helper.tag.FUN_141b41ca0();
            const uint32_t size = file->m_chunkSize;
            helper.uiDescriptorFormID = 0;
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(size, 8);
            char* data = buffer.m_data;
            file->FUN_1401317f0(data, size);
            memcpy_s(&helper.uiDescriptorFormID, sizeof(helper.uiDescriptorFormID), data, sizeof(helper.uiDescriptorFormID));
            helper.tag.FUN_141b41e70(data + 4);
            buffer.FUN_141b0ed40();
            SoundTags.m_table.Insert(helper.tag, (BGSSoundDescriptorForm*)(uintptr_t)helper.uiDescriptorFormID);
            helper.tag.FUN_141b41e60();
            break;
        }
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
    return true;
}
}   // namespace f4m_1402dec80
