// src/f4staging/f4blk_1404d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1404dc040
namespace f4m_1404dc040 {
struct Record
{
    uint8_t unknown000[0x1a];
    uint8_t unknown01a;
};

struct Element
{
    Record* record;
    uint8_t unknown008[0x20];
};

struct ElementArray
{
    Element* begin() const { return count == 0 ? 0 : data; }
    Element* end() const { return count == 0 ? 0 : data + count; }

    Element* data;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Context
{
    const uint8_t* key;
    void** receiver;
};

void FUN_140011500(void* receiver, Element& element);

int FUN_1404dc040(ElementArray* array, Context* context)
{
    for (Element& element : *array)
    {
        if (element.record->unknown01a == *context->key)
            FUN_140011500(*context->receiver, element);
    }
    return 1;
}
}   // namespace f4m_1404dc040

// @f4 0x1404dc290
namespace f4m_1404dc290 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1404dc290 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1404dc290* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1404dc290* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1404dc290 {
    explicit ReadLockGuard1404dc290(ReadWriteLock1404dc290* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1404dc290() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1404dc290* lock;
};

struct Collection1404dc290 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1404dc290 lock;  // 78

    void FUN_1404dc290(void* argument);
};
// Work on the items with `argument`.
void FUN_1404dc1b0(void* items, void* argument) throw();

// Run FUN_1404dc1b0 on the items under the read lock.
void Collection1404dc290::FUN_1404dc290(void* argument)
{
    ReadLockGuard1404dc290 guard(&lock);
    FUN_1404dc1b0(items, argument);
}
}   // namespace f4m_1404dc290

// @f4 0x1404dc2e0
namespace f4m_1404dc2e0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // BGSInventoryItem::SumStackCounts  // src: modding community (Buffout 4 PDB)
    int32_t FUN_1401a61d0();

    TESBoundObject* object;
    void* stacks;
};

namespace {
// Counts the items whose object is in a list.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct GetItemCountFunctor {
    BSContainer::ForEachResult operator()(BGSInventoryItem& item)
    {
        TESBoundObject* object = item.object;
        uint32_t index = 0xFFFFFFFF;
        for (int32_t i = 0; static_cast<uint32_t>(i) < objects.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<TESBoundObject**>(objects.data)[i] == object) {
                index = i;
            }
        }
        if (index < objects.size) {
            count += item.FUN_1401a61d0();
        }
        return BSContainer::kContinue;
    }

    uint8_t pad00[0x8];
    BSTArray<TESBoundObject*, BSTArrayHeapAllocator> objects;  // src: reasoned (+0x8)
    int32_t count;                                             // src: reasoned (+0x20)
};
}

// Calls the functor on each item until it says to stop.
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetItemCountFunctor>(GetItemCountFunctor& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSInventoryItem& item : *this) {
        result = functor(item);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1404dc2e0

// @f4 0x1404dc380
namespace f4m_1404dc380 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1404dc380 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1404dc380* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1404dc380* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1404dc380 {
    explicit ReadLockGuard1404dc380(ReadWriteLock1404dc380* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1404dc380() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1404dc380* lock;
};

struct Collection1404dc380 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1404dc380 lock;  // 78

    void FUN_1404dc380(void* argument);
};
// Work on the items with `argument`.
void FUN_1404dc2e0(void* items, void* argument) throw();

// Run FUN_1404dc2e0 on the items under the read lock.
void Collection1404dc380::FUN_1404dc380(void* argument)
{
    ReadLockGuard1404dc380 guard(&lock);
    FUN_1404dc2e0(items, argument);
}
}   // namespace f4m_1404dc380

