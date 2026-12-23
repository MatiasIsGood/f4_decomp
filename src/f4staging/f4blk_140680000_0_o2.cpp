// src/f4staging/f4blk_140680000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x140680a20
namespace f4m_140680a20 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_140680a20
{
    explicit BSAutoWriteLock_140680a20(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_140680a20() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed) throw();

struct Table_140680a20
{
    char pad00[0x20];
    void* entries;          // 0x20
    bool FUN_140680c10(void* entries, uint32_t hash, const uint64_t* key, void* out) throw();
};

struct Registry_140680a20
{
    char pad00[8];
    Table_140680a20 table;  // 0x08
    BSReadWriteLock lock;   // 0x30

    bool FUN_140680a20(const uint64_t* key);
};

bool Registry_140680a20::FUN_140680a20(const uint64_t* key)
{
    BSAutoWriteLock_140680a20 guard(&lock);
    Table_140680a20* t = &table;
    uint32_t hash;
    FUN_141b10830(hash, *key, 0);
    bool out;
    return t->FUN_140680c10(t->entries, hash, key, &out);
}
}   // namespace f4m_140680a20

// @f4 0x140680ab0
namespace f4m_140680ab0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458d08a0;
void FUN_1400f2d90(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140680ab0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_1400f2d90(&DAT_1458d08a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140680ab0

// @f4 0x140680b40
namespace f4m_140680b40 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458d08a0;

void FUN_1400ee940(DispatchSink* sink, Record* record);

bool FUN_140680b40(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458d08a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400ee940(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140680b40

// @f4 0x140680b90
namespace f4m_140680b90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d08a0;

void FUN_1400ee940(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140680b90(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d08a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee940(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140680b90

// @f4 0x140680d40
namespace f4m_140680d40 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;
};

struct RefPtr_140680d40
{
    NiRefObject* object;

    RefPtr_140680d40& operator=(NiRefObject* rhs)
    {
        NiRefObject* old = object;
        if (old != rhs)
        {
            if (rhs)
                _InterlockedIncrement(&rhs->refCount);
            object = rhs;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis();
        }
        return *this;
    }
};

struct HashEntry
{
    unsigned __int64 key;
    NiRefObject* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned __int64 free;
    HashEntry* eol;

    bool Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140680d40& out);
};

bool HashTable::Get(HashEntry* entries, unsigned int hash, const unsigned __int64* key, RefPtr_140680d40& out)
{
    HashEntry* found = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != eol);
        }
    }
    bool result = found != 0;
    if (result)
        out = found->value;
    return result;
}
}   // namespace f4m_140680d40

// @f4 0x140680ec0
namespace f4m_140680ec0 {
struct FixedStr_140680ec0;
extern "C" void FUN_141b41d70(FixedStr_140680ec0* dst, const FixedStr_140680ec0* src);

struct FixedStr_140680ec0 {
    void* pData;
    __forceinline FixedStr_140680ec0(const FixedStr_140680ec0& o) { FUN_141b41d70(this, &o); }
};

struct NiObj_140680ec0 {
    virtual ~NiObj_140680ec0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_140680ec0 {
    NiObj_140680ec0* ptr;

    __forceinline NiPtr_140680ec0& operator=(const NiPtr_140680ec0& other) {
        NiObj_140680ec0* old = ptr;
        NiObj_140680ec0* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    __forceinline NiPtr_140680ec0(const NiPtr_140680ec0& other) : ptr(other.ptr) {
        NiObj_140680ec0* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_140680ec0;
extern "C" void FUN_1406817f0(ScatterEntry_140680ec0* dst, ScatterEntry_140680ec0* next, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value);

struct ScatterEntry_140680ec0 {
    FixedStr_140680ec0 key;
    NiPtr_140680ec0 value;
    ScatterEntry_140680ec0* next;

    __forceinline ScatterEntry_140680ec0(ScatterEntry_140680ec0* nextEntry, const FixedStr_140680ec0& newKey, const NiPtr_140680ec0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140680ec0;
extern ScatterEntry_140680ec0* FUN_140681a50(ScatterTable_140680ec0* table, ScatterEntry_140680ec0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_140680ec0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140680ec0* sentinel;
    bool SetAt(ScatterEntry_140680ec0* entries, uint32_t hash, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value);
};

// src: PC_PDB_2019 0x140680ec0
bool ScatterTable_140680ec0::SetAt(ScatterEntry_140680ec0* entries, uint32_t hash, const FixedStr_140680ec0* key, const NiPtr_140680ec0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140680ec0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140680ec0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140680ec0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140680ec0* freeEntry = FUN_140681a50(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_140680ec0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1406817f0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140680ec0), entry, sizeof(ScatterEntry_140680ec0));
                        home->next = freeEntry;
                        FUN_1406817f0(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140680ec0
