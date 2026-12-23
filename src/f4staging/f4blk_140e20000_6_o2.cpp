// src/f4staging/f4blk_140e20000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140e260a0
namespace f4m_140e260a0 {
// src: modding community (lock type)
struct BSReadWriteLock {
    __declspec(nothrow) void UnlockWrite();

    uint32_t owningThread;
    uint32_t lockState;
};

__declspec(nothrow) void FUN_141b109b0(BSReadWriteLock* lock);

// src: reasoned name (a scoped write lock)
class WriteLockGuard {
public:
    __declspec(nothrow) explicit WriteLockGuard(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b109b0(lock);
    }

    __declspec(nothrow) ~WriteLockGuard()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }

private:
    BSReadWriteLock* lock;
};

// src: reasoned name (the thread's active allocation context)
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// src: reasoned name (restores the thread's allocation context)
class ScopedMemoryContext {
public:
    __declspec(nothrow) explicit ScopedMemoryContext(uint32_t context)
        : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    __declspec(nothrow) ~ScopedMemoryContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    uint32_t previousContext;
};

// src: modding community (form ID layout)
struct TESForm {
    void* unk00;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

// src: reasoned name (a record keyed by form ID)
struct FormEntry {
    uint32_t formID;
    uint32_t unk04;
    void* unk08;
};

// src: reasoned name (the heap array of form records)
class FormEntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class Iterator {
    public:
        __declspec(nothrow) Iterator(FormEntry* entry) : entry(entry) {}
        __declspec(nothrow) ~Iterator() {}

        __declspec(nothrow) bool operator!=(Iterator other) const
        {
            return entry != other.entry;
        }

        __declspec(nothrow) FormEntry* operator->() const { return entry; }
        __declspec(nothrow) void operator++() { ++entry; }

        FormEntry* entry;
    };

    __declspec(nothrow) FormEntry* begin(uint32_t& count)
    {
        count = size;
        if (!count) {
            return 0;
        }
        return static_cast<FormEntry*>(data);
    }

    __declspec(nothrow) FormEntry* end(uint32_t count)
    {
        if (!count) {
            return 0;
        }
        return static_cast<FormEntry*>(data) + count;
    }

    __declspec(nothrow) bool hasNext(const Iterator* position, uint32_t count)
    {
        return position && *position != Iterator(end(count));
    }

    __declspec(nothrow) FormEntry* erase(FormEntry* position, uint32_t& remaining)
    {
        FormEntry* entries = static_cast<FormEntry*>(data);
        const uint32_t index = static_cast<uint32_t>(position - entries);
        if (remaining == 1) {
            if (entries) {
                static_cast<BSTArrayBase&>(*this).size = 0;
                remaining = size;
                return 0;
            }
        } else {
            MoveItems(entries, index, index + 1, remaining - index - 1, sizeof(FormEntry));
            --size;
        }
        remaining = size;
        if (!remaining) {
            return 0;
        }
        return static_cast<FormEntry*>(data) + index;
    }
};

// src: reasoned name (the write lock protects the record arrays)
class FormEntryCollection {
public:
    void FUN_140e260a0(const TESForm* form);

private:
    FormEntryArray otherEntries;
    FormEntryArray entries;
    BSReadWriteLock lock;
};

// src: reasoned behavior (erase every entry with the form's ID)
void FormEntryCollection::FUN_140e260a0(const TESForm* form)
{
    WriteLockGuard guard(&lock);
    ScopedMemoryContext memoryGuard(101);
    uint32_t remaining;
    for (FormEntryArray::Iterator entry(entries.begin(remaining)); entries.hasNext(&entry, remaining);) {
        if (entry->formID == form->formID) {
            entry.entry = entries.erase(entry.entry, remaining);
        } else {
            ++entry;
        }
    }
}
}   // namespace f4m_140e260a0

// @f4 0x140e263a0
namespace f4m_140e263a0 {
// The per-thread heap lock flag (TLS offset 0x9c0).  src: reasoned name
extern "C" __declspec(thread) int32_t DAT_146a8c9c0;

extern "C" void FUN_141b109b0(void* lock);
extern "C" void FUN_140e27040(void* context, void* object);
extern "C" void FUN_140e271c0(void* context, void* array);

// The engine's read/write lock.  src: modding community
struct BSReadWriteLock
{
    uint32_t m_uOwningThread;  // 0x00
    uint32_t m_uLockCount;     // 0x04

