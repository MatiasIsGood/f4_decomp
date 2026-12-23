// src/f4staging/f4blk_1401b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1401b6270
namespace f4m_1401b6270 {
struct PoolEntry2;
struct PoolTable2;

void FUN_1401b73e0(void*, void*);
void FUN_141b427e0(void*);
void FUN_141b0f2e0(uint64_t*, void*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

struct PoolTable2
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry2* entries;
};

struct PoolEntry2
{
    uint64_t unk00;
    uint64_t unk08;
    int64_t unk10;
};

void FUN_1401b6270(void* tablePtr)
{
    PoolTable2* table = (PoolTable2*)tablePtr;
    PoolEntry2* entry = table->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = table->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->unk10 != 0)
                {
                    FUN_1401b73e0(entry, &entry->unk08);
                    entry->unk10 = 0;
                    FUN_141b427e0(&entry->unk08);
                }
                ++entry;
            } while (remaining != 0);
        }
        PoolEntry2* released = table->entries;
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, released, 0);
        table->count = 0;
        table->unk08 = 0;
        table->entries = nullptr;
        table->unk0c = 0;
    }
    else
    {
        table->count = 0;
        table->unk08 = 0;
        table->unk0c = 0;
    }
}
}   // namespace f4m_1401b6270

// @f4 0x1401b6350
namespace f4m_1401b6350 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1401b73f0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1401b6350(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1401b73f0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1401b6350

// @f4 0x1401b6420
namespace f4m_1401b6420 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_1401b7400(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_1401b6420(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_1401b7400(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_1401b6420

// @f4 0x1401b65c0
namespace f4m_1401b65c0 {
// src: reasoned name
struct First {
    char unknown000[1];
};

struct Second {
    char unknown000[1];
};

// An object with members at +0x8 and +0x30.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    First first;
    char unknown009[0x27];
    Second second;

    void FUN_1401b65c0();
};

void FUN_141b41e60(Second* second);
void FUN_1401b6270(First* first);

// Tears the members down, last first.
void Owner::FUN_1401b65c0()
{
    FUN_141b41e60(&second);
    FUN_1401b6270(&first);
}
}   // namespace f4m_1401b65c0

// @f4 0x1401b65e0
namespace f4m_1401b65e0 {
extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void FUN_141b0f450(void* allocator, int32_t* state);
void FUN_141b0f2e0(void* allocator, void* block, int flags);
void FUN_141b41e60(void* str); // releases a fixed string

// src: reasoned (a shared resource: the reference count lives in the upper 20 bits of the flags)
class SharedResource_1401b65e0
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0 (a deleting destructor)
    virtual void Unk01();
    virtual void OnDetach();            // slot 2

    uint32_t      unk08;
    volatile long flags; // 0x0C
};

// Frees a block back to the shared allocator.
inline void FreeBlock_1401b65e0(void* block)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, block, 0);
}

// src: reasoned
struct Owner_1401b65e0
{
    void FUN_1401b65e0();

    void*                     block00;  // 0x00
    uint64_t                  unk08;
    void*                     block10;  // 0x10
    uint64_t                  unk18;
    SharedResource_1401b65e0* resource; // 0x20
    uint64_t                  unk28;
    uint8_t                   name[8];  // 0x30
};

// Detaches the resource, frees both blocks and the name, then drops the resource reference.
void Owner_1401b65e0::FUN_1401b65e0()
{
    SharedResource_1401b65e0* detached = resource;
    if (detached)
    {
        long old;
        do
        {
            old = detached->flags;
        } while (_InterlockedCompareExchange(&detached->flags, old & ~0xE, old) != old);
        detached->OnDetach();
    }
    FreeBlock_1401b65e0(block00);
    FreeBlock_1401b65e0(block10);
    FUN_141b41e60(name);
    SharedResource_1401b65e0* r = resource;
    if (r)
    {
        long current = r->flags;
        long expected;
        long count;
        do
        {
            expected = current;
            count = expected - 0x1000;
            current = _InterlockedCompareExchange(&r->flags, count, expected);
        } while (current != expected);
        if ((count & 0xFFFFF000) == 0)
        {
            r->DeleteThis(1);
        }
    }
}
}   // namespace f4m_1401b65e0

