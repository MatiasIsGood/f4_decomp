// src/f4staging/f4blk_140ce0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140ce8000
namespace f4m_140ce8000 {
struct Record_140ce8000
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool FUN_140ce8000(const Record_140ce8000* record)
{
    return record->flag;
}
}   // namespace f4m_140ce8000

// @f4 0x140ce8010
namespace f4m_140ce8010 {
struct Self140ce8010 {
    void* f000; void* f008;
    float value;
};

// src: reasoned - field accessor at offset 0x10
float FUN_140ce8010(Self140ce8010* self)
{
    return self->value;
}
}   // namespace f4m_140ce8010

// @f4 0x140ce8020
namespace f4m_140ce8020 {
extern char DAT_143789a30;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140ce8020() const;
};

const void* BGSProcedureRangeExecState::FUN_140ce8020() const
{
    return &DAT_143789a30;
}
}   // namespace f4m_140ce8020

// @f4 0x140ce8030
namespace f4m_140ce8030 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140ce8030(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140ce8030

// @f4 0x140ce8040
namespace f4m_140ce8040 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_140ce8040(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140ce8040

// @f4 0x140ce8050
namespace f4m_140ce8050 {
// Element of the hashed array (0x18 bytes).
struct Node140ce8050 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140ce8050 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140ce8050* f20;     // +0x20 data

    void FUN_140ce8050();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140ce8200(Cls140ce8050*, Node140ce8050*, int, Node140ce8050*);
extern void FUN_141b14580(void*, void*);

void Cls140ce8050::FUN_140ce8050()
{
    uint32_t count = f04;
    Node140ce8050* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140ce8050* data = (Node140ce8050*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140ce8050), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140ce8050* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140ce8050* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140ce8200(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_140ce8050

// @f4 0x140ce8120
namespace f4m_140ce8120 {
struct UnkTable_140ce8120
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_140ce8120
{
    uint64_t unk00;
    UnkTable_140ce8120 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140ce71c0(UnkTable_140ce8120* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_140ce8120(UnkOwner_140ce8120* owner, uint64_t* key)
{
    UnkTable_140ce8120* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_140ce71c0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_140ce8120

// @f4 0x140ce8170
namespace f4m_140ce8170 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ce71c0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ce8170(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ce71c0(table, entries, count, key, &removed);
}
}   // namespace f4m_140ce8170

// @f4 0x140ce8190
namespace f4m_140ce8190 {
struct HashMap_140ce8190
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_140ce71c0(HashMap_140ce8190* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_140ce8190(HashMap_140ce8190* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_140ce71c0(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ce8190

// @f4 0x140ce8200
namespace f4m_140ce8200 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_140ce7ea0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ce8200(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140ce7ea0(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_140ce8200

// @f4 0x140ce8350
namespace f4m_140ce8350 {
struct HashMap_140ce8350
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ce7530(HashMap_140ce8350* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140ce8050(HashMap_140ce8350* map);

void FUN_140ce8350(HashMap_140ce8350* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ce7530(map, map->entries, keyHash, key, value, &result))
        FUN_140ce8050(map);
}
}   // namespace f4m_140ce8350

// @f4 0x140ce8940
namespace f4m_140ce8940 {
extern "C" void FUN_14006e150(void* self, const char* str);
extern "C" const char* FUN_141b41fe0(void* self);
extern "C" const char DAT_142d37534;
extern "C" const char DAT_142c55330;

struct Cls_140ce8940 {
    void* data;
    uint32_t size;
};

struct Src_140ce8940 {
    uint8_t unk00[0x128];
    void** items;
    uint8_t unk130[4];
    uint16_t count;
};

extern "C" Cls_140ce8940* FUN_140ce8940(Cls_140ce8940* self, void* arg)
{
    self->data = nullptr;
    self->size = 0;
    void** vtbl = *reinterpret_cast<void***>(arg);
    Src_140ce8940* src = reinterpret_cast<Src_140ce8940*>(
        reinterpret_cast<void*(*)(void*)>(vtbl[4])(arg));
    if (src != nullptr && 0 < src->count) {
        uint32_t i = 0;
        do {
            void* item = src->items[i];
            if (item != nullptr) {
                FUN_14006e150(self, &DAT_142d37534);
                const char* s = FUN_141b41fe0(reinterpret_cast<uint8_t*>(item) + 0x10);
                FUN_14006e150(self, s);
                FUN_14006e150(self, &DAT_142c55330);
            }
            ++i;
        } while (i < src->count);
    }
    return self;
}
}   // namespace f4m_140ce8940

// @f4 0x140ce8a00
namespace f4m_140ce8a00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce8a00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce8a00

// @f4 0x140ce8a80
namespace f4m_140ce8a80 {
// BSResource::Entry<BSStaticTriShapeDB::CpuBuffer*, ...> // src: PDB 1.10.155
struct TriShapeEntry;

// BSResource::RHandleType: a load handle whose first member is the entry it resolves to // src: PDB 1.10.155
struct TriShapeHandle {
    TriShapeEntry* pEntry;
};

extern unsigned __int64 DAT_1438ccfd8; // EntryDB singleton instance pointer

void FUN_140006840(void* streamer, TriShapeEntry* entry, unsigned int id);

// Reschedules the entry behind aHandle with the streamer so it is retried; a null entry does nothing.
// <lambda_bc44678c4e3612a6412551aa7a76b5ca>::operator() // src: PDB 1.10.155
bool FUN_140ce8a80(const TriShapeHandle* aHandle, TriShapeEntry** aEntry)
{
    TriShapeEntry* entry = *aEntry;
    if (entry != nullptr) {
        // The streamer lives at offset 0x200 in the EntryDB singleton instance.
        FUN_140006840((void*)(DAT_1438ccfd8 + 0x200), entry, (unsigned int)aHandle->pEntry);
    }
    return false;
}
}   // namespace f4m_140ce8a80

// @f4 0x140ce8b10
namespace f4m_140ce8b10 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce8b10(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce8b10

// @f4 0x140ce8b60
namespace f4m_140ce8b60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce8b60(ManagedObject* const& object)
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
}   // namespace f4m_140ce8b60

// @f4 0x140ce8be0
namespace f4m_140ce8be0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140ce8be0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ce8be0

// @f4 0x140ce8c00
namespace f4m_140ce8c00 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140ce8c00(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ce8c00

// @f4 0x140ce8ca0
namespace f4m_140ce8ca0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140ce8ca0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ce8ca0

// @f4 0x140ce8cf0
namespace f4m_140ce8cf0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140ce8cf0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140ce8cf0
