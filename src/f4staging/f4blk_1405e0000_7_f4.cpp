// src/f4staging/f4blk_1405e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1405e7150
namespace f4m_1405e7150 {
class HandleManager;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    // src: reasoned name (a handle of a derived class converts to a handle of its base)
    template <class U>
    BSPointerHandle(const BSPointerHandle<U, Handle>& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; its own members are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks a reference up by its handle; the pointer comes back holding one reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace
{
    struct CheckRefAgainstConditionsFunc;
}

// src: PC_PDB_2019 0x1405f02a0 (`anonymous namespace'::CheckRefAgainstConditionsFunc::operator())
BSContainer::ForEachResult FUN_1405f02a0(const CheckRefAgainstConditionsFunc* apThis, TESObjectREFR* apRef);

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::CheckRefAgainstConditionsFunc, a functor of
    // Shared/TESForms/Character/TESQuest.cpp that tests references against conditions)
    struct CheckRefAgainstConditionsFunc
    {
        // Looks the actor of a handle up as a reference and tests it; a handle that no longer resolves is
        // passed over and the walk goes on.
        BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
        {
            BSContainer::ForEachResult eResult = BSContainer::kContinue;
            BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahActor));
            if (spref)
                eResult = FUN_1405f02a0(this, spref);
            return eResult;
        }
    };
}

// src: PC_PDB_2019 (BSTArrayIterator<T>: the element pointer)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};


// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator ElementsBegin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator ElementsEnd()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    // Hands every element to the functor in order and stops early when the functor asks to.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        // Q14: the answer is declared before the two iterators; declared after them, it is set to kContinue
        // again in front of every array instead of keeping the value the outer loop has just tested.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = ElementsBegin();
        iterator itEnd = ElementsEnd();
        for (; it != itEnd; ++it)
        {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const iterator& itCurrent = it;
            eResult = functor(*itCurrent);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (ProcessLists; 0x218 bytes, only the members up to the ones used here)
class ProcessLists
{
public:
    template <class Visitor>
    BSContainer::ForEachResult ForAllActors(const Visitor& aVisitor) const;

    void* pEventSinkVtbl;                                                       // 00  BSTEventSink<PositionPlayerEvent>
    uint64_t uiSingletonPad;                                                    // 08  BSTSingletonSDM base
    void* MovementSyncSema;                                                     // 10
    float fCrimeUpdateTimer;                                                    // 18
    float fRemoveExcessDeadTimer;                                               // 1c
    int iNumberHighActors;                                                      // 20
    int iNumberFullyEnabledHighActors;                                          // 24
    int iCrimeNumber;                                                           // 28
    BSPointerHandle<Actor> hStatdetect;                                         // 2c
    bool bRunDetection;                                                         // 30
    bool bShowDetectionStats;                                                   // 31
    bool bProcessHigh;                                                          // 32
    bool bProcessLow;                                                           // 33
    bool bProcessMHigh;                                                         // 34
    bool bProcessMLow;                                                          // 35
    bool bProcessSche;                                                          // 36
    bool bShowSubtitle;                                                         // 37
    bool bUpdatingLowList;                                                      // 38
    float fSecondsPassedNoProcess;                                              // 3c
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> HighActorHandleArray;        // 40
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> LowActorHandleArray;         // 58
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleHighActorHandleArray;  // 70
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> MiddleLowActorHandleArray;   // 88
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>* AllProcessArrays[4];        // a0  the four arrays above
};

// src: PC_PDB_2019 0x1405e7150
// Hands every actor of the four process lists to the visitor, until the visitor asks to stop.
template <>
BSContainer::ForEachResult ProcessLists::ForAllActors<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& aVisitor) const
{
    // Q14: the count is tested before the visitor's answer; with the answer tested first, or with a plain loop over
    // the four lists that returns early, the loop is laid out differently.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < 4 && eResult == BSContainer::kContinue; ++i)
        eResult = AllProcessArrays[i]->ForEach(aVisitor);
    return eResult;
}
}   // namespace f4m_1405e7150
