// src/f4staging/f4blk_140280000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSSimpleList.h"

// @f4 0x14028a120
namespace f4m_14028a120 {
struct Result1;

struct Member140_Result1
{
	char data[0x8];
};

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	Member140_Result1 k140;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142c69cb8[];
void FUN_141b0f450(void*, void*);
void FUN_1424c1f50(Result1*);
void FUN_14077ff40(void*);
void FUN_140780110(void*);

Result1* FUN_14028a120()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x190, 0, false));
	if (r1)
	{
	FUN_1424c1f50(r1);
	r1->pVtable = DAT_142c69cb8;
	FUN_14077ff40(&r1->k140);
	FUN_140780110(&r1->k140);
	return r1;
	}
	return r1;
}
}   // namespace f4m_14028a120

// @f4 0x14028a1d0
namespace f4m_14028a1d0 {
class QuestPathingRequest
{
public:
    virtual ~QuestPathingRequest();
};

class QuestPathingRequestCreator
{
public:
    void FUN_14028a1d0(QuestPathingRequest* item);
};

void QuestPathingRequestCreator::FUN_14028a1d0(QuestPathingRequest* item)
{
    delete item;
}
}   // namespace f4m_14028a1d0

// @f4 0x14028a1f0
namespace f4m_14028a1f0 {
void FUN_14028a1f0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14028a1f0

// @f4 0x14028a200
namespace f4m_14028a200 {
void FUN_14028a200(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_14028a200

// @f4 0x14028a210
namespace f4m_14028a210 {
struct Obj { char m_pad[1]; };
Obj* FUN_14028a210(Obj* self) { return (Obj*)((char*)self + 0xd0); }
}   // namespace f4m_14028a210

// @f4 0x14028a220
namespace f4m_14028a220 {
void *FUN_14028a220(void **self)
{
    return *self;
}
}   // namespace f4m_14028a220

// @f4 0x14028a230
namespace f4m_14028a230 {
// Reasoned: whether the 2-bit state in bits 2-3 of the flags at 0xd8 is 1.
struct FUN_14028a230_Object
{
    bool FUN_14028a230() const;

    uint8_t           unk00[0xd8];
    volatile uint32_t flags; // 0xd8, updated by other threads
};

bool FUN_14028a230_Object::FUN_14028a230() const
{
    return (flags & 0xC) == 4;
}
}   // namespace f4m_14028a230

// @f4 0x14028a240
namespace f4m_14028a240 {
struct FUN_14028a240_Entry
{
    uint8_t data[0x38];
};

// Reasoned: a BSTArray (data at 0x00, size at 0x10); its last entry.
struct FUN_14028a240_Array
{
    FUN_14028a240_Entry* FUN_14028a240();

    FUN_14028a240_Entry* data;     // 0x00
    uint64_t      capacity; // 0x08
    uint32_t      size;     // 0x10
};

FUN_14028a240_Entry* FUN_14028a240_Array::FUN_14028a240()
{
    return &data[size - 1];
}
}   // namespace f4m_14028a240

// @f4 0x14028a250
namespace f4m_14028a250 {
// BSTScatterTableEntry<uint, IBSTCreator<BSPathingRequest>*>: one slot of the hash table.
struct UintIBSTCreatorBSPathingRequestEntry {
    uint32_t key;
    void* value;
    UintIBSTCreatorBSPathingRequestEntry* next;
};

// BSTScatterTableKernel for keys uint and values IBSTCreator<BSPathingRequest>*: the counts of a hash table.
struct UintIBSTCreatorBSPathingRequestEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIBSTCreatorBSPathingRequestEntry* FUN_14028a250(UintIBSTCreatorBSPathingRequestEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIBSTCreatorBSPathingRequestEntry* UintIBSTCreatorBSPathingRequestEntryKernel::FUN_14028a250(UintIBSTCreatorBSPathingRequestEntry* entries)
{
    UintIBSTCreatorBSPathingRequestEntry* entry = nullptr;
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
}   // namespace f4m_14028a250

// @f4 0x14028a2b0
namespace f4m_14028a2b0 {
// BSTScatterTableEntry<uint, IPathBuilderFactoryBase*>: one slot of the hash table.
struct UintIPathBuilderFactoryBaseEntry {
    uint32_t key;
    void* value;
    UintIPathBuilderFactoryBaseEntry* next;
};

// BSTScatterTableKernel for keys uint and values IPathBuilderFactoryBase*: the counts of a hash table.
struct UintIPathBuilderFactoryBaseEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintIPathBuilderFactoryBaseEntry* FUN_14028a2b0(UintIPathBuilderFactoryBaseEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintIPathBuilderFactoryBaseEntry* UintIPathBuilderFactoryBaseEntryKernel::FUN_14028a2b0(UintIPathBuilderFactoryBaseEntry* entries)
{
    UintIPathBuilderFactoryBaseEntry* entry = nullptr;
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
}   // namespace f4m_14028a2b0

// @f4 0x14028a3f0
namespace f4m_14028a3f0 {
// Does nothing (an empty override or callback).
void FUN_14028a3f0()
{
}
}   // namespace f4m_14028a3f0

// @f4 0x14028a400
namespace f4m_14028a400 {
// Does nothing (an empty override or callback).
void FUN_14028a400()
{
}
}   // namespace f4m_14028a400

// @f4 0x14028a410
namespace f4m_14028a410 {
// src: PC_PDB_2019 0x14028a410
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingRequest>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingRequest;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436df220;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436df220), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingRequest>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e222c;
extern uint32_t DAT_1458e2858;
extern FactoryInstance DAT_1458e2230;
void FUN_142b61c20();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e222c;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e222c, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e222c;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2858 & 1))
    {
        DAT_1458e2858 |= 1;
        new (&DAT_1458e2230) FactoryInstance;
        atexit(FUN_142b61c20);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e222c = 2;
    }
    return DAT_1458e2230;
}
}   // namespace f4m_14028a410

// @f4 0x14028a4f0
namespace f4m_14028a4f0 {
// src: PC_PDB_2019 0x14028a4f0
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IPathBuilderFactoryBase,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IPathBuilderFactoryBase;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_1436df21c;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_1436df21c), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=1?1:N<=2?2:N<=4?4:N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IPathBuilderFactoryBase, 48, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_1458e1bfc;
extern uint32_t DAT_1458e2228;
extern FactoryInstance DAT_1458e1c00;
void FUN_142b61c30();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_1458e1bfc;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_1458e1bfc, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_1458e1bfc;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_1458e2228 & 1))
    {
        DAT_1458e2228 |= 1;
        new (&DAT_1458e1c00) FactoryInstance;
        atexit(FUN_142b61c30);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_1458e1bfc = 2;
    }
    return DAT_1458e1c00;
}
}   // namespace f4m_14028a4f0

