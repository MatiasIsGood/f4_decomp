// src/f4staging/f4blk_140b00000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140b0e580
namespace f4m_140b0e580 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_140b0e580 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140b0e580(PointerArray_140b0e580* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140b0e580

// @f4 0x140b0ec10
namespace f4m_140b0ec10 {
// One entry of the array scanned below.  src: reasoned name
struct ArrayItem {
    void* first;   // +0x00
    void* second;  // +0x08
};

// What the scan reports on: the item it looks for and where to record a hit.
// src: reasoned name
struct ScanRequest {
    ArrayItem* target;  // +0x00
    uint8_t* found;     // +0x08
};

// The table that owns the array and the lock that guards it.  src: reasoned name
struct ItemTable {
    char pad000[0x58];
    ArrayItem* items;    // +0x58
    char pad060[8];
    uint32_t count;      // +0x68
    char pad06c[0x0c];
    BSSpinLock lock;     // +0x78
};

extern "C" void FUN_141b10930(BSSpinLock* lock);
extern "C" void FUN_141b10bf0(BSSpinLock* lock);

// Holds the spin lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { FUN_141b10930(m_lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            FUN_141b10bf0(m_lock);
    }

    BSSpinLock* m_lock;
};

// Takes the table's lock, records whether the requested item is in the array,
// and releases the lock again.  src: reasoned name
void ScanItems(ItemTable* self, ScanRequest* request)
{
    LockGuard guard(self->lock);

    ArrayItem* begin, *end;
    begin = end = NULL;
    if (self->count != 0) {
        begin = self->items;
        end = begin + self->count;
    }

    for (ArrayItem* item = begin; item != end; ++item) {
        if (item == request->target)
            *request->found = 1;
        if (*request->found)
            break;
    }
}
}   // namespace f4m_140b0ec10

// @f4 0x140b0ec90
namespace f4m_140b0ec90 {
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

uint32_t FUN_140b0cdb0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b0ec90(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b0cdb0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ec90

// @f4 0x140b0ed00
namespace f4m_140b0ed00 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0ed00 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b0ed00* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b0ed00* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0ed00 {
    explicit ReadLockGuard140b0ed00(ReadWriteLock140b0ed00* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b0ed00() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b0ed00* lock;
};

struct Collection140b0ed00 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0ed00 lock;  // 78

    void FUN_140b0ed00(void* argument);
};
// Work on the items with `argument`.
void FUN_140b0ec90(void* items, void* argument) throw();

// Run FUN_140b0ec90 on the items under the read lock.
void Collection140b0ed00::FUN_140b0ed00(void* argument)
{
    ReadLockGuard140b0ed00 guard(&lock);
    FUN_140b0ec90(items, argument);
}
}   // namespace f4m_140b0ed00

// @f4 0x140b0ed50
namespace f4m_140b0ed50 {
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

uint32_t FUN_140b0d8d0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b0ed50(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b0d8d0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ed50

// @f4 0x140b0edc0
namespace f4m_140b0edc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0edc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b0edc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b0edc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0edc0 {
    explicit ReadLockGuard140b0edc0(ReadWriteLock140b0edc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b0edc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b0edc0* lock;
};

struct Collection140b0edc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0edc0 lock;  // 78

    void FUN_140b0edc0(void* argument);
};
// Work on the items with `argument`.
void FUN_140b0ed50(void* items, void* argument) throw();

// Run FUN_140b0ed50 on the items under the read lock.
void Collection140b0edc0::FUN_140b0edc0(void* argument)
{
    ReadLockGuard140b0edc0 guard(&lock);
    FUN_140b0ed50(items, argument);
}
}   // namespace f4m_140b0edc0

// @f4 0x140b0ee10
namespace f4m_140b0ee10 {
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

uint32_t FUN_140b0dc60(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140b0ee10(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140b0dc60(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140b0ee10

// @f4 0x140b0ee80
namespace f4m_140b0ee80 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140b0ee80 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140b0ee80* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140b0ee80* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140b0ee80 {
    explicit ReadLockGuard140b0ee80(ReadWriteLock140b0ee80* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140b0ee80() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140b0ee80* lock;
};

struct Collection140b0ee80 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140b0ee80 lock;  // 78

    void FUN_140b0ee80(void* argument);
};
// Work on the items with `argument`.
void FUN_140b0ee10(void* items, void* argument) throw();

// Run FUN_140b0ee10 on the items under the read lock.
void Collection140b0ee80::FUN_140b0ee80(void* argument)
{
    ReadLockGuard140b0ee80 guard(&lock);
    FUN_140b0ee10(items, argument);
}
}   // namespace f4m_140b0ee80

// @f4 0x140b0eed0
namespace f4m_140b0eed0 {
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

uint32_t FUN_140b0dc60(void* owner, Target* target);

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
        result = FUN_140b0dc60(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b0eed0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0eed0

// @f4 0x140b0ef60
namespace f4m_140b0ef60 {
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

uint32_t FUN_140b0cdb0(void* owner, Target* target);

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
        result = FUN_140b0cdb0(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140b0ef60(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140b0ef60

// @f4 0x140b0eff0
namespace f4m_140b0eff0 {
// addr: 0x140b0eff0
// src: PC_PDB_2019 0x140b0eff0
// src: public symbol name, PC_PDB_2019 0x140b0eff0
// TESContainer::ForEachContainerObject, instantiated for a functor that
// records each object into an entry and stops once the entry is found.

enum ForEachResult_140b0eff0 { kStop_140b0eff0 = 0, kContinue_140b0eff0 = 1 };

struct ContainerObject_140b0eff0 {
    uint32_t iCount;
    void* pObj;
};

struct StackData_140b0eff0 {
    uint8_t pad[0x20];
    uint32_t uiCount;
};

struct ItemEntry_140b0eff0 {
    void* pObject;
    StackData_140b0eff0* pStack;
};

struct FoundCheck_140b0eff0 {
    ItemEntry_140b0eff0* pTarget;
    bool* pbFound;
};

struct ContainerFunc_140b0eff0 {
    ItemEntry_140b0eff0* pEntry;
    FoundCheck_140b0eff0* pCheck;
};

struct TESContainer_140b0eff0 {
    void* vtbl;
    ContainerObject_140b0eff0** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

ForEachResult_140b0eff0 FUN_140b0eff0(TESContainer_140b0eff0* self, ContainerFunc_140b0eff0& arFunc) {
    ForEachResult_140b0eff0 eResult = kContinue_140b0eff0;
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_140b0eff0* pObject = self->pContainerObjectsA[i];
        ForEachResult_140b0eff0 eLocal = kContinue_140b0eff0;
        if (pObject) {
            uint32_t uiCount = pObject->iCount;
            ItemEntry_140b0eff0* pEntry = arFunc.pEntry;
            pEntry->pObject = pObject->pObj;
            if (pEntry->pStack) pEntry->pStack->uiCount = uiCount < 1u ? 1u : uiCount;
            FoundCheck_140b0eff0* pCheck = arFunc.pCheck;
            if (arFunc.pEntry == pCheck->pTarget) *pCheck->pbFound = true;
            eLocal = (ForEachResult_140b0eff0)!*pCheck->pbFound;
        }
        eResult = eLocal;
        if (eLocal != kContinue_140b0eff0) i = self->uiNumContainerObjects;
    }
    return eResult;
}
}   // namespace f4m_140b0eff0
