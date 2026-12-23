// src/f4staging/f4blk_140dd0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140dd0400
namespace f4m_140dd0400 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void IncRefHandle() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct TESForm
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer() throw() : m_pObject(0) {}
    NiPointer(T* p) throw() : m_pObject(p) { if (p) p->IncRefHandle(); }
    NiPointer(const NiPointer& o) throw() { T* p = o.m_pObject; if (p) p->IncRefHandle(); m_pObject = p; }
    ~NiPointer() throw() { if (m_pObject) m_pObject->DecRefHandle(); }
    operator T*() const throw() { return m_pObject; }
    T* m_pObject;
};

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {};

template <class I>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& o) throw() : NiPointer<TESObjectREFR>(o) {}
    ~BSPointerHandleSmartPointer() throw() {}
};

template <class T, class Allocator>
class BSTArray : public Allocator
{
public:
    template <class U>
    uint32_t Add_140dd0400(U item);

    BSTArrayBase base;          // 0x18
};

// src: PC_PDB_2019 0x140dd0400
template <class T, class Allocator>
template <class U>
uint32_t BSTArray<T, Allocator>::Add_140dd0400(U item)
{
    uint32_t capacity = this->capacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xffffffff)
    {
        NiPointer<TESObjectREFR> tmp(item);
        new (static_cast<T*>(this->data) + index) T(tmp);
    }
    return index;
}

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > RefSmartPtr;
template uint32_t BSTArray<TESObjectREFR*, BSScrapArrayAllocator>::Add_140dd0400<RefSmartPtr>(RefSmartPtr);
}   // namespace f4m_140dd0400

// @f4 0x140dd0640
namespace f4m_140dd0640 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The heap or local block of a BSTSmallArray: the top bit of the first word says the local buffer is in use.
// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocal) : pHeap; }

    unsigned int uiAllocSize : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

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

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QData() { return static_cast<T*>(this->QBuffer()); }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QData() + size); }

    // Removes elements and closes the gap (the order is kept).
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (QData())
                size = 0;
        }
        else
        {
            const uint32_t uiTail = size - auiIndex - auiCount;
            MoveItems(QData(), auiIndex, auiIndex + auiCount, uiTail, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes elements by moving the last ones into their place (the order is not kept).
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMove = uiTail < auiCount ? uiTail : auiCount;
        const uint32_t uiFrom = size - uiMove;
        MoveItems(QData(), auiIndex, uiFrom, uiMove, sizeof(T));
        size -= auiCount;
    }

    // The iterator forms: remove the element and return an iterator to the element now in its place.
    BSTArrayIterator<T> RemoveAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        Remove(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }
    BSTArrayIterator<T> RemoveFastAt(const BSTArrayIterator<T>& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - QData());
        RemoveFast(uiIndex, 1);
        return BSTArrayIterator<T>(size == 0 ? 0 : QData() + uiIndex);
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

extern float DAT_145b5b6d0;   // the time step of this update (name assumed)

class TESIdleForm;

// An idle that may not replay until its delay runs out (field names assumed).
// src: PC_PDB_2019 (IDLE_REPLAY_DELAY, 16 bytes)
struct IDLE_REPLAY_DELAY
{
    TESIdleForm* pIdle;
    float fDelay;
};

// The lambda in Actor.cpp that counts the idle replay delays down and drops the ones that ran out.
class lambda_3a187f85786f259f601429cac6e2f37b
{
public:
    BSContainer::ForEachResult operator()(IDLE_REPLAY_DELAY& arEntry, bool& rbRemove) const
    {
        arEntry.fDelay -= DAT_145b5b6d0;
        if (!(arEntry.fDelay > 0.0f))
            rbRemove = true;
        return BSContainer::Continue;
    }
};

// Removes the elements the functor marks, until the functor stops.
// src: PC_PDB_2019 0x140dd0640
template <class T, class Allocator>
template <class F>
void BSTArray<T, Allocator>::ConditionalRemove(const F& aFunctor, bool abRemoveFast)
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

template void BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16> >::ConditionalRemove<
    lambda_3a187f85786f259f601429cac6e2f37b>(const lambda_3a187f85786f259f601429cac6e2f37b& aFunctor, bool abRemoveFast);
}   // namespace f4m_140dd0640
