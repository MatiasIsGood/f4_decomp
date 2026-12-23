// src/f4staging/f4blk_140410000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14041c2b0
namespace f4m_14041c2b0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data) {
            if (_InterlockedDecrement(&data->uiRefCount) == 0)
                delete data;
        }
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;   // a BSTSmartPointer in the game; its release is written out in the destructor
};

class TESBoundObject : public TESForm {};
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
};
// Class name from RTTI. Slot 0 name is a guess (an operator() overload next to the one-argument operator());
// slot 1 is pure here and GetBestWeaponFunctor overrides it as ItemQualifies.
class InventoryScoringFunctor {
public:
    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem&, const BGSObjectInstance&);
    virtual bool ItemQualifies(const BGSObjectInstance& arInstance) const = 0;
};

struct lambda_cabe194b51389450c378396b1f0927a0 {
    InventoryScoringFunctor* pScorer;
    const BGSInventoryItem& rItem;

    BSContainer::ForEachResult operator()(TBO_InstanceData* const& apData) const {
        TESForm* pObject = rItem.pObject;
        return (*pScorer)(rItem, BGSObjectInstance(pObject, apData));
    }
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() { return (uiCapacity & 0x80000000u) ? local : pHeap; }
    uint32_t uiCapacity;
    union {
        void* pHeap;
        unsigned char local[N]; // Inline element storage when the high capacity bit is set.
    };
};

template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    BSTArrayIterator(const BSTArrayIterator& arOther) : pItem(arOther.pItem) {}
    BSTArrayIterator& operator=(const BSTArrayIterator& rhs) {
        if (this != &rhs)
            pItem = rhs.pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }

    T* pItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(!this->size ? 0 : static_cast<T*>(this->GetBuffer())); }
    iterator end() { return iterator(this->size ? static_cast<T*>(this->GetBuffer()) + this->size : 0); }

    // src: PC_PDB_2019 0x14041c2b0
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) {
        iterator aIt(0);
        aIt = begin();
        const iterator aEnd = end();
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

template BSContainer::ForEachResult BSTArray<TBO_InstanceData*, BSTSmallArrayHeapAllocator<512> >::ForEach(const lambda_cabe194b51389450c378396b1f0927a0&);
}   // namespace f4m_14041c2b0

// @f4 0x14041c830
namespace f4m_14041c830 {
namespace BSContainer
{
    enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    volatile uint32_t uiWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

private:
    BSReadWriteLock* pLock;
};

class CollectUsedUniqueIDsVisitor;

class BGSInventoryItem
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachExtraList(T& arFunctor) const;

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FUN_14041c830(CollectUsedUniqueIDsVisitor& arFunctor) const;

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;

    class iterator
    {
    public:
        iterator(BGSInventoryItem* apEntry) : entry(apEntry) {}
        BGSInventoryItem& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        BGSInventoryItem* entry;
    };

    iterator begin() const
    {
        return iterator(!uiSize ? nullptr : DataA);
    }

    iterator end() const
    {
        return iterator(!uiSize ? nullptr : DataA + uiSize);
    }};

// src: PC_PDB_2019 0x14041c830 (BGSInventoryList::ForEach<CollectUsedUniqueIDsVisitor>; a member template, so placeholder name)
void BGSInventoryList::FUN_14041c830(CollectUsedUniqueIDsVisitor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (const BGSInventoryItem& item : *this)
        item.ForEachExtraList(arFunctor);
}
}   // namespace f4m_14041c830
