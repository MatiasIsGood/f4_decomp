// src/f4staging/f4blk_141710000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <string.h>
#include <new>

// @f4 0x141712010
namespace f4m_141712010 {
struct BSFixedString
{
    void* entry;

    bool FUN_141b42020(const char* text) const;
};

// A string handle whose low bit is a flag.
struct TaggedString
{
    uintptr_t raw;

    const char* GetText() const { return reinterpret_cast<const char*>(raw & ~static_cast<uintptr_t>(1)); }
};

struct NameArray : BSTArrayHeapAllocator, BSTArrayBase
{
    bool FUN_141712010(const TaggedString& name);
};

// Returns whether any name in the array equals the given string.
bool NameArray::FUN_141712010(const TaggedString& name)
{
    uint32_t count = size;
    int index = -1;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (static_cast<BSFixedString*>(data)[i].FUN_141b42020(name.GetText()))
            index = static_cast<int>(i);
    }
    return index != -1;
}
}   // namespace f4m_141712010

// @f4 0x141712090
namespace f4m_141712090 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    unsigned int m4;
    int m8;
    int mc;
    uint8_t pad10[0x10];
    void* m20;
};

struct Object2
{
    uint8_t pad0[0x8];
    Object3* m8;
    void* m10;
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    long m30;
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f450(void*, void*);
void FUN_141b0f2e0(void*, void*, int);

void FUN_141712090(Object* apArg1, void* apArg2, unsigned char apArg3)
{
    Object2* pTable = (Object2*)apArg1->m20;
    void* zero = nullptr;
    if (pTable != nullptr)
    {
        uint32_t count = apArg1->m4;
        if (count != 0)
        {
            do
            {
                --count;
                if (pTable->m10 != zero)
                {
                    ((void (*)(void*, void*))apArg2)(pTable, (uint8_t*)pTable + 8);
                    Object3* value = pTable->m8;
                    pTable->m10 = zero;
                    if (value != nullptr)
                    {
                        long refCount = _InterlockedDecrement(&value->m30);
                        if (refCount == 0)
                        {
                            value->vf0(1);
                        }
                    }
                }
                pTable = (Object2*)((uint8_t*)pTable + 0x18);
            } while (count != 0);
        }
        if (apArg3 != 0)
        {
            Object2* block = (Object2*)apArg1->m20;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, block, 0);
            apArg1->m4 = 0;
            apArg1->m20 = zero;
        }
    }
    else
    {
        apArg1->m4 = 0;
    }
    int value2 = apArg1->m4;
    apArg1->m8 = value2;
    apArg1->mc = value2;
}
}   // namespace f4m_141712090

