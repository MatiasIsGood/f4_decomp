// src/f4staging/f4blk_140bc0000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140bcf890
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140bcf890 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (function name; class, base, member, method and parameter names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// The heap allocator's buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x1400248f0); the game's code inlines it.// src: PDB 1.10.155 (members, the constructors and the destructor)
template <unsigned int Bits, unsigned int Mask>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    unsigned int iBits;
};

// src: PDB 1.10.155 (base, the copy constructor and the assignment); the copy constructor member-wise
template <class T, class HandleBase>
class BSPointerHandle : public HandleBase
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aHandle) : HandleBase(aHandle) {}
    const BSPointerHandle& operator=(const BSPointerHandle& aHandle)
    {
        this->iBits = aHandle.iBits;
        return *this;
    }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

// src: PDB 1.10.155 (GetUniqueID and GetOriginalReference with their parameters), shared map names
class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& arusRefID, unsigned int& aruiBaseID) const;
    ObjectHandle GetOriginalReference() const;
};

// src: PDB 1.10.155 (the first members up to the form type, which the function reads)
class TESBoundObject
{
public:
    virtual void unknown000();
    uint8_t unknown008[0x12];
    uint8_t ucFormType;
};

class BGSNote : public TESBoundObject
{
};

// src: PDB 1.10.155 (member, GetPtr and the dereference of the smart pointer)
template <class T>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the nested stack data class with its members and QExtra); the body of QExtra is ours
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual void unknown000();

        ExtraDataList& QExtra() const { return *spExtra.GetPtr(); }

        unsigned int uiRefCount;
        uint8_t unknown00C[4];
        void* spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        unsigned int uiCount;
        unsigned short usFlags;
    };

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (member, the constructors and the destructor with their parameters); the copy constructor
// member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& aIt) : pCurrent(aIt.pCurrent) {}
    ~BSTArrayConstIterator() {}

    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    const T* pCurrent;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, the const begin and end and the member
// template ForEach with its parameter); the inline members with their bodies as the template defines them; an empty
// array gives null iterators, as the game's code shows
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const;
};

class GetCurrentHolotapeLambda
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        if (arItem.pObject && arItem.pObject->ucFormType == 0x32)
        {
            pterminalHolotape = static_cast<BGSNote*>(arItem.pObject);
            arItem.spStackData->QExtra().GetUniqueID(arusCurrentHolotapeRefID, aruiCurrentHolotapeBaseID);
            arhHolotapeOriginalRef = arItem.spStackData->QExtra().GetOriginalReference();
        }
        return BSContainer::Stop;
    }

    BGSNote*& pterminalHolotape;
    unsigned short& arusCurrentHolotapeRefID;
    unsigned int& aruiCurrentHolotapeBaseID;
    ObjectHandle& arhHolotapeOriginalRef;
};

template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<GetCurrentHolotapeLambda>(
    const GetCurrentHolotapeLambda& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        result = functor(*it);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_140bcf890
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