// @f4 0x14028a690
namespace f4m_14028a690 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_14028a690(Arg* first, Arg* second);
};

void FUN_14028ab10(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_14028a690(Arg* first, Arg* second)
{
    FUN_14028ab10(&member, first, &second);
    return true;
}
}   // namespace f4m_14028a690

// @f4 0x14028a6b0
namespace f4m_14028a6b0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_14028a6b0(Arg* first, Arg* second);
};

void FUN_14028aba0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_14028a6b0(Arg* first, Arg* second)
{
    FUN_14028aba0(&member, first, &second);
    return true;
}
}   // namespace f4m_14028a6b0

// @f4 0x14028a6d0
namespace f4m_14028a6d0 {
// A bucket in the hash table: a 32-bit key, an associated value and the next bucket in the chain.
// src: reasoned from the table layout in the binary (0x18-byte stride).
struct Bucket {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    Bucket* next;
};

// The table keeps an inline array of 64 buckets and a pointer to the bucket array in use.
// src: reasoned from the 0x600-byte inline array and the pointer at offset 0x618.
struct HashTable {
    uint32_t unk00;
    uint32_t count;
    uint32_t capacity8;
    uint32_t capacityC;
    uint64_t unk10;
    Bucket inlineBuckets[64];
    Bucket* buckets;
};

void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t seed);
void FUN_14028a870(HashTable* self, Bucket* table, uint32_t hash, Bucket* item);

