// src/f4staging/f4blk_1409c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x1409c7020
namespace f4m_1409c7020 {
// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b107a0(Handle* handle, uint32_t id, int flags);

// The handle for the id.
uint32_t FUN_1409c7020(const uint32_t* id, int flags)
{
    Handle handle;
    FUN_141b107a0(&handle, *id, flags);
    return handle.value;
}
}   // namespace f4m_1409c7020

// @f4 0x1409c7040
namespace f4m_1409c7040 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1409c7040(int* apThis, int aiValue, void* apUnused)
{
	int iResult;
	FUN_141b107a0(&iResult, *apThis, aiValue);
	return iResult;
}
}   // namespace f4m_1409c7040

// @f4 0x1409c7060
namespace f4m_1409c7060 {
class BGSKeyword;

// src: PC_PDB_2019
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

// src: RTTI. The method distinguishes passenger interactions.
class RefrInteraction {
public:
    enum INTERACT_METHOD {
        kPassenger = 1
    };

    virtual ~RefrInteraction();
    virtual void BeginInteractionFinalizeImpl();
    virtual void EndInteractionFinalizeImpl();
    virtual INTERACT_METHOD GetInteractionMethod() const throw(); // Q14: The method query has no exception cleanup.

    long refCount;
    uint32_t actorHandle;
    uint32_t targetHandle;
    uint64_t interactionState;
    const BGSKeyword* seatKeyword;
};

// src: PC_PDB_2019. The intrusive policy owns a reference to each non-null object.
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) throw() : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(&object->refCount);
        }
    }

    ~BSTSmartPointer() throw()
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: Reasoned name for the captured seat search state.
struct SeatSearch {
    const BGSKeyword*& availableSeat;
};

// src: Reasoned name for the seat-availability predicate.
struct FindOccupiedSeat {
    SeatSearch& search;

    BSContainer::ForEachResult operator()(
        BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> interaction) const throw()
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (interaction.get() &&
            interaction.get()->GetInteractionMethod() == RefrInteraction::kPassenger) {
            SeatSearch& seatSearch = search;
            if (interaction.get()->seatKeyword == seatSearch.availableSeat) {
                seatSearch.availableSeat = nullptr;
            }
            result = seatSearch.availableSeat ? BSContainer::kContinue : BSContainer::kStop;
        }
        return result;
    }
};

// src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class Iterator {
    public:
        explicit Iterator(T* item) : item(item) {}
        T& operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

    private:
        T* item;
    };

    Iterator begin()
    {
        T* first = nullptr;
        if (this->size) {
            first = static_cast<T*>(this->data);
        }
        return Iterator(first);
    }

    Iterator end()
    {
        T* last;
        if (!this->size) {
            last = nullptr;
        } else {
            last = static_cast<T*>(this->data) + this->size;
        }
        return Iterator(last);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

typedef BSTSmartPointer<RefrInteraction, BSTSmartPointerIntrusiveRefCount> InteractionPointer;
typedef BSTArray<InteractionPointer, BSTArrayHeapAllocator> InteractionArray;

// src: PC_PDB_2019 0x1409c7060
template <>
template <>
BSContainer::ForEachResult InteractionArray::ForEach(const FindOccupiedSeat& functor)
{
    auto&& current = begin(); // Q14: Traverse with the iterator returned by begin().
    const Iterator finish = end();

    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; current != finish; ++current) {
        result = functor(*current);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_1409c7060

// @f4 0x1409c7150
namespace f4m_1409c7150 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_1409c7060(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_1409c7150(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_1409c7060(owner->part, argument);
}
}   // namespace f4m_1409c7150

// @f4 0x1409c71c0
namespace f4m_1409c71c0 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

class TBO_InstanceData;

// src: PC_PDB_2019 (TESForm: the form type at 0x1a)
class TESForm
{
public:
    static TESForm* GetFormByEditorID(const BSFixedString& arEditorID);

    char cTESForm[0x1a];
    unsigned char cFormType;
};

enum
{
    FORM_TYPE_KEYWORD = 4,   // 'KYWD'
};

class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019 (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData = 0) const;   // slot 1 (+0x8)
};

// The object whose keywords the lambda checks (its keyword form base at 0x50).  src: offsets this function reads
struct KeywordObject
{
    char cData[0x50];
    IKeywordFormBase kKeywords;
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, 8 bytes)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSConnectPoint::Parent: its parent name at 0x10)
namespace BSConnectPoint
{
    class Parent
    {
    public:
        char cData[0x10];
        BSFixedString strParentName;
    };
}

