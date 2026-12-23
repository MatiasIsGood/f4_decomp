// src/f4staging/f4blk_140c90000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x140c95080
namespace f4m_140c95080 {
extern "C" void FUN_141ac8a60(void* self, int value);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_140c95080 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* unk20;
};

extern "C" void FUN_140c95080(Cls_140c95080* self, uint8_t* flag, uint8_t freeAll)
{
    void* block = self->unk20;
    if (block != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            uint8_t* p = static_cast<uint8_t*>(block) + 0x10;
            do {
                --count;
                if (*reinterpret_cast<void**>(p) != nullptr) {
                    void* item = *reinterpret_cast<void**>(p - 8);
                    if (item != nullptr) {
                        if (*flag != 0) {
                            FUN_141ac8a60(item, 0x12c);
                        }
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, item, false);
                    }
                    *reinterpret_cast<void**>(p) = nullptr;
                }
                p += 0x18;
            } while (count != 0);
        }
        if (freeAll != 0) {
            void* blk = self->unk20;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, blk, false);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_140c95080

// @f4 0x140c95190
namespace f4m_140c95190 {
struct RefCountedObject_140c95190
{
    long refCount;
    uint64_t unk08;
    uint64_t unk10;
};

struct RefTableEntry_140c95190
{
    uint64_t unk00;
    RefCountedObject_140c95190* object;
    int64_t unk10;
};

struct RefTable_140c95190
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    RefTableEntry_140c95190* entries;
};

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_140c94430(void*, void**);
void FUN_140c2c9e0(void*);
void FUN_141b0f450(uint64_t*, int*);
void FUN_141b0f2e0(uint64_t*, void*, int);