// @f4 0x1404dc3d0
namespace f4m_1404dc3d0 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_1404dc3d0(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_1404dc3d0(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_1404dc3d0

// @f4 0x1404dc4a0
namespace f4m_1404dc4a0 {
struct Sub_1404dc4a0
{
    char pad00[0x20];
    uint32_t field20;               // 0x20
};

struct Entry_1404dc4a0
{
    void* head;                     // 0x00
    Sub_1404dc4a0* sub;             // 0x08
};

struct List_1404dc4a0
{
    char pad00[8];
    void** data;                    // 0x08
    char pad10[8];
    uint32_t count;                 // 0x18
    char pad1c[4];
    uint32_t total;                 // 0x20
};

struct Context_1404dc4a0
{
    Entry_1404dc4a0* entry;         // 0x00
    List_1404dc4a0* list;           // 0x08
};

struct Item_1404dc4a0
{
    uint32_t level;                 // 0x00
    char pad04[4];
    void* head;                     // 0x08
};

struct Items_1404dc4a0
{
    char pad00[8];
    Item_1404dc4a0** data;          // 0x08
    uint32_t count;                 // 0x10

    int FUN_1404dc4a0(Context_1404dc4a0* context);
};

uint32_t FUN_1401a61d0(Entry_1404dc4a0* entry);

int Items_1404dc4a0::FUN_1404dc4a0(Context_1404dc4a0* context)
{
    for (uint32_t i = 0; i < count; ++i)
    {
        Item_1404dc4a0* item = data[i];
        if (!item)
            continue;
        uint32_t level = item->level;
        Entry_1404dc4a0* entry = context->entry;
        entry->head = item->head;
        if (entry->sub)
            entry->sub->field20 = level < 1 ? 1 : level;
        List_1404dc4a0* list = context->list;
        entry = context->entry;
        void* head = entry->head;
        uint32_t found = 0xffffffff;
        uint32_t listCount = list->count;
        for (uint32_t j = 0; j < listCount && found == 0xffffffff; ++j)
        {
            if (list->data[j] == head)
                found = j;
        }
        if (found < listCount)
            list->total += FUN_1401a61d0(entry);
    }
    return 1;
}
}   // namespace f4m_1404dc4a0

// @f4 0x1404dc670
namespace f4m_1404dc670 {
struct EntryTarget {
    char field_00[0x1a];
    uint8_t kind;
};

struct ListEntry {
    EntryTarget* target;
    char field_08[0x20];
};

// A BSTArray<ListEntry> laid out as the engine's arrays are.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListEntry* begin() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data);
    }
    ListEntry* end() const {
        return base.size == 0 ? 0 : static_cast<ListEntry*>(allocator.data) + base.size;
    }
};

BSSpinLock* FUN_140e7ace0(void* container);
EntryArray* FUN_140e7ad00(void* container);
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140011500(void* target, ListEntry* entry);

int FUN_1404dc670(void* container, uint8_t kind, void* const* context)
{
    BSSpinLock* lock = FUN_140e7ace0(container);
    if (lock) {
        FUN_1400244d0(lock, NULL);
    }
    EntryArray* entries = FUN_140e7ad00(container);
    if (entries) {
        for (ListEntry& entry : *entries) {
            if (entry.target->kind == kind) {
                FUN_140011500(*context, &entry);
            }
        }
    }
    if (lock) {
        uint32_t lockCount = lock->lockCount;
        uint32_t newCount = lockCount - 1;
        if (newCount == 0) {
            lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&lock->lockCount, 0, lockCount);
            return newCount + 1;
        }
        _InterlockedDecrement((long*)&lock->lockCount);
    }
    return 1;
}
}   // namespace f4m_1404dc670

// @f4 0x1404dc750
namespace f4m_1404dc750 {
// FUN_1404dc750: when the owner has its shared data, adds a_item to the data's list under the
// data's lock.

struct ReadWriteLock
{
    volatile long writerThread;
    volatile long lockValue;
};

void FUN_141b10930(ReadWriteLock* a_lock) throw();
void FUN_141b10bf0(ReadWriteLock* a_lock) throw();

struct ScopedLock
{
    explicit ScopedLock(ReadWriteLock* a_lock) throw() : lock(a_lock)
    {
        FUN_141b10930(lock);
    }

    ~ScopedLock() throw()
    {
        if (lock) {
            FUN_141b10bf0(lock);
        }
    }

    ReadWriteLock* lock;
};

struct ItemList
{
    void FUN_1404dc1b0(void** a_item) throw();
};

struct SharedData
{
    unsigned char pad00[0x58];
    ItemList items;
    unsigned char pad59[0x1f];
    ReadWriteLock lock;
};

struct DataOwner
{
    void FUN_1404dc750(void* a_item);

    unsigned char pad000[0xf8];
    SharedData* data;
};

void DataOwner::FUN_1404dc750(void* a_item)
{
    SharedData* shared = data;
    if (shared) {
        void* item = a_item;
        ScopedLock locker(&shared->lock);
        shared->items.FUN_1404dc1b0(&item);
    }
}
}   // namespace f4m_1404dc750

