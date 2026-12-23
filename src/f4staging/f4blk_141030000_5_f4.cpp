// src/f4staging/f4blk_141030000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "Actor.h"

// @f4 0x1410356b0
namespace f4m_1410356b0 {
template <class T0, class T1> class BSTArray;


// The engine's intrusive smart pointer.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// One slot of the handle manager's table: the handle's age and in-use bits, and the object it stands for.
struct HandleEntry
{
    bool IsInUse() const { return (uiBits >> 26) & 1; }
    unsigned int QAge() const { return uiBits & 0x3e00000; }

    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Looks a handle up; clears the handle and the pointer when the handle is stale.
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1fffff;
            const unsigned int uiAge = uiBits & 0x3e00000;
            const HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(rEntry.pObject);
            if (!rEntry.IsInUse() || rEntry.QAge() != uiAge || (static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};



namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// The inner callback this lambda hands each live actor to (compiled out of line in CombatGroup.cpp; the shared map
// names it this way).
struct Ctx;
int lambda(Ctx* apContext, const Actor* apActor);

inline bool IsLive(Actor* const& arpActor) { return arpActor != 0; }
inline Actor* Pass(Actor* const& arpActor) { return arpActor; }

// Stands for the lambda in CombatGroup.cpp: looks each handle up and hands live actors to the inner callback.
struct LookupActorFunctor
{
    BSContainer::ForEachResult operator()(ActorHandle ahActor) const
    {
        BSContainer::ForEachResult eResult;
        // Q14: the looked-up pointer and a plain copy of it share one local (the game keeps the copy in the slot
        // next to the smart pointer and never reads it back).
        struct
        {
            NiPointer<Actor> spActor;
            Actor* pActor;
        } kLookup;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahActor, kLookup.spActor);
        kLookup.pActor = kLookup.spActor;
        if (kLookup.pActor)
            eResult = (BSContainer::ForEachResult)lambda(pContext, kLookup.pActor);
        else
            eResult = BSContainer::kContinue;
        return eResult;
    }

    Ctx* pContext;
};

// Iterator bookkeeping shared by the engine's containers (it has a destructor of its own).
class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<ActorHandle> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : (ActorHandle*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (ActorHandle*)data + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor);
};

// src: PC_PDB_2019 0x1410356b0
// BSTArray<ActorHandle>::ForEach<lambda> (CombatGroup.cpp): hands each element to the functor until it stops.
template <class F>
BSContainer::ForEachResult BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach(const F& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}

template BSContainer::ForEachResult BSTArray<ActorHandle, BSTArrayHeapAllocator>::ForEach<LookupActorFunctor>(const LookupActorFunctor& functor);
}   // namespace f4m_1410356b0
