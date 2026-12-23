// src/f4staging/f4blk_140c60000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140c6d2f0
namespace f4m_140c6d2f0 {
template <class T0, class T1> class BSTArray;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// An active magic effect: its reference count and unique ID only.  src: PC_PDB_2019 (layout)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    void DecRef()
    {
        if (!_InterlockedDecrement(&iRefCount))
            delete this;
    }

    volatile long iRefCount;     // 0x08
    char cPad0C[0x8C - 0x0C];
    unsigned short usUniqueID;   // 0x8C
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// A reference to an object that counts its own references; assigning adds the new reference before it lets go of
// the old one.
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr)
            pPtr->DecRef();
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pNew != pOld)
        {
            if (pNew)
                pNew->IncRef();
            pPtr = pNew;
            if (pOld)
                pOld->DecRef();
        }
        return *this;
    }

    T* pPtr;
};

// Keeps the active effect whose unique ID matches and stops the walk there.
class FindActiveEffectByIDFunctor
{
public:
    BSContainer::ForEachResult operator()(BSTSmartPointer<ActiveEffect>& arspEffect)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (arspEffect.pPtr && arspEffect.pPtr->usUniqueID == usID)
        {
            spEffect = arspEffect;
            eResult = BSContainer::kStop;
        }
        return eResult;
    }

    explicit FindActiveEffectByIDFunctor(unsigned short ausID) : usID(ausID) {}

    unsigned short usID;
    BSTSmartPointer<ActiveEffect> spEffect;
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
class BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<BSTSmartPointer<ActiveEffect> > iterator;

    iterator begin() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (BSTSmartPointer<ActiveEffect>*)data + size); }

    // Hands each element to the functor until it stops. The game compiles this template member out of line in the
    // file and the caller's code depends on its body being visible.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

// The list of a magic target's active effects, with a count of the walks in progress.  src: PC_PDB_2019 (layout)
class ActiveEffectList : public BSTArray<BSTSmartPointer<ActiveEffect>, BSTArrayHeapAllocator>
{
public:
    unsigned char ucIterating;   // 0x18
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
    virtual ActiveEffectList* GetActiveEffectList();   // +0x38

    ActiveEffect* FindActiveEffectByID(unsigned short ausID);
};

// src: PC_PDB_2019 0x140c6d2f0
// The active effect with a unique ID, or null.
ActiveEffect* MagicTarget::FindActiveEffectByID(unsigned short ausID)
{
    FindActiveEffectByIDFunctor kFunctor(ausID);
    ActiveEffectList* pList = GetActiveEffectList();
    if (pList)
    {
        ++pList->ucIterating;
        pList->ForEach(kFunctor);
        --pList->ucIterating;
    }
    return kFunctor.spEffect.pPtr;
}
}   // namespace f4m_140c6d2f0
