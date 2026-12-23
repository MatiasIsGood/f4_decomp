// src/f4staging/f4blk_140410000_b_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x14041bc10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14041bc10 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (the BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<lambda_8c8cb38120e409319a3032432d0ada3f>
// instantiation, written under FUN_14041bc10; the functor parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and enumerator names, bases and layouts of the stand-in
// types; untouched ranges are gaps named by their offset)
// The lambda of TESObjectREFR::GetComponentItems, written out as the closure the compiler generates (its captures
// and its call operator), because the checker binds only placeholders.

class BGSComponent;
class BGSSaveFormBuffer;
class ScrapHeap;
class TESBoundObject;
class TESForm;
class TESObject;
class TESObjectMISC;
class TESObjectREFR;
class lambda_8c8cb38120e409319a3032432d0ada3f;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (enumerators)
enum ENUM_FORM_ID
{
    MISC_ID = 0x23,
    WEAP_ID = 0x2b,
    NPC__ID = 0x2d,
    REFR_ID = 0x40,
    ACHR_ID = 0x41
};

// src: PDB 1.10.155 (CheckInGameFormFlags and its parameter, the members, the size, 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual bool CheckSaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

    bool CheckInGameFormFlags(unsigned short ausFlags) const { return (sInGameFormFlags & ausFlags) != 0; }

    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual TESObjectREFR* IsReference();
    virtual const TESObjectREFR* IsReference() const;
    virtual void unknown1a0();
    virtual void unknown1a8();
    virtual void unknown1b0();
    virtual void unknown1b8();
    virtual void unknown1c0();
    virtual void unknown1c8();
    virtual void unknown1d0();
    virtual void unknown1d8();
    virtual void unknown1e0();
    virtual void unknown1e8();
    virtual void unknown1f0();
    virtual void unknown1f8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();

private:
    uint8_t unknown008[0x8];
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;

public:
    unsigned char cFormType;

private:
    uint8_t unknown01b[0x5];
};

// src: PDB 1.10.155 (base, the size, 0x20)
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESObject
{
private:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (member, GetPtr and operator->)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (members, the nested stack class, the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (members)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

template <class T, class BlockAllocator>
class BSTArray;

// src: PDB 1.10.155 (union BGSTypedFormValuePair::SharedVal, named only: this function never reads its members)
namespace BGSTypedFormValuePair
{
union SharedVal;

// src: PDB 1.10.155 (GetFormValue)
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}

// src: PDB 1.10.155 (members, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (QAllocSize, operator[], Add, AddUninitialized and ConstructItems with their parameters); the
// inline members with their bodies as the template defines them, Add and AddUninitialized after the game's own
// copies (0x140429530, 0x140429d30)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    // BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach over the lambda of TESObjectREFR::GetComponentItems
    // (src: PDB 1.10.155): the shared map name carries the raw lambda type, so the instance is written under its
    // placeholder name.
    BSContainer::ForEachResult FUN_14041bc10(const lambda_8c8cb38120e409319a3032432d0ada3f& functor) const;

    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    void* QBuffer() { return BlockAllocator::QBuffer(); }
    const void* QBuffer() const { return BlockAllocator::QBuffer(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->data)[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0]); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0] + size); }

    unsigned int Add(const T& aValue)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<const T&>(index, 1, aValue);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0);
            ++item;
        }
    }
};

// src: PDB 1.10.155 (base, the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (base, the size, 0xa8)
class BGSComponent : public TESBoundObject
{
private:
    uint8_t unknown068[0x40];
};

// src: PDB 1.10.155 (member, the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = MISC_ID };

    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA;

private:
    uint8_t unknown160[0x8];
};

// src: PDB 1.10.155 (the comparison and its parameters), after the game's own copy 0x140427920
template <class Item, class Sought>
struct ArrayEqualFunctor
{
    bool operator()(const Item& arOne, const Sought& arTwo) const { return arOne == arTwo; }
};

// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af00: the index of the first item
// from the start index on that the functor matches with the value, or 0xFFFFFFFF
template <class Item, class EqualFunctor, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue, unsigned int aiStartIndex,
                  const EqualFunctor& arFunctor)
{
    unsigned int index = 0xFFFFFFFF;
    for (unsigned int i = aiStartIndex; i < arArray.size && index == 0xFFFFFFFF; ++i)
    {
        if (arFunctor(arArray[i], arValue))
            index = i;
    }
    return index;
}

// src: PDB 1.10.155 (Find with its parameters), after the game's own copy 0x14041af60
template <class Item, class BlockAllocator, class Sought>
unsigned int Find(const BSTArray<Item, BlockAllocator>& arArray, const Sought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<Item, Sought>());
}

// src: PDB 1.10.155 (AddUnique with its parameters), after the game's own copy 0x14041a180: the value's index, added
// when the array does not hold it yet
template <class Item, class BlockAllocator>
unsigned int AddUnique(BSTArray<Item, BlockAllocator>& arArray, const Item& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == 0xFFFFFFFF)
        index = arArray.Add(arValue);
    return index;
}

// src: PDB 1.10.155 (class lambda_8c8cb38120e409319a3032432d0ada3f: the captures in order and its call operator): the lambda of
// TESObjectREFR::GetComponentItems, which gathers the misc objects of the inventory that carry the component
class lambda_8c8cb38120e409319a3032432d0ada3f
{
public:
    lambda_8c8cb38120e409319a3032432d0ada3f(BGSComponent*& apComponentArg, BSScrapArray<TESForm*>& arOutObjectsArg)
        : apComponent(apComponentArg), arOutObjects(arOutObjectsArg)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESForm* form = arItem.pObject;
        TESObjectMISC* pMisc = (form && form->cFormType == TESObjectMISC::kFormType) ? form->As<TESObjectMISC>() : 0;
        if (pMisc && BGSTypedFormValuePair::GetFormValue(pMisc->pComponentDataA, apComponent))
            AddUnique(arOutObjects, static_cast<TESForm*>(arItem.pObject));
        return BSContainer::Continue;
    }

    BGSComponent*& apComponent;
    BSScrapArray<TESForm*>& arOutObjects;
};

// src: PDB 1.10.155 (BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach over the lambda of TESObjectREFR::GetComponentItems)
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::FUN_14041bc10(
    const lambda_8c8cb38120e409319a3032432d0ada3f& functor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> pItem = begin(), pItemEnd = end(); pItem != pItemEnd; ++pItem)
    {
        result = functor(*pItem);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}
}   // namespace f4m_14041bc10
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
