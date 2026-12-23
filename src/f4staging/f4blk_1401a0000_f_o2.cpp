// src/f4staging/f4blk_1401a0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>

// @f4 0x1401af000
namespace f4m_1401af000 {
class BGSLoadFormBuffer;
class TESBoundObject;
class InventoryStack;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    volatile uint32_t writerThread;
    volatile uint32_t lockState;
};

struct InventoryReadLock {
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& source)
    {
        lock = &source;
        lock->LockForRead();
    }

    void Leave()
    {
        if (lock)
            lock->UnlockRead();
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    InventoryStack* stack;
};

void FUN_1401a6990(void*, void*);

struct InventoryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        BGSInventoryItem* item;
        explicit Iterator(BGSInventoryItem* source) : item(source) {}
        BGSInventoryItem& operator*() const { return *item; }
        bool operator!=(Iterator right) const { return item != right.item; }
        void operator++() { ++item; }
    };

    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data) + size); }
};

struct InventoryLoadVisitor {
    BGSLoadFormBuffer*& buffer;
    void operator()(BGSInventoryItem& item) const { FUN_1401a6990(&item, buffer); }
};

struct InventoryEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    BSSpinLock eventLock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    bool notifying;
};

class BGSInventoryList : public InventoryEventSource {
    InventoryArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    BSReadWriteLock readWriteLock;

public:
    void FUN_1401af000(const InventoryLoadVisitor& visitor);
};

void BGSInventoryList::FUN_1401af000(const InventoryLoadVisitor& visitor)
{
    InventoryReadLock guard;
    guard.Enter(readWriteLock);
    for (BGSInventoryItem& item : items)
        visitor(item);
    guard.Leave();
}
}   // namespace f4m_1401af000

// @f4 0x1401af090
namespace f4m_1401af090 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

class TESBoundObject;
class EnchantmentItem;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    void Enchant(EnchantmentItem* apEnchantment);

    TESBoundObject* pObject;
    Stack* pStackData;
};

// The lambda in BGSInventoryList.cpp that enchants the item of an object: what it captures, in order.
class lambda_6314cda78f44928430d272592bfe71a1
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (arItem.pObject == rpObject)
        {
            arItem.Enchant(rpEnchantment);
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    TESBoundObject* const& rpObject;
    EnchantmentItem* const& rpEnchantment;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401af090
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_6314cda78f44928430d272592bfe71a1>(
    const lambda_6314cda78f44928430d272592bfe71a1& functor);
}   // namespace f4m_1401af090

// @f4 0x1401af130
namespace f4m_1401af130 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af130 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af130* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af130* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af130 {
    explicit ReadLockGuard1401af130(ReadWriteLock1401af130* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af130() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af130* lock;
};

struct Collection1401af130 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af130 lock;  // 78

    void FUN_1401af130(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af090(void* items, void* argument) throw();

// Run FUN_1401af090 on the items under the read lock.
void Collection1401af130::FUN_1401af130(void* argument)
{
    ReadLockGuard1401af130 guard(&lock);
    FUN_1401af090(items, argument);
}
}   // namespace f4m_1401af130

// @f4 0x1401af180
namespace f4m_1401af180 {
struct ArrayEntry
{
    void* key;
    void* value;
};

struct EntryVisitor
{
    int FUN_1401adc30(ArrayEntry& entry);
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ArrayEntry* begin()
    {
        ArrayEntry* first = 0;
        if (size)
            first = static_cast<ArrayEntry*>(data);
        return first;
    }

    ArrayEntry* end()
    {
        ArrayEntry* last = 0;
        if (size)
            last = static_cast<ArrayEntry*>(data) + size;
        return last;
    }

