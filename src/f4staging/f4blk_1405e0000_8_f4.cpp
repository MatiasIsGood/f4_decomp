// src/f4staging/f4blk_1405e0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1405e8590
namespace f4m_1405e8590 {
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

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// Hands every element to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8590
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach<CheckRefAgainstConditionsFunc>(
    const CheckRefAgainstConditionsFunc& functor)
{
    iterator it = ElementsBegin();
    iterator itEnd = ElementsEnd();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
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
}   // namespace f4m_1405e8590

// @f4 0x1405e8d10
namespace f4m_1405e8d10 {
class HandleManager;
class BGSKeyword;
class BGSBaseAlias;
class BGSQuestInstanceText;
class TESFile;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: a written-out copy constructor; with the implicit one the copy handed to RemoveReference is made in a
    // register instead of in memory and the body changes.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();         // 00

    void* sourceFiles;          // 08
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

class TESObjectREFR;

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL
{
public:
    // src: PC_PDB_2019 0x1403b6850
    void RemoveReference(BSPointerHandle<TESObjectREFR> ahRef);
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: reasoned name (form flag bit 14: the reference is persistent)
    bool IsPersistentRef() const { return ((formFlags >> 14) & 1) != 0; }

    // src: PC_PDB_2019 0x140481020
    void SetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell)
    TESObjectCELL* parentCell;              // b8
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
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
    // src: PC_PDB_2019 0x1405f3550
    static void Destroy(BSPointerHandle<T>& handle);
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
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<4>)
// src: modding-community layout (the capacity with the local-buffer flag in its top bit, then the buffer)
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    // src: reasoned name (the elements: the local buffer, or the heap block)
    void* GetBuffer() const { return (capacity & 0x80000000) ? const_cast<char*>(local) : heap; }

    uint32_t capacity;          // 00
    union
    {
        void* heap;
        char local[N];
    };                          // 08
};

// src: reasoned name (the elements of a heap-allocated array)
inline void* GetElements(const BSTArrayHeapAllocator& arAllocator) { return arAllocator.data; }

// src: reasoned name (the elements of a small array)
template <uint32_t N>
inline void* GetElements(const BSTSmallArrayHeapAllocator<N>& arAllocator) { return arAllocator.GetBuffer(); }

// src: PC_PDB_2019 (BSTArray<T,Allocator>: the allocator at 0, BSTArrayBase with the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(GetElements(*this))[index]; }
};

// src: PC_PDB_2019 (BSTSmallArray<T,N>)
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: PC_PDB_2019 (BSTTuple<TESFile *,unsigned int>)
template <class T1, class T2>
struct BSTTuple;

// src: PC_PDB_2019 (BSTHashMap<unsigned int,BGSLocation *,BSTDefaultScatterTable>; 0x30 bytes)
// src: modding-community layout (the scatter table members)
class BSTHashMapLocations
{
public:
    uint64_t unk00;             // 00
    uint32_t unk08;             // 08
    uint32_t uiCapacity;        // 0c
    uint32_t uiFree;            // 10
    uint32_t uiLastFree;        // 14
    void* pSentinel;            // 18
    uint64_t unk20;             // 20
    void* pEntries;             // 28
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (the lambda of Shared/TESForms/Character/TESQuest.cpp handed to ForEachAliasedRef)
struct lambda_70f841fb9da9444230baebd0b11ce1ca
{
    // Removes a persistent aliased reference from its cell, clears its linked reference and frees its handle.
    BSContainer::ForEachResult operator()(const BGSBaseAlias* apAlias, BSPointerHandle<TESObjectREFR> ahRef) const
    {
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        if (spref && spref->IsPersistentRef())
        {
            TESObjectCELL* pCell = spref->parentCell;
            if (pCell)
                pCell->RemoveReference(ahRef);
            spref->SetLinkedRef(0, 0);
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::Destroy(ahRef);
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (TESQuest; 0x2f0 bytes: BGSStoryManagerTreeForm at 00, TESFullName at 28, then the members)
class TESQuest : public TESForm
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    // src: modding-community layout (BGSStoryManagerTreeForm's last visitor, then TESFullName's members)
    uint32_t uiLastVisitorID;                                                       // 20
    void* fullNameVtable;                                                           // 28
    const char* pFullName;                                                          // 30
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;           // 38
    uint32_t uiCurrentInstanceID;                                                   // 50
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;      // 58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                       // 70
    BSTHashMapLocations pAliasedLocMap;                                             // 88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;  // b8
};

// Hands every aliased reference handle, with its alias, to the functor, and stops early when the functor asks to.
// src: PC_PDB_2019 0x1405e8d10
template <>
void TESQuest::ForEachAliasedRef<lambda_70f841fb9da9444230baebd0b11ce1ca>(
    const lambda_70f841fb9da9444230baebd0b11ce1ca& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        const BSTSmallArray<BSPointerHandle<TESObjectREFR>, 1>& handles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < handles.size && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(pAliasesA[i], handles[j]);
    }
}
}   // namespace f4m_1405e8d10