    void UnlockWrite();
};

// The object the write session touches.  src: reasoned name
struct CacheObject
{
    uint8_t m_auGap00[0x18];
    uint64_t m_uField18;       // 0x18
    uint8_t m_auGap20[0x10];
    BSReadWriteLock m_kLock;   // 0x30
};

// Saves and restores the thread heap flag.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_uSaved;

    explicit ThreadFlagGuard(int32_t value) throw() : m_uSaved(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = value;
    }
    ~ThreadFlagGuard() throw() { DAT_146a8c9c0 = m_uSaved; }
};

// Holds the write lock for the scope.  src: reasoned name
struct WriteLockGuard
{
    BSReadWriteLock* m_pLock;

    explicit WriteLockGuard(BSReadWriteLock* lock) throw() : m_pLock(lock)
    {
        FUN_141b109b0(lock);
    }
    ~WriteLockGuard() throw()
    {
        if (m_pLock)
            m_pLock->UnlockWrite();
    }
};

// src: reasoned name — rebuilds a cache under the write lock.
void FUN_140e263a0(CacheObject* self, void* context)
{
    ThreadFlagGuard flag(0x65);
    WriteLockGuard lock(&self->m_kLock);

    FUN_140e27040(context, self);
    FUN_140e271c0(context, &self->m_uField18);
}
}   // namespace f4m_140e263a0

// @f4 0x140e26440
namespace f4m_140e26440 {
void FUN_140e266b0();

void FUN_140e26440(void)
{
    FUN_140e266b0();
    return;
}
}   // namespace f4m_140e26440

// @f4 0x140e26450
namespace f4m_140e26450 {
// The write lock held while the two arrays are replaced.
struct BSReadWriteLock {
    void UnlockWrite();
};

void FUN_141b109b0(BSReadWriteLock* lock);   // acquire write lock
void FUN_140e266b0(void* target);            // release the target's arrays
void FUN_140e26d40(const void* source, void* target);
void FUN_140e26ee0(const void* sourceArray, void* targetArray);

// Keeps the lock pointer for the duration of the replacement.
struct LockRef {
    BSReadWriteLock* lock;
};

class SomeClass {
public:
    // src: reasoned name - copies both arrays under the write lock.
    void CopyArraysLocked(const SomeClass& other);

private:
    // First array (elements of eight bytes).
    void* array1Data;             // +0x00
    uint32_t array1Capacity;      // +0x08
    uint32_t array1Size;          // +0x0c
    uint32_t array1Unused10;      // +0x10
    uint32_t array1Unused14;      // +0x14
    // Second array (elements of sixteen bytes).
    void* array2Data;             // +0x18
    uint32_t array2Capacity;      // +0x20
    uint32_t array2Size;          // +0x24
    uint32_t array2Unused28;      // +0x28
    uint32_t array2Unused2c;      // +0x2c
    BSReadWriteLock lock;         // +0x30
};

void SomeClass::CopyArraysLocked(const SomeClass& other) {
    LockRef guard = {&this->lock};
    FUN_141b109b0(guard.lock);
    FUN_140e266b0(this);
    FUN_140e26d40(&other, this);
    FUN_140e26ee0(&other.array2Data, &this->array2Data);
    if (guard.lock) {
        guard.lock->UnlockWrite();
    }
}
}   // namespace f4m_140e26450

// @f4 0x140e267c0
namespace f4m_140e267c0 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140e267c0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140e267c0

