// src/f4staging/f4blk_140f10000_6_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140f16450
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140f16450 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name, parameter and the local)
// src: PDB 1.10.155 (classes, members, layouts and parameter names of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class TESObjectREFR;

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template, the handle comparison with its parameter, the member)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    bool operator==(const BSUntypedPointerHandle& ahHandle) const { return iBits == ahHandle.iBits; }
    bool operator!=(const BSUntypedPointerHandle& ahHandle) const { return iBits != ahHandle.iBits; }

    unsigned int iBits;
};

// src: PDB 1.10.155 (class template, the base)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// src: PDB 1.10.155 (struct, the member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (class, the base, the enumeration and its enumerators, the virtual functions)
class SyncQueueObj : public BSIntrusiveRefCounted
{
public:
    enum SYNC_STATUS
    {
        SYNC_OK = 0,
        SYNC_WAIT = 1,
        SYNC_FAIL = 2
    };

    virtual ~SyncQueueObj();
    virtual SYNC_STATUS QueuedSync() = 0;
};

// src: PDB 1.10.155 (class, the base, the members; the size, 0x20)
class RefrInteraction : public SyncQueueObj
{
public:
    virtual ~RefrInteraction();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > QActorHandle() const { return hActor; }

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;         // 10
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRefr;  // 14
    bool bSynced;                                                           // 18
};

// src: PDB 1.10.155 (struct template, Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, member, the copy constructor with its parameter, the destructor, the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

    T* pPtr;
};

class ScrapHeap;

// src: PDB 1.10.155 (struct, the member at its offset; the size, 0x8)
struct BSTObjectArenaScrapAllocBase
{
    ScrapHeap* pScrapHeap;
};

// src: PDB 1.10.155 (struct, the base)
struct BSTObjectArenaScrapAlloc : private BSTObjectArenaScrapAllocBase
{
};

// src: PDB 1.10.155 (class template, the base, the members, the nested Page, Reserve; the size, 0x40)
template <class T, class TAllocator, unsigned int BufferCount>
class BSTObjectArena : protected TAllocator
{
public:
    struct Page
    {
        char cBuffer[BufferCount * sizeof(T)];
        Page* pNext;
    };

    static const unsigned __int64 BufferSizeC;

    unsigned int Add(const T& arElem)
    {
        T* pElem = static_cast<T*>(Reserve());
        new (pElem) T(arElem);
        return Size - 1;
    }

private:
    void* Reserve();

public:

    Page* pHead;        // 08
    Page** ppTail;      // 10
    Page* pCurr;        // 18
    Page* pAvail;       // 20
    char* pCurrAddPos;  // 28
    char* pCurrHeadPos; // 30
    unsigned int Size;  // 38
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template, the base, the constructor, the dereference and the increment)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

// a .data global with no name in the shared map: the player handle (hPlayer, src: PDB 1.10.155)
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > DAT_145aa4390;

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the closure's member)
class lambda_4ce17ca0045126f182223c5ee4a39615
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> aspPassenger) const
    {
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = aspPassenger->QActorHandle();
        if (hActor != DAT_145aa4390) dependentA.Add(hActor);
        return BSContainer::Continue;
    }

    BSTObjectArena<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTObjectArenaScrapAlloc, 32>& dependentA;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const;

    // BSTArray<BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>::ForEach<<lambda_4ce17ca0045126f182223c5ee4a39615> >
    // (functor) (src: PDB 1.10.155): the one instance this unit defines; it is written under its FUN_ name.
    BSContainer::ForEachResult FUN_140f16450(const lambda_4ce17ca0045126f182223c5ee4a39615& functor);
};

BSContainer::ForEachResult
    BSTArray<BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::FUN_140f16450(
        const lambda_4ce17ca0045126f182223c5ee4a39615& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (auto& aspInteraction : *this)
    {
        eResult = functor(aspInteraction);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace f4m_140f16450
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
