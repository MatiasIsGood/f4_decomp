// src/f4staging/f4blk_140f40000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140f40360
namespace f4m_140f40360 {
// src: PC_PDB_2019 0x140f40360

class BSIntrusiveRefCounted
{
public:
    volatile long iRefCount;
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    BSIntrusiveRefCounted kRef; // +0x08
};

class BSScrapArrayAllocator
{
public:
    void* pAllocator;     // +0x00
    void* data;           // +0x08
    uint32_t capacity;    // +0x10
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& rhs) : pPtr(rhs.pPtr)
    {
        if (rhs.pPtr)
            _InterlockedIncrement(&rhs.pPtr->kRef.iRefCount);
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->kRef.iRefCount) == 0)
            delete p;
    }
    T* pPtr;
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    T1 first;
    T2 second;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class P0, class P1> void ConstructItem(unsigned int uiIndex, P0 aP0, P1 aP1)
    {
        T* pEntry = static_cast<T*>(data) + uiIndex;
        if (pEntry)
            new (pEntry) T(aP0, aP1);
    }
    template <class P0, class P1> unsigned int Add(P0 aP0, P1 aP1)
    {
        BSTArrayAllocatorFunctor<Allocator> kFunctor(this);
        unsigned int uiIndex = AddUninitialized(kFunctor, capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            ConstructItem(uiIndex, aP0, aP1);
        return uiIndex;
    }
};

typedef BSTArray<BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> >, BSScrapArrayAllocator> RequestPairArray;

template unsigned int RequestPairArray::Add<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> >(BSPathingRequest*, BSTSmartPointer<BSPathingRequest>);
}   // namespace f4m_140f40360

// @f4 0x140f40430
namespace f4m_140f40430 {
// src: PC_PDB_2019 0x140f40430

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

// The memory manager singleton, initialised on first use.
inline MemoryManager& GetMemoryManager_140f40430()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

// Intrusive reference count.  src: PC_PDB_2019 (BSIntrusiveRefCounted)
class BSIntrusiveRefCounted {
public:
    unsigned int uiRefCount;
};

// A computed path.  src: PC_PDB_2019 (BSPathingSolution : BSIntrusiveRefCounted)
class BSPathingSolution : public BSIntrusiveRefCounted {
public:
    ~BSPathingSolution();
    static void operator delete(void* apMemory) { GetMemoryManager_140f40430().Deallocate(apMemory, false); }
};

struct BSTSmartPointerIntrusiveRefCount {};

// Intrusive smart pointer.  src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject) {
        if (pObject) _InterlockedIncrement((long*)&pObject->uiRefCount);
    }
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && _InterlockedDecrement((long*)&pTemp->uiRefCount) == 0) delete pTemp;
    }
    T* pObject;
};

// A pair of values.  src: PC_PDB_2019 (BSTTuple<T1, T2>)
template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const T1& arFirst, const T2& arSecond) : first(arFirst), second(arSecond) {}
    T1 first;
    T2 second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (layout)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* QData() { return static_cast<T*>(this->data); }

    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int uiStart, unsigned int uiCount, P0 aP0, P1 aP1) {
        T* pItem = QData() + uiStart;
        for (unsigned int i = 0; i < uiCount; ++i, ++pItem) {
            new (pItem) T(aP0, aP1);
        }
    }
};

// Appends a (solution, reference) pair built in place; returns its index, or -1.  src: PC_PDB_2019 0x140f40430
template <>
template <>
unsigned int BSTArray<BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >, BSScrapArrayAllocator>::Add<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >(BSPathingSolution* aP0, BSTSmartPointer<BSPathingSolution> aP1)
{
    unsigned int uiCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    unsigned int uiIndex = AddUninitialized(functor, uiCapacity, sizeof(BSTTuple<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >));
    if (uiIndex != (unsigned int)-1) {
        ConstructItems<BSPathingSolution*, BSTSmartPointer<BSPathingSolution> >(uiIndex, 1, aP0, aP1);
    }
    return uiIndex;
}
}   // namespace f4m_140f40430

// @f4 0x140f40730
namespace f4m_140f40730 {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (other.pPtr)
            other.pPtr->IncRef();
    }
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    T* pPtr;
};

template <class Key, class Value>
struct BSTTuple {
    BSTTuple(const Key& key, const Value& value) : first(key), second(value) {}
    Key first;
    Value second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0, class P1>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P0 aP0, P1 aP1);
};

typedef BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> > IdleEntry;

typedef BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> IdleResultPtr;
template<> template<>
// src: PC_PDB_2019 0x140f40730
void BSTArray<IdleEntry, BSScrapArrayAllocator>::ConstructItems<IMovementPlayIdleResult*, IdleResultPtr>(
    unsigned aiStartIndex, unsigned aiCount, IMovementPlayIdleResult* aP0, IdleResultPtr aP1) {
    IdleEntry* next = static_cast<IdleEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) IdleEntry(aP0, aP1);
}
}   // namespace f4m_140f40730
