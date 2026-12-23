// src/f4staging/f4blk_142750000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x142753050
namespace f4m_142753050 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FUN_142703a20(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void FUN_142753050(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FUN_142703a20(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_142753050

// @f4 0x142753160
namespace f4m_142753160 {
extern "C" void FUN_142703a20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b14580(void* a, void* b);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct RefCounted_142753160 {
    volatile long refCount;
};

struct Cls_142753160 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Entry_142753160 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_142753160(Cls_142753160* self, void (*callback)(void*, void**), uint8_t flag)
{
    Entry_142753160* entry = static_cast<Entry_142753160*>(self->unk20);
    if (entry != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    callback(entry, &entry->unk08);
                    void* ptr = entry->unk08;
                    entry->unk10 = nullptr;
                    if (ptr != nullptr) {
                        if (_InterlockedDecrement(&static_cast<RefCounted_142753160*>(ptr)->refCount) == 0) {
                            FUN_142703a20(ptr);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
                        }
                    }
                }
                entry = reinterpret_cast<Entry_142753160*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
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
}   // namespace f4m_142753160

// @f4 0x142753250
namespace f4m_142753250 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

struct InternedName
{
    const char* text;
};

void FUN_141b41e60(InternedName* name);

struct SharedValue;
struct SharedValueDispatch
{
    void (*Destroy)(SharedValue* value, uint32_t flags);
};
struct SharedValue
{
    const SharedValueDispatch* dispatch;
    volatile long referenceCount;
};

typedef void (*EntryCallback)(const InternedName& name, SharedValue*& value);

struct TableEntry
{
    InternedName name;
    SharedValue* value;
    TableEntry* next;

    void Clear(EntryCallback callback)
    {
        callback(name, value);
        SharedValue* previous = value;
        next = 0;
        if (previous && !_InterlockedDecrement(&previous->referenceCount))
            previous->dispatch->Destroy(previous, 1);
        FUN_141b41e60(&name);
    }
};

struct NameTable
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSearchIndex;
    TableEntry* chainEnd;
    void* allocationPolicy;
    TableEntry* entries;

    void FUN_142753250(EntryCallback callback, bool releaseStorage);
};

void NameTable::FUN_142753250(EntryCallback callback, bool releaseStorage)
{
    TableEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
                entry->Clear(callback);
            ++entry;
        }

        if (releaseStorage)
        {
            ReleaseMemory(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }

    freeCount = capacity;
    freeSearchIndex = capacity;
}
}   // namespace f4m_142753250

// @f4 0x142753340
namespace f4m_142753340 {
extern "C" void FUN_14275cb80(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void FUN_141b41e60(void* self);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Cls_142753340 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* data;
};

struct Entry_142753340 {
    volatile long refCount;
    uint32_t unk04;
    void* ptr;
    void* unk10;
};

extern "C" void FUN_142753340(Cls_142753340* self, void (*fn)(void*, void*), uint8_t flag)
{
    Entry_142753340* entry = static_cast<Entry_142753340*>(self->data);
    if (entry != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (entry->unk10 != nullptr) {
                    fn(entry, &entry->ptr);
                    Entry_142753340* p = static_cast<Entry_142753340*>(entry->ptr);
                    entry->unk10 = nullptr;
                    if (p != nullptr) {
                        if (_InterlockedDecrement(&p->refCount) == 0) {
                            FUN_14275cb80(p);
                            if (DAT_1438cce00 != 2) {
                                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                            }
                            FUN_141b0f2e0(&DAT_1438cc980, p, false);
                        }
                    }
                    FUN_141b41e60(entry);
                }
                entry = reinterpret_cast<Entry_142753340*>(reinterpret_cast<uint8_t*>(entry) + 0x18);
            } while (count != 0);
        }
        if (flag != 0) {
            void* block = self->data;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, false);
            self->count = 0;
            self->data = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t c = self->count;
    self->unk08 = c;
    self->unk0c = c;
}
}   // namespace f4m_142753340

// @f4 0x142753460
namespace f4m_142753460 {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;  // 00
};

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// An intrusively reference-counted object with a virtual destructor.
class RefCountedObject
{
public:
    virtual ~RefCountedObject();

    volatile long refCount;  // 08
};

// Smart pointer that releases its object when the last reference goes away.
struct RefCountedPtr_142753460
{
    RefCountedObject* object;

    ~RefCountedPtr_142753460()
    {
        RefCountedObject* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0) {
            delete current;
        }
    }
};

