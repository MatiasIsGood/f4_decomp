#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;  // src: PDB 1.10.155

// src: PDB 1.10.155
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
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;

// src: PDB 1.10.155
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Q14: noalias stands in for the whole-program (LTCG) knowledge that the lookup keeps no pointer to its out parameter.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

int FUN_140d79810(Actor* apActor);   // Actor::InitializeChairBedQuickPosition (returns QUICK_FURN_INIT)

namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }

// The lambda ProcessLists::ProcessInitAnimPositionQueue hands to the queue: drops actors that are gone or
// whose quick furniture init is no longer pending.
struct InitAnimPositionQueueLambda
{
    BSContainer::ForEachResult operator()(const ActorHandle& arHandle, bool& abRemove) const
    {
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arHandle, spActor);
        abRemove = !spActor || FUN_140d79810(spActor) != 2;
        return BSContainer::Continue;
    }
};

template<class T> class BSTArrayConstIterator {
public:
    const T* pCurrent;
    ~BSTArrayConstIterator() {}
    explicit BSTArrayConstIterator(const T* p) : pCurrent(p) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : pCurrent(other.pCurrent) {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
};

template<class T> class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    ~BSTArrayIterator() {}
    explicit BSTArrayIterator(T* p) : BSTArrayConstIterator<T>(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : BSTArrayConstIterator<T>(other) {}
    const BSTArrayIterator& operator=(const BSTArrayIterator& other) {
        pCurrent = other.pCurrent;
        return *this;
    }
    T& operator*() const { return *const_cast<T*>(pCurrent); }
    BSTArrayIterator& operator++() { ++pCurrent; return *this; }
};

// src: PDB 1.10.155
template <>
class BSTArray<ActorHandle, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<ActorHandle> iterator;
    ActorHandle* buffer() { return static_cast<ActorHandle*>(data); }
    iterator at(unsigned index) {
        if (size == 0)
            return iterator(0);
        return iterator(buffer() + index);
    }
    iterator begin() { return iterator(size == 0 ? 0 : buffer()); }
    iterator end() { return iterator(size == 0 ? 0 : buffer() + size); }
    void Remove(unsigned index, unsigned count)
    {
        if (size == count)
        {
            if (data)
                size = 0;
        }
        else
        {
            MoveItems(data, index, index + count, size - index - count, sizeof(ActorHandle));
            size -= count;
        }
    }
    iterator RemoveAt(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        Remove(index, 1);
        return at(index);
    }
    iterator RemoveFast(iterator pos) {
        unsigned index = static_cast<unsigned>(pos.pCurrent - buffer());
        unsigned tail = size - index - 1;
        unsigned count = tail < 1 ? tail : 1;
        MoveItems(data, index, size - count, count, sizeof(ActorHandle));
        --size;
        return at(index);
    }
    template<class Predicate> void FUN_140f15210(const Predicate&, bool);
};

// BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ConditionalRemove<lambda_2cd66446094c8a36bc0cd8b98b346f18>
// src: PC_PDB_2019 0x140f15210
template<>
void BSTArray<ActorHandle, BSTArrayHeapAllocator>::FUN_140f15210(
    const InitAnimPositionQueueLambda& aFunctor, bool abRemoveFast) {
    iterator curr = begin();
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (result == BSContainer::Continue && curr != end()) {
        bool remove = false;
        result = aFunctor(*curr, remove);
        if (remove) {
            if (abRemoveFast)
                curr = RemoveFast(curr);
            else
                curr = RemoveAt(curr);
        } else {
            ++curr;
        }
    }
}
