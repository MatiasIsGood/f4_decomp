// src/f4staging/f4blk_140870000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14087a000
namespace f4m_14087a000 {
struct PathRequest;
struct CombatPathingManager;
typedef void (*DestroyPathRequest)(PathRequest* request, uint32_t flags);

struct PathRequest
{
    const DestroyPathRequest* vtable;
    long referenceCount;
};

struct CombatPathingContext
{
    uint8_t combatState[0x110];
    PathRequest* request;
};

struct PathRequestReference
{
    PathRequest* request;

    void Release()
    {
        PathRequest* current = request;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
        {
            current->vtable[0](current, 1);
        }
    }
};

extern CombatPathingManager* DAT_145a5c770;
bool FUN_1411de900(CombatPathingManager* manager, CombatPathingContext* context,
                   PathRequestReference* request);

bool FUN_14087a000(CombatPathingContext* context)
{
    PathRequestReference reference = {context->request};
    if (reference.request)
    {
        _InterlockedIncrement(&reference.request->referenceCount);
    }

    const bool success = FUN_1411de900(DAT_145a5c770, context, &reference);
    reference.Release();
    return success;
}
}   // namespace f4m_14087a000

// @f4 0x14087a060
namespace f4m_14087a060 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a060(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a060

// @f4 0x14087a0c0
namespace f4m_14087a0c0 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd8.
struct CountedArgumentOwnerd8 {
    char unk00[0xd8];                // 00
    CountedCallArgument* argument;  // d8
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a0c0(CountedArgumentOwnerd8* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a0c0

// @f4 0x14087a120
namespace f4m_14087a120 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x98.
struct CountedArgumentOwner98 {
    char unk00[0x98];                // 00
    CountedCallArgument* argument;  // 98
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x98 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a120(CountedArgumentOwner98* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a120

// @f4 0x14087a180
namespace f4m_14087a180 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xb8.
struct CountedArgumentOwnerb8 {
    char unk00[0xb8];                // 00
    CountedCallArgument* argument;  // b8
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xb8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a180(CountedArgumentOwnerb8* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a180

// @f4 0x14087a1e0
namespace f4m_14087a1e0 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CountedCallArgument* argument;  // 78
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a1e0(CountedArgumentOwner78* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a1e0

// @f4 0x14087a240
namespace f4m_14087a240 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x80.
struct CountedArgumentOwner80 {
    char unk00[0x80];                // 00
    CountedCallArgument* argument;  // 80
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x80 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a240(CountedArgumentOwner80* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a240

// @f4 0x14087a2a0
namespace f4m_14087a2a0 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CountedCallArgument* argument;  // 40
};

extern RefCallManager* DAT_145a5c770;  // the manager the call goes to

bool FUN_1411de900(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool FUN_14087a2a0(CountedArgumentOwner40* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = FUN_1411de900(DAT_145a5c770, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace f4m_14087a2a0

// @f4 0x14087a300
namespace f4m_14087a300 {
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t FUN_141b12cf0();  // the position
    bool FUN_14087a300();
};

// Whether the position is valid.
bool PositionedValue::FUN_14087a300()
{
    return FUN_141b12cf0() < 0x7fffffff;
}
}   // namespace f4m_14087a300

// @f4 0x14087a320
namespace f4m_14087a320 {
float FUN_141b12ec0();

// Whether the given value is at least the number the call returns.
bool RandomBoolChance(float value)
{
    return value >= FUN_141b12ec0();
}
}   // namespace f4m_14087a320

// @f4 0x14087a550
namespace f4m_14087a550 {
void FUN_14087d810(uint64_t* next, uint64_t value, uint64_t* count);

bool FUN_14087a550(uint64_t* object, uint64_t source, uint64_t count)
{
    FUN_14087d810(object + 1, source, &count);
    return true;
}
}   // namespace f4m_14087a550

// @f4 0x14087a570
namespace f4m_14087a570 {
// Resizes a scatter table and re-inserts the occupied entries of the old table.
// src: PDB 1.10.155 (BSTScatterTableBase<...>::Rehash)

extern unsigned char DAT_1438cc980[];  // memory manager buffer
extern unsigned DAT_1438cce00;         // memory manager init fence

void FUN_141b0f450(void* buffer, unsigned* fence);                         // MemoryManager::UpdateInitState
void* FUN_141b0efd0(void* buffer, size_t bytes, unsigned align, bool aligned); // MemoryManager::Allocate
void FUN_141b0f2e0(void* buffer, const void* memory, bool aligned);        // MemoryManager::Deallocate
void FUN_141b107a0(unsigned* crc, unsigned key, unsigned seed);            // BSCRC32::GenerateCRC
void FUN_14087d210(void* table, void* entries, unsigned crc, void* entry); // SetAt

// BSTScatterTableEntry<unsigned, BSTSmallArray<CombatDelegateBase, 2> *, ...>  src: PDB 1.10.155
struct RehashEntry
{
    unsigned Key;
    void* Value;
    RehashEntry* pNext;
};

// BSTScatterTableBase<...>  src: PDB 1.10.155
struct RehashTable
{
    unsigned char gap0;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    unsigned char gap10[0x10];
    RehashEntry* pTable;
};

void FUN_14087a570(RehashTable* table)
{
    unsigned uiSize = table->uiSize;
    RehashEntry* pTable = table->pTable;
    unsigned newSize = uiSize ? 2 * uiSize : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    RehashEntry* newTable = (RehashEntry*)FUN_141b0efd0(DAT_1438cc980, (size_t)newSize * 24, 0, false);
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTable;
    table->uiLastFree = newSize;

    if (newTable != nullptr && newSize != 0)
    {
        RehashEntry** pNext = &newTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pTable != nullptr)
    {
        for (RehashEntry* entry = pTable; uiSize != 0; ++entry)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned crc;
                FUN_141b107a0(&crc, entry->Key, 0);
                FUN_14087d210(table, table->pTable, crc, entry);
            }
        }

        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pTable, false);
    }
}
}   // namespace f4m_14087a570

// @f4 0x14087a680
namespace f4m_14087a680 {
struct TableEntry
{
    uint32_t key;
    uint64_t value;
    TableEntry* next;
};

struct InlineTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* sentinel;
    TableEntry inlineEntries[512];
    TableEntry* entries;

    void FUN_14087a680();
};

uint32_t* FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
void FUN_14087d360(InlineTable* table, TableEntry* entries, uint32_t hash, const TableEntry* source);

void InlineTable::FUN_14087a680()
{
    uint32_t oldCount = capacity;
    TableEntry* oldEntry = entries;
    uint32_t newCapacity = oldCount ? oldCount * 2 : 512;
    TableEntry* newEntries = reinterpret_cast<TableEntry*>(reinterpret_cast<uintptr_t>(this) + offsetof(InlineTable, inlineEntries));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        for (uint32_t remaining = newCapacity; remaining; --remaining, ++newEntries)
            newEntries->next = 0;
    }

    if (oldEntry && oldCount)
    {
        do
        {
            --oldCount;
            if (oldEntry->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, oldEntry->key, 0);
                FUN_14087d360(this, entries, hash, oldEntry);
            }
            ++oldEntry;
        } while (oldCount);
    }
}
}   // namespace f4m_14087a680

// @f4 0x14087a730
namespace f4m_14087a730 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_14087a730
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_14087a730* next;
};

struct Table_FUN_14087a730
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14087a730* entries;
};

void FUN_14087d4b0(Table_FUN_14087a730* table, Entry_FUN_14087a730* entries, unsigned int hash, Entry_FUN_14087a730* source);

void FUN_14087a730(Table_FUN_14087a730* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14087a730* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14087a730* entries = (Entry_FUN_14087a730*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14087a730), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14087a730* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_14087d4b0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14087a730

// @f4 0x14087aa20
namespace f4m_14087aa20 {
// 0x18-byte array element.
struct Item
{
    uint8_t bytes[0x18];
};

// Small-buffer allocator: two items inline, heap block once grown (top bit of the capacity word marks inline).
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[2 * sizeof(Item)];
    };  // 0x08

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

// BSTSmallArray of 0x18-byte items.
struct SmallItemArray : SmallArrayAllocator
{
    BSTArrayBase base;  // 0x38

    void FUN_14087aa20(uint32_t index, uint32_t count);
};

// Removes count items starting at index, shifting the rest down.
void SmallItemArray::FUN_14087aa20(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (GetData())
            base.size = 0;
    }
    else
    {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(Item));
        base.size -= count;
    }
}
}   // namespace f4m_14087aa20

// @f4 0x14087aaa0
namespace f4m_14087aaa0 {
void FUN_14087aaa0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14087aaa0

// @f4 0x14087ab00
namespace f4m_14087ab00 {
struct UnkMap_14087ab00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_14087ab00
{
    uint64_t unk00;
    UnkMap_14087ab00 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140856880(UnkMap_14087ab00* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_14087ab00(UnkOwner_14087ab00* a_this, const uint32_t* a_key)
{
    UnkMap_14087ab00* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140856880(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_14087ab00

// @f4 0x14087ab50
namespace f4m_14087ab50 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_140856880(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14087ab50(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14087ab50(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_140856880(table, hash, key, removed);
}
}   // namespace f4m_14087ab50

// @f4 0x14087ab70
namespace f4m_14087ab70 {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class CombatDelegateBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14087ab70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48 > >::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
}   // namespace f4m_14087ab70

// @f4 0x14087ac10
namespace f4m_14087ac10 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_14087ac10(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_14087ac10(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14087ac10

// @f4 0x14087acb0
namespace f4m_14087acb0 {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator FUN_14087acb0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::FUN_14087acb0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14087acb0

// @f4 0x14087ad40
namespace f4m_14087ad40 {
void FUN_14087ad40(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14087ad40

// @f4 0x14087ada0
namespace f4m_14087ada0 {
// Removes the first element of an array of 32-bit values (clearing it when that was the only one).

struct UInt32Array
{
	void FUN_14087ada0();

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void UInt32Array::FUN_14087ada0()
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, 0, 1, base.size - 1, sizeof(uint32_t));
		--base.size;
	}
}
}   // namespace f4m_14087ada0

// @f4 0x14087adf0
namespace f4m_14087adf0 {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b137e0(void* block);
};

// A stand-in for AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> (104 bytes, read from the page size).  src: reasoned
struct AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem {
    uint8_t bytes[0x68];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        FUN_141b137e0(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace f4m_14087adf0

// @f4 0x14087ae70
namespace f4m_14087ae70 {
struct UnkMap_14087ae70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140856880(UnkMap_14087ae70* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14087ae70(UnkMap_14087ae70* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140856880(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14087ae70

// @f4 0x14087aef0
namespace f4m_14087aef0 {
// One 0x68-byte pooled item.
struct PoolItem
{
    uint8_t data[0x68];
};

// A block of 512 items followed by the link to the next block.
struct PoolBlock
{
    PoolItem items[512];
    PoolBlock* next;  // 0xd000
};

// Pool that hands out items from chained blocks, reusing freed blocks first.
struct ItemPool
{
    void* owner;              // 0x00
    PoolBlock** tailLink;     // 0x08
    PoolBlock* currentBlock;  // 0x10
    PoolBlock* freeBlocks;    // 0x18
    PoolItem* cursor;         // 0x20
    PoolBlock* firstBlock;    // 0x28
    uint32_t count;           // 0x30

    PoolItem* FUN_14087aef0();
};

PoolBlock* FUN_141b13790(ItemPool* pool, uint32_t size);

// Returns the next free item, starting a new block when the current one is full.
PoolItem* ItemPool::FUN_14087aef0()
{
    if (!currentBlock || cursor == currentBlock->items + 512)
    {
        PoolBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = FUN_141b13790(this, sizeof(PoolBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        cursor = block->items;
        if (!firstBlock)
            firstBlock = block;
    }
    PoolItem* item = cursor;
    ++count;
    cursor = item + 1;
    return item;
}
}   // namespace f4m_14087aef0

// @f4 0x14087afd0
namespace f4m_14087afd0 {
extern float DAT_145ac7a08;

// Stand-in (Q5 flagged until include/ has the class).
class Cls14087afd0 {
public:
    char pad1[0x14];        // Q4 debt (0x00-0x13)
    int f14;                // +0x14
    char pad2[0x10];        // Q4 debt (0x18-0x27)
    float f28;              // +0x28
    float f2c;              // +0x2c
    char pad3[0x88];        // Q4 debt (0x30-0xb7)
    int fB8;                // +0xb8 state

    void FUN_14087afd0();
};

extern bool FUN_1411dbe20(Cls14087afd0*);
extern bool FUN_1411dbea0(Cls14087afd0*);
extern void FUN_1411dc520(Cls14087afd0*, int);
extern void FUN_1408aced0(Cls14087afd0*);

void Cls14087afd0::FUN_14087afd0()
{
    if (fB8 == 9 || FUN_1411dbe20(this)) {
        if (fB8 == 7) {
            int six = 6;
            bool b = FUN_1411dbea0(this);
            int s = b ? 9 : six;
            int arg = six;
            if (s != six) {
                arg = f14;
            }
            FUN_1411dc520(this, arg);
            fB8 = s;
        } else {
            float d = DAT_145ac7a08 - f28;
            if (d >= f2c) {
                FUN_1408aced0(this);
            }
        }
    } else {
        int six = 6;
        FUN_1411dc520(this, six);
        fB8 = six;
    }
}
}   // namespace f4m_14087afd0