// One slot of a hash table keyed by string.
struct HashEntry
{
    BSFixedString key;    // 00
    RefCountedPtr_142753460 value;  // 08
    HashEntry* next;      // 10
};

typedef void (*HashEntryVisitor)(HashEntry* entry, RefCountedPtr_142753460* value);

// String-keyed hash table of reference-counted objects.
struct HashTable
{
    uint32_t pad00;       // 00
    uint32_t capacity;    // 04
    uint32_t free;        // 08
    uint32_t good;        // 0C
    HashEntry* sentinel;  // 10
    uint64_t pad18;       // 18
    HashEntry* entries;   // 20
};

// Destroys every used slot (after handing it to the visitor) and optionally releases the slot storage.
void FUN_142753460(HashTable* table, HashEntryVisitor visitor, bool release)
{
    HashEntry* entry = table->entries;
    if (entry) {
        uint32_t count = table->capacity;
        while (count) {
            --count;
            if (entry->next) {
                visitor(entry, &entry->value);
                RefCountedObject* object = entry->value.object;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    delete object;
                }
                entry->key.~BSFixedString();
            }
            ++entry;
        }
        if (release) {
            HashEntry* storage = table->entries;
            GetMemoryManager().Deallocate(storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    } else {
        table->capacity = 0;
    }
    table->free = table->capacity;
    table->good = table->capacity;
}
}   // namespace f4m_142753460

// @f4 0x142753550
namespace f4m_142753550 {
// Generic shapes for a table of named, reference-counted entries.
struct BSFixedString {
    uint64_t handle;
    ~BSFixedString();
};

struct RefTarget {
    uint32_t refCount;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
};

struct TableEntry {
    BSFixedString name;
    RefTarget* value;
    uint64_t flag;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    TableEntry* entries;
};

typedef void (*EntryCallback)(TableEntry* entry, RefTarget** value);

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager* manager, uint32_t* guard);
extern void FUN_1412f9a60(void* object, void (*handler)(), bool flag);
extern void FUN_1413033a0();

