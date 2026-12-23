// src/f4staging/f4blk_142750000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x142751900
namespace f4m_142751900 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRHS);
    const char* pString;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pObject(0)
    {
        if (arRHS.pObject)
        {
            pObject = arRHS.pObject;
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }

    ~BSTSmartPointer()
    {
        if (pObject && !_InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)))
            delete pObject;
    }

    T* operator->() const { return pObject; }
    T* pObject;
};

namespace BSScript
{
    class TypeOwner
    {
    public:
        virtual ~TypeOwner();
        unsigned int uiRefCount;
        const void* pKey;
    };

    class StructTypeInfo
    {
    public:
        BSTSmartPointer<TypeOwner> GetContainingObjType() const { return spOwner; }

        void* pUnk00;
        void* pUnk08;
        void* pUnk10;
        BSTSmartPointer<TypeOwner> spOwner;
    };
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }

        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }

        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type* operator->() const { return pEntry; }

        entry_type* pEntry;
        entry_type* pEnd;
    };

    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

struct BSTObjectArenaScrapAlloc
{
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena
{
public:
    void PushBack(const T& arValue)
    {
        void* pSlot = Reserve();
        if (pSlot)
            new (pSlot) T(arValue);
    }

private:
    void* Reserve();
};

struct CollectStructsFunctor
{
    BSContainer::ForEachResult operator()(const BSFixedString& arName, const BSTSmartPointer<BSScript::StructTypeInfo>& arspType) const
    {
        if (arspType.pObject)
        {
            BSTSmartPointer<BSScript::TypeOwner> spOwner(arspType->GetContainingObjType());
            if (spOwner->pKey == rpKey)
                rNames.PushBack(arName);
        }
        return BSContainer::kContinue;
    }

    const void* const& rpKey;
    BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& rNames;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo>, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::StructTypeInfo>, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// src: PC_PDB_2019 0x142751900
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = aFunctor(it->kKey, it->kValue);
}

template void TargetTable::ForEachImpl<CollectStructsFunctor>(const CollectStructsFunctor& aFunctor) const;
}   // namespace f4m_142751900