// @f4 0x1401b66d0
namespace f4m_1401b66d0 {
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Holder
{
    RefCounted* refCounted;
};

Holder* FUN_1401b66d0(Holder* holder, RefCounted* refCounted)
{
    RefCounted* previous = holder->refCounted;
    if (refCounted != previous)
    {
        if (refCounted != NULL)
        {
            long value = refCounted->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand + 0x1000;
                result = _InterlockedCompareExchange(&refCounted->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
        }
        holder->refCounted = refCounted;
        if (previous != NULL)
        {
            long value = previous->refCount;
            long comparand;
            long newRef;
            long result;
            do
            {
                comparand = value;
                newRef = comparand - 0x1000;
                result = _InterlockedCompareExchange(&previous->refCount, newRef, comparand);
                value = result;
            } while (result != comparand);
            if ((newRef & 0xfffff000) == 0)
                previous->unknown000(1);
        }
    }
    return holder;
}
}   // namespace f4m_1401b66d0

// @f4 0x1401b67a0
namespace f4m_1401b67a0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_1401b6270(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" uint32_t FUN_1401b67a0(void* a, void* b, uint8_t* obj)
{
    if (obj != nullptr) {
        FUN_141b41e60(obj + 0x30);
        FUN_1401b6270(obj + 8);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1401b67a0

// @f4 0x1401b6800
namespace f4m_1401b6800 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1401b65e0(void*, void*, void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_1401b6800(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        FUN_1401b65e0(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_1401b6800

// @f4 0x1401b6850
namespace f4m_1401b6850 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b427e0(void*, int);

void* FUN_1401b6850(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b427e0((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401b6850

// @f4 0x1401b68c0
namespace f4m_1401b68c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1401b68c0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401b68c0

// @f4 0x1401b6920
namespace f4m_1401b6920 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1401b6920(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1401b6920

// @f4 0x1401b6980
namespace f4m_1401b6980 {
// The object being destroyed.
struct Self
{
    unsigned char pad[0x30];
    unsigned char name[8];    // 0x30
};

extern "C" MemoryManager DAT_1438cc980;
extern "C" int32_t DAT_1438cce00;
extern "C" void FUN_141b0f450(MemoryManager* manager, int32_t* state);
extern "C" void FUN_141b41e60(void* string);
extern "C" void FUN_1401b6270(void* field);

// Destroys the members and, when deleting is set, frees the object.
extern "C" void* FUN_1401b6980(Self* self, uint32_t deleting)
{
    FUN_141b41e60((char*)self + 0x30);
    FUN_1401b6270((char*)self + 8);

    if ((deleting & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(self, false);
    }
    return self;
}
}   // namespace f4m_1401b6980

// @f4 0x1401b69f0
namespace f4m_1401b69f0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_1401b65e0(void* object);
void FUN_141b0f450(void* allocator, int* state);
void FUN_141b0f2e0(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* FUN_1401b69f0(void* object, uint32_t flags)
{
    FUN_1401b65e0(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1401b69f0

// @f4 0x1401b6a50
namespace f4m_1401b6a50 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<uint, BSFixedStringCS>: one slot of the hash table.
struct UintBSFixedStringCSEntry {
    uint32_t key;
    void* value;
    UintBSFixedStringCSEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint, BSFixedStringCS>>
struct UintBSFixedStringCSEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401b6a50(uint32_t count);
};

// Allocates the entry block for count entries.
void* UintBSFixedStringCSEntryAllocator::FUN_1401b6a50(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(UintBSFixedStringCSEntry), 0, false);
}
}   // namespace f4m_1401b6a50

// @f4 0x1401b6aa0
namespace f4m_1401b6aa0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_PersistentStringInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::PersistentStringInfo*>>
struct BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401b6aa0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_PersistentStringInfoEntryAllocator::FUN_1401b6aa0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringAnonymous_namespace_PersistentStringInfoEntry), 0, false);
}
}   // namespace f4m_1401b6aa0

// @f4 0x1401b6af0
namespace f4m_1401b6af0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>: one slot of the hash table.
struct BSFixedStringAnonymous_namespace_StringFileInfoEntry {
    void* key;
    void* value;
    BSFixedStringAnonymous_namespace_StringFileInfoEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, `anonymous_namespace'::StringFileInfo*>>
struct BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1401b6af0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringAnonymous_namespace_StringFileInfoEntryAllocator::FUN_1401b6af0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringAnonymous_namespace_StringFileInfoEntry), 0, false);
}
}   // namespace f4m_1401b6af0

// @f4 0x1401b6b50
namespace f4m_1401b6b50 {
extern "C" void FUN_141b42770(void* self, void* src);

extern "C" void FUN_1401b6b50(void* self, void* a2, uint32_t* a3, void* a4)
{
    if (self == nullptr) {
        return;
    }
    uint32_t value = *a3;
    *(uint32_t*)self = value;
    FUN_141b42770(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10) = a2;
}
}   // namespace f4m_1401b6b50

// @f4 0x1401b6b90
namespace f4m_1401b6b90 {
struct FixedString
{
    const char* data;

    FixedString* FUN_141b41d70(const FixedString& source);
};

struct Entry
{
    FixedString key;
    void* value;
    Entry* next;
};

void FUN_1401b6b90(Entry* entry, Entry* next, const FixedString& key, void* const& value)
{
    if (entry)
    {
        entry->key.FUN_141b41d70(key);
        entry->value = value;
        entry->next = next;
    }
}
}   // namespace f4m_1401b6b90

// @f4 0x1401b6be0
namespace f4m_1401b6be0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1401b6be0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1401b6be0

// @f4 0x1401b6c30
namespace f4m_1401b6c30 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401b6c30(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6c30

// @f4 0x1401b6c70
namespace f4m_1401b6c70 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401b6c70(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6c70

// @f4 0x1401b6cb0
namespace f4m_1401b6cb0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1401b6cb0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1401b6cb0

// @f4 0x1401b6d30
namespace f4m_1401b6d30 {
extern "C" __declspec(dllimport) int __stdcall strncmp(const char* str1, const char* str2, size_t count);
extern "C" __declspec(dllimport) unsigned long long __stdcall _strtoui64(const char* nptr, char** endptr, int base);

unsigned int FUN_1401b6d30(const char* apString)
{
    unsigned int result = (unsigned int)-1;
    bool same = false;
    if (apString != nullptr)
    {
        same = strncmp(apString, "<ID=", 4) == 0;
    }
    if (same)
    {
        char* pstop = nullptr;
        unsigned long long value = _strtoui64(apString + 4, &pstop, 16);
        if (*pstop != '>')
        {
            result = (unsigned int)-1;
        }
        else
        {
            result = (unsigned int)value;
        }
    }
    return result;
}
}   // namespace f4m_1401b6d30

// @f4 0x1401b6de0
namespace f4m_1401b6de0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1401b6de0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401b6de0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b6de0

// @f4 0x1401b6e40
namespace f4m_1401b6e40 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1401b6e40(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1401b6e40(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1401b6e40

// @f4 0x1401b6ea0
namespace f4m_1401b6ea0 {
struct FixedString
{
    const char* text;
};

struct Entry
{
    FixedString key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t count;
    uint32_t capacity;
    Entry* entries;
    Entry* end;

    Entry* FUN_1401b6ea0(Entry* buckets, uint32_t hash, const FixedString& key) const;
};

Entry* EntryTable::FUN_1401b6ea0(Entry* buckets, uint32_t hash, const FixedString& key) const
{
    Entry* found = 0;
    if (buckets)
    {
        Entry* entry = buckets + (size_t(capacity - 1) & size_t(hash));
        if (entry && entry->next)
        {
            do
            {
                if (entry->key.text == key.text)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != end);
        }
    }
    return found;
}
}   // namespace f4m_1401b6ea0

// @f4 0x1401b6f00
namespace f4m_1401b6f00 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_141b42850(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_1401b6f00(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_141b42850(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_1401b6f00

// @f4 0x1401b6fa0
namespace f4m_1401b6fa0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_1401b6fa0
{
    uint64_t key;
    uint64_t value;
    HashEntry_1401b6fa0* next;
};

struct HashMap_1401b6fa0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_1401b6fa0* sentinel;
    uint64_t unk18;
    HashEntry_1401b6fa0* entries;
};

bool FUN_1401b6fa0(HashMap_1401b6fa0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_1401b6fa0* found = nullptr;
    if (map->entries) {
        HashEntry_1401b6fa0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_1401b6fa0
