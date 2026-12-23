// src/f4staging/f4blk_140370000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140378030
namespace f4m_140378030 {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSLargeRefData_REF_CELL_DATAArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
}
}   // namespace f4m_140378030

// @f4 0x140378060
namespace f4m_140378060 {
// Does nothing (an empty override or callback).
void FUN_140378060()
{
}
}   // namespace f4m_140378060

// @f4 0x140378070
namespace f4m_140378070 {
// Does nothing (an empty override or callback).
void FUN_140378070()
{
}
}   // namespace f4m_140378070

// @f4 0x140378080
namespace f4m_140378080 {
struct QueuedPromoteLargeReferencesTask;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct QueuedPromoteLargeReferencesTask
{
    uint8_t pad0[0x58];
    void* m58;
    uint8_t pad60[0x8];
    unsigned int m68;
    uint8_t pad6c[0x4];
    Object5* m70;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void* vf132(int);
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual Object3* vf140();
    uint8_t pad8[0x18];
    unsigned char m20;
    uint8_t pad21[0x97];
    void* mb8;
    uint8_t padc0[0x40];
    void* m100;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(unsigned char);
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object5
{
    uint8_t pad0[0x40];
    unsigned char m40;
    uint8_t pad41[0x87];
    Object6* mc8;
};

struct Object6
{
    uint8_t pad0[0x258];
    unsigned char m258;
};

extern void* DAT_145aa4288;
void* FUN_140008880(void*);
void* FUN_14000ab60(void*, void*);
void* FUN_1400897f0(void*, void*);
void* FUN_1400f5350(void*);
void* FUN_140374f70(void*);
void FUN_140375b20(void*, void*);
unsigned char FUN_1403b34c0(void*, void*);
void* FUN_1404965f0(void*, void*);

void FUN_140378080(QueuedPromoteLargeReferencesTask* apThis)
{
    Object5* lrd = apThis->m70;
    void* skyCell = FUN_1400f5350(DAT_145aa4288);
    void* nullRef = 0;
    unsigned int i = (unsigned int)(uintptr_t)nullRef;
    if (apThis->m68 > (unsigned int)(uintptr_t)nullRef)
    {
        do
        {
            void* spref = nullRef;
            FUN_14000ab60((uint8_t*)apThis->m58 + ((unsigned __int64)i) * 4, &spref);
            Object2* refr = (Object2*)spref;
            if (spref != 0)
            {
                FUN_140374f70(spref);
                FUN_1400897f0(refr->m100, lrd);
                if (refr->mb8 != skyCell && skyCell != 0)
                {
                    void* worldSpace = FUN_140008880(skyCell);
                    FUN_1404965f0(worldSpace, refr);
                }
                Object3* refrBase = refr->vf140();
                if (refrBase != 0)
                {
                    unsigned char combined = FUN_1403b34c0(lrd, refr);
                    if (combined != 0)
                    {
                        Object3* combinedBase = refr->vf140();
                        combinedBase->vf45(1);
                        refr->vf132(0);
                    }
                }
                Object4* sub = (Object4*)((uint8_t*)refr + 0x20);
                long result12 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
                if (((result12 - 1) & 0x3ff) == 0)
                {
                    sub->vf1();
                }
            }
        } while (++i < apThis->m68);
    }
    if ((lrd->m40 & 1) == 0 && lrd->mc8 != 0)
    {
        FUN_140375b20(&lrd->mc8->m258, lrd);
        return;
    }
}
}   // namespace f4m_140378080

// @f4 0x1403782a0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403782a0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_140378670(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1403782a0(unsigned char* table)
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
                FUN_140378670(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403782a0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403783b0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1403783b0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
extern bool FUN_1403787c0(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_1403783b0(unsigned char* table)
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
                FUN_1403787c0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_1403783b0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1403784e0
namespace f4m_1403784e0 {
struct UnkMap_1403784e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_1403784e0
{
    uint64_t unk00;
    UnkMap_1403784e0 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140376060(UnkMap_1403784e0* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_1403784e0(UnkOwner_1403784e0* a_this, const uint32_t* a_key)
{
    UnkMap_1403784e0* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140376060(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_1403784e0

// @f4 0x140378530
namespace f4m_140378530 {
uintptr_t FUN_140376060(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140378530(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_140376060(self, a, b, c, scratch);
}
}   // namespace f4m_140378530

// @f4 0x140378550
namespace f4m_140378550 {
struct BGSLargeRefData_REF_CELL_DATA;  // BGSLargeRefData::REF_CELL_DATA

// BSTArray<BGSLargeRefData::REF_CELL_DATA, BSTArrayHeapAllocator>
struct BGSLargeRefData_REF_CELL_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140378550(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BGSLargeRefData_REF_CELL_DATAArray::FUN_140378550(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 8  /* sizeof(BGSLargeRefData::REF_CELL_DATA) */);
    size -= count;
}
}   // namespace f4m_140378550

// @f4 0x1403785b0
namespace f4m_1403785b0 {
struct UnkMap_1403785b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140376060(UnkMap_1403785b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_1403785b0(UnkMap_1403785b0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140376060(map, map->entries, hash, key, &found);
}
}   // namespace f4m_1403785b0

// @f4 0x140378600
namespace f4m_140378600 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140378600(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140378600(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140378600

// @f4 0x140378670
namespace f4m_140378670 {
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

extern ScatterEntry* FUN_140377e20(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140378670(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140377e20(table, entries);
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
}   // namespace f4m_140378670

// @f4 0x1403787c0
namespace f4m_1403787c0 {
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

extern ScatterEntry* FUN_140377e80(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1403787c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140377e80(table, entries);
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
}   // namespace f4m_1403787c0

// @f4 0x140378910
namespace f4m_140378910 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140378910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140376830(HashMap_140378910* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403782a0(HashMap_140378910* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140378910(HashMap_140378910* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140376830(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403782a0(map);
    }
}
}   // namespace f4m_140378910

// @f4 0x1403789a0
namespace f4m_1403789a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1403789a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1403769a0(HashMap_1403789a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1403783b0(HashMap_1403789a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1403789a0(HashMap_1403789a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1403769a0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1403783b0(map);
    }
}
}   // namespace f4m_1403789a0

// @f4 0x140378a30
namespace f4m_140378a30 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140378a30 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_140378a30(PointerArray_140378a30* array, uint32_t count)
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
}   // namespace f4m_140378a30

// @f4 0x140378bb0
namespace f4m_140378bb0 {
extern "C" void FUN_140151e30(void* self);
extern "C" void FUN_140379610(void* self);
extern "C" void FUN_14018b4c0(void* self);
extern "C" void* DAT_142c83078;

struct BGSLightingTemplate_140378bb0 {
    void* vtable;
    uint8_t unk08[0x12];
    uint8_t unk1a;
    uint8_t unk1b[0x95];
    uint64_t unk_b0;
    uint8_t unk_b8[0x8];
};

extern "C" BGSLightingTemplate_140378bb0* FUN_140378bb0(BGSLightingTemplate_140378bb0* self)
{
    FUN_140151e30(self);
    self->vtable = &DAT_142c83078;
    FUN_140379610(reinterpret_cast<uint8_t*>(self) + 0x20);
    FUN_14018b4c0(reinterpret_cast<uint8_t*>(self) + 0xB8);
    self->unk1a = 0x70;
    self->unk_b0 = 0;
    return self;
}
}   // namespace f4m_140378bb0

// @f4 0x140378c20
namespace f4m_140378c20 {
void FUN_140378c20(void* self)
{
    *reinterpret_cast<uint64_t*>(static_cast<unsigned char*>(self) + 0xb0) = 0;
}
}   // namespace f4m_140378c20

// @f4 0x140378c40
namespace f4m_140378c40 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378c40 {
    uint8_t unknown0[32];
    int value;
};

// Reads the value through argument 1.
int FUN_140378c40(Owner_140378c40* p) { return p->value; }
}   // namespace f4m_140378c40

// @f4 0x140378c50
namespace f4m_140378c50 {
extern float DAT_142c5b73c;

struct ColorSource_140378c50
{
    char pad00[0x20];
    uint32_t color;
};

struct ColorFloat_140378c50
{
    float r;
    float g;
    float b;
};

void FUN_140378c50(const ColorSource_140378c50* source, ColorFloat_140378c50* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    uint16_t word = (uint16_t)color;
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)(uint8_t)(word >> 8) * scale;
    out->b = (float)(uint8_t)(color >> 16) * scale;
}
}   // namespace f4m_140378c50

// @f4 0x140378cb0
namespace f4m_140378cb0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378cb0 {
    uint8_t unknown0[32];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140378cb0(Owner_140378cb0* p, int value) { p->value = value; }
}   // namespace f4m_140378cb0

// @f4 0x140378cc0
namespace f4m_140378cc0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378cc0 {
    uint8_t unknown0[36];
    int value;
};

// Reads the value through argument 1.
int FUN_140378cc0(Owner_140378cc0* p) { return p->value; }
}   // namespace f4m_140378cc0

// @f4 0x140378cd0
namespace f4m_140378cd0 {
extern float DAT_142c5b73c;

struct ColorSource_140378cd0
{
    char pad00[0x24];
    uint32_t color;
};

struct ColorFloat_140378cd0
{
    float r;
    float g;
    float b;
};

void FUN_140378cd0(ColorSource_140378cd0* source, ColorFloat_140378cd0* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    uint16_t low = (uint16_t)color;
    uint8_t g = (uint8_t)(low >> 8);
    uint8_t b = (uint8_t)(color >> 16);
    out->r = (float)(uint8_t)color * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace f4m_140378cd0

// @f4 0x140378d30
namespace f4m_140378d30 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378d30 {
    uint8_t unknown0[36];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140378d30(Owner_140378d30* p, int value) { p->value = value; }
}   // namespace f4m_140378d30

// @f4 0x140378d40
namespace f4m_140378d40 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378d40 {
    uint8_t unknown0[52];
    int value;
};

// Reads the value through argument 1.
int FUN_140378d40(Owner_140378d40* p) { return p->value; }
}   // namespace f4m_140378d40

// @f4 0x140378d50
namespace f4m_140378d50 {
// Reasoned: an angle in degrees, clamped to 360.
struct FUN_140378d50_Object
{
    void FUN_140378d50(uint32_t degrees);

    uint8_t  unk00[0x34];
    uint32_t angle; // 0x34
};

void FUN_140378d50_Object::FUN_140378d50(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace f4m_140378d50

// @f4 0x140378d70
namespace f4m_140378d70 {
uint32_t FUN_140378d70(const unsigned char* object)
{
    return *reinterpret_cast<const uint32_t*>(object + 0x38);
}
}   // namespace f4m_140378d70

// @f4 0x140378d80
namespace f4m_140378d80 {
// Reasoned: an angle in degrees, clamped to 360.
struct FUN_140378d80_Object
{
    void FUN_140378d80(uint32_t degrees);

    uint8_t  unk00[0x38];
    uint32_t angle; // 0x38
};

void FUN_140378d80_Object::FUN_140378d80(uint32_t degrees)
{
    angle = degrees > 360 ? 360 : degrees;
}
}   // namespace f4m_140378d80

// @f4 0x140378da0
namespace f4m_140378da0 {
// Stand-in for the object this getter reads.
struct RatioOwnerA0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

float FUN_140378da0(RatioOwnerA0* owner)
{
    return owner->ratio;
}
}   // namespace f4m_140378da0

// @f4 0x140378db0
namespace f4m_140378db0 {
// Stand-in for the object this setter writes.
struct RatioOwnerB0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint64_t unk10; // 10
    uint64_t unk18; // 18
    uint64_t unk20; // 20
    uint64_t unk28; // 28
    uint64_t unk30; // 30
    float unk38;    // 38
    float ratio;    // 3C
};

void FUN_140378db0(RatioOwnerB0* owner, float ratio)
{
    owner->ratio = ratio;
}
}   // namespace f4m_140378db0

// @f4 0x140378dc0
namespace f4m_140378dc0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378dc0 {
    uint8_t unknown0[40];
    int value;
};

// Reads the value through argument 1.
int FUN_140378dc0(Owner_140378dc0* p) { return p->value; }
}   // namespace f4m_140378dc0

// @f4 0x140378dd0
namespace f4m_140378dd0 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140378dd0 {
    uint8_t unknown0[104];
    int value;
};

// Reads the value through argument 1.
int FUN_140378dd0(Owner_140378dd0* p) { return p->value; }
}   // namespace f4m_140378dd0

// @f4 0x140378de0
namespace f4m_140378de0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    unsigned char pad80;
    unsigned char pad81;
    unsigned char pad82;
    unsigned char pad83;
    unsigned int unk84;
};

unsigned int FUN_140378de0(C* self)
{
    return self->unk84;
}
}   // namespace f4m_140378de0

// @f4 0x140378df0
namespace f4m_140378df0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    unsigned int unk88;
};

unsigned int FUN_140378df0(C* self)
{
    return self->unk88;
}
}   // namespace f4m_140378df0

// @f4 0x140378e00
namespace f4m_140378e00 {
extern const float DAT_142c5b73c;

struct NiColor
{
    float r, g, b;
};

// src: PDB 1.10.155 (BGSLightingTemplate::Data) - packed RGB fog color at +0x28
struct BGSLightingTemplate
{
    char pad[0x28];
    unsigned int iFogColorNear;
};

// src: PDB 1.10.155 BGSLightingTemplate::GetDataFogColorNear
void FUN_140378e00(BGSLightingTemplate* this_ptr, NiColor* acolColor)
{
    unsigned int iFogColorNear = this_ptr->iFogColorNear;
    float scale = DAT_142c5b73c;
    acolColor->r = (float)(unsigned char)(iFogColorNear) * scale;
    acolColor->g = (float)(unsigned char)((unsigned short)iFogColorNear >> 8) * scale;
    acolColor->b = (float)(unsigned char)(iFogColorNear >> 16) * scale;
}
}   // namespace f4m_140378e00

// @f4 0x140378e60
namespace f4m_140378e60 {
// Reciprocal of 255, used to normalise 8-bit colour channels.
extern float DAT_142c5b73c;

// An object holding a packed 24-bit colour at offset 0x68.
struct PackedColourSource {
    char reserved[0x68];
    uint32_t colour;
};

// Expands the three packed colour channels into normalised floating-point
// components, writing the result to out.
void FUN_140378e60(const PackedColourSource* source, float* out)
{
    uint32_t packed = source->colour;
    float scale = DAT_142c5b73c;

    uint8_t red = uint8_t(packed);
    uint8_t green = uint8_t(uint16_t(packed) >> 8);
    uint8_t blue = uint8_t(packed >> 16);

    out[0] = float(int(red)) * scale;
    out[1] = float(int(green)) * scale;
    out[2] = float(int(blue)) * scale;
}
}   // namespace f4m_140378e60

// @f4 0x140378ec0
namespace f4m_140378ec0 {
extern float DAT_142c5b73c;

struct ColorSource_140378ec0
{
    char pad00[0x84];
    uint32_t color;
};

struct ColorFloat_140378ec0
{
    float r;
    float g;
    float b;
};

void FUN_140378ec0(ColorSource_140378ec0* source, ColorFloat_140378ec0* out)
{
    uint32_t color = source->color;
    float scale = DAT_142c5b73c;
    int r = (uint8_t)color;
    int g = (uint8_t)((uint16_t)color >> 8);
    int b = (uint8_t)(color >> 16);
    out->r = (float)r * scale;
    out->g = (float)g * scale;
    out->b = (float)b * scale;
}
}   // namespace f4m_140378ec0

// @f4 0x140378f20
namespace f4m_140378f20 {
void FUN_140378f20(const void* self, float* out) {
    const uint32_t packed = static_cast<const uint32_t*>(self)[34];
    const float scale = 1.0f / 255.0f;

    out[0] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed))) * scale;
    out[1] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(static_cast<uint16_t>(packed) >> 8))) * scale;
    out[2] = static_cast<float>(static_cast<int>(static_cast<uint8_t>(packed >> 16))) * scale;
}
}   // namespace f4m_140378f20

// @f4 0x140378f80
namespace f4m_140378f80 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378f80 {
    uint8_t unknown0[40];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140378f80(Owner_140378f80* p, int value) { p->value = value; }
}   // namespace f4m_140378f80

// @f4 0x140378f90
namespace f4m_140378f90 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140378f90 {
    uint8_t unknown0[104];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_140378f90(Owner_140378f90* p, int value) { p->value = value; }
}   // namespace f4m_140378f90

// @f4 0x140378fa0
namespace f4m_140378fa0 {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

void FUN_140378fa0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140378fa0

// @f4 0x140378fb0
namespace f4m_140378fb0 {
struct Obj {
    char m_pad[0x88];
    int m_value;
};

void FUN_140378fb0(Obj* self, int v) { self->m_value = v; }
}   // namespace f4m_140378fb0

// @f4 0x140378fc0
namespace f4m_140378fc0 {
float FUN_140378fc0(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const float *>(bytes + 0x90);
}
}   // namespace f4m_140378fc0

// @f4 0x140378fd0
namespace f4m_140378fd0 {
float FUN_140378fd0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x94);
}
}   // namespace f4m_140378fd0

// @f4 0x140378fe0
namespace f4m_140378fe0 {
float FUN_140378fe0(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x98);
}
}   // namespace f4m_140378fe0

// @f4 0x140378ff0
namespace f4m_140378ff0 {
float FUN_140378ff0(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace f4m_140378ff0
