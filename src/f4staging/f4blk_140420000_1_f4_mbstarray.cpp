// src/f4staging/f4blk_140420000_1_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140421390
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140421390 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one InventoryScoringFunctor::operator() passes to this ForEachStack instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's member,
// layouts)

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

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); the members with the bodies of the game's own copies
// (0x14002ef10, 0x14000e7d0, 0x14002ef90)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }

    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    const void* QBuffer() const
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        return Buffer.pExternal;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (the buffer union, QAllocSize and QBuffer, after this instance's own copies 0x14042cc60,
// 0x14042cde0, 0x14042ce00); the union's byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, operator[], Add, AddUninitialized and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them, Add and
// AddUninitialized after the game's own copies (0x140429530, 0x140429d30)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(this->QBuffer())[aiIndex]; }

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

// src: PDB 1.10.155 (base); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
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

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

class TBO_InstanceData;
class TESBoundObject;

// src: PDB 1.10.155 (GetInstanceData); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QExtra and QNext, ForEachStack
// and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint8_t unknown020[0x8];
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the closure's member, its constructor and call operator; the closure's name is ours):
// InventoryScoringFunctor::operator()'s lambda, which gathers the instance data of every stack once
struct InstanceDataGatherer
{
    InstanceDataGatherer(BSTSmallArray<TBO_InstanceData*, 64>& instanceDataArray)
        : instanceDataArray(instanceDataArray)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        AddUnique(instanceDataArray, arStack.QExtra().GetInstanceData());
        return BSContainer::Continue;
    }

    BSTSmallArray<TBO_InstanceData*, 64>& instanceDataArray;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<InstanceDataGatherer>(
    const InstanceDataGatherer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_140421390
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140421500
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140421500 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one RemoveMostValuableItem passes to this ForEachStack instance.
#define BSTARRAY_SPECIAL_MEMBERS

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

class TBO_InstanceData;
class BGSKeyword;
class ExtraDataList;

// src: PDB 1.10.155 (GetInstanceData, HasQuestObjectAlias, CompareListForUI); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
    bool HasQuestObjectAlias() const;
    bool CompareListForUI(const ExtraDataList& arOther) const;
};

// src: PDB 1.10.155 (member, GetPtr and the dereference); a private stand-in until include/ has it
template <class T>
class BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (the array over the shared BSTArray base types: QAllocSize, QBuffer, Add, AddUninitialized and
// ConstructItems with their parameters, and Clear with its parameter); Add and AddUninitialized after the game's
// own copy 0x14004e010, Clear after the game's own copies of the other array instantiations
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }
    void* QBuffer() { return BlockAllocator::QBuffer(); }
    const void* QBuffer() const { return BlockAllocator::QBuffer(); }

    void Clear(bool abDeallocate)
    {
        if (QBuffer())
        {
            if (abDeallocate)
                this->Deallocate();
            size = 0;
        }
    }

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

// src: PDB 1.10.155 (the scrap array over its allocator, as the game's own copies show it)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (GetPlayable in slot 29); the other slots by their offset, a private stand-in until include/ has it
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
    virtual void unknownVirtual008();
    virtual void unknownVirtual010();
    virtual void unknownVirtual018();
    virtual void unknownVirtual020();
    virtual void unknownVirtual028();
    virtual void unknownVirtual030();
    virtual void unknownVirtual038();
    virtual void unknownVirtual040();
    virtual void unknownVirtual048();
    virtual void unknownVirtual050();
    virtual void unknownVirtual058();
    virtual void unknownVirtual060();
    virtual void unknownVirtual068();
    virtual void unknownVirtual070();
    virtual void unknownVirtual078();
    virtual void unknownVirtual080();
    virtual void unknownVirtual088();
    virtual void unknownVirtual090();
    virtual void unknownVirtual098();
    virtual void unknownVirtual0a0();
    virtual void unknownVirtual0a8();
    virtual void unknownVirtual0b0();
    virtual void unknownVirtual0b8();
    virtual void unknownVirtual0c0();
    virtual void unknownVirtual0c8();
    virtual void unknownVirtual0d0();
    virtual void unknownVirtual0d8();
    virtual void unknownVirtual0e0();
    virtual bool GetPlayable(const TBO_InstanceData* apInstanceData) const;
};

