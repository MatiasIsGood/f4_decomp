// src/f4staging/f4blk_1411c0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1411c81c0
namespace f4m_1411c81c0 {
struct Flagged_1411c81c0 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Object_1411c81c0 {
    uint8_t unk00[0x94];
    float value;               // +0x94
};

struct Target_1411c81c0 {
    uint8_t unk00[0x20];
    Object_1411c81c0* object;  // +0x20
};

struct Entry_1411c81c0 {
    Flagged_1411c81c0* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_1411c81c0* target;  // +0x20
};

extern float DAT_143721410;

template <class T>
class Iter_1411c81c0 {
public:
    explicit Iter_1411c81c0(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_1411c81c0& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_1411c81c0& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_1411c81c0 {
    Iter_1411c81c0<Entry_1411c81c0> begin()
    {
        Entry_1411c81c0* first = 0;
        if (size) {
            first = data;
        }
        return Iter_1411c81c0<Entry_1411c81c0>(first);
    }
    Iter_1411c81c0<Entry_1411c81c0> end()
    {
        Entry_1411c81c0* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_1411c81c0<Entry_1411c81c0>(last);
    }

    Entry_1411c81c0* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_1411c81c0 {
    uint32_t operator()(Entry_1411c81c0& a_entry) const
    {
        Object_1411c81c0* object = a_entry.target->object;
        if (!object) {
            return 1;
        }
        return !(object->value < DAT_143721410 * 1000.0f);
    }
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_1411c81c0* FUN_140e7ad00();
    uint32_t FUN_1411c81c0(uint8_t a_kind, const Functor_1411c81c0& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor stops at the first item whose object's value is below the game setting at DAT_143721410 times 1000.
uint32_t AIProcess::FUN_1411c81c0(uint8_t a_kind, const Functor_1411c81c0& a_functor)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_1411c81c0* entries = FUN_140e7ad00();
    uint32_t result;
    if (entries) {
        result = 1;
        for (Entry_1411c81c0& entry : *entries) {
            if (entry.owner->kind == a_kind) {
                result = a_functor(entry);
            } else {
                result = 1;
            }
            if (result != 1) {
                break;
            }
        }
    } else {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1411c81c0

// @f4 0x1411c8920
namespace f4m_1411c8920 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145a5cf38;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_1411c8920 {
    ScopedSpinLock_1411c8920(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_1411c8920()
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
struct LockedHashTable_1411c8920 {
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

bool FUN_1411c8920(LockedHashTable_1411c8920* table, void* argument)
{
    ScopedSpinLock_1411c8920 guard(&table->lock);
    uint32_t key = DAT_145a5cf38;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_1411c8920

// @f4 0x1411c8a20
namespace f4m_1411c8a20 {
struct Callback;
struct CallbackTable;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_141b10d00(BSTArrayBase* base);
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11be0(void* allocator);
void FUN_1408a4200(void* list, void* array);
bool FUN_1411c8920(CallbackTable* table, Callback* callback);

extern uint32_t DAT_145a5cf38;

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
bool FUN_1411c8a20(CallbackTable* table, void* argument)
{
    bool called = false;
    if ((table->enabledMask & (1 << DAT_145a5cf38)) > 0) {
        ScopedLock guard(&table->lock);

        uint32_t key = DAT_145a5cf38;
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
                if (table->stamp == stamp || FUN_1411c8920(table, callback)) {
                    callback->function(callback, argument);
                    called = true;
                }
            }
        }
    }
    return called;
}
}   // namespace f4m_1411c8a20
