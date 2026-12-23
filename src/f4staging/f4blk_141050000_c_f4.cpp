// src/f4staging/f4blk_141050000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x14105c8b0
namespace f4m_14105c8b0 {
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

// src: PC_PDB_2019 (NiPointer<Actor>)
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
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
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

// src: PC_PDB_2019 (<lambda_046db60ea36cc45748cbc251cb19c566>, a lambda of Game/AI/Combat/CombatMagicCaster.cpp
// that is called for every actor)
struct lambda_046db60ea36cc45748cbc251cb19c566
{
};

// src: PC_PDB_2019 0x14105a800 (<lambda_046db60ea36cc45748cbc251cb19c566>::operator())
BSContainer::ForEachResult FUN_14105a800(const lambda_046db60ea36cc45748cbc251cb19c566* apThis, Actor* apActor);

// src: PC_PDB_2019 (<lambda_ac43a5024e63dc020ebdd3c33b873008>: looks each handle up and hands the actor on to the
// lambda it captured by reference)
struct lambda_ac43a5024e63dc020ebdd3c33b873008
{
    const lambda_046db60ea36cc45748cbc251cb19c566& rfunctor;

    BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const
    {
        BSScopedHandleRef<Actor> spref(LookupActorByHandle(ahActor));
        if (spref)
            return FUN_14105a800(&rfunctor, spref);
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements in order)
    struct const_iterator
    {
        const_iterator(const T* apElement) : pElement(apElement) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const_iterator& operator++() { ++pElement; return *this; }
        const T& operator*() const { return *pElement; }

        const T* pElement;
    };

    // src: reasoned name (the first element, or null when the array is empty)
    // Q14: written as a null pointer that is set when the array has elements; the conditional expression
    // (size ? data : 0) compiles to longer code.
    const T* GetData() const
    {
        const T* pData = 0;
        if (size)
            pData = static_cast<const T*>(data);
        return pData;
    }