// @f4 0x141712280
namespace f4m_141712280 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void FUN_140006a20(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t FUN_141712280(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_141712280

// @f4 0x1417123a0
namespace f4m_1417123a0 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void FUN_1400041b0(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int FUN_1417123a0(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        FUN_1400041b0(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_1417123a0

// @f4 0x141712540
namespace f4m_141712540 {
struct NiObj_141712540 {
    virtual ~NiObj_141712540();
    uint64_t unk08[5];
    volatile long refCount;
};

struct NiPtr_141712540 {
    NiObj_141712540* ptr;

    __forceinline NiPtr_141712540& operator=(const NiPtr_141712540& other) {
        NiObj_141712540* old = ptr;
        NiObj_141712540* p = other.ptr;
        if (old != p) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    NiPtr_141712540(const NiPtr_141712540& other) : ptr(other.ptr) {
        NiObj_141712540* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry_141712540 {
    uint64_t key;
    NiPtr_141712540 value;
    ScatterEntry_141712540* next;
    ScatterEntry_141712540(const uint64_t& newKey, const NiPtr_141712540& newValue, ScatterEntry_141712540* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141712540;
extern ScatterEntry_141712540* FUN_141715b20(ScatterTable_141712540* table, ScatterEntry_141712540* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141712540 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141712540* sentinel;
    bool SetAt(ScatterEntry_141712540* entries, uint32_t hash, const uint64_t* key, const NiPtr_141712540* value);
};

// src: PC_PDB_2019 0x141712540
bool ScatterTable_141712540::SetAt(ScatterEntry_141712540* entries, uint32_t hash, const uint64_t* key, const NiPtr_141712540* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141712540* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141712540(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141712540* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141712540* freeEntry = FUN_141715b20(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141712540* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141712540(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141712540), entry, sizeof(ScatterEntry_141712540));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141712540(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141712540

// @f4 0x141712880
namespace f4m_141712880 {
struct Resource;
struct ResourcePtr
{
    Resource* resource;
};

struct Entry
{
    const void* key;
    ResourcePtr value;
    Entry* next;
};

void FUN_141b10830(uint32_t* hash, const void* key, uint32_t seed);

struct ResourceTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_141712540(Entry* storage, uint32_t hash, const void* const& key,
                       const ResourcePtr& value, bool* inserted);
    void FUN_141716bb0();
    void FUN_141712880(const void* const& key, const ResourcePtr& value, bool* inserted);
};

void ResourceTable::FUN_141712880(const void* const& key, const ResourcePtr& value, bool* inserted)
{
    uint32_t hashValue;
    FUN_141b10830(&hashValue, key, 0);
    const uint32_t hash = hashValue;
    while (!FUN_141712540(entries, hash, key, value, inserted))
        FUN_141716bb0();
}
}   // namespace f4m_141712880

// @f4 0x141712910
namespace f4m_141712910 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141716cc0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141712710(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141712910(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141712710(table, table->entries, keyHash, key, value, extra)) {
        FUN_141716cc0(table);
    }
}
}   // namespace f4m_141712910

// @f4 0x1417129c0
namespace f4m_1417129c0 {
// A byte array: the heap block and its capacity, followed by the element count.
struct ByteArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Constructs one of the two parts above in place.
void FUN_141b10fd0(BSTArrayHeapAllocator* storage);
void FUN_141b10d00(BSTArrayBase* base);

// Reserves room for `capacity` bytes.
void FUN_141b10d50(BSTArrayBase* base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t itemSize);

// Builds a byte array with the requested capacity.
ByteArray* FUN_1417129c0(ByteArray* object, uint32_t capacity)
{
    FUN_141b10fd0(&object->storage);
    FUN_141b10d00(&object->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&object->storage);
    FUN_141b10d50(&object->base, &allocator, capacity, sizeof(uint8_t));
    return object;
}
}   // namespace f4m_1417129c0

// @f4 0x141712bc0
namespace f4m_141712bc0 {
union HandleState
{
    long word;
    struct
    {
        uint16_t references;
        uint16_t handle;
    } fields;
};

struct HandleObject
{
    void* dispatch;
    HandleState state;

    void AddHandleReference()
    {
        if (state.fields.handle)
        {
            long observed;
            long updated;
            do
            {
                observed = state.word;
                updated = (observed & ~0xffff) | ((static_cast<uint32_t>(observed) + 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&state.word, updated, observed) != observed);
        }
    }
};

struct HandleRef
{
    HandleObject* object;

    void CopyFrom(const HandleRef& source)
    {
        object = source.object;
        HandleObject* target = source.object;
        if (target)
            target->AddHandleReference();
    }
};

struct NamedHandle
{
    void* name;
    HandleRef handle;
};

void FUN_141b41d70(void** name, const char* text);

NamedHandle* FUN_141712bc0(NamedHandle* destination, const char* name, const HandleRef& source)
{
    FUN_141b41d70(&destination->name, name);
    destination->handle.CopyFrom(source);
    return destination;
}
}   // namespace f4m_141712bc0

// @f4 0x141712c50
namespace f4m_141712c50 {
class BSFixedString {
public:
    void* data;
    // Copy constructor body.
    BSFixedString* FUN_141b41d70(const BSFixedString& other);
};

// Reference word: a 16-bit count and 16 bits of flags.
union RefCountWord {
    long raw;
    struct {
        uint32_t count : 16;
        uint32_t flags : 16;
    } bits;
};

// Shared object with a 16-bit reference count at +8.
struct SharedEntry {
    void* unk00;       // 0x00
    long refWord;      // 0x08

    uint16_t GetFlags() const { return reinterpret_cast<const uint16_t*>(&refWord)[1]; }
    void IncRef()
    {
        long oldValue, newValue;
        do {
            oldValue = refWord;
            RefCountWord word;
            word.raw = oldValue;
            word.bits.count = word.bits.count + 1;
            newValue = word.raw;
        } while (_InterlockedCompareExchange(&refWord, newValue, oldValue) != oldValue);
    }
};

struct SharedHandle {
    SharedEntry* entry;
};

struct NamedEntry {
    BSFixedString name;     // 0x00
    SharedHandle shared;    // 0x08
    void* value;            // 0x10

    NamedEntry* FUN_141712c50(void* newValue, const BSFixedString& newName, const SharedHandle& handle);
};

NamedEntry* NamedEntry::FUN_141712c50(void* newValue, const BSFixedString& newName, const SharedHandle& handle)
{
    name.FUN_141b41d70(newName);
    shared.entry = handle.entry;
    if (handle.entry && handle.entry->GetFlags() != 0)
        handle.entry->IncRef();
    value = newValue;
    return this;
}
}   // namespace f4m_141712c50

// @f4 0x141712e20
namespace f4m_141712e20 {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const DAT_142d3b428;   // IGCQueue vftable
extern const void* const DAT_142dc1f88;   // CleanupQueue vftable
extern void* DAT_145b04780;               // singleton instance
extern void* DAT_145a73d10;               // queue collection

struct ItemQueue_140d261c0 { char data[0xe00]; };
void FUN_141712f60(ItemQueue_140d261c0* queue);
void FUN_141b66d40(void* collection, void* queue);

struct SingletonBase_140d261c0 { char pad[0x78]; };

struct OverflowList_140d261c0
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow_140d261c0
{
    ItemQueue_140d261c0 itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList_140d261c0 overflow;

    void Init()
    {
        FUN_141712f60(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct CleanupQueue_140d261c0
{
    const void* vtable;
    SingletonBase_140d261c0 singleton;
    QueueWithOverflow_140d261c0 queue;

    CleanupQueue_140d261c0* FUN_141712e20();
};

CleanupQueue_140d261c0* CleanupQueue_140d261c0::FUN_141712e20()
{
    vtable = &DAT_142d3b428;
    SingletonBase_140d261c0* base = &singleton;
    DAT_145b04780 = base ? (CleanupQueue_140d261c0*)((char*)base - 8) : 0;
    vtable = &DAT_142dc1f88;
    queue.Init();
    if (DAT_145a73d10)
        FUN_141b66d40(DAT_145a73d10, this);
    return this;
}
}   // namespace f4m_141712e20

// @f4 0x141712f40
namespace f4m_141712f40 {
void FUN_141712f60(void* apThis);

void* FUN_141712f40(void* apThis)
{
	FUN_141712f60(apThis);
	return apThis;
}
}   // namespace f4m_141712f40

// @f4 0x141712f60
namespace f4m_141712f60 {
struct SubBehaviorGraphSingletonDataQueueItem {
    void* object;

    SubBehaviorGraphSingletonDataQueueItem() : object(0) {}
};

struct SubBehaviorGraphSingletonDataPointerQueue {
    SubBehaviorGraphSingletonDataQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    SubBehaviorGraphSingletonDataPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void FUN_1417150b0(SubBehaviorGraphSingletonDataPointerQueue* queue, SubBehaviorGraphSingletonDataQueueItem* item);

// src: Reasoned from the BSSubBehaviorGraphSingletonDataQueuePolicy caller and the BSTLocklessQueue object layout.
struct SubBehaviorGraphSingletonDataObjectQueue {
    SubBehaviorGraphSingletonDataQueueItem data[64];
    SubBehaviorGraphSingletonDataPointerQueue queued;
    SubBehaviorGraphSingletonDataPointerQueue free;

    SubBehaviorGraphSingletonDataObjectQueue();
};

SubBehaviorGraphSingletonDataObjectQueue::SubBehaviorGraphSingletonDataObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        FUN_1417150b0(&free, &data[i]);
}
}   // namespace f4m_141712f60
