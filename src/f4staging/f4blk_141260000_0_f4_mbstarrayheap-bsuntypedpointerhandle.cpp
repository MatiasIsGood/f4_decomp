// src/f4staging/f4blk_141260000_0_f4_mbstarrayheap-bsuntypedpointerhandle.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"

// @f4 0x141260c10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace f4m_141260c10 {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x141260c10 (the instantiation, its parameters and the local)
// src: PDB 1.10.155 (class, struct, member, method, parameter and layout of the stand-in types; untouched ranges are gaps named by their offset)

class HandleManager;

// src: PDB 1.10.155 (bases; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xe0];
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the conversion and the dereference)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObject) : m_pObject(apObject)
    {
        if (m_pObject) m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject) m_pObject->DecRefCount();
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (class template, GetSmartPointer with its parameters)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// src: PDB 1.10.155 (class template BSPointerHandleSmartPointer: base, the constructor from a handle)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& aHandle)
    {
        Interface::GetSmartPointer(aHandle, *this);
    }
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The closure type is named as the shared map names the game's lambda type for this instance, so the call binds by its map name (the PDB's lambda is local to Console::PickNextRef).
class lambda_8a87c8c06f9df626e98bd32010bc40cb
{
public:
    bool operator()(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahRef, unsigned int) const
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(ahRef);
        TESObjectREFR* pRefr = 0; // Q14: the referenced object when it is an actor reference, kept for the bytes (the PDB lists no such local); without pRefr and bRemove, returning the direct logical test, 313 B against 323 B
        if (spref)
            pRefr = spref->cFormType == 0x41 ? spref.m_pObject : 0;
        bool bRemove; // Q14: whether this element is removed, kept for the bytes (the PDB lists no such local); without it, returning the pointer test directly, 317 B against 323 B
        if (pRefr)
            bRemove = false;
        else
            bRemove = true;
        return bRemove;
    }
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the constructors, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (class template BSTArrayIterator: base, the constructors, the destructor, the assignments, the dereference and the increment and decrement)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
    BSTArrayIterator(const BSTArrayConstIterator<T>& aIt) : BSTArrayConstIterator<T>(aIt) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : BSTArrayConstIterator<T>(aIt) {}
    ~BSTArrayIterator() {}

    BSTArrayIterator& operator=(const BSTArrayIterator& aIt)
    {
        this->pCurrent = aIt.pCurrent;
        return *this;
    }

    T& operator*() const { return const_cast<T&>(*this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
    BSTArrayIterator& operator--()
    {
        --this->pCurrent;
        return *this;
    }
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: QEmpty, begin, end, GetIndex and RemoveAt with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    unsigned int GetIndex(BSTArrayIterator<T> aIt) { return static_cast<unsigned int>(&*aIt - static_cast<T*>(this->QBuffer())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> aIt)
    {
        unsigned int uiIndex = GetIndex(aIt);
        if (size == 1)
        {
            if (static_cast<T*>(this->QBuffer())) size = 0;
        }
        else
        {
            BSTArrayBase::MoveItems(static_cast<T*>(this->QBuffer()), uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(T));
            --size;
        }
        if (size == 0) return begin();
        return BSTArrayIterator<T>(static_cast<T*>(this->QBuffer()) + uiIndex);
    }
};

// src: PDB 1.10.155 0x141260c10 (RemoveAllEqual over BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, the lambda above, BSTArrayHeapAllocator and int)
unsigned int FUN_141260c10(BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator>& arArray,
                           const int& arValue, const lambda_8a87c8c06f9df626e98bd32010bc40cb& arFunctor)
{
    unsigned int uiSize = arArray.size; // the element count before the removals: the result is this minus what remains
    BSTArrayIterator<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > it = arArray.begin();
    while (it != arArray.end())
    {
        if (arFunctor(*it, arValue))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uiSize - arArray.size;
}
}   // namespace f4m_141260c10
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