// @f4 0x1404dc7a0
namespace f4m_1404dc7a0 {
struct EntryOwner;
struct EntryArray;
struct ConditionContext;

struct EntryCondition
{
    const uint8_t& formType;
    ConditionContext& context;
};

struct EntryLock
{
    uint32_t ownerThread;
    long recursionCount;

    void Leave()
    {
        const long count = recursionCount;
        if (count - 1 == 0)
        {
            ownerThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&recursionCount, 0, count);
        }
        else
        {
            _InterlockedDecrement(&recursionCount);
        }
    }
};

EntryLock* FUN_140e7ace0(EntryOwner* owner);
EntryArray* FUN_140e7ad00(EntryOwner* owner);
void FUN_1400244d0(EntryLock* lock, uint32_t spinCount);
int32_t FUN_1404dc0c0(EntryArray* entries, const EntryCondition& condition);

int32_t FUN_1404dc7a0(EntryOwner* owner, uint8_t formType, ConditionContext& context)
{
    EntryLock* lock = FUN_140e7ace0(owner);
    if (lock)
        FUN_1400244d0(lock, 0);

    EntryArray* entries = FUN_140e7ad00(owner);
    int32_t result;
    if (entries)
    {
        const EntryCondition condition = { formType, context };
        result = FUN_1404dc0c0(entries, condition);
    }

    else
    {
        result = 1;
    }

    if (lock)
        lock->Leave();
    return result;
}
}   // namespace f4m_1404dc7a0

// @f4 0x1404dc850
namespace f4m_1404dc850 {
// Walks the equipped weapons of the process, calling back for the given list.
int FUN_1404dc570(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int FUN_1404dc850(void* process, const void* callback)
{
    const void* slot = callback;
    return FUN_1404dc570(process, 0x2b, &slot);
}
}   // namespace f4m_1404dc850

// @f4 0x1404dc870
namespace f4m_1404dc870 {
// Stand-in (Q5 flagged until include/ has the class).
class Rel1404dc870 {
public:
    uint32_t f00;       // +0x00
    long refc;          // +0x04
};

extern void* FUN_140e7ace0(void*);
extern void FUN_1400244d0(void*, int);
extern void* FUN_140e7ad00(void*);
extern int FUN_1404dc0c0(void*, void**);

int FUN_1404dc870(Rel1404dc870* self, void* p2)
{
    void* q = p2;
    char c = '+';
    Rel1404dc870* obj = (Rel1404dc870*)FUN_140e7ace0(self);
    if (obj) {
        FUN_1400244d0(obj, 0);
    }
    int res;
    void* t = FUN_140e7ad00(self);
    if (t) {
        void* pr[2] = { &c, &q };
        res = FUN_1404dc0c0(t, pr);
    } else {
        res = 1;
    }
    if (obj) {
        long old = obj->refc;
        long nw = old - 1;
        if (nw == 0) {
            obj->f00 = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&obj->refc, 0, old);
        } else {
            _InterlockedDecrement(&obj->refc);
        }
    }
    return res;
}
}   // namespace f4m_1404dc870

// @f4 0x1404dc970
namespace f4m_1404dc970 {
struct Elem_1404dc970 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual bool Test();
};

struct Ctx_1404dc970 {
    float value;
    uint32_t pad;
    void* target;
};

struct Holder_1404dc970 {
    char pad[0x20];
    Elem_1404dc970** data;
    uint32_t pad2;
    uint32_t pad3;
    uint32_t size;

    Elem_1404dc970** begin() { return size == 0 ? 0 : data; }
    Elem_1404dc970** end() { return size == 0 ? 0 : data + size; }
};

bool FUN_1403fb100(void* target, Elem_1404dc970* e, int flag);

void FUN_1404dc970(Holder_1404dc970* self, Ctx_1404dc970* ctx)
{
    Elem_1404dc970** it = self->begin();
    Elem_1404dc970** last = self->end();
    for (; it != last; ++it) {
        Elem_1404dc970* e = *it;
        if (e->Test() && FUN_1403fb100(ctx->target, e, 0)) {
            ctx->value = 1.0f;
            break;
        }
    }
}
}   // namespace f4m_1404dc970

// @f4 0x1404dca00
namespace f4m_1404dca00 {
// A form; formType is the byte at +0x1a.
struct FormEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;

    bool FUN_14037fd10(void* target, bool useVirtualLookup);
};

// The array of forms checked against the query.
struct FormEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// The query: the object to look for and the result weight set when it is found.
struct FormQuery
{
    void* target;
    float weight;
};

