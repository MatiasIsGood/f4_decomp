// src/f4staging/f4blk_140e20000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include "Setting.h"

// @f4 0x140e25c40
namespace f4m_140e25c40 {
class TESFile;
struct TESFileContainer {
    TESFile** files;
};

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent {
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
};

class ActorValueInfo : public TESForm {};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

template <class T>
struct BSAutoLockWriteLockPolicy {
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

template <class First, class Second>
struct BSTTuple {
    BSTTuple(First aFirst, Second aSecond) : first(aFirst), second(aSecond) {}
    First first;
    Second second;
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    BSTArrayIterator(const BSTArrayIterator& aRhs) : pEntry(aRhs.pEntry) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator++() { ++pEntry; return *this; }
    T& operator*() const { return *pEntry; }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    T* GetData() const { return static_cast<T*>(this->data); }
    iterator begin() { return iterator(size == 0 ? 0 : GetData()); }
    iterator end() { return iterator(size == 0 ? 0 : GetData() + size); }

};

struct Modifiers;

class ActorValueStorage {
public:
    void SetBaseActorValue(const ActorValueInfo& arInfo, float afValue);
    BSTArray<BSTTuple<unsigned int, float> > BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers> > ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25c40
void ActorValueStorage::SetBaseActorValue(const ActorValueInfo& arInfo, float afValue)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> lock(AVLock);
    typedef BSTTuple<unsigned int, float> Entry;
    for (Entry& value : BaseValuesA) {
        if (value.first == arInfo.iFormID) {
            value.second = afValue;
            return;
        }
    }

    unsigned int formID = arInfo.iFormID;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&BaseValuesA);
    unsigned int index = BaseValuesA.AddUninitialized(allocator, BaseValuesA.capacity, sizeof(Entry));
    if (index != ~0u)
        new (static_cast<Entry*>(BaseValuesA.data) + index) Entry(formID, afValue);
}
}   // namespace f4m_140e25c40

// @f4 0x140e25d20
namespace f4m_140e25d20 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Removes elements and closes the gap, keeping the order.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (Allocator::data)
                size = 0;
        }
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount);

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }

    // Removes the elements the functor marks, until the functor stops.
    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        BSTArrayIterator<T> it = begin();
        while (it != end() && eResult == BSContainer::Continue)
        {
            bool bRemove = false;
            eResult = aFunctor(*it, bRemove);
            if (bRemove)
            {
                if (abRemoveFast)
                    it = RemoveFastAt(it);
                else
                    it = RemoveAt(it);
            }
            else
                ++it;
        }
    }
};

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped write lock.  src: PC_PDB_2019 (BSAutoWriteLock)
class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (ActorValueInfo: a form; its form id at 0x14)
class ActorValueInfo
{
public:
    virtual ~ActorValueInfo();

    char cData08[0xc];
    unsigned int uiFormID;   // 0x14
};

// One stored actor value: the form id of its ActorValueInfo and the value.
struct ActorValueStorageEntry
{
    unsigned int uiFormID;
    float fValue;
};

// src: PC_PDB_2019 (ActorValueStorage: the base values at 0, the lock at 0x30)
class ActorValueStorage
{
public:
    void RemoveBaseActorValue(const ActorValueInfo& arInfo);

    BSTArray<ActorValueStorageEntry> BaseValues;       // 0x00
    BSTArray<ActorValueStorageEntry> ModifiedValues;   // 0x18
    BSReadWriteLock Lock;                              // 0x30
};

// Removes the base value of the actor value.
// src: PC_PDB_2019 0x140e25d20
void ActorValueStorage::RemoveBaseActorValue(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&Lock);
    BaseValues.ConditionalRemove([&](const ActorValueStorageEntry& arEntry, bool& rbRemove) -> BSContainer::ForEachResult
    {
        rbRemove = arEntry.uiFormID == arInfo.uiFormID;
        return BSContainer::Continue;
    }, false);
}
}   // namespace f4m_140e25d20