// @f4 0x140e26850
namespace f4m_140e26850 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e26850(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e26850

// @f4 0x140e26870
namespace f4m_140e26870 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e26870(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e26870

// @f4 0x140e26910
namespace f4m_140e26910 {
struct ArrayEntry;
struct AllocatorOperations;

struct EntryStorage
{
    ArrayEntry** entries;
    uint32_t capacity;
};

struct EntryArray : EntryStorage
{
    uint32_t size;
};

struct ArrayAllocator
{
    const AllocatorOperations* operations;
    EntryStorage* storage;
};

extern const AllocatorOperations DAT_142c4a948;
bool FUN_141b10f40(uint32_t* size, ArrayAllocator* allocator, uint32_t capacity,
                   uint32_t required, uint32_t elementSize);

void FUN_140e26910(EntryArray* array, uint32_t additionalCount)
{
    const uint32_t required = array->size + additionalCount;
    const uint32_t capacity = array->capacity;
    if (required > capacity)
    {
        ArrayAllocator allocator = { &DAT_142c4a948, array };
        FUN_141b10f40(&array->size, &allocator, capacity, required, sizeof(ArrayEntry*));
    }
}
}   // namespace f4m_140e26910

// @f4 0x140e26950
namespace f4m_140e26950 {
// The same machine code as AllocateSufficient<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>(BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>,BSTArrayHeapAllocator>&,uint) (0x1410146f0); the declarations below are named after that copy's types.

struct BSTTupleBhkCollisionQueryResultHandleFloat;  // BSTTuple<bhkCollisionQueryResultHandle,float>
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void FUN_141b10f40(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSTTuple<bhkCollisionQueryResultHandle,float>, BSTArrayHeapAllocator>
struct BSTTupleBhkCollisionQueryResultHandleFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    
};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void FUN_140e26950(BSTTupleBhkCollisionQueryResultHandleFloatArray& array, uint32_t count)
{
    uint32_t needed = array.size + count;
    if (needed > array.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array);
        FUN_141b10f40(array, allocator, array.capacity, needed, 16  /* sizeof(BSTTuple<bhkCollisionQueryResultHandle,float>) */);
    }
}
}   // namespace f4m_140e26950

// @f4 0x140e26c30
namespace f4m_140e26c30 {
struct Modifiers {
    float fModifiers[3];
    Modifiers(const Modifiers& rhs) {
        fModifiers[0] = rhs.fModifiers[0];
        fModifiers[1] = rhs.fModifiers[1];
        fModifiers[2] = rhs.fModifiers[2];
    }
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned, Modifiers> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x140e26c30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_140e26c30

// @f4 0x140e26d40
namespace f4m_140e26d40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140e26d40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class Unknown140e26d40Array;

bool FUN_141b10f40(BSTArrayBase* base, Unknown140e26d40Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void FUN_140e27c00(Unknown140e26d40Array* array, uint32_t count);

// A pair of 32-bit values.
struct Unknown140e26d40Item {
    Unknown140e26d40Item(const Unknown140e26d40Item& other) : first(other.first), second(other.second) {}
    Unknown140e26d40Item& operator=(const Unknown140e26d40Item& other)
    {
        if (&other != this) {
            first = other.first;
            second = other.second;
        }
        return *this;
    }

    uint32_t first;
    uint32_t second;
};

// A position in an array.
template <class T>
class Unknown140e26d40Iterator {
public:
    explicit Unknown140e26d40Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140e26d40Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140e26d40Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pairs on the heap allocator.
class Unknown140e26d40Array {
public:
    typedef Unknown140e26d40Item Item;

    Item* Data() const { return static_cast<Item*>(allocator.data); }

    Unknown140e26d40Iterator<Item> begin() const
    {
        Item* first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140e26d40Iterator<Item>(first);
    }
    Unknown140e26d40Iterator<Item> end() const
    {
        Item* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140e26d40Iterator<Item>(last);
    }

    void Push(const Item& item)
    {
        Unknown140e26d40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Item(item);
        }
    }

    bool CopyTo(Unknown140e26d40Array& other) const;

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown140e26d40Array::CopyTo(Unknown140e26d40Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        FUN_140e27c00(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown140e26d40Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = &other.allocator;
        if (!FUN_141b10f40(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140e26d40

// @f4 0x140e26ee0
namespace f4m_140e26ee0 {
struct Modifiers
{
    Modifiers& operator=(const Modifiers& arSource)
    {
        fA = arSource.fA;
        fB = arSource.fB;
        fC = arSource.fC;
        return *this;
    }

    float fA;
    float fB;
    float fC;
};

template <class T1, class T2>
struct BSTTuple
{
    BSTTuple& operator=(const BSTTuple& arSource)
    {
        if (&arSource != this) {
            first = arSource.first;
            second = arSource.second;
        }
        return *this;
    }

    T1 first;
    T2 second;
};

typedef BSTTuple<unsigned int, Modifiers> ModifierTuple_140e26ee0;

struct BSTTupleUintModifiers;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class BSTTupleUintModifiersArray
{
public:
    uint32_t Add(const BSTTupleUintModifiers& arItem);
};

template <>
inline uint32_t BSTArray<ModifierTuple_140e26ee0, BSTArrayHeapAllocator>::Add(const ModifierTuple_140e26ee0& arItem)
{
    return reinterpret_cast<BSTTupleUintModifiersArray*>(this)->Add(
        reinterpret_cast<const BSTTupleUintModifiers&>(arItem));
}

// src: PC_PDB_2019 0x140e26ee0
template <>
template <>
bool BSTArray<ModifierTuple_140e26ee0, BSTArrayHeapAllocator>::CopyTo<ModifierTuple_140e26ee0, BSTArrayHeapAllocator>(BSTArray<ModifierTuple_140e26ee0, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(ModifierTuple_140e26ee0)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_140e26ee0