    const_iterator cbegin() const { return const_iterator(GetData()); }
    // Q14: the empty case comes first and the buffer is read directly; with (size ? data + size : 0) the code is
    // longer, and with GetData() + size the count and the array pointer swap registers.
    const_iterator cend() const { return const_iterator(!size ? 0 : static_cast<const T*>(data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x14105c8b0
template <class T>
template <class F>
BSContainer::ForEachResult BSTArray<T>::ForEach(const F& functor) const
{
    // Call the functor for every element until it asks to stop; the answer of the last call is returned.
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = cbegin();
    const_iterator itEnd = cend();
    for (; it != itEnd; ++it) {
        // Q14: the answer for one element is kept in a local of its own and tested there; assigning it to eResult
        // and testing eResult duplicates the test of the answer behind the release of the actor.
        BSContainer::ForEachResult eItemResult = functor(*it);
        eResult = eItemResult;
        if (eItemResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<Actor> >::ForEach<lambda_ac43a5024e63dc020ebdd3c33b873008>(
    const lambda_ac43a5024e63dc020ebdd3c33b873008& functor) const;
}   // namespace f4m_14105c8b0

// @f4 0x14105ca10
namespace f4m_14105ca10 {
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

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; none of its own members is used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base; none of its own members is used here)
class Actor : public TESObjectREFR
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
    // src: PC_PDB_2019 0x140023740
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

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(BSPointerHandle<Actor> handle)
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

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/CombatMagicCaster.cpp that takes each live actor)
struct lambda_3e44366572dffbf29d7070b448c653d1;

// src: PC_PDB_2019 0x141059f10 (<lambda_3e44366572dffbf29d7070b448c653d1>::operator())
BSContainer::ForEachResult FUN_141059f10(const lambda_3e44366572dffbf29d7070b448c653d1& functor, Actor* apActor);

// src: PC_PDB_2019 (the closure of a lambda in Game/AI/Combat/CombatMagicCaster.cpp: the actor callback captured by
// reference)
struct lambda_edb3efbee7942f7c0519ee4c31165bbd
{
    const lambda_3e44366572dffbf29d7070b448c653d1& actorFunctor;

    // Looks the actor of a handle up and hands it to the actor callback; a handle without an actor is skipped.
    BSContainer::ForEachResult operator()(const BSPointerHandle<Actor>& ahActor) const
    {
        BSScopedHandleRef<Actor> spactor(LookupActorByHandle(ahActor));
        // A handle whose actor is gone is skipped; otherwise the actor callback decides.
        return spactor ? FUN_141059f10(actorFunctor, spactor) : BSContainer::kContinue;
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
    typedef BSTArrayIterator<const T> const_iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    const_iterator begin() const
    {
        const T* p = 0;
        if (size != 0)
            p = static_cast<const T*>(this->data);
        return const_iterator(p);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    const_iterator end() const
    {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(this->data) + size);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// Hands every element to the functor in order and stops as soon as the functor answers anything but continue.
// src: PC_PDB_2019 0x14105ca10
template <>
template <>
BSContainer::ForEachResult
BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>::ForEach<lambda_edb3efbee7942f7c0519ee4c31165bbd>(
    const lambda_edb3efbee7942f7c0519ee4c31165bbd& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    for (; it != itEnd; ++it)
    {
        // Q14: the answer is kept in one local and the loop is left with break; returning the answer from inside
        // the loop and continue after it compiles to different, 12 bytes shorter code.
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace f4m_14105ca10

// @f4 0x14105cc10
namespace f4m_14105cc10 {
struct Flagged_14105cc10 {
    uint8_t unk00[0x1a];
    uint8_t kind;              // +0x1a
};

struct Target_14105cc10 {
    uint8_t unk00[0x38];
    uint32_t state;            // +0x38
};

struct Entry_14105cc10 {
    Flagged_14105cc10* owner;  // +0x00
    uint8_t unk08[0x18];
    Target_14105cc10* target;  // +0x20
};

template <class T>
class Iter_14105cc10 {
public:
    explicit Iter_14105cc10(T* a_ptr) : ptr(a_ptr) {}
    T& operator*() const { return *ptr; }
    T* operator->() const { return ptr; }
    Iter_14105cc10& operator++()
    {
        ++ptr;
        return *this;
    }
    bool operator!=(const Iter_14105cc10& a_other) const { return ptr != a_other.ptr; }

    T* ptr;
};

struct EntryArray_14105cc10 {
    Iter_14105cc10<Entry_14105cc10> begin()
    {
        Entry_14105cc10* first = 0;
        if (size) {
            first = data;
        }
        return Iter_14105cc10<Entry_14105cc10>(first);
    }
    Iter_14105cc10<Entry_14105cc10> end()
    {
        Entry_14105cc10* last;
        if (!size) {
            last = 0;
        } else {
            last = data + size;
        }
        return Iter_14105cc10<Entry_14105cc10>(last);
    }

    Entry_14105cc10* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;             // +0x10
};

struct Functor_14105cc10 {
    uint32_t operator()(Entry_14105cc10& a_entry) const
    {
        bool*& found = *flag;
        const uint32_t state = a_entry.target->state;
        *found = *found || (state - 1 <= 5);
        if (state == 0) {
            return 1;
        }
        return !(state - 15 <= 1 || state - 8 <= 3);
    }
    bool** flag;
};

class AIProcess {
public:
    BSSpinLock* FUN_140e7ace0();
    EntryArray_14105cc10* FUN_140e7ad00();
    uint32_t FUN_14105cc10(uint8_t a_kind, const Functor_14105cc10& a_functor);
};

// AIProcess::ForEachEquippedItem<lambda> in the 2019 build's symbols (a lambda instantiation has no name to give
// it here). Runs the functor on every equipped item of that form type until it says stop, under the process lock;
// the functor notes whether any such item is in states 1-6 and stops at the first item in states 8-11 or 15-16.
uint32_t AIProcess::FUN_14105cc10(uint8_t a_kind, const Functor_14105cc10& a_functor)
{
    BSAutoLock<BSSpinLock> guard(FUN_140e7ace0());
    EntryArray_14105cc10* entries = FUN_140e7ad00();
    uint32_t result = 1;
    if (entries) {
        for (Entry_14105cc10& entry : *entries) {
            if (entry.owner->kind == a_kind && a_functor(entry) != 1) {
                result = 0;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_14105cc10