inline void ReleaseStorage(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

void FUN_142753550(EntryTable* table, EntryCallback callback, bool freeStorage)
{
    TableEntry* entries = table->entries;
    if (entries) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entries->flag != 0) {
                    callback(entries, &entries->value);
                    RefTarget* value = entries->value;
                    entries->flag = 0;
                    if (value) {
                        if (_InterlockedDecrement(reinterpret_cast<long*>(&value->refCount)) == 0) {
                            FUN_1412f9a60(&value->field_10, FUN_1413033a0, true);
                            ReleaseStorage(value);
                        }
                    }
                    entries->name.~BSFixedString();
                }
                ++entries;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ReleaseStorage(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142753550

// @f4 0x142753680
namespace f4m_142753680 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_142753680(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_142753680

// @f4 0x142753740
namespace f4m_142753740 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

inline void HeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(memory, false);
}

struct ScriptObjectData {
    long refCount;
};

// Destroys the object's members (the reference count has reached zero).
void FUN_142718050(ScriptObjectData* object);

struct ObjectEntry {
    void* key;
    ScriptObjectData* value;
    void* unk10;
    ObjectEntry* next;
};

typedef void (*EntryVisitor)(ObjectEntry* entry, ScriptObjectData** value);

struct ObjectTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ObjectEntry* entries;

    void FUN_142753740(EntryVisitor visitor, bool freeMemory);
};

// Passes every used entry to the visitor, releases its object and empties the table, optionally freeing the storage.
void ObjectTable::FUN_142753740(EntryVisitor visitor, bool freeMemory)
{
    ObjectEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                visitor(entry, &entry->value);
                ScriptObjectData* object = entry->value;
                entry->next = 0;
                if (object && _InterlockedDecrement(&object->refCount) == 0) {
                    FUN_142718050(object);
                    HeapFree(object);
                }
            }
            ++entry;
        }
        if (freeMemory) {
            HeapFree(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace f4m_142753740

// @f4 0x142753850
namespace f4m_142753850 {
extern uint32_t FUN_1426ed210(void* p);
extern void FUN_1426ebfa0(void* p);
extern void FUN_141b0f450(void* mgr, uint32_t* initState);
extern void FUN_141b0f2e0(void* mgr, void* ptr, bool aligned);

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

__forceinline void BSFree_142753850(void* p) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, p, false);
}

struct SmallSharedArr_142753850 {
    uint32_t size;
    uint32_t unk04;
    uint64_t data;

    __forceinline ~SmallSharedArr_142753850() {
        if (size == 1) {
            data &= ~1ULL;
            void* p = (void*)data;
            if (p && FUN_1426ed210(p) == 0) {
                FUN_1426ebfa0(p);
                BSFree_142753850(p);
            }
        }
    }
};

struct ScatterEntry_142753850 {
    uint64_t key;
    SmallSharedArr_142753850 value;
    ScatterEntry_142753850* next;

    __forceinline ~ScatterEntry_142753850() {
        next = 0;
    }
};

typedef void (*Callback_142753850)(const uint64_t&, const SmallSharedArr_142753850&);

struct ScatterTableBase_142753850 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142753850* sentinel;
    uint64_t unk18;
    ScatterEntry_142753850* entries;

    void KillTable(Callback_142753850 fn, bool freeMem);
};