    int FUN_1401af180(EntryVisitor& visitor);
};

// Visits every entry until the visitor returns something other than 1 (continue).
int EntryArray::FUN_1401af180(EntryVisitor& visitor)
{
    int result = 1;
    for (ArrayEntry& entry : *this)
    {
        result = visitor.FUN_1401adc30(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af180

// @f4 0x1401af1f0
namespace f4m_1401af1f0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af1f0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af1f0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af1f0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af1f0 {
    explicit ReadLockGuard1401af1f0(ReadWriteLock1401af1f0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af1f0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af1f0* lock;
};

struct Collection1401af1f0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af1f0 lock;  // 78

    void FUN_1401af1f0(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af180(void* items, void* argument) throw();

// Run FUN_1401af180 on the items under the read lock.
void Collection1401af1f0::FUN_1401af1f0(void* argument)
{
    ReadLockGuard1401af1f0 guard(&lock);
    FUN_1401af180(items, argument);
}
}   // namespace f4m_1401af1f0

// @f4 0x1401af240
namespace f4m_1401af240 {
struct Entry_1401af240
{
    void* key;
    void* value;
};

void FUN_1401a76f0(Entry_1401af240* entry, void* value, uint32_t flags);

struct Visitor_1401af240
{
    void** key;                 // 0x00
    void** value;               // 0x08
    uint32_t* flags;            // 0x10

    int Visit(Entry_1401af240* entry)
    {
        int r = 1;
        if (entry->key == *key)
        {
            FUN_1401a76f0(entry, *value, *flags);
            r = 0;
        }
        return r;
    }
};

struct Array_1401af240
{
    int FUN_1401af240(Visitor_1401af240* visitor);

    Entry_1401af240* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Entry_1401af240* begin() { return size == 0 ? 0 : data; }
    Entry_1401af240* end() { return size == 0 ? 0 : data + size; }
};

int Array_1401af240::FUN_1401af240(Visitor_1401af240* visitor)
{
    Entry_1401af240* it = begin();
    Entry_1401af240* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = visitor->Visit(it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af240

// @f4 0x1401af2e0
namespace f4m_1401af2e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af2e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af2e0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af2e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af2e0 {
    explicit ReadLockGuard1401af2e0(ReadWriteLock1401af2e0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af2e0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af2e0* lock;
};

struct Collection1401af2e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af2e0 lock;  // 78

    void FUN_1401af2e0(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af240(void* items, void* argument) throw();

// Run FUN_1401af240 on the items under the read lock.
void Collection1401af2e0::FUN_1401af2e0(void* argument)
{
    ReadLockGuard1401af2e0 guard(&lock);
    FUN_1401af240(items, argument);
}
}   // namespace f4m_1401af2e0

// @f4 0x1401af330
namespace f4m_1401af330 {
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

uint32_t FUN_1401ae0a0(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1401af330(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1401ae0a0(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af330

// @f4 0x1401af3a0
namespace f4m_1401af3a0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af3a0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af3a0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af3a0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af3a0 {
    explicit ReadLockGuard1401af3a0(ReadWriteLock1401af3a0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af3a0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af3a0* lock;
};

struct Collection1401af3a0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af3a0 lock;  // 78

    void FUN_1401af3a0(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af330(void* items, void* argument) throw();

// Run FUN_1401af330 on the items under the read lock.
void Collection1401af3a0::FUN_1401af3a0(void* argument)
{
    ReadLockGuard1401af3a0 guard(&lock);
    FUN_1401af330(items, argument);
}
}   // namespace f4m_1401af3a0

// @f4 0x1401af3f0
namespace f4m_1401af3f0 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

// One entry of an inventory list: the stored object and the data that follows it.
// src: PDB 1.10.155
struct BGSInventoryItem {
    void* pObject;    // +0x00
    char pad08[8];    // +0x08
};

// What the name lookup lambda captures: where the found name is written, the
// stack id to look the item up under, and the object the item has to hold.
// src: PDB 1.10.155
struct InventoryNameFunctor {
    const char** ppName;      // +0x00
    unsigned int auiStackID;  // +0x08
    char pad0c[4];            // +0x0C
    void* pObject;            // +0x10
};

// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data;
    }

    T* end() const
    {
        if (size == 0)
            return nullptr;
        return (T*)data + size;
    }
};

// BGSInventoryItem::GetDisplayFullName  // src: PC_PDB_2019
extern const char* FUN_1401a6510(const BGSInventoryItem* pItem, unsigned int auiStackID);

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_85cc04d31f55b26987bd6904d2cc0b1c> >
// Walks the array until the lambda writes a name, and reports kStop once it has one.
// src: PC_PDB_2019 0x1401af3f0
BSContainer::ForEachResult FUN_1401af3f0(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>* pArray,
                                         const InventoryNameFunctor* functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSInventoryItem* pItem = pArray->begin(), *pItemEnd = pArray->end(); pItem != pItemEnd; ++pItem) {
        if (pItem->pObject == functor->pObject) {
            *functor->ppName = FUN_1401a6510(pItem, functor->auiStackID);
        }
        eResult = (*functor->ppName == nullptr) ? BSContainer::kContinue : BSContainer::kStop;
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1401af3f0

// @f4 0x1401af490
namespace f4m_1401af490 {
struct InventoryItem;
struct InventoryStack;
struct InventoryEventSink;
struct Form;

struct InventoryLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

struct SinkArray
{
    InventoryEventSink** entries;
    uint32_t capacity;
    uint32_t size;
    void* allocator;
};

struct InventoryEventSource
{
    InventoryLock lock;
    SinkArray sinks;
    SinkArray pendingAdditions;
    SinkArray pendingRemovals;
    bool notifying;
};

struct InventoryItems
{
    InventoryItem* entries;
    uint64_t capacity;
    uint32_t size;
    void* allocator;
};

struct InventoryList
{
    InventoryEventSource events;
    InventoryItems items;
    InventoryLock lock;
};

struct FindStack
{
    InventoryStack** result;
    uint32_t stackId;
    const Form* form;
};

void FUN_141b10930(InventoryLock* lock);
void FUN_141b10bf0(InventoryLock* lock);
uint32_t FUN_1401af3f0(InventoryItems* items, const FindStack* find);

struct InventoryReadScope
{
    InventoryLock* lock;

    void Enter(InventoryLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_1401af490(InventoryList* inventory, const FindStack* find)
{
    InventoryReadScope scope;
    scope.Enter(&inventory->lock);
    FUN_1401af3f0(&inventory->items, find);
    scope.Leave();
}
}   // namespace f4m_1401af490

// @f4 0x1401af4e0
namespace f4m_1401af4e0 {
extern int DAT_1438cce04;

struct Entry_1401af4e0
{
    uint64_t key;
    uint64_t value;
};

struct Context_1401af4e0
{
    uint64_t* key;         // 0x00
    void* first;            // 0x08
    void* second;           // 0x10
};

void FUN_1401a84b0(Entry_1401af4e0* entry, void* first, void* second, uint32_t flags, const int* extra);

struct EntryList_1401af4e0
{
    Entry_1401af4e0* data;          // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Entry_1401af4e0* begin() { return size == 0 ? 0 : data; }
    Entry_1401af4e0* end() { return size == 0 ? 0 : data + size; }

    int FUN_1401af4e0(Context_1401af4e0* ctx);
};

int EntryList_1401af4e0::FUN_1401af4e0(Context_1401af4e0* ctx)
{
    Entry_1401af4e0* it = begin();
    Entry_1401af4e0* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        int r = 1;
        if (it->key == *ctx->key)
        {
            const int extra = DAT_1438cce04;
            FUN_1401a84b0(it, ctx->first, ctx->second, 0, &extra);
            r = 0;
        }
        result = r;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af4e0

// @f4 0x1401af590
namespace f4m_1401af590 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af590 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af590* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af590* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af590 {
    explicit ReadLockGuard1401af590(ReadWriteLock1401af590* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af590() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af590* lock;
};

struct Collection1401af590 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af590 lock;  // 78

    void FUN_1401af590(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af4e0(void* items, void* argument) throw();

// Run FUN_1401af4e0 on the items under the read lock.
void Collection1401af590::FUN_1401af590(void* argument)
{
    ReadLockGuard1401af590 guard(&lock);
    FUN_1401af4e0(items, argument);
}
}   // namespace f4m_1401af590

// @f4 0x1401af5e0
namespace f4m_1401af5e0 {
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

uint32_t FUN_1401ae190(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_1401af5e0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_1401ae190(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_1401af5e0

// @f4 0x1401af650
namespace f4m_1401af650 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af650 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af650* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af650* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af650 {
    explicit ReadLockGuard1401af650(ReadWriteLock1401af650* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af650() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af650* lock;
};

struct Collection1401af650 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af650 lock;  // 78

    void FUN_1401af650(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af5e0(void* items, void* argument) throw();

// Run FUN_1401af5e0 on the items under the read lock.
void Collection1401af650::FUN_1401af650(void* argument)
{
    ReadLockGuard1401af650 guard(&lock);
    FUN_1401af5e0(items, argument);
}
}   // namespace f4m_1401af650

// @f4 0x1401af6a0
namespace f4m_1401af6a0 {
struct TESBoundObject;
struct InventoryStack;

struct InventoryItem
{
    TESBoundObject* object;
    InventoryStack* stack;
};

struct InventoryItems
{
    InventoryItem* items;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    InventoryItem* Begin() const
    {
        return count == 0 ? nullptr : items;
    }

    InventoryItem* End() const
    {
        return count == 0 ? nullptr : items + count;
    }
};

struct EquippedFlagUpdate
{
    TESBoundObject* const* object;
    const bool* enabled;
};

enum VisitResult { Stop, Continue };

void FUN_1401a6e90(InventoryItem* item, bool enabled);

inline VisitResult UpdateItem(InventoryItem* item, const EquippedFlagUpdate& update)
{
    VisitResult result = Continue;
    if (item->object == *update.object)
    {
        FUN_1401a6e90(item, *update.enabled);
        result = Stop;
    }
    return result;
}

VisitResult FUN_1401af6a0(const InventoryItems* inventory, const EquippedFlagUpdate& update)
{
    VisitResult result = Continue;
    InventoryItem* item = inventory->Begin();
    InventoryItem* end = inventory->End();
    for (; item != end; ++item)
    {
        result = UpdateItem(item, update);
        if (result != Continue)
        {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1401af6a0

// @f4 0x1401af740
namespace f4m_1401af740 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af740 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af740* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af740* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af740 {
    explicit ReadLockGuard1401af740(ReadWriteLock1401af740* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af740() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af740* lock;
};

struct Collection1401af740 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af740 lock;  // 78

    void FUN_1401af740(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af6a0(void* items, void* argument) throw();

// Run FUN_1401af6a0 on the items under the read lock.
void Collection1401af740::FUN_1401af740(void* argument)
{
    ReadLockGuard1401af740 guard(&lock);
    FUN_1401af6a0(items, argument);
}
}   // namespace f4m_1401af740

// @f4 0x1401af790
namespace f4m_1401af790 {
// addr: 0x1401af790
// src: public symbol name, PC_PDB_2019 0x1401af790
// BSTArray<BGSInventoryItem>::ForEach with the lambda that writes stack data:
// for every item whose object matches (or any item when no object is given),
// walks its stacks and writes the ones that pass the original reference test.

namespace BSContainer
{
    enum ForEachResult_1401af790 : int
    {
        kStop_1401af790 = 0,
        kContinue_1401af790 = 1
    };
}

class TESBoundObject_1401af790;

class PointerHandle_1401af790
{
public:
    PointerHandle_1401af790() : m_handle(0) {}
    PointerHandle_1401af790(const PointerHandle_1401af790& arOther) : m_handle(arOther.m_handle) {}

    unsigned int m_handle;
};

class ExtraDataList_1401af790
{
public:
    PointerHandle_1401af790 FUN_14008acc0() const;
};

class InventoryStack_1401af790
{
public:
    unsigned int m_uiUnk00;
    unsigned int m_uiUnk04;
    unsigned int m_uiUnk08;
    unsigned int m_uiUnk0C;
    InventoryStack_1401af790* m_pNext;
    ExtraDataList_1401af790* m_pExtraList;
    unsigned int m_uiUnk20;
    unsigned int m_uiUnk24;
};

class StackDataWriteFunctor_1401af790
{
public:
    void FUN_1401a80b0(TESBoundObject_1401af790& arObject, InventoryStack_1401af790& arStack);
};

struct InventoryItem_1401af790
{
    TESBoundObject_1401af790* m_pObject;
    InventoryStack_1401af790* m_pStack;
};

extern unsigned int DAT_1438cce04;

struct WriteStacksLambda_1401af790
{
    TESBoundObject_1401af790** m_ppObject;
    bool* m_pbAll;
    StackDataWriteFunctor_1401af790* m_pWriter;

    BSContainer::ForEachResult_1401af790 operator()(InventoryItem_1401af790& arItem) const
    {
        if (*m_ppObject && arItem.m_pObject != *m_ppObject)
            return BSContainer::kContinue_1401af790;

        TESBoundObject_1401af790* pObject = arItem.m_pObject;
        InventoryStack_1401af790* pStack = arItem.m_pStack;
        while (pStack)
        {
            if (*m_pbAll || pStack->m_pExtraList->FUN_14008acc0().m_handle == DAT_1438cce04)
                m_pWriter->FUN_1401a80b0(*pObject, *pStack);
            pStack = pStack->m_pNext;
        }
        return BSContainer::kContinue_1401af790;
    }
};

struct ItemIterator_1401af790
{
    InventoryItem_1401af790* m_pCurrent;

    ItemIterator_1401af790(InventoryItem_1401af790* apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const ItemIterator_1401af790& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    ItemIterator_1401af790& operator++() { ++m_pCurrent; return *this; }
    InventoryItem_1401af790& operator*() const { return *m_pCurrent; }
};

struct InventoryItemArray_1401af790
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemIterator_1401af790 begin() const
    {
        InventoryItem_1401af790* pResult = 0;
        if (base.size)
            pResult = (InventoryItem_1401af790*)allocator.data;
        return ItemIterator_1401af790(pResult);
    }

    ItemIterator_1401af790 end() const
    {
        InventoryItem_1401af790* pResult = 0;
        if (base.size)
            pResult = (InventoryItem_1401af790*)allocator.data + base.size;
        return ItemIterator_1401af790(pResult);
    }

    BSContainer::ForEachResult_1401af790 FUN_1401af790(const WriteStacksLambda_1401af790& arFunctor) const;
};

BSContainer::ForEachResult_1401af790 InventoryItemArray_1401af790::FUN_1401af790(const WriteStacksLambda_1401af790& arFunctor) const
{
    ItemIterator_1401af790 kIter = begin();
    ItemIterator_1401af790 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (arFunctor(*kIter) == BSContainer::kStop_1401af790)
            return BSContainer::kStop_1401af790;
    }
    return BSContainer::kContinue_1401af790;
}
}   // namespace f4m_1401af790

// @f4 0x1401af840
namespace f4m_1401af840 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af840 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af840* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af840* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af840 {
    explicit ReadLockGuard1401af840(ReadWriteLock1401af840* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af840() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af840* lock;
};

struct Collection1401af840 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af840 lock;  // 78

    void FUN_1401af840(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af790(void* items, void* argument) throw();

// Run FUN_1401af790 on the items under the read lock.
void Collection1401af840::FUN_1401af840(void* argument)
{
    ReadLockGuard1401af840 guard(&lock);
    FUN_1401af790(items, argument);
}
}   // namespace f4m_1401af840

// @f4 0x1401af890
namespace f4m_1401af890 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

class TESBoundObject;
class TESObjectREFR;

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}

    Handle kHandle;
};

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    class StackDataCompareFunctor;
    class StackDataWriteFunctor;

    bool FindAndWriteStackData(StackDataCompareFunctor& arCompare, StackDataWriteFunctor& arWrite, bool abCreateIfMissing, BSPointerHandle<TESObjectREFR> ahContainer);

    TESBoundObject* pObject;
    void* pStackData;
};

// The lambda in BGSInventoryList.cpp that writes the stack data of the items the filter accepts.
class lambda_e0581ae2013530c76f6f7af95dc2b606
{
public:
    BSContainer::ForEachResult operator()(BGSInventoryItem& arItem) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        if (!rpFilter || rpFilter(arItem.pObject, rpFilterData))
        {
            arItem.FindAndWriteStackData(rCompare, rWrite, false, rhContainer);
            if (!rbAllItems)
                eResult = BSContainer::Stop;
        }
        return eResult;
    }

    bool (* const& rpFilter)(TESBoundObject* apObject, void* apData);
    void* const& rpFilterData;
    BGSInventoryItem::StackDataCompareFunctor& rCompare;
    BGSInventoryItem::StackDataWriteFunctor& rWrite;
    const BSPointerHandle<TESObjectREFR>& rhContainer;
    const bool& rbAllItems;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1401af890
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BGSInventoryItem>::ForEach<lambda_e0581ae2013530c76f6f7af95dc2b606>(const lambda_e0581ae2013530c76f6f7af95dc2b606& functor);
}   // namespace f4m_1401af890

// @f4 0x1401af970
namespace f4m_1401af970 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401af970 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401af970* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401af970* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401af970 {
    explicit ReadLockGuard1401af970(ReadWriteLock1401af970* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401af970() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401af970* lock;
};

struct Collection1401af970 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401af970 lock;  // 78

    void FUN_1401af970(void* argument);
};
// Work on the items with `argument`.
void FUN_1401af890(void* items, void* argument) throw();

// Run FUN_1401af890 on the items under the read lock.
void Collection1401af970::FUN_1401af970(void* argument)
{
    ReadLockGuard1401af970 guard(&lock);
    FUN_1401af890(items, argument);
}
}   // namespace f4m_1401af970

// @f4 0x1401af9c0
namespace f4m_1401af9c0 {
struct Element
{
    uint8_t unknown000[0x10];
};

struct Callback
{
    void* function;
};

struct Visitor
{
    Callback* callback;
};

void FUN_1401a6b00(Element* element, void* function);

class ElementArray
{
public:
    uint32_t FUN_1401af9c0(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::FUN_1401af9c0(Visitor* visitor)
{
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        FUN_1401a6b00(element, visitor->callback->function);
    }
    return 1;
}
}   // namespace f4m_1401af9c0

// @f4 0x1401afa20
namespace f4m_1401afa20 {
class BGSLoadFormBuffer;
class TESBoundObject;
class InventoryStack;

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    volatile uint32_t writerThread;
    volatile uint32_t lockState;
};

struct InventoryReadLock {
    BSReadWriteLock* lock;

    void Enter(BSReadWriteLock& source)
    {
        lock = &source;
        lock->LockForRead();
    }

    void Leave()
    {
        if (lock)
            lock->UnlockRead();
    }
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    InventoryStack* stack;

    void FinishLoadGame(BGSLoadFormBuffer* buffer);
};

struct InventoryArray : BSTArrayHeapAllocator, BSTArrayBase {
    struct Iterator {
        BGSInventoryItem* item;
        explicit Iterator(BGSInventoryItem* source) : item(source) {}
        BGSInventoryItem& operator*() const { return *item; }
        bool operator!=(Iterator right) const { return item != right.item; }
        void operator++() { ++item; }
    };

    Iterator begin() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data)); }
    Iterator end() { return Iterator(size == 0 ? 0 : static_cast<BGSInventoryItem*>(data) + size); }
};

struct InventoryLoadVisitor {
    BGSLoadFormBuffer*& buffer;
    void operator()(BGSInventoryItem& item) const { item.FinishLoadGame(buffer); }
};

struct InventoryEventSource {
    struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase {};
    BSSpinLock eventLock;
    SinkArray sinks;
    SinkArray pendingRegistrations;
    SinkArray pendingRemovals;
    bool notifying;
};

class BGSInventoryList : public InventoryEventSource {
    InventoryArray items;
    float cachedWeight;
    uint32_t ownerHandle;
    BSReadWriteLock readWriteLock;

public:
    void FUN_1401afa20(const InventoryLoadVisitor& visitor);
};

void BGSInventoryList::FUN_1401afa20(const InventoryLoadVisitor& visitor)
{
    InventoryReadLock guard;
    guard.Enter(readWriteLock);
    for (BGSInventoryItem& item : items)
        visitor(item);
    guard.Leave();
}
}   // namespace f4m_1401afa20

// @f4 0x1401afab0
namespace f4m_1401afab0 {
namespace BSContainer {
// What a for-each functor tells the loop.  src: modding community (Buffout 4 PDB)
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

// class key unknown (no RTTI)
class BGSInventoryItem {
public:
    uint8_t bytes[0x10];
};

namespace BGSInventoryList {
// src: RTTI (class key)
class InventoryWeightFunctor {
public:
    virtual BSContainer::ForEachResult operator()(BGSInventoryItem& item) = 0;
};
}

template <class T, class Allocator>
class BSTArray;

// BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>
template <>
class BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

// Calls functor on each item until it asks to stop; returns its last answer.  src: modding community (Buffout 4 PDB)
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BGSInventoryList::InventoryWeightFunctor>(BGSInventoryList::InventoryWeightFunctor& functor)
{
    BGSInventoryItem* last = 0;
    BGSInventoryItem* it = 0;
    if (size) {
        it = static_cast<BGSInventoryItem*>(data);
        last = it + size;
    }
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; it != last; ++it) {
        result = functor(*it);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1401afab0

// @f4 0x1401afb20
namespace f4m_1401afb20 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock1401afb20 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock1401afb20* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock1401afb20* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard1401afb20 {
    explicit ReadLockGuard1401afb20(ReadWriteLock1401afb20* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard1401afb20() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock1401afb20* lock;
};

struct Collection1401afb20 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock1401afb20 lock;  // 78

    void FUN_1401afb20(void* argument);
};
// Work on the items with `argument`.
void FUN_1401afab0(void* items, void* argument) throw();

// Run FUN_1401afab0 on the items under the read lock.
void Collection1401afb20::FUN_1401afb20(void* argument)
{
    ReadLockGuard1401afb20 guard(&lock);
    FUN_1401afab0(items, argument);
}
}   // namespace f4m_1401afb20

// @f4 0x1401afb70
namespace f4m_1401afb70 {
struct Elem_1401afb70
{
    void FUN_1401a65e0(void* arg) throw();
    char data[16];
};

struct Holder_1401afb70
{
    Elem_1401afb70* data;           // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Elem_1401afb70* begin() const { return size == 0 ? 0 : data; }
    Elem_1401afb70* end() const { return size == 0 ? 0 : data + size; }

    int FUN_1401afb70(void** arg);
};

int Holder_1401afb70::FUN_1401afb70(void** arg)
{
    Elem_1401afb70* it = begin();
    Elem_1401afb70* last = end();
    for (; it != last; ++it)
        it->FUN_1401a65e0(*arg);
    return 1;
}
}   // namespace f4m_1401afb70

// @f4 0x1401afe20
namespace f4m_1401afe20 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::GetInstanceData  // src: modding community (Buffout 4 PDB)
    TBO_InstanceData* FUN_14008a430();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// The search that the lambda below belongs to.  src: reasoned (fields the lambda reads)
struct EquippedStackSearch {
    uint8_t pad00[0x8];
    TBO_InstanceData* instance;  // src: reasoned (+0x8)
    uint32_t slotBit;            // src: reasoned (+0x10)
    bool notFlag8;               // src: reasoned (+0x14)
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
        bool IsFlag8() const { return (flags & 8) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_367b5fb1c236fb7397912256b55b297f_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1401afe20(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_367b5fb1c236fb7397912256b55b297f_: finds the stack with one instance that is equipped in one slot (its type
// has no name in C++).
struct EquippedStack367b5fb1 {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        TBO_InstanceData* wanted = search.instance;
        if (stack.extra->FUN_14008a430() == wanted && (stack.flags & (1 << search.slotBit)) != 0) {
            search.notFlag8 = !stack.IsFlag8();
            result = BSContainer::kStop;
        }
        return result;
    }

    EquippedStackSearch& search;
    BSContainer::ForEachResult& result;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_1401afe20<EquippedStack367b5fb1>(EquippedStack367b5fb1& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401afe20

// @f4 0x1401afea0
namespace f4m_1401afea0 {
struct Stack;
struct Functor;
struct InventoryItem;

struct Stack
{
    uint8_t pad0[0x10];
    Stack* m10;
};

struct Functor
{
    void* m0;
    void** m8;
};

struct InventoryItem
{
    void* pObject;      // +0x0
    Stack* spStackData; // +0x8
};

extern "C" void FUN_1401ab3b0(void*, void*, Stack*, uint64_t*, uint64_t*);

static inline bool HasStack(Stack* p, Stack* q)
{
    return p != 0 && q != 0;
}

uint32_t FUN_1401afea0(const InventoryItem* apItem, const Functor& arFunctor)
{
    uint64_t* pCount = 0;
    Stack* stack = apItem->spStackData;
    while (HasStack(stack, stack))
    {
        pCount = 0;
        FUN_1401ab3b0(arFunctor.m0, *arFunctor.m8, stack, 0, pCount);
        stack = stack->m10;
    }
    return 1;
}
}   // namespace f4m_1401afea0

// @f4 0x1401aff00
namespace f4m_1401aff00 {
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

// A form.  src: RTTI
class TESForm;

// A base object that can be placed in the world.  src: RTTI
class TESBoundObject;

// The instance data of a base object (its mods).  src: RTTI
class TBO_InstanceData;

// src: RTTI
class ExtraDataList {
public:
    // ExtraDataList::HasQuestObjectAlias  // src: modding community (Buffout 4 PDB)
    bool FUN_1400989a0();
};

// The state of one inventory stack.  src: modding community (Buffout 4 PDB, name)
struct InventoryStackState {
    // src: modding community (Buffout 4 PDB)
    bool HaveEquivalentStackData(const InventoryStackState* other) const;
};

// An item in an inventory.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct BGSInventoryItem {
    // One stack of the item.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
    struct Stack : InventoryStackState {
        uint8_t pad00[0x10];
        Stack* nextStack;      // src: reasoned (+0x10)
        ExtraDataList* extra;  // src: reasoned (+0x18)
        uint32_t count;        // src: reasoned (+0x20)
        uint16_t flags;        // src: reasoned (+0x24)

        bool IsFlag20() const { return (flags & 0x20) != 0; }
    };

    // BGSInventoryItem::ForEachStack<_lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult FUN_1401aff00(F& functor);

    TESBoundObject* object;
    Stack* stacks;
};

// _lambda_ed0f6f7e78a644a1fac4fd8d6a7624a9_: adds up the counts of the stacks that a quest alias uses (its type has no
// name in C++).
struct StackCountEd0f6f7e {
    BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& stack)
    {
        if (stack.extra->FUN_1400989a0()) {
            total += stack.count;
        }
        return BSContainer::kContinue;
    }

    int32_t& total;
};

// Calls the lambda on each stack until it says to stop.
template <>
BSContainer::ForEachResult BGSInventoryItem::FUN_1401aff00<StackCountEd0f6f7e>(StackCountEd0f6f7e& functor)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    Stack* stack = stacks;
    while (result == BSContainer::kContinue && stack) {
        result = functor(*stack);
        stack = stack->nextStack;
    }
    return result;
}
}   // namespace f4m_1401aff00

// @f4 0x1401aff50
namespace f4m_1401aff50 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1401aff50(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1401aff50

// @f4 0x1401affc0
namespace f4m_1401affc0 {
struct BSTEventSinkBGSInventoryListEvent_Event;  // BSTEventSink<BGSInventoryListEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryListEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryListEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSInventoryListEvent::Event>*, BSTEventSink<BGSInventoryListEvent::Event>*>: tells whether two items are the same.
struct BSTEventSinkBGSInventoryListEvent_EventEqualFunctor {
    bool operator()(const BSTEventSinkBGSInventoryListEvent_Event* a, const BSTEventSinkBGSInventoryListEvent_Event* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool FUN_1401affc0(BSTEventSinkBGSInventoryListEvent_EventPtrArray& array, BSTEventSinkBGSInventoryListEvent_Event*& key, BSTEventSinkBGSInventoryListEvent_EventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBGSInventoryListEvent_Event**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1401affc0
