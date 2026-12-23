// src/f4staging/f4blk_1411e0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411e9d30
namespace f4m_1411e9d30 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145a5d178;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_1411e9d30 {
    ScopedSpinLock_1411e9d30(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_1411e9d30()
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
struct LockedHashTable_1411e9d30 {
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

bool FUN_1411e9d30(LockedHashTable_1411e9d30* table, void* argument)
{
    ScopedSpinLock_1411e9d30 guard(&table->lock);
    uint32_t key = DAT_145a5d178;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_1411e9d30

// @f4 0x1411e9e30
namespace f4m_1411e9e30 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1411e9d30(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a5d178;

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
bool FUN_1411e9e30(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a5d178)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a5d178;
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
                if (table->stamp == stamp || FUN_1411e9d30(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1411e9e30
