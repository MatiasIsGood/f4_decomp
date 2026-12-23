// src/f4staging/f4blk_1400f0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1400f3000
namespace f4m_1400f3000 {
void* FUN_141b138a0(void* heap, size_t size);

struct Pool {
    void* heap;
    uint64_t unk08;
    uint8_t** tail;
    uint8_t* curBlock;
    uint8_t* freeList;
    uint8_t* cursor;
    uint8_t* first;
    int32_t count;

    uint8_t* FUN_1400f3000();
};

uint8_t* Pool::FUN_1400f3000()
{
    if (!curBlock || cursor == curBlock + 0x30) {
        uint8_t* block = freeList;
        if (block) {
            freeList = *(uint8_t**)(block + 0x30);
        } else {
            block = (uint8_t*)FUN_141b138a0(this, 0x38);
        }
        if (block) {
            uint8_t** link = (uint8_t**)(block + 0x30);
            *link = 0;
            *tail = block;
            tail = link;
        }
        curBlock = block;
        cursor = block;
        if (!first) {
            first = block;
        }
    }
    uint8_t* result = cursor;
    ++count;
    cursor = result + 8;
    return result;
}
}   // namespace f4m_1400f3000

// @f4 0x1400f3080
namespace f4m_1400f3080 {
struct Object;

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern float DAT_143845850;
unsigned __int64 FUN_141b158f0();

void FUN_1400f3080(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = FUN_141b158f0();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
	unsigned __int64 v1 = (__int64)(DAT_143845850 * afArg1);
	float v2 = DAT_143845850 * afArg1;
	apThis->u8 = v1;
}
}   // namespace f4m_1400f3080

// @f4 0x1400f30c0
namespace f4m_1400f30c0 {
// Does nothing (an empty override or callback).
void FUN_1400f30c0()
{
}
}   // namespace f4m_1400f30c0

// @f4 0x1400f30d0
namespace f4m_1400f30d0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d4280;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1400ef170(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x90488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d4280);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1400f30d0(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_1400f30d0(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1400ef170(pRoot, apReq, pcurr);
}
}   // namespace f4m_1400f30d0