// The lambda in PassengerInteraction.cpp that finds the first connect point named after a keyword the object has.
class lambda_6e953b5790a9acb8a8e0d6d11270f64e
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSConnectPoint::Parent>& aspParent) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        TESForm* pForm = TESForm::GetFormByEditorID(aspParent->strParentName);
        if (pForm && pForm->cFormType == FORM_TYPE_KEYWORD)
        {
            BGSKeyword* pKeyword = static_cast<BGSKeyword*>(pForm);
            if (pObject->kKeywords.HasKeyword(pKeyword))
            {
                rpKeyword = pKeyword;
                eResult = BSContainer::Stop;
            }
        }
        return eResult;
    }

    KeywordObject* pObject;
    BGSKeyword*& rpKeyword;
};

// Visits the elements until the functor stops.
// src: PC_PDB_2019 0x1409c71c0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::Continue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<BSConnectPoint::Parent> >::ForEach<lambda_6e953b5790a9acb8a8e0d6d11270f64e>(
    const lambda_6e953b5790a9acb8a8e0d6d11270f64e& functor) const;
}   // namespace f4m_1409c71c0

// @f4 0x1409c72a0
namespace f4m_1409c72a0 {
class HandleManager;
class TESObjectCELL;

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

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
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
    // src: modding-community layout (the parent cell, then a 30-byte block: a 16-byte rotation, a 16-byte position
    // and the base object)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
    float unkdc;                            // dc
    TESForm* pObjectReference;              // e0
    uint64_t unke8;                         // e8  the last 8 bytes of the block
    // src: PC_PDB_2019 (TESObjectREFR: the members from f0 on; the three pointers stand for LOADED_REF_DATA*,
    // BGSInventoryList* and BSTSmartPointer<ExtraDataList>)
    void* pLoadedData;                      // f0
    void* pInventoryList;                   // f8
    void* spExtraList;                      // 100
    uint16_t usRefScale;                    // 108
    uint8_t eModelState;                    // 10a
    bool bPredestroyed;                     // 10b
};

// src: RTTI (MagicTarget, the base sub-object of Actor at 110)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk08;             // 08
    uint64_t unk10;             // 10
};

// src: RTTI (ActorState, the base sub-object of Actor at 128; its IMovementState base is folded in)
class ActorState
{
public:
    virtual ~ActorState();      // 00

    uint32_t uiFlags08;         // 08
    uint32_t uiFlags0C;         // 0c
};

// src: PC_PDB_2019 (Actor: its base sub-objects; none of its own members is used here)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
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

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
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

// src: PC_PDB_2019 (RefrInteraction, held by BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>)
// src: reasoned name (the members: the reference count, then the actor handle at 10 that this callback looks up)
class RefrInteraction
{
public:
    virtual ~RefrInteraction();             // 00

    // src: reasoned name (the handle of the actor taking part in the interaction)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    uint32_t uiRefCount;                    // 08
    uint32_t unk0C;                         // 0c
    BSPointerHandle<Actor> hActor;          // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount, the reference policy of BSTSmartPointer)
class BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<RefrInteraction,BSTSmartPointerIntrusiveRefCount>: the pointer only)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return m_pObject; }

    T* m_pObject;               // 00
};

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/PassengerInteraction.cpp: one flag captured by reference)
struct lambda_dbc67aaad4fa36487a8649231cc60bc6
{
    bool& bFound;