// src: PDB 1.10.155 (a keyword form's keyword-access subobject at offset 8, its slot 1 test); a private stand-in
// for the parts this function touches, its layout beyond that is unproven
class BGSKeywordFormPrimaryComponent
{
public:
    virtual ~BGSKeywordFormPrimaryComponent();
};

class BGSKeywordFormKeywordAccess
{
public:
    virtual ~BGSKeywordFormKeywordAccess();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class BGSKeywordForm : public BGSKeywordFormPrimaryComponent, public BGSKeywordFormKeywordAccess
{
};

namespace BGSInventoryItemUtils
{
int GetInventoryValue(TESBoundObject* apObject, const ExtraDataList& arExtra);
}

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QExtra and QNext, ForEachStack
// and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        BSTSmartPointer<ExtraDataList> spExtra;
        uint8_t unknown020[0x8];
    };

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* QObject() const { return pObject; }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// src: PDB 1.10.155 (the nested closure's members, in order); the closure's name is ours
struct BestStackFinder
{
    const BGSInventoryItem* apItem;
    bool* pbNoMatchingStack;
    const BGSInventoryItem::Stack* apStack;
};

// BSTArray<unsigned int,BSScrapArrayAllocator>::ForEach<<lambda_ba60dd45fae09928755640c7d2f56c60> > (src: PDB 1.10.155 0x14041c120)
BSContainer::ForEachResult FUN_14041c120(BSScrapArray<unsigned int>* apArray, const BestStackFinder& arFinder);

// src: PDB 1.10.155 (the closure's members and call operator; the closure's name is ours):
// RemoveMostValuableItem's lambda, which keeps the most valuable stack of an item and every stack tied with it
struct MostValuableStackFinder
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* instanceData = arStack.QExtra().GetInstanceData(); // Q14: the stack's instance data, kept for the bytes (the PDB lists no such local); 475 B with it, 494 B without
        if (arItem.QObject()->GetPlayable(instanceData) && !arStack.QExtra().HasQuestObjectAlias())
        {
            if (!apIgnoreKeyword || !pkeywordForm || !pkeywordForm->HasKeyword(apIgnoreKeyword, instanceData))
            {
                int value = BGSInventoryItemUtils::GetInventoryValue(arItem.QObject(), arStack.QExtra());
                if (!pbestItem || value > ibestVal)
                {
                    bestStackIDA.Clear(true);
                    pbestItem = &arItem;
                    bestStackIDA.Add(ithisStackID);
                    ibestVal = value;
                }
                else if (pbestItem == &arItem && value == ibestVal)
                {
                    bool bNoMatchingStack = true; // Q14: whether no existing best stack matches, kept for the bytes (the PDB lists no such local); 475 B with the separate local, 473 B with the flag kept inside the finder
                    BestStackFinder finder = { &arItem, &bNoMatchingStack, &arStack };
                    FUN_14041c120(&bestStackIDA, finder);
                    if (bNoMatchingStack)
                        bestStackIDA.Add(ithisStackID);
                }
            }
        }
        ++ithisStackID;
        return BSContainer::Continue;
    }

    const BGSInventoryItem& arItem;
    BGSKeyword*& apIgnoreKeyword;
    BGSKeywordForm*& pkeywordForm;
    const BGSInventoryItem*& pbestItem;
    int& ibestVal;
    BSScrapArray<unsigned int>& bestStackIDA;
    unsigned int& ithisStackID;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
// src: PDB 1.10.155 0x140421500
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<MostValuableStackFinder>(
    const MostValuableStackFinder& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_140421500
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