// @f4 0x1400f3160
namespace f4m_1400f3160 {
// addr: 0x1400f3160
// src: PC_PDB_2019 0x1400f3160
// src: public symbol name, PC_PDB_2019 0x1400f3160

struct StreamRequest_1400f3160
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f3160 DAT_1436d4200;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f3160
{
    StreamRequest_1400f3160* pReq;

    StreamRequestKey_1400f3160(StreamRequest_1400f3160* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f3160& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1400ef360(StreamRequest_1400f3160*& aprRoot, StreamRequest_1400f3160* apNode, StreamRequest_1400f3160*& aprCurr);

// resource streamer with 512 request slots
struct Streamer_1400f3160
{
    uint8_t pad00000[0x11488];
    StreamRequest_1400f3160* pRoot;
    StreamRequest_1400f3160* pFirst;

    static const StreamRequestKey_1400f3160& GetKey(StreamRequest_1400f3160* apReq)
    {
        const StreamRequestKey_1400f3160& kKey = apReq ? StreamRequestKey_1400f3160(apReq) : StreamRequestKey_1400f3160(&DAT_1436d4200);
        const StreamRequestKey_1400f3160* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1400f3160(StreamRequest_1400f3160* apReq);
};

void Streamer_1400f3160::FUN_1400f3160(StreamRequest_1400f3160* apReq)
{
    StreamRequest_1400f3160* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1400ef360(pRoot, apReq, pcurr);
}
}   // namespace f4m_1400f3160

// @f4 0x1400f31f0
namespace f4m_1400f31f0 {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest_1400f31f0
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest_1400f31f0 DAT_1436d40c0;

// key wrapper built from a request pointer
struct StreamRequestKey_1400f31f0
{
    StreamRequest_1400f31f0* pReq;

    StreamRequestKey_1400f31f0(StreamRequest_1400f31f0* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey_1400f31f0& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void FUN_1400ef550(StreamRequest_1400f31f0*& aprRoot, StreamRequest_1400f31f0* apNode, StreamRequest_1400f31f0*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer_1400f31f0
{
    uint8_t pad00000[0x22488];
    StreamRequest_1400f31f0* pRoot;
    StreamRequest_1400f31f0* pFirst;

    static const StreamRequestKey_1400f31f0& GetKey(StreamRequest_1400f31f0* apReq)
    {
        const StreamRequestKey_1400f31f0& kKey = apReq ? StreamRequestKey_1400f31f0(apReq) : StreamRequestKey_1400f31f0(&DAT_1436d40c0);
        const StreamRequestKey_1400f31f0* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void FUN_1400f31f0(StreamRequest_1400f31f0* apReq);
};

void Streamer_1400f31f0::FUN_1400f31f0(StreamRequest_1400f31f0* apReq)
{
    StreamRequest_1400f31f0* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    FUN_1400ef550(pRoot, apReq, pcurr);
}
}   // namespace f4m_1400f31f0

// @f4 0x1400f32f0
namespace f4m_1400f32f0 {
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

extern ScatterEntry* FUN_1400eed40(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1400f32f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1400eed40(table, entries);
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
}   // namespace f4m_1400f32f0

// @f4 0x1400f3440
namespace f4m_1400f3440 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1400f3440
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1400e8d80(HashMap_1400f3440* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1400f1100(HashMap_1400f3440* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1400f3440(HashMap_1400f3440* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1400e8d80(map, map->entries, hash, key, value, &existed))
    {
        FUN_1400f1100(map);
    }
}
}   // namespace f4m_1400f3440

// @f4 0x1400f3960
namespace f4m_1400f3960 {
// Finds the entry for a key in the fixed open-addressing table (8192 slots, probing index * 5 + 1); returns null when
// the key is absent.

struct PooledEntry
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t key;    // 38
};

struct PooledEntryTable
{
	PooledEntry* FUN_1400f3960(uint64_t a_key);

	PooledEntry* slots[0x2000];       // 00000
	PooledEntry pool[0x2000];         // 10000
	uint64_t unk90000;  // 90000
	uint64_t unk90008;  // 90008
	uint64_t unk90010;  // 90010
	uint64_t unk90018;  // 90018
	uint64_t unk90020;  // 90020
	uint64_t unk90028;  // 90028
	uint64_t unk90030;  // 90030
	uint64_t unk90038;  // 90038
	uint64_t unk90040;  // 90040
	uint64_t unk90048;  // 90048
	uint64_t unk90050;  // 90050
	uint64_t unk90058;  // 90058
	uint64_t unk90060;  // 90060
	uint64_t unk90068;  // 90068
	uint64_t unk90070;  // 90070
	uint64_t unk90078;  // 90078
	uint64_t unk90080;  // 90080
	uint64_t unk90088;  // 90088
	uint64_t unk90090;  // 90090
	uint64_t unk90098;  // 90098
	uint64_t unk900A0;  // 900A0
	uint64_t unk900A8;  // 900A8
	uint64_t unk900B0;  // 900B0
	uint64_t unk900B8;  // 900B8
	uint64_t unk900C0;  // 900C0
	uint64_t unk900C8;  // 900C8
	uint64_t unk900D0;  // 900D0
	uint64_t unk900D8;  // 900D8
	uint64_t unk900E0;  // 900E0
	uint64_t unk900E8;  // 900E8
	uint64_t unk900F0;  // 900F0
	uint64_t unk900F8;  // 900F8
	uint64_t unk90100;  // 90100
	uint64_t unk90108;  // 90108
	uint64_t unk90110;  // 90110
	uint64_t unk90118;  // 90118
	uint64_t unk90120;  // 90120
	uint64_t unk90128;  // 90128
	uint64_t unk90130;  // 90130
	uint64_t unk90138;  // 90138
	uint64_t unk90140;  // 90140
	uint64_t unk90148;  // 90148
	uint64_t unk90150;  // 90150
	uint64_t unk90158;  // 90158
	uint64_t unk90160;  // 90160
	uint64_t unk90168;  // 90168
	uint64_t unk90170;  // 90170
	uint64_t unk90178;  // 90178
	uint64_t unk90180;  // 90180
	uint64_t unk90188;  // 90188
	uint64_t unk90190;  // 90190
	uint64_t unk90198;  // 90198
	uint64_t unk901A0;  // 901A0
	uint64_t unk901A8;  // 901A8
	uint64_t unk901B0;  // 901B0
	uint64_t unk901B8;  // 901B8
	uint64_t unk901C0;  // 901C0
	uint64_t unk901C8;  // 901C8
	uint64_t unk901D0;  // 901D0
	uint64_t unk901D8;  // 901D8
	uint64_t unk901E0;  // 901E0
	uint64_t unk901E8;  // 901E8
	uint64_t unk901F0;  // 901F0
	uint64_t unk901F8;  // 901F8
	uint64_t unk90200;  // 90200
	uint64_t unk90208;  // 90208
	uint64_t unk90210;  // 90210
	uint64_t unk90218;  // 90218
	uint64_t unk90220;  // 90220
	uint64_t unk90228;  // 90228
	uint64_t unk90230;  // 90230
	uint64_t unk90238;  // 90238
	uint64_t unk90240;  // 90240
	uint64_t unk90248;  // 90248
	uint64_t unk90250;  // 90250
	uint64_t unk90258;  // 90258
	uint64_t unk90260;  // 90260
	uint64_t unk90268;  // 90268
	uint64_t unk90270;  // 90270
	uint64_t unk90278;  // 90278
	uint64_t unk90280;  // 90280
	uint64_t unk90288;  // 90288
	uint64_t unk90290;  // 90290
	uint64_t unk90298;  // 90298
	uint64_t unk902A0;  // 902A0
	uint64_t unk902A8;  // 902A8
	uint64_t unk902B0;  // 902B0
	uint64_t unk902B8;  // 902B8
	uint64_t unk902C0;  // 902C0
	uint64_t unk902C8;  // 902C8
	uint64_t unk902D0;  // 902D0
	uint64_t unk902D8;  // 902D8
	uint64_t unk902E0;  // 902E0
	uint64_t unk902E8;  // 902E8
	uint64_t unk902F0;  // 902F0
	uint64_t unk902F8;  // 902F8
	uint64_t unk90300;  // 90300
	uint64_t unk90308;  // 90308
	uint64_t unk90310;  // 90310
	uint64_t unk90318;  // 90318
	uint64_t unk90320;  // 90320
	uint64_t unk90328;  // 90328
	uint64_t unk90330;  // 90330
	uint64_t unk90338;  // 90338
	uint64_t unk90340;  // 90340
	uint64_t unk90348;  // 90348
	uint64_t unk90350;  // 90350
	uint64_t unk90358;  // 90358
	uint64_t unk90360;  // 90360
	uint64_t unk90368;  // 90368
	uint64_t unk90370;  // 90370
	uint64_t unk90378;  // 90378
	uint64_t unk90380;  // 90380
	uint64_t unk90388;  // 90388
	uint64_t unk90390;  // 90390
	uint64_t unk90398;  // 90398
	uint64_t unk903A0;  // 903A0
	uint64_t unk903A8;  // 903A8
	uint64_t unk903B0;  // 903B0
	uint64_t unk903B8;  // 903B8
	uint64_t unk903C0;  // 903C0
	uint64_t unk903C8;  // 903C8
	uint64_t unk903D0;  // 903D0
	uint64_t unk903D8;  // 903D8
	uint64_t unk903E0;  // 903E0
	uint64_t unk903E8;  // 903E8
	uint64_t unk903F0;  // 903F0
	uint64_t unk903F8;  // 903F8
	uint64_t unk90400;  // 90400
	uint64_t unk90408;  // 90408
	uint64_t unk90410;  // 90410
	uint64_t unk90418;  // 90418
	uint64_t unk90420;  // 90420
	uint64_t unk90428;  // 90428
	uint64_t unk90430;  // 90430
	uint64_t unk90438;  // 90438
	uint64_t unk90440;  // 90440
	uint64_t unk90448;  // 90448
	uint64_t unk90450;  // 90450
	uint64_t unk90458;  // 90458
	uint64_t unk90460;  // 90460
	uint64_t unk90468;  // 90468
	uint64_t unk90470;  // 90470
	uint64_t unk90478;  // 90478
	uint64_t unk90480;  // 90480
	uint64_t unk90488;  // 90488
	uint64_t unk90490;  // 90490
	PooledEntry* removed;             // 90498 (marks a freed slot)
	uint32_t count;                   // 904A0
};

PooledEntry* PooledEntryTable::FUN_1400f3960(uint64_t a_key)
{
	uint32_t remaining = count;
	uint32_t index = (uint32_t)(a_key >> 4) & 0x1FFF;
	PooledEntry* result = 0;
	for (uint32_t tries = 0x2000; remaining != 0 && tries != 0; --tries) {
		PooledEntry* entry = slots[index];
		if (!entry) {
			remaining = 0;
		} else if (entry != removed) {
			if (entry->key == a_key) {
				result = entry;
				remaining = 0;
			} else {
				--remaining;
			}
		}
		index = (index * 5 + 1) & 0x1FFF;
	}
	return result;
}
}   // namespace f4m_1400f3960

// @f4 0x1400f39e0
namespace f4m_1400f39e0 {
struct AllocationRecord
{
    size_t size;
    size_t alignment;
    void* heap;
    void* owner;
    void* caller;
    AllocationRecord* previous;
    AllocationRecord* next;
    const void* address;
};

struct AllocationTableState
{
    AllocationRecord* deletedBucket;
    uint32_t count;
};

struct AllocationTable
{
    AllocationRecord* buckets[1024];

    const AllocationTableState& GetState() const
    {
        const size_t stateOffset = 0x11498;
        return *reinterpret_cast<const AllocationTableState*>(
            reinterpret_cast<const char*>(this) + stateOffset);
    }
};

AllocationRecord* FUN_1400f39e0(const AllocationTable* table, const void* address)
{
    uint32_t remaining = table->GetState().count;
    uint32_t bucket = (reinterpret_cast<uintptr_t>(address) >> 4) & 1023;
    AllocationRecord* result = 0;
    uint32_t probes = 1024;
    while (remaining)
    {
        if (!probes)
            break;
        AllocationRecord* record = table->buckets[bucket];
        if (!record)
        {
            remaining = 0;
        }
        else if (record != table->GetState().deletedBucket)
        {
            if (record->address == address)
            {
                result = record;
                remaining = 0;
            }
            else
            {
                --remaining;
            }
        }
        bucket = (bucket * 5 + 1) & 1023;
        --probes;
    }
    return result;
}
}   // namespace f4m_1400f39e0

// @f4 0x1400f3a60
namespace f4m_1400f3a60 {
struct HashEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t key;
};

struct HashTable2048 {
    HashEntry* buckets[0x800];

    HashEntry* FUN_1400f3a60(uint64_t key);
};

HashEntry* HashTable2048::FUN_1400f3a60(uint64_t key) {
    const uint8_t* raw = reinterpret_cast<const uint8_t*>(this);
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(raw + 0x224A0);
    uint32_t idx = static_cast<uint32_t>((key >> 4) & 0x7FF);
    HashEntry* result = 0;
    for (uint32_t probes = 0x800; remaining != 0 && probes != 0; --probes) {
        HashEntry* entry = buckets[idx];
        if (!entry) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<HashEntry* const*>(raw + 0x22498)) {
            if (entry->key == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }
        idx = (idx * 5 + 1) & 0x7FF;
    }
    return result;
}
}   // namespace f4m_1400f3a60

// @f4 0x1400f3ae0
namespace f4m_1400f3ae0 {
struct Entry1400f3ae0 {
    char pad00[0x30];
    Entry1400f3ae0** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x2000 entries (probe: index * 5 + 1).
struct EntryTable1400f3ae0 {
    Entry1400f3ae0* slots[0x2000];   // 00000
    char pad10000[0x80498];
    Entry1400f3ae0* removed;        // 90498 (tombstone)
    uint32_t count;                 // 904A0

    void FUN_1400f3ae0(Entry1400f3ae0* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable1400f3ae0::FUN_1400f3ae0(Entry1400f3ae0* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    uint32_t tries = 0x2000;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry1400f3ae0* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x1fff;
        --tries;
    } while (found == 0x2000);
    Entry1400f3ae0** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace f4m_1400f3ae0

// @f4 0x1400f3b50
namespace f4m_1400f3b50 {
struct Entry1400f3b50 {
    char pad00[0x30];
    Entry1400f3b50** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x400 entries (probe: index * 5 + 1).
struct EntryTable1400f3b50 {
    Entry1400f3b50* slots[0x400];   // 00000
    char pad02000[0xf498];
    Entry1400f3b50* removed;        // 11498 (tombstone)
    uint32_t count;                 // 114A0

    void FUN_1400f3b50(Entry1400f3b50* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable1400f3b50::FUN_1400f3b50(Entry1400f3b50* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x3ff);
    uint32_t found = 0x400;
    uint32_t tries = 0x400;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry1400f3b50* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x3ff;
        --tries;
    } while (found == 0x400);
    Entry1400f3b50** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace f4m_1400f3b50

// @f4 0x1400f3bc0
namespace f4m_1400f3bc0 {
struct Entry1400f3bc0 {
    char pad00[0x30];
    Entry1400f3bc0** slot;  // 30 (where the table holds it)
    uint64_t key;           // 38
};

// An open-addressing table of 0x800 entries (probe: index * 5 + 1).
struct EntryTable1400f3bc0 {
    Entry1400f3bc0* slots[0x800];   // 00000
    char pad04000[0x1e498];
    Entry1400f3bc0* removed;        // 22498 (tombstone)
    uint32_t count;                 // 224A0

    void FUN_1400f3bc0(Entry1400f3bc0* entry);
};

// Insert `entry` into the first free (empty or removed) slot along its probe sequence.
void EntryTable1400f3bc0::FUN_1400f3bc0(Entry1400f3bc0* entry)
{
    uint32_t index = static_cast<uint32_t>((entry->key >> 4) & 0x7ff);
    uint32_t found = 0x800;
    uint32_t tries = 0x800;
    do
    {
        if (tries == 0)
        {
            break;
        }
        Entry1400f3bc0* current = slots[index];
        if (current == NULL || current == removed)
        {
            found = index;
        }
        index = (index * 5 + 1) & 0x7ff;
        --tries;
    } while (found == 0x800);
    Entry1400f3bc0** slot = &slots[found];
    entry->slot = slot;
    *slot = entry;
    ++count;
}
}   // namespace f4m_1400f3bc0

// @f4 0x1400f3c30
namespace f4m_1400f3c30 {
extern "C" {
    void FUN_1400f3c30(void* param_rcx, void* param_rdx);
}

struct ParamRDX {
    uint8_t unk00[0x30];
    uint64_t field_30;
};

struct ParamRCX {
    uint8_t unk00[0x90498];
    uint64_t field_90498;
    uint32_t unk904a0;
};

extern "C" void FUN_1400f3c30(void* param_rcx, void* param_rdx) {
    ParamRCX* self = (ParamRCX*)param_rcx;
    ParamRDX* target = (ParamRDX*)param_rdx;

    uint64_t val_to_store = self->field_90498;
    uint64_t* dest = (uint64_t*)target->field_30;
    *dest = val_to_store;

    target->field_30 = 0;
    self->unk904a0 -= 1;
}
}   // namespace f4m_1400f3c30

// @f4 0x1400f3c50
namespace f4m_1400f3c50 {
extern "C" {
    void FUN_1400f3c50(void* param_rcx, void* param_rdx);
}

struct ParamRDX {
    uint8_t unk00[0x30];
    uint64_t field_30;
};

struct ParamRCX {
    uint8_t unk00[0x11498];
    uint64_t field_11498;
    uint32_t field_114a0;
};

extern "C" void FUN_1400f3c50(void* param_rcx, void* param_rdx) {
    ParamRCX* self = (ParamRCX*)param_rcx;
    ParamRDX* target = (ParamRDX*)param_rdx;

    uint64_t val_to_store = self->field_11498;
    uint64_t* dest = (uint64_t*)target->field_30;
    *dest = val_to_store;

    target->field_30 = 0;
    self->field_114a0 -= 1;
}
}   // namespace f4m_1400f3c50

// @f4 0x1400f3c70
namespace f4m_1400f3c70 {
// The engine-wide store: the pending value and the number of queued entries.
struct PendingStoreSmall
{
    uint8_t unk0000[0x22498];
    void* pending;    // 22498
    uint32_t queued;  // 224A0
};

// Queue entry whose slot at 0x30 receives the store's pending value.
struct QueuedSlotEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** slot;   // 30
};

// Hands the store's pending value to the entry's slot, clears the slot and drops
// the store's queued count.
void FUN_1400f3c70(PendingStoreSmall* store, QueuedSlotEntry* entry)
{
    *entry->slot = store->pending;
    entry->slot = 0;
    --store->queued;
}
}   // namespace f4m_1400f3c70

// @f4 0x1400f3c90
namespace f4m_1400f3c90 {
extern "C" {
    typedef uint32_t (__stdcall *PFN_WaitForSingleObject)(void* hHandle, uint32_t dwMilliseconds);
    extern PFN_WaitForSingleObject DAT_142c172a8;
}

bool FUN_1400f3c90(void* param_rcx)
{
    void* handle = *reinterpret_cast<void**>(param_rcx);
    uint32_t result = DAT_142c172a8(handle, 0);

    return (result == 0);
}
}   // namespace f4m_1400f3c90

// @f4 0x1400f3e50
namespace f4m_1400f3e50 {
extern "C" void* FUN_1400e7680(void* self);
extern "C" void FUN_1400f2300(void* self);

extern "C" void FUN_1400f3e50(void* self, void* ptr)
{
    if (ptr == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90490)) {
        void* result = FUN_1400e7680(ptr);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x90490) = result;
    }
    FUN_1400f2300(ptr);
}
}   // namespace f4m_1400f3e50

// @f4 0x1400f3e90
namespace f4m_1400f3e90 {
extern "C" void* FUN_1400e76f0(void* self);
extern "C" void FUN_1400f24a0(void* self);

extern "C" void FUN_1400f3e90(void* self, void* node)
{
    if (node == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x11490)) {
        void* result = FUN_1400e76f0(node);
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x11490) = result;
    }
    FUN_1400f24a0(node);
}
}   // namespace f4m_1400f3e90

// @f4 0x1400f3ed0
namespace f4m_1400f3ed0 {
// The owner of the cached tree node: only the cache slot this wrapper touches.
// src: reasoned name
struct TreeOwner
{
    uint8_t m_auGap00[0x22490];  // 0x00
    void* m_pCachedNode;         // 0x22490
};

extern "C" void* FUN_1400e7760(void* node);
extern "C" void FUN_1400f2640(void* node);

// Refreshes the cached node when it is the one being re-inserted, then inserts
// the node into its tree.  src: reasoned name
void FUN_1400f3ed0(TreeOwner* self, void* node)
{
    if (node == self->m_pCachedNode)
        self->m_pCachedNode = FUN_1400e7760(node);

    FUN_1400f2640(node);
}
}   // namespace f4m_1400f3ed0

// @f4 0x1400f3f60
namespace f4m_1400f3f60 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundaryC00(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0xc00) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0xc00);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1400f3f60

// @f4 0x1400f3fd0
namespace f4m_1400f3fd0 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1400f3fd0