    // Notes whether the actor of an interaction has flag 0x40000 of its actor state set.
    BSContainer::ForEachResult operator()(const BSTSmartPointer<RefrInteraction>& arspInteraction) const
    {
        // Look up the actor of this interaction; the reference is dropped at the end.
        // Q14: the interaction pointer is fetched into a local first; reading the handle straight through the
        // smart pointer reads it before the pointer is zeroed instead of after.
        RefrInteraction* pInteraction = arspInteraction.operator->();
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(pInteraction->GetActorHandle()));
        // Once one actor has the flag, it stays set.
        if (spactor)
            bFound = bFound || (spactor->uiFlags0C & 0x40000) != 0;
        // Go on with the next interaction.
        return BSContainer::kContinue;
    }
};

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
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// Hands every element to the functor in order and stops early when the functor asks to.
// src: PC_PDB_2019 0x1409c72a0
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::ForEach<lambda_dbc67aaad4fa36487a8649231cc60bc6>(
    const lambda_dbc67aaad4fa36487a8649231cc60bc6& functor)
{
    iterator it = begin();
    iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
        // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
        const iterator& itCurrent = it;
        if (functor(*itCurrent) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1409c72a0

// @f4 0x1409c7370
namespace f4m_1409c7370 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_1409c72a0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c72a0 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_1409c7370(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_1409c72a0(owner->part, argument);
}
}   // namespace f4m_1409c7370

// @f4 0x1409c73e0
namespace f4m_1409c73e0 {
// src: PC_PDB_2019 0x1409c73e0
// BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::ForEach<lambda> (Game/AI/PassengerInteraction.cpp):
// walks the reference interactions; a passenger interaction whose target is the searched reference clears the caller's
// "keep looking" flag, which stops the walk. The lambda's own name cannot be spelled in source, so the instance is
// written as a plain member under its placeholder name.

class TESObjectREFR;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (RefrInteraction, reduced: intrusive count at +0x08, target at +0x20)
class RefrInteraction
{
public:
    enum Type
    {
        kPassenger = 1
    };

    virtual ~RefrInteraction();
    virtual void Unk01();
    virtual void Unk02();
    virtual Type GetType() const;      // 18

    volatile long uiRefCount;          // 08
    char unk0C[0x20 - 0x0C];
    TESObjectREFR* pTarget;            // 20
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            if (_InterlockedDecrement(&pObject->uiRefCount) == 0)
                delete pObject;
        }
    }

    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

// The search state the lambda works on (captured through the enclosing functor).
struct PassengerSearch
{
    TESObjectREFR* const& rpTarget;
    bool& rbKeepLooking;
};

// The lambda: captures the search by pointer.
struct PassengerInteractionFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BSTSmartPointer<RefrInteraction> spInteraction) const
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (spInteraction) {
            if (spInteraction->GetType() == RefrInteraction::kPassenger) {
                PassengerSearch& rSearch = *pSearch;
                if (spInteraction->pTarget == rSearch.rpTarget)
                    rSearch.rbKeepLooking = false;
                result = rSearch.rbKeepLooking ? BSContainer::kContinue : BSContainer::kStop;
            }
        }
        return result;
    }

    PassengerSearch* pSearch;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        iterator(const iterator& arOther) : pItem(arOther.pItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }

        T* pItem;
    };

    iterator begin() const { return iterator(!this->size ? 0 : (T*)this->data); }
    iterator end() const { return iterator(!this->size ? 0 : (T*)this->data + this->size); }

    template <class F>
    __forceinline BSContainer::ForEachResult ForEachIn(iterator aIt, const F& functor) const
    {
        T* aEnd = end().pItem;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (; aIt.pItem != aEnd; ++aIt) {
            result = functor(*aIt);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }

    BSContainer::ForEachResult FUN_1409c73e0(const PassengerInteractionFunctor& functor) const throw()
    {
        return ForEachIn(begin(), functor);
    }
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<RefrInteraction>, BSTArrayHeapAllocator>::FUN_1409c73e0(const PassengerInteractionFunctor&) const throw();
}   // namespace f4m_1409c73e0

// @f4 0x1409c74d0
namespace f4m_1409c74d0 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_1409c73e0(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c73e0 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_1409c74d0(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_1409c73e0(owner->part, argument);
}
}   // namespace f4m_1409c74d0

// @f4 0x1409c76b0
namespace f4m_1409c76b0 {
struct VisitContext;
struct ExtraEntry;

struct ReadLock
{
    uint32_t ownerThread;
    uint32_t state;
};

struct ExtraEntryArray
{
    ExtraEntry** entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;
};

struct ExtraDataList
{
    void* firstEntry;
    void* lastEntry;
    const uint8_t* presenceBits;
};

struct ExtraData
{
    void* vtable;
    ExtraDataList records;