// @f4 0x140e25e30
namespace f4m_140e25e30 {
struct BSReadWriteLock {
    void UnlockWrite();
    uint32_t threadId;
    volatile uint32_t lockCount;
};

extern "C" void FUN_141b109b0(BSReadWriteLock* lock);

struct AutoWriteLock {
    explicit AutoWriteLock(BSReadWriteLock* l) : target(l) {
        FUN_141b109b0(target);
    }
    ~AutoWriteLock() {
        if (target) {
            target->UnlockWrite();
        }
    }
    BSReadWriteLock* target;
};

extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;

struct AutoMemContext_140e25e30 {
    explicit AutoMemContext_140e25e30(uint32_t id) : prev(DAT_146a8c9c0) {
        DAT_146a8c9c0 = id;
    }
    ~AutoMemContext_140e25e30() {
        DAT_146a8c9c0 = prev;
    }
    uint32_t prev;
};

struct Target_140e25e30 : public BSTArrayHeapAllocator, public BSTArrayBase {
    uint8_t unk14[0x1c];
    BSReadWriteLock lock;

    void Fn();
};

void Target_140e25e30::Fn() {
    AutoMemContext_140e25e30 ctx(0x65);
    AutoWriteLock guard(&lock);
    if (data) {
        Deallocate();
        size = 0;
    }
}
}   // namespace f4m_140e25e30

// @f4 0x140e25f50
namespace f4m_140e25f50 {
struct MemoryContextScope {
    MemoryContextScope(uint32_t c) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = c; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }
    BSReadWriteLock* pLock;
};

class ActorValueInfo {
public:
    char cPad[0x14];
    uint32_t uiFormID;
};

struct Modifiers {
    Modifiers() { for (int i = 0; i < 3; ++i) fModifiers[i] = 0.0f; }
    Modifiers(const Modifiers& r) { for (int i = 0; i < 3; ++i) fModifiers[i] = r.fModifiers[i]; }
    float fModifiers[3];
};

template <class K, class V>
struct BSTTuple {
    BSTTuple(const K& k) : first(k) {}
    K first;
    V second;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { if (!size) return 0; return (T*)this->data; }
    T* end() { if (!size) return 0; return (T*)this->data + size; }
    T& operator[](uint32_t i) { return ((T*)this->data)[i]; }
    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<A> kFunctor(this);
        uint32_t uiIndex = AddUninitialized(kFunctor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) {
            T* p = (T*)this->data + uiIndex;
            if (p) new (p) T(item);
        }
        return uiIndex;
    }
};

class ActorValueStorage {
public:
    Modifiers* AddModifiers(const ActorValueInfo& arInfo);

    BSTArray<BSTTuple<unsigned int, float>, BSTArrayHeapAllocator> BaseValuesA;
    BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator> ModifiersA;
    BSReadWriteLock AVLock;
};

// src: PC_PDB_2019 0x140e25f50
Modifiers* ActorValueStorage::AddModifiers(const ActorValueInfo& arInfo)
{
    BSAutoWriteLock kLock(&AVLock);
    Modifiers* pResult = 0;
    for (BSTTuple<unsigned int, Modifiers>* p = ModifiersA.begin(), *e = ModifiersA.end(); p != e; ++p) {
        if (p->first == arInfo.uiFormID) {
            pResult = &p->second;
            break;
        }
    }
    if (!pResult) {
        MemoryContextScope kScope(0x65);
        BSTTuple<unsigned int, Modifiers> kitem(arInfo.uiFormID);
        BSTArray<BSTTuple<unsigned int, Modifiers>, BSTArrayHeapAllocator>& kArray = ModifiersA;
        uint32_t uiIndex = kArray.Add(kitem);
        pResult = &ModifiersA[uiIndex].second;
    }
    return pResult;
}
}   // namespace f4m_140e25f50