// src: PC_PDB_2019 0x142753850
void ScatterTableBase_142753850::KillTable(Callback_142753850 fn, bool freeMem) {
    ScatterEntry_142753850* cur = entries;
    if (cur) {
        uint32_t rem = capacity;
        while (rem) {
            --rem;
            if (cur->next) {
                fn(cur->key, cur->value);
                cur->~ScatterEntry_142753850();
            }
            ++cur;
        }
        if (freeMem) {
            BSFree_142753850(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    lastFreeIndex = capacity;
}
}   // namespace f4m_142753850

// @f4 0x142753970
namespace f4m_142753970 {
extern char FUN_142767c00;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_142753550(void* object, void* table, bool flag);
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
void FUN_142753970(EntryTable* table, EntryCallback callback, bool freeStorage) {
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
                            FUN_142753550(&shared->payload, &FUN_142767c00, true);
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
}   // namespace f4m_142753970

// @f4 0x142753a90
namespace f4m_142753a90 {
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
//     BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, ...>, 8>::KillTable
// src: PDB 1.10.155

// BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> // src: PDB 1.10.155
struct ScriptObjectPtr
{
    void *pPtr; // +0
};

// BSTScatterTableEntry<unsigned __int64, BSTSmartPointer<BSScript::Object>, ...> // src: PDB 1.10.155
struct ScriptObjectEntry
{
    unsigned __int64 Key;     // +0
    ScriptObjectPtr Value;    // +8
    ScriptObjectEntry *pNext; // +0x10
};

// BSTScatterTableBase for this instantiation // src: PDB 1.10.155
struct ScriptObjectTable
{
    char pad_0;
    unsigned int uiSize;        // +4
    unsigned int uiFree;        // +8
    unsigned int uiLastFree;    // +0xC
    char pad_10[0x10];
    ScriptObjectEntry *pTable;  // +0x20
};

typedef void (__fastcall *ScriptObjectFunctor)(const unsigned __int64 *key, const ScriptObjectPtr *value);

unsigned int __fastcall FUN_1426ed210(void *pObject);                // BSScript::Object::DecRef // src: PDB 1.10.155
void __fastcall FUN_1426ebfa0(void *pObject);                        // BSScript::Object::~Object // src: PDB 1.10.155
void __fastcall FUN_141b0f450(unsigned char *buffer, unsigned int *fence); // MemoryManager::UpdateInitState // src: PDB 1.10.155
void __fastcall FUN_141b0f2e0(unsigned char *buffer, void *pObject, bool release); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void __fastcall FUN_142753a90(ScriptObjectTable *table, ScriptObjectFunctor functor, bool abFreeMemory)
{
    ScriptObjectEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                void *pPtr = pTable->Value.pPtr;
                pTable->pNext = nullptr;
                if (pPtr != nullptr && FUN_1426ed210(pPtr) == 0)
                {
                    FUN_1426ebfa0(pPtr);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(DAT_1438cc980, pPtr, false);
                }
            }
        }
        if (abFreeMemory)
        {
            ScriptObjectEntry *v9 = table->pTable;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(DAT_1438cc980, v9, false);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_142753a90

// @f4 0x142753bb0
namespace f4m_142753bb0 {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct SharedHolder
{
    long refCount;
};

void FUN_14271b7e0(SharedHolder* holder);

struct Entry
{
    uint64_t field_00;
    SharedHolder* holder;
    void* payload;
};

typedef void (*EntryCallback)(Entry* entry, SharedHolder** holderSlot);

struct EntryList
{
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

// Runs a callback over each live entry, drops its shared reference, and optionally frees the storage.
void FUN_142753bb0(EntryList* list, EntryCallback callback, bool freeStorage)
{
    Entry* entry = list->entries;
    if (entry != 0)
    {
        uint32_t remaining = list->count;
        if (remaining != 0)
        {
            do
            {
                --remaining;
                if (entry->payload != 0)
                {
                    callback(entry, &entry->holder);
                    SharedHolder* holder = entry->holder;
                    entry->payload = 0;
                    if (holder != 0 && _InterlockedDecrement(&holder->refCount) == 0)
                    {
                        FUN_14271b7e0(holder);
                        if (DAT_1438cce00 != 2)
                        {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        FUN_141b0f2e0(&DAT_1438cc980, holder, 0);
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage)
        {
            Entry* storage = list->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, 0);
            list->count = 0;
            list->entries = 0;
        }
    }
    else
    {
        list->count = 0;
    }
    list->field_08 = list->count;
    list->field_0c = list->count;
}
}   // namespace f4m_142753bb0

// @f4 0x142753cc0
namespace f4m_142753cc0 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753cc0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753cc0

// @f4 0x142753d40
namespace f4m_142753d40 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753d40(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753d40

// @f4 0x142753dc0
namespace f4m_142753dc0 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753dc0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753dc0

// @f4 0x142753e40
namespace f4m_142753e40 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753e40(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753e40

// @f4 0x142753ec0
namespace f4m_142753ec0 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753ec0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753ec0

// @f4 0x142753f40
namespace f4m_142753f40 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753f40(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753f40

// @f4 0x142753fc0
namespace f4m_142753fc0 {
extern char DAT_142d8dce0;

void FUN_14270a120(void* object);
void FUN_14270a140(void* object);
void FUN_141b41ca0(void* object);
void FUN_141b41e60(void* object);
void FUN_14270a8f0(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void FUN_142753fc0(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = lambda;
    FUN_141b41ca0(&message.cachedMessage);
    FUN_14270a8f0(logger, &message, severity);
    FUN_141b41e60(&message.cachedMessage);
    FUN_14270a140(&message);
}
}   // namespace f4m_142753fc0