void FUN_14028a6d0(HashTable* self) {
    uint32_t oldCount = self->count;
    Bucket* oldBuckets = self->buckets;

    uint32_t newCap = oldCount ? oldCount + oldCount : 0x40;

    Bucket* base = self->inlineBuckets;
    self->count = newCap;
    self->capacity8 = newCap;
    self->buckets = base;
    self->capacityC = newCap;

    uint32_t n;
    if (self->buckets && newCap) {
        n = newCap;
        Bucket* p = base;
        while (n--) {
            p->next = nullptr;
            ++p;
        }
    }

    if (oldBuckets) {
        n = oldCount;
        Bucket* b = oldBuckets;
        while (n--) {
            if (b->next) {
                uint32_t hash;
                FUN_141b107a0(&hash, b->key, 0);
                FUN_14028a870(self, self->buckets, hash, b);
            }
            ++b;
        }
    }
}
}   // namespace f4m_14028a6d0

// @f4 0x14028a780
namespace f4m_14028a780 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_14028a9c0(void* table, void* entries, uint32_t hash, void* entry);

void FUN_14028a780(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_14028a9c0(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_14028a780

// @f4 0x14028a870
namespace f4m_14028a870 {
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

extern ScatterEntry* FUN_14028a250(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14028a870(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14028a250(table, entries);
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
}   // namespace f4m_14028a870

// @f4 0x14028a9c0
namespace f4m_14028a9c0 {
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

extern ScatterEntry* FUN_14028a2b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14028a9c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14028a2b0(table, entries);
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
}   // namespace f4m_14028a9c0

// @f4 0x14028ab10
namespace f4m_14028ab10 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140288f90(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_14028a6d0(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_14028ab10(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140288f90(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_14028a6d0(a_map);
	}
}
}   // namespace f4m_14028ab10

// @f4 0x14028aba0
namespace f4m_14028aba0 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140289100(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_14028a780(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_14028aba0(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140289100(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_14028a780(a_map);
	}
}
}   // namespace f4m_14028aba0

// @f4 0x14028ad10
namespace f4m_14028ad10 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state) throw();

class MemoryManager
{
public:
    void* Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class TESForm_FUN_140151e30
{
public:
    TESForm_FUN_140151e30() throw();
    virtual ~TESForm_FUN_140151e30();

    char pad08[0x1A - 0x8];
    uint8_t formType;           // 0x1A
    char pad1B[0x20 - 0x1B];
};

class TESRegionDataList
{
public:
    TESRegionDataList(bool flag) throw();
    char data[0x18];
};

class TESRegionPointList;
class TESWorldSpace;
class TESWeather;

struct NiColor
{
    NiColor() : r(0.0f), g(0.0f), b(0.0f) {}
    float r;
    float g;
    float b;
};

// src: RTTI (class name)
class TESRegion : public TESForm_FUN_140151e30
{
public:
    TESRegion();
    virtual ~TESRegion();

    static BSSimpleList<TESRegionPointList*>* InitList(BSSimpleList<TESRegionPointList*>* node)
    {
        node->m_item = 0;
        node->m_pkNext = 0;
        return node;
    }

    TESRegionDataList* pDataList;                   // 0x20
    BSSimpleList<TESRegionPointList*>* pPointLists; // 0x28
    TESWorldSpace* pWorldSpace;                     // 0x30
    TESWeather* pCurrentWeather;                    // 0x38
    NiColor EmittanceColor;                         // 0x40
    float LODDistanceModifier;                      // 0x4c
    float OcclusionAccuracy;                        // 0x50
};

// src: PC_PDB_2019 0x14028ad10
TESRegion::TESRegion()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* dataList = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x18, 0, false);
    pDataList = dataList ? new (dataList) TESRegionDataList(true) : 0;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    BSSimpleList<TESRegionPointList*>* list = (BSSimpleList<TESRegionPointList*>*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x10, 0, false);
    pPointLists = list ? InitList(list) : 0;
    formType = 0x3d;
    pWorldSpace = 0;
    pCurrentWeather = 0;
    LODDistanceModifier = 0.0f;
    OcclusionAccuracy = 0.0f;
}
}   // namespace f4m_14028ad10

// @f4 0x14028adf0
namespace f4m_14028adf0 {
// Forward declarations from DECLS.txt
extern const unsigned char DAT_142c69de8[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// Forward declarations for callees
void FUN_140152030(void* pObj);
void FUN_14028bd60(void* pObj);
void FUN_14028d500(void* pObj);
void FUN_140297040(void* pObj);
void FUN_141b0f2e0(void* cbuffer, void* ptr, int isStack);
void FUN_141b0f450(void* cbuffer, void* pFence);

// BSSimpleList node (offsets from disassembly)
struct BSSimpleList_Node {
    void* m_item;
    void* m_pkNext;
};

// TESRegion layout (from PDB 1.10.155)
struct TESRegion {
    void* vtable;
    char pad8[0x18];
    void* pDataList;
    BSSimpleList_Node* pPointLists;
};

// TESRegion::~TESRegion  // src: PDB 1.10.155
void FUN_14028adf0(TESRegion* pThis) {
    void* pDataList = pThis->pDataList;
    pThis->vtable = (void*)DAT_142c69de8;

    if (pDataList != nullptr) {
        FUN_14028d500(pDataList);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, pDataList, 0);
    }

    BSSimpleList_Node* pPointLists = pThis->pPointLists;
    if (pPointLists != nullptr) {
        void* i = pPointLists->m_item;
        if (i != nullptr) {
            do {
                void* m_pkNext = pPointLists->m_pkNext;
                if (m_pkNext != nullptr) {
                    pPointLists->m_pkNext = ((BSSimpleList_Node*)m_pkNext)->m_pkNext;
                    pPointLists->m_item = ((BSSimpleList_Node*)m_pkNext)->m_item;
                    ((BSSimpleList_Node*)m_pkNext)->m_pkNext = nullptr;
                    FUN_14028bd60(m_pkNext);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, m_pkNext, 0);
                } else {
                    pPointLists->m_item = nullptr;
                }

                if (i != nullptr) {
                    FUN_140297040(i);
                    if (DAT_1438cce00 != 2) {
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(DAT_1438cc980, i, 0);
                }

                pPointLists = pThis->pPointLists;
                i = pPointLists->m_item;
            } while (i != nullptr);
        }

        pPointLists = pThis->pPointLists;
        if (pPointLists != nullptr) {
            FUN_14028bd60(pPointLists);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, pPointLists, 0);
        }
    }

    FUN_140152030(pThis);
}
}   // namespace f4m_14028adf0

// @f4 0x14028af80
namespace f4m_14028af80 {
// src: RTTI (TESRegion). Loads a region record from the plugin file: reads
// every chunk, then drops region data entries that are no longer valid.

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

struct TESRegionData;

struct RegionDataNode
{
    TESRegionData*  item;
    RegionDataNode* next;
};

class RegionDataManager
{
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void LoadChunk(TESFile* file, void* region);
};

struct DataHandler
{
    uint8_t unk0000[0x1010];
    uint8_t loading;                    // +0x1010
    uint8_t unk1011[7];
    RegionDataManager* regionManager;   // +0x1018
};

class TESRegion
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

    bool FUN_14028af80(TESFile* file);

    uint64_t unk08;
    uint32_t flags;              // +0x10
    uint32_t unk14;
    uint64_t unk18[2];
    RegionDataNode* dataList;    // +0x28
    uint64_t worldSpace;         // +0x30
    uint64_t unk38[2];
    uint32_t unk48;
    uint32_t mapColor;           // +0x4c
    uint32_t distance;           // +0x50
};

uint8_t FUN_1401312a0(TESFile* file);
void    FUN_140154520(TESRegion* form, TESFile* file);
void    FUN_140153d70(TESRegion* form, uint32_t value);
int32_t FUN_1401316e0(TESFile* file);
bool    FUN_140131730(TESFile* file);
bool    FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void    FUN_140154230(TESRegion* form, TESFile* file);
void    FUN_141b0ecc0(ScrapBuffer* buffer, uint32_t size, uint32_t align);
void    FUN_141b0ed40(ScrapBuffer* buffer);
void    FUN_140051400(void* objectTemplate, TESFile* file);
void    FUN_1401544d0(TESRegion* form, TESFile* file);
void    FUN_1402970b0(TESRegionData* data, TESFile* file);
TESRegionData* FUN_140297000(void* memory, bool flag);
void    FUN_1402972d0(TESRegionData* data, uint32_t type);
bool    FUN_140298090(TESRegionData* data, bool flag);
void    FUN_140297040(TESRegionData* data);
void    FUN_14028bd60(RegionDataNode* node);
void    FUN_140493220(uint64_t worldSpace, bool flag);
void    FUN_141b0f450(void* heap, uint32_t* state);
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern DataHandler* DAT_1458cf080;

inline RegionDataNode* InitNode(RegionDataNode* node, TESRegionData* item)
{
    node->item = item;
    node->next = 0;
    return node;
}

bool TESRegion::FUN_14028af80(TESFile* file)
{
    TESRegionData* current = 0;
    if (FUN_1401312a0(file) != 0x3d)
        return false;
    FUN_140154520(this, file);
    FUN_140153d70(this, 0);
    int32_t chunk = FUN_1401316e0(file);
    while (chunk) {
        switch (chunk) {
        case 0x44534452: case 0x41534452: case 0x424f4452: case 0x4a4f4452: case 0x4e4c4452: case 0x4e4f4349:
        case 0x504d4452: case 0x4f4d4452: case 0x53474452: case 0x54414452: case 0x544f4452: case 0x54574452:
            DAT_1458cf080->regionManager->LoadChunk(file, this);
            break;
        case 0x44414d56:
            FUN_140154230(this, file);
            break;
        case 0x44494445:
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
        case 0x444c5052:
            if (current)
                FUN_1402970b0(current, file);
            break;
        case 0x444e424f:
            LoadBounds(file);
            break;
        case 0x4554424f:
        case 0x4c4d424f:
        case 0x544c424f:
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    FUN_140051400(objectTemplate, file);
            }
            break;
        case 0x4d414e41:
            FUN_1401317f0(file, &distance, 4);
            break;
        case 0x494c5052:
            {
                uint32_t type = 0;
                FUN_1401317f0(file, &type, 4);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                void* mem = DAT_1438cc980.Allocate(0x38, 0, false);
                current = mem ? FUN_140297000(mem, true) : 0;
                FUN_1402972d0(current, type);
                if (current) {
                    RegionDataNode* node = dataList;
                    while (node->next)
                        node = node->next;
                    if (node->item) {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        RegionDataNode* added = (RegionDataNode*)DAT_1438cc980.Allocate(0x10, 0, false);
                        node->next = added ? InitNode(added, current) : 0;
                    } else {
                        node->item = current;
                    }
                }
            }
            break;
        case 0x4d414e57:
            {
                uint32_t id = 0;
                FUN_1401317f0(file, &id, 4);
                worldSpace = id;
                if (worldSpace && (bool)((flags >> 6) & 1) && !DAT_1458cf080->loading)
                    FUN_140493220(worldSpace, true);
            }
            break;
        case 0x4d444c52:
            FUN_1401317f0(file, &mapColor, 4);
            break;
        case 0x4e525450:
            LoadPattern(file);
            break;
        case 0x50435453:
            FUN_1401544d0(this, file);
            break;
        }
        if (!FUN_140131730(file))
            break;
        chunk = FUN_1401316e0(file);
    }

    RegionDataNode* node = dataList;
    while (node && node->item) {
        if (!FUN_140298090(node->item, true)) {
        TESRegionData* data = node->item;
        RegionDataNode* list = dataList;
        if (data) {
            RegionDataNode* second = list->next;
            if (second || list->item) {
                RegionDataNode* cur = list;
                RegionDataNode* prev = cur;
                for (; cur; prev = cur, cur = cur->next) {
                    if (cur->item == data)
                        break;
                }
                if (cur) {
                    if (cur == list) {
                        if (second) {
                            list->next = second->next;
                            list->item = second->item;
                            second->next = 0;
                            FUN_14028bd60(second);
                            if (DAT_1438cce00 != 2)
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            DAT_1438cc980.Deallocate(second, false);
                        } else {
                            list->item = 0;
                        }
                    } else {
                        prev->next = cur->next;
                        cur->next = 0;
                        FUN_14028bd60(cur);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        DAT_1438cc980.Deallocate(cur, false);
                    }
                }
            }
            FUN_140297040(data);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            DAT_1438cc980.Deallocate(data, false);
        }
        node = dataList;
        } else {
            node = node->next;
        }
    }
    return true;
}
}   // namespace f4m_14028af80