    ReadLock lock;
};

struct ExtraArrayRecord
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;

    ExtraEntryArray entries;
};

struct Reference
{
    ExtraData* GetExtraData()
    {
        const size_t extraDataOffset = 0x100;
        return *reinterpret_cast<ExtraData**>(reinterpret_cast<char*>(this) + extraDataOffset);
    }
};

struct SpinLock
{
    long ownerThread;
    long lockCount;

    void Unlock()
    {
        long count = lockCount;
        long remaining = count - 1;
        if (remaining == 0)
        {
            ownerThread = remaining;
            _mm_mfence();
            _InterlockedCompareExchange(&lockCount, remaining, count);
        }
        else
        {
            _InterlockedDecrement(&lockCount);
        }
    }
};

struct ExtraArrayVisitor
{
    VisitContext* context;
};

extern SpinLock DAT_1458d0658;

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);
struct ReadAccess
{
    ReadLock* lock;

    void Enter(ReadLock* source)
    {
        lock = source;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

ExtraArrayRecord* FUN_140080680(ExtraDataList* records, uint8_t type);
void FUN_1400244d0(SpinLock* lock, uint32_t delay);
void FUN_1409c73e0(ExtraEntryArray* entries, const ExtraArrayVisitor& visitor);

void FUN_1409c76b0(Reference* reference, VisitContext* context)
{
    ExtraData* extra = reference->GetExtraData();
    ReadAccess access;
    access.Enter(&extra->lock);
    ExtraArrayRecord* record = FUN_140080680(&extra->records, 0xa9);
    access.Leave();

    if (record)
    {
        ExtraArrayVisitor visitor = {context};
        FUN_1400244d0(&DAT_1458d0658, 0);
        FUN_1409c73e0(&record->entries, visitor);
        DAT_1458d0658.Unlock();
    }
}
}   // namespace f4m_1409c76b0

// @f4 0x1409c7810
namespace f4m_1409c7810 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_1409c7810(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 0x8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
            *reinterpret_cast<void**>(base + 0xd8) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 0x4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 0x4);
    *reinterpret_cast<uint32_t*>(base + 0x8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_1409c7810

// @f4 0x1409c78a0
namespace f4m_1409c78a0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_1409c8210(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_1409c78a0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1409c8210(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1409c78a0

// @f4 0x1409c7a10
namespace f4m_1409c7a10 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" bool FUN_1409c78a0(void* self, void* a, uint32_t b, void* c, void* d, void* e);
extern "C" void FUN_1409c8460(void* self);

extern "C" void FUN_1409c7a10(void* self, uint32_t* a, void* b, void* c)
{
    uint32_t local;
    FUN_141b107a0(&local, *a, 0);
    uint32_t r14d = local;
    void* rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
    if (!FUN_1409c78a0(self, rdx, r14d, a, b, c)) {
        do {
            FUN_1409c8460(self);
            rdx = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0xd8);
        } while (!FUN_1409c78a0(self, rdx, r14d, a, b, c));
    }
}
}   // namespace f4m_1409c7a10

// @f4 0x1409c7ab0
namespace f4m_1409c7ab0 {
// FUN_1409c7ab0: walks a scene graph depth first. Each node is handed to FUN_1409c6870 with the visitor; its result 0
// goes on, 1 stops the whole walk and 2 skips the node's children. Objects that are not nodes are passed over.
// NiObject's slots follow CommonLibF4 NiObject.h (overloads declared in reverse); NiNode and its child array are
// private stand-ins with CommonLibF4's field names (NiNode.h, NiTArray.h); the visitor is opaque.

class NiRTTI;
class NiNode;

class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
};

class NiAVObject : public NiObject
{
};

struct NiTObjectArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t FUN_1409c6870(Visitor* visitor, NiNode* node);

uint32_t FUN_1409c7ab0(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = FUN_1409c6870(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = FUN_1409c7ab0(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1409c7ab0

// @f4 0x1409c7b70
namespace f4m_1409c7b70 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_142d10d68[];
extern const void* const DAT_142d10d88[];

struct FixedString1409c7b70 {
    const char* data;
};

struct FactoryManager1409c7b70 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager1409c7b70* FUN_1409c8300();
// Register a creator under a name.
void FUN_1409c8690(void* factories, const FixedString1409c7b70& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1409c7b70 {
    const void* const* vftable;

    AutoRegisterCreator1409c7b70* FUN_1409c7b70(const FixedString1409c7b70& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1409c7b70* AutoRegisterCreator1409c7b70::FUN_1409c7b70(const FixedString1409c7b70& name)
{
    vftable = DAT_142d10d68;
    void* self = this;
    FUN_1409c8690(FUN_1409c8300()->factories, name, self);
    vftable = DAT_142d10d88;
    return this;
}
}   // namespace f4m_1409c7b70

// @f4 0x1409c7bc0
namespace f4m_1409c7bc0 {
// vftable (src: RTTI): the AutoRegisterFactory.
extern const void* const DAT_142d10d68[];

struct Key1409c7bc0 {
    const void* data;
};

struct FactoryManager1409c7bc0 {
    void* vftable;       // 00
    char factories[1];   // 08 (map key -> creator)
};
// The factory manager singleton.
FactoryManager1409c7bc0* FUN_1409c8300();
// Register a creator under a key.
void FUN_1409c8690(void* factories, const Key1409c7bc0& key, void* const& creator);

// Stand-in for the AutoRegisterFactory.
struct AutoRegisterFactory1409c7bc0 {
    const void* const* vftable;

    AutoRegisterFactory1409c7bc0* FUN_1409c7bc0(const Key1409c7bc0& key);
};

// src: RTTI - AutoRegisterFactory constructor: register this factory under `key`.
AutoRegisterFactory1409c7bc0* AutoRegisterFactory1409c7bc0::FUN_1409c7bc0(const Key1409c7bc0& key)
{
    vftable = DAT_142d10d68;
    void* self = this;
    FUN_1409c8690(FUN_1409c8300()->factories, key, self);
    return this;
}
}   // namespace f4m_1409c7bc0

// @f4 0x1409c7df0
namespace f4m_1409c7df0 {
// One 0x18-byte record of the owner's table.
struct Record {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

// Owner layout as used here.
struct Owner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint8_t unk_10[0xc8];
    Record* records;
};

extern void FUN_1409c82f0(Record* record, uint64_t* payload);

// Releases each record that holds a pointer, then empties the table.
void FUN_1409c7df0(Owner* owner) {
    Record* records = owner->records;
    if (records != 0) {
        uint32_t remaining = owner->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (records->field_10 != 0) {
                    FUN_1409c82f0(records, &records->field_08);
                    records->field_10 = 0;
                }
                ++records;
            } while (remaining != 0);
        }
        owner->count = 0;
        owner->field_08 = 0;
        owner->records = 0;
    } else {
        owner->count = 0;
        owner->field_08 = 0;
    }
    owner->field_0c = 0;
}
}   // namespace f4m_1409c7df0

// @f4 0x1409c7f30
namespace f4m_1409c7f30 {
class RefrInteraction;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Destroys the creator and releases its storage when requested.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* FUN_1409c7f30(uint8_t deleteFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deleteFlags & 1)
        {
            ReleaseMemory(this);
        }
        return this;
    }
};

template class IBSTCreator<RefrInteraction>;
}   // namespace f4m_1409c7f30

// @f4 0x1409c7f80
namespace f4m_1409c7f80 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

class RefrInteraction;

// src: RTTI (IBSTCreator<RefrInteraction>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* FUN_1409c7f80(unsigned int flags);
};

template <>
void* IBSTCreator<RefrInteraction>::FUN_1409c7f80(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1409c7f80

// @f4 0x1409c7fd0
namespace f4m_1409c7fd0 {
class RefrInteraction;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PassengerInteraction, RefrInteraction>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<RefrInteraction>* BSTDerivedCreator_PassengerInteraction_ScalarDeletingDestructor(IBSTCreator<RefrInteraction>* creator, uint32_t flags)
{
    creator->IBSTCreator<RefrInteraction>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409c7fd0
