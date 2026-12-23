// src/f4staging/f4blk_141090000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141090310
namespace f4m_141090310 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145ad85a0;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_141090310 {
    ScopedSpinLock_141090310(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_141090310()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable_141090310 {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool FUN_141090310(LockedHashTable_141090310* table, void* argument)
{
    ScopedSpinLock_141090310 guard(&table->lock);
    uint32_t key = DAT_145ad85a0;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_141090310

// @f4 0x141090400
namespace f4m_141090400 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145ad85a4;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_141090400 {
    ScopedSpinLock_141090400(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_141090400()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable_141090400 {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool FUN_141090400(LockedHashTable_141090400* table, void* argument)
{
    ScopedSpinLock_141090400 guard(&table->lock);
    uint32_t key = DAT_145ad85a4;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_141090400

// @f4 0x141090510
namespace f4m_141090510 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_141090310(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145ad85a0;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { FUN_141b10d00(&base); }

    ~CallbackArray()
    {
        if (data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool FUN_141090510(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145ad85a0)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145ad85a0;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            FUN_1408a4200(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || FUN_141090310(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_141090510

// @f4 0x141090700
namespace f4m_141090700 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_141090400(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145ad85a4;

// Holds a spin lock for the life of the object.
struct ScopedLock {
    ScopedLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, NULL); }

    ~ScopedLock()
    {
        if (lock) {
            uint32_t lockCount = lock->lockCount;
            if (lockCount - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// One registered callback: two words of context and the function to call.
struct Callback {
    void* field_00;
    void* field_08;
    void (*function)(Callback* callback, void* argument);
};

// An array of callbacks with room for 16 in place before it uses the heap.
struct CallbackArray {
    struct Allocator {
        Allocator() : capacity(0), local(1) {}

        uint32_t capacity : 31;
        uint32_t local : 1;
        union {
            Callback* heap;
            Callback buffer[16];
        };
    };

    CallbackArray() { FUN_141b10d00(&base); }

    ~CallbackArray()
    {
        if (data()) {
            FUN_141b11be0(&allocator);
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    Callback* data() { return allocator.local ? allocator.buffer : allocator.heap; }

    Allocator allocator;
    BSTArrayBase base;
};

// One bucket entry of the key-to-list table.
struct TableEntry {
    uint32_t key;
    void* value;
    TableEntry* next;
};

// The result of a lookup: the entry and whether there was one.
struct TableLookup {
    TableEntry* entry;
    bool found;
};

struct CallbackTable {
    uint8_t field_00[0xc];
    uint32_t capacity;
    uint8_t field_10[0x8];
    TableEntry* sentinel;
    uint8_t field_20[0x8];
    TableEntry* entries;
    BSSpinLock lock;
    uint32_t enabledMask;
    uint32_t stamp;

    TableEntry* entryFor(uint32_t key, uint32_t hash)
    {
        TableEntry* result = NULL;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return result;
    }

    TableLookup find(uint32_t key, uint32_t hash)
    {
        TableLookup result;
        result.entry = entryFor(key, hash);
        result.found = result.entry != NULL;
        return result;
    }
};

// Calls every callback registered under the current key, under the table's lock.
bool FUN_141090700(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145ad85a4)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145ad85a4;
        uint32_t stamp = table->stamp;
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);

        TableLookup found = table->find(key, hash);
        if (found.found) {
            void* list = found.entry->value;
            CallbackArray callbacks;
            FUN_1408a4200(list, &callbacks);

            for (uint32_t i = 0; i < callbacks.base.size; ++i) {
                Callback* callback = &callbacks.data()[i];
                if (table->stamp == stamp || FUN_141090400(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_141090700

// @f4 0x1410908f0
namespace f4m_1410908f0 {
class TESObjectREFR; // src: RTTI

class AITimeStamp { // src: PC_PDB_2019 0x1410908f0
    float time; // src: reasoned name for the stored timestamp
};

template <class First, class Second>
struct BSTTuple { // src: PC_PDB_2019 0x1410908f0
    First first;
    Second second;

    BSTTuple& operator=(const BSTTuple& rhs)
    {
        if (&rhs != this) {
            first = rhs.first;
            second = rhs.second;
        }
        return *this;
    }
};

class CombatBlackboardMemberBase { // src: RTTI
public:
    virtual ~CombatBlackboardMemberBase();
    virtual unsigned int GetSize() const; // src: reasoned name for the stack allocation size
    virtual void Destroy(void* data) const; // src: reasoned name for member cleanup
    virtual void Construct(void* data) const; // src: reasoned name for initializing the stack allocation
};

template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase {}; // src: RTTI

class BSReadWriteLock { // src: PC_PDB_2019 0x1410908f0
public:
    void LockForWrite();
    void UnlockWrite();

private:
    unsigned int owningThread;
    unsigned int lockCount;
};

template <class T>
struct BSAutoLockWriteLockPolicy { // src: PC_PDB_2019
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

namespace BSCRC32 { // src: PC_PDB_2019
void GenerateCRC(unsigned int& crc, uint64_t data, unsigned int seed);
}

class CombatBehaviorStack { // src: PC_PDB_2019 0x1410908f0
public:
    void CheckBuffer(unsigned int size);

    unsigned int Allocate(unsigned int size) // src: reasoned name for reserving stack storage
    {
        unsigned int newSize = used + ((size + 3) & ~3u);
        CheckBuffer(newSize);
        unsigned int offset = used;
        used = newSize;
        return offset;
    }

    char* buffer; // src: reasoned names for the stack buffer and its bounds
    unsigned int capacity;
    unsigned int used;
};

// src: reasoned names for the blackboard's key-to-offset table
struct BlackboardOffsetEntry {
    const CombatBlackboardMemberBase* key;
    unsigned int value;
    BlackboardOffsetEntry* next;
};

struct BlackboardOffsetTable {
    struct NoOpPreviousValueFunctor {};

    unsigned int size;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    BlackboardOffsetEntry* sentinel;
    void* allocator;
    BlackboardOffsetEntry* entries;

    BlackboardOffsetEntry* FindEntry(unsigned int hash, const CombatBlackboardMemberBase* key) const
    {
        BlackboardOffsetEntry* result = 0;
        BlackboardOffsetEntry* entry = entries ? &entries[hash & (capacity - 1)] : 0;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    bool GetAt(const CombatBlackboardMemberBase* const& key, unsigned int& value) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        BlackboardOffsetEntry* entry = FindEntry(hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->value;
        return found;
    }

    void Set(const CombatBlackboardMemberBase* const& key, const unsigned int& value);
};

bool FUN_14088a880(BlackboardOffsetTable* table, BlackboardOffsetEntry* entries, unsigned int hash,
    const CombatBlackboardMemberBase* const& key, const unsigned int& value,
    BlackboardOffsetTable::NoOpPreviousValueFunctor& previous);
void FUN_14088dca0(BlackboardOffsetTable* table);

inline void BlackboardOffsetTable::Set(const CombatBlackboardMemberBase* const& key, const unsigned int& value)
{
    NoOpPreviousValueFunctor previous;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
    const unsigned int keyHash = hash;
    if (!FUN_14088a880(this, entries, keyHash, key, value, previous)) {
        do {
            FUN_14088dca0(this);
        } while (!FUN_14088a880(this, entries, keyHash, key, value, previous));
    }
}

struct BlackboardOffsetMap { // src: reasoned name for the blackboard map and its entry table
    void* entryStorage;
    BlackboardOffsetTable table;

    bool GetAt(const CombatBlackboardMemberBase* const& key, unsigned int& value) const
    {
        return table.GetAt(key, value);
    }

    void SetAt(const CombatBlackboardMemberBase* const& key, const unsigned int& value)
    {
        table.Set(key, value);
    }
};

class CombatBlackboard { // src: PC_PDB_2019 0x1410908f0
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

private:
    BlackboardOffsetMap Map;
    CombatBehaviorStack Stack;
    BSReadWriteLock Lock;
    unsigned int uiFlags;
};

typedef BSTTuple<TESObjectREFR*, AITimeStamp> ReferenceTime; // src: reasoned name for the reference and its timestamp

// src: PC_PDB_2019 0x1410908f0
template <>
void CombatBlackboard::Set(const CombatBlackboardKey<ReferenceTime>& arKey, const ReferenceTime& arData)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(Lock);

    const unsigned int offsetMask = 0x0fffffff;
    const unsigned int invalidOffset = ~0u;
    unsigned int uioffset;
    const bool found = Map.GetAt(&arKey, uioffset);
    if (!found || (uioffset & ~offsetMask) != 0) {
        if (!found || uioffset == invalidOffset)
            uioffset = Stack.Allocate(arKey.GetSize());
        else
            uioffset &= offsetMask;

        const unsigned int storedOffset = uioffset;
        arKey.Construct(Stack.buffer + storedOffset);
        Map.SetAt(&arKey, storedOffset);
    }

    *reinterpret_cast<ReferenceTime*>(Stack.buffer + uioffset) = arData;
}
}   // namespace f4m_1410908f0