struct FormEntryOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    FormEntryArray entries;

    void FUN_1404dca00(FormQuery* query);
};

// Sets the query's weight to 1.0 when one of the type 0x6b entries matches its target.
void FormEntryOwner::FUN_1404dca00(FormQuery* query)
{
    FormEntry** it = NULL;
    if (entries.size)
        it = static_cast<FormEntry**>(entries.data);
    FormEntry** end = NULL;
    if (entries.size)
        end = static_cast<FormEntry**>(entries.data) + entries.size;
    for (; it != end; ++it) {
        FormEntry* entry = *it;
        if (entry->formType == 0x6b && entry->FUN_14037fd10(query->target, false)) {
            query->weight = 1.0f;
            return;
        }
    }
}
}   // namespace f4m_1404dca00

// @f4 0x1404dcb10
namespace f4m_1404dcb10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown1404dcb10ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown1404dcb10Functor {
    const void* const* vtable;
    Unknown1404dcb10ScrapAllocator* allocator;
};

// A form; virtual function 46 (0x170) tells whether it is the kind of form the caller collects.
class TESForm {
public:
    virtual ~TESForm();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2a();
    virtual void Unk2b();
    virtual void Unk2c();
    virtual void Unk2d();
    virtual bool Unk2e() const;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

// The forms a container holds that the condition counts.  src: PC_PDB_2019 (anonymous namespace)::GetItemCountFunctor
struct Unknown1404dcb10Count {
    void operator()(TESForm* apForm)
    {
        if (apForm && apForm->Unk2e()) {
            Unknown1404dcb10Functor functor;
            functor.vtable = DAT_142c49db8;
            functor.allocator = &kForms;
            uint32_t index = kFormsBase.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), kForms.uiAllocSize, sizeof(TESForm*));
            functor.vtable = DAT_142c496c8;
            TESForm** slot = static_cast<TESForm**>(kForms.pBuffer) + index;
            if (slot) {
                *slot = apForm;
            }
        }
    }

    Unknown1404dcb10ScrapAllocator kForms;
    BSTArrayBase kFormsBase;
};

// A position in a BSTArray.
class Unknown1404dcb10Iterator {
public:
    explicit Unknown1404dcb10Iterator(TESForm** item) : item(item) {}
    TESForm**& Get() { return item; }
    TESForm*& operator*() const { return *item; }
    Unknown1404dcb10Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown1404dcb10Iterator& other) const { return item != other.item; }

    TESForm** item;
};

// A BSTArray<TESForm*> on the heap allocator.
class Unknown1404dcb10Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown1404dcb10Iterator begin()
    {
        TESForm** first = nullptr;
        if (size) {
            first = static_cast<TESForm**>(data);
        }
        return Unknown1404dcb10Iterator(first);
    }
    Unknown1404dcb10Iterator end()
    {
        TESForm** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<TESForm**>(data) + size;
        }
        return Unknown1404dcb10Iterator(last);
    }
};

// A list of forms.  src: PC_PDB_2019 (class BGSListForm: TESForm, then ArrayOfForms at 0x20)
class BGSListForm : public TESForm {
public:
    // Calls arFunc on every form of the list.  src: PC_PDB_2019 0x1404dcb10 (BGSListForm::ForEachInList<GetItemCountFunctor>)
    void FUN_1404dcb10(Unknown1404dcb10Count& arFunc);

    Unknown1404dcb10Array ArrayOfForms;
};

void BGSListForm::FUN_1404dcb10(Unknown1404dcb10Count& arFunc)
{
    for (auto& pForm : ArrayOfForms) {
        arFunc(pForm);
    }
}
}   // namespace f4m_1404dcb10

// @f4 0x1404dcc70
namespace f4m_1404dcc70 {
bool FUN_1404dcc70(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1404dcc70

// @f4 0x1404dcce0
namespace f4m_1404dcce0 {
bool FUN_1404dcce0(uint8_t* arr, const uint64_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_1404dcce0

// @f4 0x1404dce80
namespace f4m_1404dce80 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404dce80 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1404dce80* FUN_1404dce80();
};

extern void FUN_141b10d00(void*);

Cls1404dce80* Cls1404dce80::FUN_1404dce80()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1404dce80

// @f4 0x1404dceb0
namespace f4m_1404dceb0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1404dceb0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1404dceb0* FUN_1404dceb0();
};

extern void FUN_141b10d00(void*);

Cls1404dceb0* Cls1404dceb0::FUN_1404dceb0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1404dceb0
