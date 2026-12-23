// src/f4staging/f4blk_1408a0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1408a52d0
namespace f4m_1408a52d0 {
// FUN_1408a52d0: under the object's spin lock, looks up the entry for the key in DAT_145a594e4 and, when there is
// one, returns what FUN_1408a5250 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t DAT_145a594e4;

bool FUN_1408a5250(Value* value, Argument* argument);

struct LockedTable
{
    bool FUN_1408a52d0(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::FUN_1408a52d0(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = DAT_145a594e4;
    Value* value;
    if (table.GetAt(key, value))
        result = FUN_1408a5250(value, argument);
    return result;
}
}   // namespace f4m_1408a52d0

// @f4 0x1408a53c0
namespace f4m_1408a53c0 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145a5ccf4;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_1408a53c0 {
    ScopedSpinLock_1408a53c0(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_1408a53c0()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            if (count - 1 == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, 0, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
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
struct LockedHashTable_1408a53c0 {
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

bool FUN_1408a53c0(LockedHashTable_1408a53c0* table, void* argument)
{
    ScopedSpinLock_1408a53c0 guard(&table->lock);
    uint32_t key = DAT_145a5ccf4;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_1408a53c0

// @f4 0x1408a54b0
namespace f4m_1408a54b0 {
// FUN_1408a54b0: under the object's spin lock, looks up the entry for the key in DAT_145a594ec and, when there is
// one, returns what FUN_1408a5250 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t DAT_145a594ec;

bool FUN_1408a5250(Value* value, Argument* argument);

struct LockedTable
{
    bool FUN_1408a54b0(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::FUN_1408a54b0(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = DAT_145a594ec;
    Value* value;
    if (table.GetAt(key, value))
        result = FUN_1408a5250(value, argument);
    return result;
}
}   // namespace f4m_1408a54b0

// @f4 0x1408a55a0
namespace f4m_1408a55a0 {
// FUN_1408a55a0: under the object's spin lock, looks up the entry for the key in DAT_145a5cce8 and, when there is
// one, returns what FUN_1408a5250 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t DAT_145a5cce8;

bool FUN_1408a5250(Value* value, Argument* argument);

struct LockedTable
{
    bool FUN_1408a55a0(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::FUN_1408a55a0(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = DAT_145a5cce8;
    Value* value;
    if (table.GetAt(key, value))
        result = FUN_1408a5250(value, argument);
    return result;
}
}   // namespace f4m_1408a55a0

// @f4 0x1408a5b50
namespace f4m_1408a5b50 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1408a52d0(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a594e4;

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
bool FUN_1408a5b50(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a594e4)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a594e4;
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
                if (table->stamp == stamp || FUN_1408a52d0(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1408a5b50

// @f4 0x1408a5d40
namespace f4m_1408a5d40 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1408a53c0(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a5ccf4;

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
bool FUN_1408a5d40(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a5ccf4)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a5ccf4;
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
                if (table->stamp == stamp || FUN_1408a53c0(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1408a5d40

// @f4 0x1408a5f30
namespace f4m_1408a5f30 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1408a54b0(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a594ec;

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
bool FUN_1408a5f30(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a594ec)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a594ec;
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
                if (table->stamp == stamp || FUN_1408a54b0(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1408a5f30
