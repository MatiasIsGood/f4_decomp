// src/f4staging/f4blk_140c30000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include <windows.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140c3e0a0
namespace f4m_140c3e0a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140c3e0a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140c3e0a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140c3e0a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140c3e0a0 {
    explicit ReadLockGuard140c3e0a0(ReadWriteLock140c3e0a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140c3e0a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140c3e0a0* lock;
};

struct Collection140c3e0a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140c3e0a0 lock;  // 78

    void FUN_140c3e0a0(void* argument);
};
// Work on the items with `argument`.
void FUN_140c3dfe0(void* items, void* argument) throw();

// Run FUN_140c3dfe0 on the items under the read lock.
void Collection140c3e0a0::FUN_140c3e0a0(void* argument)
{
    ReadLockGuard140c3e0a0 guard(&lock);
    FUN_140c3dfe0(items, argument);
}
}   // namespace f4m_140c3e0a0

// @f4 0x140c3e0f0
namespace f4m_140c3e0f0 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& FUN_14006b1f0();
// lambda operator()
int FUN_140c3d700(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void FUN_140c3e0f0(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = FUN_14006b1f0().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!FUN_140c3d700(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!FUN_140c3d700(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140c3e0f0

// @f4 0x140c3e220
namespace f4m_140c3e220 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock140c3e220 {
    uint32_t words[2];
};

void FUN_141b10930(EntryLock140c3e220* lock) throw();
void FUN_141b10bf0(EntryLock140c3e220* lock) throw();

struct ReadLockGuard140c3e220 {
    EntryLock140c3e220* lock;
    ReadLockGuard140c3e220(EntryLock140c3e220* target) : lock(target) { FUN_141b10930(lock); }
    ~ReadLockGuard140c3e220()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct Entry140c3e220 {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList140c3e220 {
    uint8_t unk00[0x58];
    Entry140c3e220* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock140c3e220 lock;

    inline Entry140c3e220* Begin() { return !count ? 0 : entries; }
    inline Entry140c3e220* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner140c3e220 {
    uint8_t unk00[0xf8];
    EntryList140c3e220* list;
};

struct EntryVisitor140c3e220;

bool FUN_1401a6c20(Entry140c3e220* entry, void* filter) throw();
uint32_t FUN_140c3d600(EntryVisitor140c3e220* visitor, Entry140c3e220* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries_140c3e220(EntryOwner140c3e220* owner, EntryVisitor140c3e220* visitor)
{
    EntryList140c3e220* list = owner->list;
    if (!list)
        return;
    ReadLockGuard140c3e220 guard(&list->lock);
    struct { Entry140c3e220* p; } it;
    it.p = list->Begin();
    Entry140c3e220* end = list->End();
    for (; it.p != end; ++it.p) {
        if (FUN_1401a6c20(it.p, 0)) {
            if (FUN_140c3d600(visitor, it.p) != 1)
                break;
        }
    }
}
}   // namespace f4m_140c3e220

// @f4 0x140c3e2d0
namespace f4m_140c3e2d0 {
struct Item {
    uint8_t field_000[0x16c];
    uint32_t flags;
    uint32_t kind;
};

struct ItemList {
    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Owner {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    ItemList lists[1];
};

struct Query {
    const int* wanted;
    void* target;
};

int FUN_140c3d700(void* target, Item* item);

// Walks one list and stops at the first matching item the target rejects.
void FUN_140c3e2d0(Owner* owner, int index, Query* query) {
    for (Item* item : owner->lists[index]) {
        if (item) {
            int kind = *query->wanted;
            if (kind == 10 || item->kind == kind) {
                bool disabled = ((item->flags >> 1) & 1) != 0;
                if (!disabled) {
                    if (FUN_140c3d700(query->target, item) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_140c3e2d0

// @f4 0x140c3e360
namespace f4m_140c3e360 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c3e360 { uint64_t key; void* value; ScatterEntry_140c3e360* next; };

struct ScatterTable_140c3e360 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c3e360* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c3e360* entries;

    __forceinline ScatterEntry_140c3e360* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c3e360* result = 0;
        if (entries) {
            ScatterEntry_140c3e360* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c3e360 {
    uint8_t pad0[0x20];
    ScatterTable_140c3e360 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140c3e360(Owner_140c3e360* self, const uint64_t& key)
{
    void* value = 0;
    ScatterEntry_140c3e360* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140c3e360

// @f4 0x140c3e3f0
namespace f4m_140c3e3f0 {
extern unsigned char DAT_145a69a70[];
extern void* DAT_145a69a68;
void* FUN_140c3e6e0(void*, void*);

void FUN_140c3e3f0(void* apArg1)
{
    if (DAT_145a69a68 == 0)
    {
        DAT_145a69a68 = FUN_140c3e6e0(DAT_145a69a70, apArg1);
    }
}
}   // namespace f4m_140c3e3f0

// @f4 0x140c3e420
namespace f4m_140c3e420 {
extern unsigned char DAT_145a69a70[];
extern void* DAT_145a69a68;
void* FUN_140c3e6e0(void*, void*);

void FUN_140c3e420(void* apArg1)
{
    if (DAT_145a69a68 == 0)
    {
        DAT_145a69a68 = FUN_140c3e6e0(DAT_145a69a70, apArg1);
    }
}
}   // namespace f4m_140c3e420

// @f4 0x140c3e450
namespace f4m_140c3e450 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<PerkPointIncreaseEvent>*, BSTEventSink<PerkPointIncreaseEvent>*>: tells whether two items are the same.
struct BSTEventSinkPerkPointIncreaseEventEqualFunctor {
    bool operator()(const BSTEventSinkPerkPointIncreaseEvent* a, const BSTEventSinkPerkPointIncreaseEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key, BSTEventSinkPerkPointIncreaseEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c3e450

// @f4 0x140c3e4b0
namespace f4m_140c3e4b0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkPerkPointIncreaseEventPtrArray& array, BSTEventSinkPerkPointIncreaseEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkPerkPointIncreaseEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_140c3e4b0

// @f4 0x140c3e560
namespace f4m_140c3e560 {
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (passes the object held at offset 0 and its argument to FUN_141b0a730 with mode 1, then answers 1).
uint32_t FUN_140c3e560(void** holder, void* argument)
{
    FUN_141b0a730(*holder, argument, 1);
    return 1;
}
}   // namespace f4m_140c3e560

// @f4 0x140c3e5a0
namespace f4m_140c3e5a0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140c3e5a0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140c3e5a0

// @f4 0x140c3e600
namespace f4m_140c3e600 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140C3E600 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140C3E600();
};

// Starts unlocked with empty lists.
LockedLists140C3E600::LockedLists140C3E600() : flag(false)
{
}
}   // namespace f4m_140c3e600

// @f4 0x140c3e790
namespace f4m_140c3e790 {
void FUN_140c47ac0(char*, void*);
extern char DAT_142d2c060[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* FUN_140c3e790(char* arg0, uint8_t arg1, void* arg2)
{
    FUN_140c47ac0(arg0, arg2);
    *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
    *reinterpret_cast<char**>(arg0) = DAT_142d2c060;
    return arg0;
}
}   // namespace f4m_140c3e790

// @f4 0x140c3e7d0
namespace f4m_140c3e7d0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140c3e7d0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkPerkPointIncreaseEventPtrArray::FUN_140c3e7d0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140c3e7d0

// @f4 0x140c3e810
namespace f4m_140c3e810 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_140c3e810(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_140c3e810

// @f4 0x140c3e8e0
namespace f4m_140c3e8e0 {
struct RegisteredObject140c3e8e0 { const void* dispatch; void* state; unsigned char cleanupMember; };
void FUN_140c3e810(void* member);
extern const char DAT_142c4b900[];
extern void* DAT_145a69a68;

void FUN_140c3e8e0(RegisteredObject140c3e8e0* self)
{
    FUN_140c3e810(&self->cleanupMember);
    self->dispatch = DAT_142c4b900;
    DAT_145a69a68 = nullptr;
}
}   // namespace f4m_140c3e8e0

// @f4 0x140c3e920
namespace f4m_140c3e920 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140c3e920(char* arg0, uint8_t arg1)
{
    uint8_t value1 = *reinterpret_cast<uint8_t*>((arg0 + 0x18));
    if (value1 != arg1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        *reinterpret_cast<uint8_t*>((arg0 + 0x18)) = arg1;
        (*reinterpret_cast<void (***)(char*)>(arg0))[5](arg0);
    }
    return arg0;
}
}   // namespace f4m_140c3e920

// @f4 0x140c3e95c
namespace f4m_140c3e95c {
struct PipboyPlayerInfoDataPrimaryBase_140c3e95c {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e95c();
    char pad[0x90];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e95c {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e95c();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e95c, public PipboyPlayerInfoDataSecondaryBase_140c3e95c {
public:
    // src: RTTI 0x140c3e95c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e95c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e95c<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e95c

// @f4 0x140c3e968
namespace f4m_140c3e968 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e968 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e968();
    char pad[0x98];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e968 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e968();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e968, public PipboyPlayerInfoDataSecondaryBase_140c3e968 {
public:
    // src: RTTI 0x140c3e968
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e968() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e968<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e968

// @f4 0x140c3e974
namespace f4m_140c3e974 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e974 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e974();
    char pad[0xa0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e974 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e974();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e974, public PipboyPlayerInfoDataSecondaryBase_140c3e974 {
public:
    // src: RTTI 0x140c3e974
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e974() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e974<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e974

// @f4 0x140c3e980
namespace f4m_140c3e980 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e980 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e980();
    char pad[0xa8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e980 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e980();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e980, public PipboyPlayerInfoDataSecondaryBase_140c3e980 {
public:
    // src: RTTI 0x140c3e980
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e980() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e980<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e980

// @f4 0x140c3e98c
namespace f4m_140c3e98c {
struct PipboyPlayerInfoDataPrimaryBase_140c3e98c {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e98c();
    char pad[0xb0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e98c {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e98c();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e98c, public PipboyPlayerInfoDataSecondaryBase_140c3e98c {
public:
    // src: RTTI 0x140c3e98c
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e98c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e98c<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e98c

// @f4 0x140c3e998
namespace f4m_140c3e998 {
// src: RTTI PipboyPlayerInfoData base classes in virtual table order
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }

class PipboyThrottleManager;
class PipboyValue {};
class PipboyObject : public PipboyValue {};
struct PipboyValueChangedEvent;

// src: reasoned layout of the data group and the six sinks preceding HourPassed.
// Only the sink whose destructor adjusts the object pointer needs a separate base.
class PlayerInfoPrefix
{
public:
    virtual ~PlayerInfoPrefix();

    BSTEventSource<PipboyValueChangedEvent> valueChanges;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSSpinLock lock;
    BSTArray<PipboyValue*, BSTArrayHeapAllocator> changedValues;

    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValueSink;
    BSTEventSink<BGSInventoryListEvent::Event> inventorySink;
    BSTEventSink<ActorEquipManagerEvent::Event> equipSink;
    BSTEventSink<LevelIncrease::Event> levelSink;
    BSTEventSink<PerkPointIncreaseEvent> perkPointSink;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntrySink;
};

// src: PC_PDB_2019 0x140c3e998
// RTTI and the deleting destructor identify the HourPassed base adjustment.
class PipboyPlayerInfoData : public PlayerInfoPrefix, public BSTEventSink<HourPassed::Event>
{
public:
    PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object);
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::PipboyPlayerInfoData(PipboyThrottleManager& manager, PipboyObject& object)
{
    throttleManager = &manager;
    root = &object;
}
}   // namespace f4m_140c3e998

// @f4 0x140c3e9a4
namespace f4m_140c3e9a4 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9a4 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9a4();
    char pad[0xc0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9a4 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9a4();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9a4, public PipboyPlayerInfoDataSecondaryBase_140c3e9a4 {
public:
    // src: RTTI 0x140c3e9a4
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9a4() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9a4<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9a4

// @f4 0x140c3e9b0
namespace f4m_140c3e9b0 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9b0 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9b0();
    char pad[0xc8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9b0 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9b0();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9b0, public PipboyPlayerInfoDataSecondaryBase_140c3e9b0 {
public:
    // src: RTTI 0x140c3e9b0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9b0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9b0<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9b0

// @f4 0x140c3e9bc
namespace f4m_140c3e9bc {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9bc {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9bc();
    char pad[0xd0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9bc {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9bc();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9bc, public PipboyPlayerInfoDataSecondaryBase_140c3e9bc {
public:
    // src: RTTI 0x140c3e9bc
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9bc() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9bc<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9bc

// @f4 0x140c3e9c8
namespace f4m_140c3e9c8 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9c8 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9c8();
    char pad[0xd8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9c8 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9c8();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9c8, public PipboyPlayerInfoDataSecondaryBase_140c3e9c8 {
public:
    // src: RTTI 0x140c3e9c8
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9c8() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9c8<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9c8

// @f4 0x140c3e9d4
namespace f4m_140c3e9d4 {
// src: RTTI for the event sinks in PipboyPlayerInfoData
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace BGSInventoryListEvent { struct Event; }
namespace ActorEquipManagerEvent { struct Event; }
namespace LevelIncrease { struct Event; }
struct PerkPointIncreaseEvent;
namespace PerkValueEvents { struct PerkEntryUpdatedEvent; }
namespace HourPassed { struct Event; }
namespace SPECIALMenuEvent { struct NameChangedEvent; }
struct PlayerUpdateEvent;
namespace BGSInventoryItemEvent { struct Event; }
namespace PlayerActiveEffectChanged { struct Event; }
struct PipboyValueChangedEvent;
class PipboyThrottleManager;
class PipboyValue;

// src: reasoned layout of the primary group and preceding sink subobjects
class PipboyPlayerInfoPrefix
{
public:
    virtual ~PipboyPlayerInfoPrefix();

    CRITICAL_SECTION lock;
    PipboyThrottleManager* throttleManager;
    PipboyValue* root;
    BSTEventSource<PipboyValueChangedEvent> valueChanged;
    BSTEventSink<ActorValueEvents::ActorValueChangedEvent> actorValue;
    BSTEventSink<BGSInventoryListEvent::Event> inventoryList;
    BSTEventSink<ActorEquipManagerEvent::Event> equipment;
    BSTEventSink<LevelIncrease::Event> level;
    BSTEventSink<PerkPointIncreaseEvent> perkPoints;
    BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent> perkEntry;
    BSTEventSink<HourPassed::Event> hour;
    BSTEventSink<SPECIALMenuEvent::NameChangedEvent> name;
    BSTEventSink<PlayerUpdateEvent> playerUpdate;
    BSTEventSink<BGSInventoryItemEvent::Event> inventoryItem;
};

// src: RTTI, PC_PDB_2019 0x140c3e9d4 (singleton attribution unverified)
class PipboyPlayerInfoData : public PipboyPlayerInfoPrefix,
                             public BSTEventSink<PlayerActiveEffectChanged::Event>
{
public:
    virtual ~PipboyPlayerInfoData();
};

PipboyPlayerInfoData::~PipboyPlayerInfoData()
{
}
}   // namespace f4m_140c3e9d4

// @f4 0x140c3e9e0
namespace f4m_140c3e9e0 {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9e0 {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9e0();
    char pad[0xe8];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9e0 {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9e0();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9e0, public PipboyPlayerInfoDataSecondaryBase_140c3e9e0 {
public:
    // src: RTTI 0x140c3e9e0
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9e0() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9e0<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9e0

// @f4 0x140c3e9ec
namespace f4m_140c3e9ec {
struct PipboyPlayerInfoDataPrimaryBase_140c3e9ec {
    virtual ~PipboyPlayerInfoDataPrimaryBase_140c3e9ec();
    char pad[0xf0];
};

struct PipboyPlayerInfoDataSecondaryBase_140c3e9ec {
    virtual ~PipboyPlayerInfoDataSecondaryBase_140c3e9ec();
};

class PipboyPlayerInfoData : public PipboyPlayerInfoDataPrimaryBase_140c3e9ec, public PipboyPlayerInfoDataSecondaryBase_140c3e9ec {
public:
    // src: RTTI 0x140c3e9ec
    virtual ~PipboyPlayerInfoData();
};


template <class T>
void InstantiateVtable_140c3e9ec() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_140c3e9ec<PipboyPlayerInfoData>();
}   // namespace f4m_140c3e9ec

// @f4 0x140c3ea00
namespace f4m_140c3ea00 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145a69a68;

struct EventSource140c3ea00 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource140c3ea00* FUN_140c3ea00(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_140c3e810(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource140c3ea00* EventSource140c3ea00::FUN_140c3ea00(uint32_t flags)
{
    FUN_140c3e810(source);
    vftable = DAT_142c4b900;
    DAT_145a69a68 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140c3ea00

// @f4 0x140c3ea70
namespace f4m_140c3ea70 {
extern const void* const DAT_142d2c060[];
void FUN_140c47af0(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI PipboyPrimitiveValueChar; REASONED destroys the object and conditionally releases its storage.
void* DeletePipboyPrimitiveValueChar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d2c060;
    FUN_140c47af0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c3ea70

// @f4 0x140c3ead0
namespace f4m_140c3ead0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class PipboyPlayerInfoData;

void FUN_140c08a80(PipboyPlayerInfoData* object);  // PipboyPlayerInfoData's destructor

// src: RTTI (slot 0 of PipboyPlayerInfoData's vtable, .?AVPipboyPlayerInfoData@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(PipboyPlayerInfoData* object, unsigned int flags)
{
    FUN_140c08a80(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140c3ead0

// @f4 0x140c3eb30
namespace f4m_140c3eb30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140c3eb30(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140c3eb30

// @f4 0x140c3eb90
namespace f4m_140c3eb90 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkPerkPointIncreaseEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace f4m_140c3eb90

// @f4 0x140c3ebd0
namespace f4m_140c3ebd0 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkPerkPointIncreaseEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140c3ebd0

// @f4 0x140c3ec20
namespace f4m_140c3ec20 {
template <class T>
class PipboyPrimitiveValue;

template <>
class PipboyPrimitiveValue<char> {
public:
    virtual bool FUN_140c3ec20() const;
};

bool PipboyPrimitiveValue<char>::FUN_140c3ec20() const
{
    return true;
}
}   // namespace f4m_140c3ec20

// @f4 0x140c3ec30
namespace f4m_140c3ec30 {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* g_145a69a68;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDM::KillSDM()
{
    if (g_145a69a68) {
        g_145a69a68->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        g_145a69a68 = nullptr;
    }
}
}   // namespace f4m_140c3ec30

// @f4 0x140c3ec60
namespace f4m_140c3ec60 {
// BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePerkPointIncreaseEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
};

extern BSTGlobalEvent_EventSourcePerkPointIncreaseEvent* g_145a69a68;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PerkPointIncreaseEvent>>>>
struct BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePerkPointIncreaseEventSDMBase::KillSDM()
{
    if (g_145a69a68) {
        g_145a69a68->~BSTGlobalEvent_EventSourcePerkPointIncreaseEvent();
        g_145a69a68 = nullptr;
    }
}
}   // namespace f4m_140c3ec60

// @f4 0x140c3ec90
namespace f4m_140c3ec90 {
struct BSTEventSinkPerkPointIncreaseEvent;  // BSTEventSink<PerkPointIncreaseEvent>

// BSTArray<BSTEventSink<PerkPointIncreaseEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPerkPointIncreaseEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkPerkPointIncreaseEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkPerkPointIncreaseEvent*));
}
}   // namespace f4m_140c3ec90

// @f4 0x140c3ecc0
namespace f4m_140c3ecc0 {
void FUN_140c47b80();

void FUN_140c3ecc0(void)
{
    FUN_140c47b80();
    return;
}
}   // namespace f4m_140c3ecc0

// @f4 0x140c3ecd0
namespace f4m_140c3ecd0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct PerkPointIncreaseEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >* g_145a69a68;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PerkPointIncreaseEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a69a68) {
        g_145a69a68->~EventSource();
        g_145a69a68 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140c3ecd0

// @f4 0x140c3ed60
namespace f4m_140c3ed60 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_140c3ed60(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_140c3ed60

// @f4 0x140c3ef10
namespace f4m_140c3ef10 {
void FUN_140c3ef10(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_140c3ef10

// @f4 0x140c3ef90
namespace f4m_140c3ef90 {
struct Object;
struct Localm38;

struct Object
{
	char pad00[0x18];
	signed char u18;
};

struct Localm38
{
	char pad00[0x30];
};

unsigned __int64 FUN_141489c60(void*, unsigned int);
void FUN_14148aae0(unsigned __int64, unsigned __int64);

void FUN_140c3ef90(Object* apThis, unsigned __int64 auiArg1)
{
	Localm38 kLocalm38;
	unsigned __int64 r0 = FUN_141489c60(&kLocalm38, apThis->u18);
	FUN_14148aae0(auiArg1, r0);
}
}   // namespace f4m_140c3ef90

// @f4 0x140c3efc0
namespace f4m_140c3efc0 {
void FUN_140c47b20(char*);
void FUN_141b0a730(void* target, void* argument, uint32_t mode);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c3efc0(char* arg0, char* arg1)
{
    FUN_140c47b20(arg0);
    char* value2 = *reinterpret_cast<char**>(arg1);
    FUN_141b0a730(value2, (arg0 + 0x18), 1);
}
}   // namespace f4m_140c3efc0
