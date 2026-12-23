// src/f4staging/f4blk_1412f0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1412f5f50
namespace f4m_1412f5f50 {
class lambda_9be39663e6dd887b80267ba0fe2d5499;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer; assignment bound in the symbol map)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        RefManager<T>::Release(pObject);
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld)
        {
            RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld && pOld->DecRef() == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTScatterTable building blocks: an entry is the key/value storage, then the chain pointer)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    ~BSTScatterTableDefaultKVStorage();

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    ~BSTScatterTableEntry() { pNext = 0; }

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};


template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    unsigned int QSize() const { return uiCapacity - uiFree; }

    // src: reasoned name (an empty slot below the end)
    static bool IsUnoccupied(const Entry* apEntry, const Entry* apEnd) { return apEntry < apEnd && !apEntry->pNext; }
    // the first occupied slot at or after apEntry (kept copy e.g. 0x141735b20)
    // Q14: the condition in an inline call keeps the game's top-tested loop
    static Entry* GetOccupied(Entry* apEntry, const Entry* apEnd)
    {
        while (IsUnoccupied(apEntry, apEnd))
            ++apEntry;
        return apEntry;
    }
    static void DestructEntry(Entry* apEntry) { apEntry->~Entry(); }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    Entry* pSentinel;           // 0x10
};

// src: reasoned name (the iterators' common base with a user destructor)
// Q14: the destructor keeps the iterator in its home slot through the optimizer, as the game's code does (the remove
// path keeps its null test of the current entry)
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Entry Entry;

    // src: PC_PDB_2019 (BSTScatterTableBase<>::Iterator: the current slot and the end of the table)
    struct Iterator : public BSTIteratorBase
    {
        Iterator(Entry* apEntry, Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}
        // Q14: member-wise assignment (the implicit one copies the removal result through a stack temporary)
        Iterator& operator=(const Iterator& arOther)
        {
            pEntry = arOther.pEntry;
            pEnd = arOther.pEnd;
            return *this;
        }
        Iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const Iterator& arOther) const { return pEntry != arOther.pEntry; }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    Iterator begin()
    {
        Entry* pEntry = 0;
        Entry* pEnd = 0;
        if (pTable)
        {
            pEntry = pTable;
            pEnd = pTable + this->uiCapacity;
            pEntry = Kernel::GetOccupied(pEntry, pEnd);
        }
        return Iterator(pEntry, pEnd);
    }
    Iterator end()
    {
        Entry* pEnd = pTable ? pTable + this->uiCapacity : 0;
        return Iterator(pEnd, pEnd);
    }

protected:
    // kept copies e.g. 0x14131ae90
    Iterator RemoveAtImpl(const Iterator& aIter)
    {
        Entry* pEntry = aIter.pEntry;
        if (pEntry)
        {
            Entry* pNext = pEntry->pNext;
            if (pNext)
            {
                if (pNext == this->pSentinel)
                {
                    Entry* pHome = &pTable[(*this)(pEntry->key) & (this->uiCapacity - 1)];
                    if (pHome != pEntry)
                    {
                        while (pHome->pNext != pEntry)
                            pHome = pHome->pNext;
                        pHome->pNext = this->pSentinel;
                    }
                    pNext = pEntry;
                    ++pEntry;
                }
                else
                {
                    *pEntry = *pNext;
                    if (pNext < pEntry)
                        ++pEntry;
                }
                Kernel::DestructEntry(pNext);
                ++this->uiFree;
            }
            pEntry = Kernel::GetOccupied(pEntry, aIter.pEnd);
        }
        return Iterator(pEntry, aIter.pEnd);
    }

    void FUN_1412f5f50(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor);
    template <class Functor>
    void ConditionalRemoveImpl(const Functor& aFunctor)
    {
        Iterator curr = begin();
        const Iterator last = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (curr != last && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(curr->key, curr->value, bshouldDelete);
            if (bshouldDelete)
                curr = RemoveAtImpl(curr);
            else
                ++curr;
        }
    }

public:
    void* pAllocatorPad;        // 0x18
    Entry* pTable;              // 0x20
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    ~Object();
    void IncRef();
    unsigned int DecRef();
};
}
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// src: PC_PDB_2019 (BSTArray<T, Allocator>: the allocator's block first, then the count)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
    }
};

namespace GameScript
{
namespace
{
class HitFilter;

// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet, 32 bytes: reference count, then the filters)
class HitFilterSet
{
public:
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int IncRef() { return _InterlockedIncrement(&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&uiRefCount); }
    void ForceReleaseObject(unsigned __int64 auiHandle);
    // src: reasoned name (no filters left)
    bool IsEmpty() const { return FiltersA.size == 0; }

    long uiRefCount;                                        // 0x00
    BSTArray<HitFilter*, BSTArrayHeapAllocator> FiltersA;   // 0x08
};
}
}

typedef BSTSmartPointer<GameScript::HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// The closure of the lambda that releases one object from every hit filter set (captures the object's handle).
class lambda_9be39663e6dd887b80267ba0fe2d5499
{
public:
    BSContainer::ForEachResult operator()(const ObjectPtr&, HitFilterSetPtr& aspFilters, bool& abshouldDelete) const
    {
        if (aspFilters.pPtr)
        {
            aspFilters->ForceReleaseObject(uiHandle);
            abshouldDelete = aspFilters->IsEmpty();
        }
        return BSContainer::kContinue;
    }

    unsigned __int64 uiHandle;
};

typedef BSTScatterTableTraits<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage> >, 8>
    HitFilterTableTraits;

// src: PC_PDB_2019 0x1412f5f50 (ConditionalRemoveImpl<lambda_9be39663e6dd887b80267ba0fe2d5499>; the lambda's per-compile
// name cannot be spelled, so the target keeps its FUN_ name)
// Runs the functor on every entry and removes the entries it marks, until it asks to stop.
template <>
void BSTScatterTableBase<HitFilterTableTraits>::FUN_1412f5f50(const lambda_9be39663e6dd887b80267ba0fe2d5499& aFunctor)
{
    Iterator curr = begin();
    const Iterator last = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    while (curr != last && eResult == BSContainer::kContinue)
    {
        bool bshouldDelete = false;
        eResult = aFunctor(curr->key, curr->value, bshouldDelete);
        if (bshouldDelete)
            curr = RemoveAtImpl(curr);
        else
            ++curr;
    }
}
}   // namespace f4m_1412f5f50