int FUN_140c95190(RefTable_140c95190* self, void* unused, bool freeAll)
{
    RefTableEntry_140c95190* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                RefCountedObject_140c95190* object = entry->object;
                struct FlagBox { uint8_t f; };
                FlagBox box = {};
                void* holder = &box.f;
                FUN_140c94430(&object->unk10, &holder);
                entry->unk10 = 0;
                object = entry->object;
                if (object != nullptr && _InterlockedDecrement(&object->refCount) == 0)
                {
                    FUN_140c2c9e0(&object->unk10);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, object, 0);
                }
            }
            ++entry;
        }
        if (freeAll)
        {
            RefTableEntry_140c95190* released = self->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace f4m_140c95190

// @f4 0x140c952a0
namespace f4m_140c952a0 {
// src: RTTI
class BGSSoundCategorySnapshot : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundCategorySnapshot; returns whether the read worked.
bool FUN_140c952a0(Reader* reader, BGSSoundCategorySnapshot** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSSoundCategorySnapshot*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140c952a0

// @f4 0x140c95300
namespace f4m_140c95300 {
// src: RTTI
class BGSMusicType : public TESForm {
};

struct Reader;
bool FUN_140d06bc0(Reader* reader, uint32_t* formID);
TESForm* FUN_140152c90(uint32_t formID);

// Reads a form id and resolves it to a BGSMusicType; returns whether the read worked.
bool FUN_140c95300(Reader* reader, BGSMusicType** out)
{
    uint32_t formID = 0;
    bool result = FUN_140d06bc0(reader, &formID);
    *out = dynamic_cast<BGSMusicType*>(FUN_140152c90(formID));
    return result;
}
}   // namespace f4m_140c95300

// @f4 0x140c95370
namespace f4m_140c95370 {
namespace BSTArrayInternal
{
    void SwapElements(void* apFirst, void* apSecond, void* apTemp, unsigned int auiSize);
}

namespace TESAudio
{
    namespace
    {
        struct SnapshotEntry
        {
            const void* pSnapshot;
            float fPriority;
            uint32_t uiOrder;
        };

        struct SnapshotCompareFunctor
        {
        };

        // Matches the entry that refers to the captured snapshot.
        struct SnapshotMatch
        {
            bool operator()(const SnapshotEntry& arEntry) const { return arEntry.pSnapshot == *ppSnapshot; }

            const void* const* ppSnapshot;
        };
    }
}

class SnapshotEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESAudio::SnapshotEntry& operator[](uint32_t auiIndex) { return static_cast<TESAudio::SnapshotEntry*>(data)[auiIndex]; }
};

class SnapshotHeap : public TESAudio::SnapshotCompareFunctor
{
public:
    bool FUN_140c95370(const TESAudio::SnapshotMatch& arFunctor);
    void FUN_140c9c680(uint32_t auiIndex);

    SnapshotEntryArray HeapArray;
};

// Removes the first entry the functor matches, keeping the heap ordered.
bool SnapshotHeap::FUN_140c95370(const TESAudio::SnapshotMatch& arFunctor)
{
    bool removed = false;
    uint32_t count = HeapArray.size;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (arFunctor(HeapArray[i]))
        {
            uint32_t last = count - 1;
            if (i == last)
            {
                HeapArray.size = last;
            }
            else
            {
                char temp[sizeof(TESAudio::SnapshotEntry)];
                BSTArrayInternal::SwapElements(&HeapArray[i], &HeapArray[last], temp, sizeof(TESAudio::SnapshotEntry));
                --HeapArray.size;
                FUN_140c9c680(i);
            }
            removed = true;
            count = HeapArray.size;
            i = count;
        }
    }

    return removed;
}
}   // namespace f4m_140c95370

// @f4 0x140c95420
namespace f4m_140c95420 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool target_140c95420(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95420

// @f4 0x140c95490
namespace f4m_140c95490 {
void EraseOrderedInlineRangeOfItemSize8(uint8_t* arr, uint32_t idx, uint32_t count);

struct InlineArr_140c95420 {
    uint32_t flags;
    uint32_t unk04;
    union {
        uint64_t* ptr;
        uint64_t inlineBuf[2];
    };
    uint32_t size;
};

bool FUN_140c95490(InlineArr_140c95420* self, const uint64_t& val) {
    int32_t found = -1;
    for (uint32_t i = 0; i < self->size && found == -1; ++i) {
        uint64_t* p = (self->flags & 0x80000000u) ? self->inlineBuf : self->ptr;
        if (p[i] == val) {
            found = (int32_t)i;
        }
    }
    if (found != -1) {
        EraseOrderedInlineRangeOfItemSize8((uint8_t*)self, (uint32_t)found, 1);
    }
    return found != -1;
}
}   // namespace f4m_140c95490

// @f4 0x140c95500
namespace f4m_140c95500 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_140c9baf0(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140c95500(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140c9baf0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95500

// @f4 0x140c95670
namespace f4m_140c95670 {
struct ScatterEntry_140c95670 {
    uint64_t key;
    ScatterEntry_140c95670* next;

    ScatterEntry_140c95670(const uint64_t& newKey, ScatterEntry_140c95670* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95670;
extern ScatterEntry_140c95670* FUN_140c9bb50(ScatterTable_140c95670* table, ScatterEntry_140c95670* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_140c95670 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95670* sentinel;

    // src: reasoned name (insert 8-byte key into scatter set without growing)
    bool InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key);
};

bool ScatterTable_140c95670::InsertEntry(ScatterEntry_140c95670* entries, uint32_t hash, const uint64_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95670* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95670(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95670* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c95670* freeEntry = FUN_140c9bb50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_140c95670* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95670(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95670), entry, sizeof(ScatterEntry_140c95670));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95670(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95670

// @f4 0x140c957a0
namespace f4m_140c957a0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140c9bba0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140c957a0(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140c957a0(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140c9bba0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c957a0

// @f4 0x140c95910
namespace f4m_140c95910 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_140c9bc00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140c95910(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140c9bc00(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140c95910

// @f4 0x140c95a80
namespace f4m_140c95a80 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_140c9bc60(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_140c95a80(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_140c95a80(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_140c9bc60(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95a80

// @f4 0x140c95bf0
namespace f4m_140c95bf0 {
struct RefObj_140c95bf0 {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);
void FUN_140c2c9e0(uint64_t* m);
}

struct SmartPtr_140c95bf0 {
    RefObj_140c95bf0* ptr;

    __forceinline SmartPtr_140c95bf0& operator=(const SmartPtr_140c95bf0& other) {
        RefObj_140c95bf0* old = ptr;
        RefObj_140c95bf0* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_140c2c9e0(&old->member10);
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_140c95bf0(const SmartPtr_140c95bf0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_140c95bf0 {
    uint32_t key;
    SmartPtr_140c95bf0 value;
    ScatterEntry_140c95bf0* next;

    ScatterEntry_140c95bf0(const uint32_t& newKey, const SmartPtr_140c95bf0& newValue, ScatterEntry_140c95bf0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140c95bf0;
extern ScatterEntry_140c95bf0* FUN_140c9bcc0(ScatterTable_140c95bf0* table, ScatterEntry_140c95bf0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c95bf0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95bf0* sentinel;

    bool SetAt(ScatterEntry_140c95bf0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95bf0* value);
};

// src: PC_PDB_2019 0x140c95bf0
bool ScatterTable_140c95bf0::SetAt(ScatterEntry_140c95bf0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95bf0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95bf0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95bf0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95bf0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140c95bf0* freeEntry = FUN_140c9bcc0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140c95bf0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95bf0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95bf0), entry, sizeof(ScatterEntry_140c95bf0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95bf0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95bf0

// @f4 0x140c95dd0
namespace f4m_140c95dd0 {
struct RefCounted_140c95dd0 {
    volatile long refCount;
};

struct SmartPtr_140c95dd0 {
    RefCounted_140c95dd0* ptr;

    SmartPtr_140c95dd0(const SmartPtr_140c95dd0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    SmartPtr_140c95dd0 value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(const uint32_t& newKey, const SmartPtr_140c95dd0& newValue, BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel;
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_140c98f90(SmartPtr_140c95dd0* dst, const SmartPtr_140c95dd0* src);

struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* sentinel;

    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);

    // src: reasoned name (insert key / smart-pointer entry into scatter table without growing)
    bool InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value);
};

bool BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::InsertEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries, uint32_t hash, const uint32_t* key, const SmartPtr_140c95dd0* value) {
    bool result = false;
    if (entries) {
        BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_140c98f90(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* freeEntry = GetNewEntry(entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry), entry, sizeof(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry));
                        home->next = freeEntry;
                        new (entry) BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95dd0

// @f4 0x140c95f60
namespace f4m_140c95f60 {
struct ScatterEntry_140c95f60 {
    uint32_t key;
    ScatterEntry_140c95f60* next;
    ScatterEntry_140c95f60(const uint32_t& newKey, ScatterEntry_140c95f60* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_140c95f60;
extern ScatterEntry_140c95f60* FUN_140c9bd80(ScatterTable_140c95f60* table, ScatterEntry_140c95f60* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140c95f60 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140c95f60* sentinel;
    bool SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key);
};

// src: PC_PDB_2019 0x140c95f60
bool ScatterTable_140c95f60::SetAt(ScatterEntry_140c95f60* entries, uint32_t hash, const uint32_t* key) {
    bool result = false;
    if (entries) {
        ScatterEntry_140c95f60* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140c95f60(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140c95f60* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140c95f60* freeEntry = FUN_140c9bd80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140c95f60* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140c95f60(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140c95f60), entry, sizeof(ScatterEntry_140c95f60));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140c95f60(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140c95f60
