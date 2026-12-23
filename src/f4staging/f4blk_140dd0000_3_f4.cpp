// src/f4staging/f4blk_140dd0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140dd3630
namespace f4m_140dd3630 {
struct RefrInteraction
{
    virtual ~RefrInteraction();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void Func28();
    long refs;
};

struct SmartPtr
{
    RefrInteraction* p;

    SmartPtr(const SmartPtr& other) : p(other.p)
    {
        if (p)
            _InterlockedIncrement(&p->refs);
    }

    ~SmartPtr()
    {
        if ((_InterlockedDecrement(&p->refs)) == 0)
            delete p;
    }

    RefrInteraction* operator->() const
    {
        return p;
    }
};

struct Lambda
{
    void operator()(SmartPtr refr) const
    {
        refr->Func28();
    }
};

struct IteratorState
{
    SmartPtr* volatile current;
};

class RefrInteractionArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t FUN_140dd3630(const Lambda& functor) const;
};

uint32_t RefrInteractionArray::FUN_140dd3630(const Lambda& functor) const
{
    uint32_t count = size;
    SmartPtr* first = 0;
    if (count != 0)
        first = (SmartPtr*)data;

    IteratorState S592;
    S592.current = first;

    SmartPtr* last = 0;
    if (count != 0)
        last = (SmartPtr*)data + count;

    if (first != last)
    {
        do
        {
            functor(*first);
            first = (SmartPtr*)((uint8_t*)S592.current + 8);
            S592.current = first;
        } while (first != last);
    }

    return 1;
}
}   // namespace f4m_140dd3630

// @f4 0x140dd3b50
namespace f4m_140dd3b50 {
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

class UnequipObjectFunctor;

struct UnequipEachFunctor
{
    UnequipObjectFunctor& unequipFunctor;
};

class BGSInventoryItem
{
public:
    template <class T>
    void Unequip(T& arFunctor);

    void* pObject;
    void* pStackData;
};

class BGSInventoryList
{
public:
    void FUN_140dd3b50(const UnequipEachFunctor& arFunctor) const;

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
    }

    uint64_t eventSourceBase[11];
    BGSInventoryItem* DataA;
    uint32_t uiCapacity;
    uint32_t unknown64;
    uint32_t uiSize;
    uint32_t unknown6C;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140dd3b50 (BGSInventoryList::ForEach<lambda>; placeholder name)
void BGSInventoryList::FUN_140dd3b50(const UnequipEachFunctor& arFunctor) const
{
    BSAutoReadLock lock(RWLock);
    for (BGSInventoryItem& item : *this)
        item.Unequip(arFunctor.unequipFunctor);
}
}   // namespace f4m_140dd3b50
