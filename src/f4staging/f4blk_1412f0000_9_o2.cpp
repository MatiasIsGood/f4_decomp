// src/f4staging/f4blk_1412f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1412f9a00
namespace f4m_1412f9a00 {
void FUN_1412f7b70(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412f9a00(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    FUN_1412f7b70((arg2 + 0x8), &out1);
}
}   // namespace f4m_1412f9a00

// @f4 0x1412f9a30
namespace f4m_1412f9a30 {
void FUN_1412f7ce0(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1412f9a30(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    FUN_1412f7ce0((arg2 + 0x8), &out1);
}
}   // namespace f4m_1412f9a30

// @f4 0x1412f9a60
namespace f4m_1412f9a60 {
// Empties a hash set of object references: hands every used entry to a callback, releases its reference and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9a60Object;

int FUN_1426ed210(Unknown1412f9a60Object* object);
void FUN_1426ebfa0(Unknown1412f9a60Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Drops one reference to an object and frees it when it was the last one.
inline void ReleaseObject(Unknown1412f9a60Object* held)
{
    if (held && !FUN_1426ed210(held)) {
        FUN_1426ebfa0(held);
        FreeToEngineHeap(held);
    }
}

struct Unknown1412f9a60Entry
{
    Unknown1412f9a60Object* key;
    Unknown1412f9a60Entry* next;
};

class Unknown1412f9a60Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9a60Entry* entry, Unknown1412f9a60Object** key);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9a60Entry* entries;
};

void Unknown1412f9a60Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9a60Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->key);
                Unknown1412f9a60Object* held = entry->key;
                entry->next = 0;
                ReleaseObject(held);
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9a60

// @f4 0x1412f9b80
namespace f4m_1412f9b80 {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9b80Object;

int FUN_1426ed210(Unknown1412f9b80Object* object);
void FUN_1426ebfa0(Unknown1412f9b80Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown1412f9b80Object.
class Unknown1412f9b80Ref {
public:
    ~Unknown1412f9b80Ref()
    {
        Unknown1412f9b80Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9b80Object* object;
};

// A BSTArray of plain values.
struct Unknown1412f9b80Array
{
    ~Unknown1412f9b80Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown1412f9b80Shared
{
    long refCount;
    uint32_t unk04;
    Unknown1412f9b80Array array;
};

// Holds one count of an Unknown1412f9b80Shared.
class Unknown1412f9b80SharedPtr {
public:
    ~Unknown1412f9b80SharedPtr()
    {
        Unknown1412f9b80Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown1412f9b80Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9b80Shared* shared;
};

struct Unknown1412f9b80Entry
{
    Unknown1412f9b80Ref key;
    Unknown1412f9b80SharedPtr value;
    Unknown1412f9b80Entry* next;
};

class Unknown1412f9b80Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9b80Entry* entry, Unknown1412f9b80SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9b80Entry* entries;
};

void Unknown1412f9b80Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9b80Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown1412f9b80Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown1412f9b80Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown1412f9b80Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9b80

// @f4 0x1412f9d00
namespace f4m_1412f9d00 {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown1412f9d00Object;

int FUN_1426ed210(Unknown1412f9d00Object* object);
void FUN_1426ebfa0(Unknown1412f9d00Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}

// Holds a reference to an Unknown1412f9d00Object.
class Unknown1412f9d00Ref {
public:
    ~Unknown1412f9d00Ref()
    {
        Unknown1412f9d00Object* held = object;
        if (held && !FUN_1426ed210(held)) {
            FUN_1426ebfa0(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9d00Object* object;
};

// A BSTArray of plain values.
struct Unknown1412f9d00Array
{
    ~Unknown1412f9d00Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown1412f9d00Shared
{
    long refCount;
    uint32_t unk04;
    Unknown1412f9d00Array array;
};

// Holds one count of an Unknown1412f9d00Shared.
class Unknown1412f9d00SharedPtr {
public:
    ~Unknown1412f9d00SharedPtr()
    {
        Unknown1412f9d00Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown1412f9d00Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown1412f9d00Shared* shared;
};

struct Unknown1412f9d00Entry
{
    Unknown1412f9d00Ref key;
    Unknown1412f9d00SharedPtr value;
    Unknown1412f9d00Entry* next;
};

class Unknown1412f9d00Table
{
public:
    typedef void (*EntryCallback)(Unknown1412f9d00Entry* entry, Unknown1412f9d00SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown1412f9d00Entry* entries;
};

void Unknown1412f9d00Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown1412f9d00Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown1412f9d00Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown1412f9d00Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown1412f9d00Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace f4m_1412f9d00

// @f4 0x1412f9e80
namespace f4m_1412f9e80 {
extern char FUN_1413033b0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412f9b80(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_1412f9e80(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412f9b80(&shared->payload, &FUN_1413033b0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412f9e80

// @f4 0x1412f9fa0
namespace f4m_1412f9fa0 {
extern char FUN_1413033c0;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_1412f9d00(void* object, void* table, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void FUN_1412f9fa0(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            FUN_1412f9d00(&shared->payload, &FUN_1413033c0, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1412f9fa0
