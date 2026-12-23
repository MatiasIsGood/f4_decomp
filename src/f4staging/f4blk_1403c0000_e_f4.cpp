// src/f4staging/f4blk_1403c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1403ce530
namespace f4m_1403ce530 {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

private:
    T* pCurrent;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class names)
template <int Bits, int Age>
class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};


// src: PC_PDB_2019 (class name).  The reference count's low 10 bits count references.
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_uiRefCount;
};

// src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    struct Adopt {
    };

    NiPointer(T* apObject, Adopt) : m_pObject(apObject) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (class name).  Reasoned layout.
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    void DecRefCount() { kHandleRef.DecRefCount(); }

    uint8_t unk08[0x20 - 0x08];
    BSHandleRefObject kHandleRef;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer (bound in the shared symbol map under
// another name; returns the reference with a count taken)
bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR>& arHandle, TESObjectREFR*& arpRef);

class TESObjectCELL {
public:
    // Visits the decal references of a cell.  src: PC_PDB_2019 (class name).  Reasoned virtual function.
    struct IDecalRefFunctor {
        virtual ~IDecalRefFunctor();
        virtual BSContainer::ForEachResult Visit(TESObjectREFR* apRef);

        BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& arHandle)
        {
            TESObjectREFR* pLookup = nullptr;
            FUN_14000ac90(arHandle, pLookup);
            NiPointer<TESObjectREFR> spRef(pLookup, NiPointer<TESObjectREFR>::Adopt());
            return Visit(spRef);
        }
    };
};

// src: PC_PDB_2019 0x1403ce530
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto&& current = begin();
    auto&& last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>::ForEach(TESObjectCELL::IDecalRefFunctor&);
}   // namespace f4m_1403ce530
