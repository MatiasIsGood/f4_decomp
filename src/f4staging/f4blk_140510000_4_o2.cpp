// src/f4staging/f4blk_140510000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140514080
namespace f4m_140514080 {
class ArrayElement;

uint32_t FUN_140514440(ArrayElement* element, void* first, void* second);  // visits one element with both values

// src: reasoned name. What the walk hands to each element: two values the caller set up.
struct ElementPairVisitor {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned name. A BSTArray of element pointers.
class ElementPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_140514080(ElementPairVisitor& visitor);

    ArrayElement** Items() const { return static_cast<ArrayElement**>(data); }
};

// Visits each element with the visitor's values until one asks to stop, and returns that answer (1 when the
// walk reached the end).
uint32_t ElementPointerArray::FUN_140514080(ElementPairVisitor& visitor)
{
    ArrayElement** it = size == 0 ? 0 : Items();
    ArrayElement** end = size == 0 ? 0 : Items() + size;
    uint32_t result = 1;
    for (; it != end; ++it) {
        result = FUN_140514440(*it, visitor.first, visitor.second);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140514080

// @f4 0x140514100
namespace f4m_140514100 {
struct Item;
struct Context;

uint32_t FUN_140513190(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140514100(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140513190(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140514100

// @f4 0x140514170
namespace f4m_140514170 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140515f60(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140514170(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140515f60(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140514170

// @f4 0x1405141e0
namespace f4m_1405141e0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class EntryVisitor;
class EntryKeyVisitor;  // compares each entry's first field with the key it holds

// A BSTArray of 16-byte entries.
class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_140514170(EntryVisitor& visitor) throw();
    void FUN_140514230(EntryKeyVisitor& visitor) throw();  // the same walk with a key-matching visitor
};

// src: reasoned name. An object that keeps an entry array behind a reader/writer lock; its callers reach it
// through a pointer at +0xf8 of their owner.
class LockedEntryList {
public:
    void FUN_1405141e0(EntryVisitor& visitor);
    void FUN_1405142d0(EntryKeyVisitor& visitor);

    char unk00[0x58];
    EntryArray entries;    // 58
    char unk70[0x8];
    BSReadWriteLock lock;  // 78
};

// Visits every entry while holding the read lock.
void LockedEntryList::FUN_1405141e0(EntryVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_140514170(visitor);
}
}   // namespace f4m_1405141e0

// @f4 0x140514230
namespace f4m_140514230 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<const T> begin() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data)); }
    BSTArrayIterator<const T> end() const { return BSTArrayIterator<const T>(size == 0 ? 0 : static_cast<const T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const;
};

class TESBoundObject;
class ExtraDataList;

// src: PC_PDB_2019 (class and member names).  Reasoned layout of a stack.
class BGSInventoryItem {
public:
    class Stack {
    public:
        enum {
            kFlag_EquippedMask = 7
        };

        uint8_t unk00[0x10];
        Stack* pNextStack;
        ExtraDataList* pExtra;
        unsigned int uiCount;
        uint8_t cFlags;
    };

    unsigned int SumStackCounts() const;

    TESBoundObject* pObject;
    Stack* pStackData;
};

// BGSInventoryItem::IsEquipped (bound in the shared symbol map under another name)
bool FUN_1401a6c20(const BGSInventoryItem* apItem, unsigned int auiStack);

// src: PC_PDB_2019 (class and field names)
class GatherDataFunctor {
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        if (arItem.pObject == pObj) {
            bHasObject = true;
            bObjectIsEquipped = FUN_1401a6c20(&arItem, 0);
            usCount = static_cast<unsigned short>(arItem.SumStackCounts());
            result = BSContainer::Stop;
        }
        return result;
    }

    TESBoundObject* pObj;
    bool bHasObject;
    bool bObjectIsEquipped;
    unsigned short usCount;
};

// src: PC_PDB_2019 0x140514230
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    auto current = begin();
    const auto last = end();
    while (current != last) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
        ++current;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach(GatherDataFunctor&) const;
}   // namespace f4m_140514230

// @f4 0x1405142d0
namespace f4m_1405142d0 {
// src: modding community (BSReadWriteLock: writer thread id, then a lock count masked with 0xfffffff)
class BSReadWriteLock {
public:
    void FUN_141b10930();  // LockForRead: re-entrant for the thread that holds the write lock
    void FUN_141b10bf0();  // UnlockRead

    uint32_t writerThread;  // 0
    uint32_t lockCount;     // 4
};

// Holds a read lock for its lifetime.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock) { lock->FUN_141b10930(); }
    ~BSAutoReadLock()
    {
        if (lock) {
            lock->FUN_141b10bf0();
        }
    }

    BSReadWriteLock* lock;
};

class EntryVisitor;
class EntryKeyVisitor;  // compares each entry's first field with the key it holds

// A BSTArray of 16-byte entries.
class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Calls the visitor on each entry until it asks to stop. The game keeps no unwind state across this call,
    // so it is declared as not throwing.
    void FUN_140514170(EntryVisitor& visitor) throw();
    void FUN_140514230(EntryKeyVisitor& visitor) throw();  // the same walk with a key-matching visitor
};

// src: reasoned name. An object that keeps an entry array behind a reader/writer lock; its callers reach it
// through a pointer at +0xf8 of their owner.
class LockedEntryList {
public:
    void FUN_1405141e0(EntryVisitor& visitor);
    void FUN_1405142d0(EntryKeyVisitor& visitor);

    char unk00[0x58];
    EntryArray entries;    // 58
    char unk70[0x8];
    BSReadWriteLock lock;  // 78
};

// Visits the entries with a key-matching visitor while holding the read lock.
void LockedEntryList::FUN_1405142d0(EntryKeyVisitor& visitor)
{
    BSAutoReadLock locker(&lock);
    entries.FUN_140514230(visitor);
}
}   // namespace f4m_1405142d0

// @f4 0x140514320
namespace f4m_140514320 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern void* DAT_145b02e50;

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void** FUN_1416269a0(void* element);
int FUN_1405165f0(void* visitor, void* element);

struct ContextSave_FUN_140514320
{
    explicit ContextSave_FUN_140514320(uint32_t context) : old(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = old; }
    uint32_t old;
};

struct LockGuard_FUN_140514320
{
    explicit LockGuard_FUN_140514320(BSSpinLock* l) : lock(l) { FUN_1400244d0(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_FUN_140514320
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void FUN_140514320(Owner_FUN_140514320* owner, void** visitor)
{
    ContextSave_FUN_140514320 save(0x73);
    LockGuard_FUN_140514320 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *FUN_1416269a0(*slot) == DAT_145b02e50)
            result = FUN_1405165f0(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace f4m_140514320

// @f4 0x140514440
namespace f4m_140514440 {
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
uint32_t FUN_140514440(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140514440(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140514440

// @f4 0x140514510
namespace f4m_140514510 {
struct BoundObject;
struct ExtraDataList;

struct InventoryStack
{
    const void* methods;
    uint32_t referenceCount;
    InventoryStack* next;
    ExtraDataList* extra;
    uint32_t count;
};

struct InventoryItem
{
    BoundObject* object;
    InventoryStack* stack;

    void Set(BoundObject* baseObject, uint32_t count)
    {
        object = baseObject;
        if (stack)
            stack->count = count < 1 ? 1 : count;
    }
};

struct SavedInventoryEntry
{
    uint32_t count;
    BoundObject* object;
};

struct InventoryArray
{
    void* allocator;
    SavedInventoryEntry** entries;
    uint32_t size;
};

struct MatchingItem
{
    BoundObject* object;
    bool found;
    bool equipped;
    uint16_t count;
};

bool FUN_1401a6c20(const InventoryItem* item, uint32_t stackIndex);
uint32_t FUN_1401a61d0(const InventoryItem* item);

enum VisitResult
{
    Stop,
    Continue
};

struct InventoryVisitor
{
    InventoryItem* item;
    MatchingItem* match;

    VisitResult VisitEntry(BoundObject* object, uint32_t count)
    {
        item->Set(object, count);
        MatchingItem* result = match;
        InventoryItem* current = item;
        VisitResult status = Continue;
        if (current->object == result->object)
        {
            result->found = true;
            result->equipped = FUN_1401a6c20(current, 0);
            result->count = static_cast<uint16_t>(FUN_1401a61d0(current));
            status = Stop;
        }
        return status;
    }

    VisitResult Visit(const SavedInventoryEntry* entry)
    {
        VisitResult status = Continue;
        if (entry)
            status = VisitEntry(entry->object, entry->count);
        return status;
    }
};

VisitResult FUN_140514510(const InventoryArray* inventory, InventoryVisitor* visitor)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; index < inventory->size; ++index)
    {
        SavedInventoryEntry* entry = inventory->entries[index];
        result = visitor->Visit(entry);
        if (result != Continue)
            index = inventory->size;
    }
    return result;
}
}   // namespace f4m_140514510

// @f4 0x1405145e0
namespace f4m_1405145e0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140401180(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140401180(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_1405145e0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_1405145e0

// @f4 0x140514670
namespace f4m_140514670 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140515f60(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140515f60(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140514670(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140514670

// @f4 0x1405148e0
namespace f4m_1405148e0 {
class SlotItem;

// src: reasoned name. A visitor whose walk stops when it returns 0.
class SlotItemVisitor {
public:
    uint32_t FUN_140516490(SlotItem* item);  // visits one item
};

// A BSTArray of item pointers; null slots are skipped.
class SlotItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    SlotItem** Items() const { return static_cast<SlotItem**>(data); }
};

// src: reasoned name. An object with a table of item arrays starting at +0x68, one 0x18-byte array per slot.
class SlotTable {
public:
    void FUN_1405148e0(int32_t slot, SlotItemVisitor& visitor);

    char unk00[0x68];
    SlotItemArray slots[1];  // 68
};

// Visits the non-null items of one slot until the visitor returns 0.
void SlotTable::FUN_1405148e0(int32_t slot, SlotItemVisitor& visitor)
{
    SlotItemArray& items = slots[slot];
    SlotItem** it = items.size == 0 ? 0 : items.Items();
    SlotItem** end = items.size == 0 ? 0 : items.Items() + items.size;
    for (; it != end; ++it) {
        if (*it && !visitor.FUN_140516490(*it)) {
            break;
        }
    }
}
}   // namespace f4m_1405148e0

// @f4 0x140514950
namespace f4m_140514950 {
// src: modding community (TESForm; only the virtual table up to slot 0x2e is modelled)
class TESForm {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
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
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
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
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual bool PassesCollectTest() const;  // slot 0x2e (reasoned name: the visitor keeps the forms it accepts)
};

class FormReceiver;

// Hands one form to the receiver (count, no flags, no extra data).
void FUN_14015c940(FormReceiver* receiver, TESForm* form, uint32_t count, bool flag, void* extra, void* owner);

// src: reasoned name. Where the accepted forms go, and how many of each.
struct AddFormsRequest {
    FormReceiver* receiver;  // 00
    uint32_t count;          // 08
};

// A BSTArray of form pointers.
class FormList : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    TESForm** Items() const { return static_cast<TESForm**>(data); }
};

// src: reasoned name. An object with a form list at +0x20.
class FormListOwner {
public:
    void FUN_140514950(AddFormsRequest& request);

    char unk00[0x20];
    FormList forms;  // 20
};

// Hands every form of the list that passes the slot 0x2e test to the receiver.
void FormListOwner::FUN_140514950(AddFormsRequest& request)
{
    TESForm** it = forms.size == 0 ? 0 : forms.Items();
    TESForm** end = forms.size == 0 ? 0 : forms.Items() + forms.size;
    for (; it != end; ++it) {
        TESForm* form = *it;
        if (form->PassesCollectTest()) {
            FUN_14015c940(request.receiver, form, request.count, false, 0, 0);
        }
    }
}
}   // namespace f4m_140514950

// @f4 0x1405149f0
namespace f4m_1405149f0 {
struct Form;
typedef bool (*FormPredicate)(const Form* form);

struct Form
{
    const FormPredicate* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadState;
    uint8_t formType;

    bool IsAccepted() const { return vtable[46](this); }
};

struct FormArrayStorage
{
    Form** entries;
    uint32_t capacity;
};

struct FormArray
{
    FormArrayStorage storage;
    uint32_t count;

    Form** GetIterator(uint32_t index, uint32_t available) const
    {
        Form** iterator = 0;
        if (available)
            iterator = storage.entries + index;
        return iterator;
    }
};

struct FormList
{
    Form form;
    FormArray forms;
};

struct FormCollector
{
    FormArray* accepted;
};

struct ArrayAllocatorFunctor
{
    const void* vtable;
    FormArray* array;
};

extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

uint32_t FUN_141b10d80(uint32_t* count, ArrayAllocatorFunctor* allocator, uint32_t capacity, uint32_t entrySize);

inline void AppendForm(FormArray* array, Form* form)
{
    ArrayAllocatorFunctor allocator = { DAT_142c4a948, array };
    const uint32_t index = FUN_141b10d80(&array->count, &allocator, array->storage.capacity, sizeof(Form*));
    allocator.vtable = DAT_142c496c8;
    if (index != UINT32_MAX)
    {
        Form** entry = array->storage.entries + index;
        if (entry)
            *entry = form;
    }
}

void FUN_1405149f0(const FormList* list, FormCollector* collector)
{
    const uint32_t count = list->forms.count;
    Form** iterator = list->forms.GetIterator(0, count);
    Form** end = list->forms.GetIterator(count, count);
    for (; iterator != end; ++iterator)
    {
        Form* form = *iterator;
        if (form->IsAccepted())
            AppendForm(collector->accepted, form);
    }
}
}   // namespace f4m_1405149f0

// @f4 0x140514cc0
namespace f4m_140514cc0 {
class SlotHandler;

// src: reasoned name. One filled slot: its owner key at +0x100 and a flag byte at +0x114.
struct SlotData {
    char unk000[0x100];
    void* owner;        // 100
    char unk108[0xc];
    uint8_t flags;      // 114  0x20: the slot wants the handler
};

// src: reasoned name. Called for each matching slot.
class SlotHandler {
public:
    void FUN_140db9ce0(SlotData* slot);
};

// src: reasoned name. An object with 26 slot pointers at +0x58.
class SlotOwner {
public:
    void FUN_140514cc0(void* owner, SlotHandler** const& handler);

    char unk00[0x58];
    SlotData* slots[26];  // 58
};

// Hands each slot that belongs to owner and has flag 0x20 set to the handler.
void SlotOwner::FUN_140514cc0(void* owner, SlotHandler** const& handler)
{
    for (int i = 0; i < 26; ++i) {
        SlotData* slot = slots[i];
        if (slot && slot->owner == owner && (slot->flags & 0x20)) {
            (*handler)->FUN_140db9ce0(slot);
        }
    }
}
}   // namespace f4m_140514cc0

// @f4 0x140514e50
namespace f4m_140514e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_1401c7580(void*, void*, void*, void*, void*);
void* FUN_140c74950(void*, void*);
void* FUN_140c7be70(void*, float, int);
void* FUN_140c7d5a0(void*, void*, int);
void* FUN_141b0efd0(void*, int, int, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140514e50(void* apRefObject, void* apArt, float afTime, void* apFacingTarget, unsigned char abAttachToCamera, unsigned char abInheritRotation, void* ap3D, unsigned char abInterfaceEffect)
{
    void* value7;
    void* result;
    void* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* value15;
    void* result9;
    void* result10;
    void* value11;
    if (abAttachToCamera != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            result = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result2 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x30, 0, 0);
        if (result2 == 0)
        {
            value7 = result2;
            goto L_d4;
        }
        result3 = FUN_140c7d5a0(result2, apArt, abInheritRotation);
        value11 = result3;
    }
    else
    {
        if (DAT_1438cce00 != 2)
        {
            result4 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        result5 = FUN_141b0efd0(DAT_1438cc980, 0 + 0x28, 0, 0);
        void* value8;
        void* value9;
        if (result5 != 0)
        {
            result6 = FUN_1401c7580(result5, apRefObject, apArt, apFacingTarget, ap3D);
            value8 = result6;
            value9 = result6;
        }
        else
        {
            value7 = result5;
            L_d4: ;
            value8 = value7;
            value9 = 0;
        }
        value11 = value9;
    }
    if (DAT_1438cce00 != 2)
    {
        result7 = FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    result8 = FUN_141b0efd0(DAT_1438cc980, 0xd8, 0, 0);
    value15 = 0;
    if (result8 != 0)
    {
        result9 = FUN_140c74950(result8, value11);
        value15 = result9;
    }
    result10 = FUN_140c7be70(value15, afTime, abInterfaceEffect);
    return value15;
}
}   // namespace f4m_140514e50

// @f4 0x140514fe0
namespace f4m_140514fe0 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int FUN_1405132c0(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int FUN_140514fe0(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = FUN_1405132c0(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = FUN_140514fe0(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140514fe0
