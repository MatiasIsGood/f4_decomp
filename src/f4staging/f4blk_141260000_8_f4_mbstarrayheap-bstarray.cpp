// src/f4staging/f4blk_141260000_8_f4_mbstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x141268480
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_141268480 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one TESObjectREFR::ForEachInventoryItem builds for its functor (here nsContainerMenu::BatteryCollector) and passes to this ForEachContainerObject instance.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closure's
// members, layouts)

// The heap allocator's buffer accessor and allocated size, which BSTArray.h declares, with the bodies of the game's own
// copies (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the overload and its parameters), with the body of the game's own copy 0x140014400
inline unsigned int BSMAX(unsigned int iA, unsigned int iB)
{
    return iA > iB ? iA : iB;
}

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

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add, AddUninitialized and
// ConstructItems with their parameters); the inline members with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    template <class P0, class P1, class P2>
    unsigned int Add(P0 aP0, P1 aP1, P2 aP2)
    {
        unsigned int index = AddUninitialized();
        if (index != 0xFFFFFFFF)
            ConstructItems<P0, P1, P2>(index, 1, aP0, aP1, aP2);
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0, class P1, class P2>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0, P1 aP1, P2 aP2)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(aP0, aP1, aP2);
            ++item;
        }
    }
};

class TESBoundObject;
class ContainerItemExtra;

template <class T>
class BSTSmartPointerIntrusiveRefCount;

// src: PDB 1.10.155 (member and GetPtr)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class ContainerObject
{
public:
    int i_count;
    TESBoundObject* pObj;
    ContainerItemExtra* pItemExtra;
};

// src: PDB 1.10.155 (the virtual destructor, members, ForEachContainerObject and its parameter); a private stand-in
// until include/ has it
class TESContainer
{
public:
    virtual ~TESContainer();

    template <class ObjectFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const ObjectFunctor& arFunc);

    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, QNext, QCount and SetCount,
// QObject, SetBaseObject,
// ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        const Stack* QNext() const { return spNextStack.GetPtr(); }
        unsigned int QCount() const { return uiCount; }
        void SetCount(unsigned int auiCount) { uiCount = auiCount; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack> spNextStack;
        uint8_t unknown018[0x8];
        unsigned int uiCount;
        unsigned short usFlags;
    };

    // Each stack of the item is passed to the functor while it answers Continue, and its last answer is returned.
    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(StackFunctor& arFunctor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
            result = arFunctor(*stack);
        return result;
    }

    TESBoundObject* QObject() const { return pObject; }

    // The item's object and, on its first stack, its count, as the game's own copy does (0x14012cb70).
    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (Stack* stack = spStackData.GetPtr())
            stack->SetCount(auiCount);
    }

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

namespace PowerArmor
{
bool IsPowerArmorBattery(const TESBoundObject* apItemData);
}

namespace nsContainerMenu
{
// src: PDB 1.10.155 (members, the data's constructor, the two call operators and their parameters); a private
// stand-in until include/ has it
struct BatteryCollector
{
    struct Data
    {
        Data(unsigned int auiCount, TESBoundObject* apObj, unsigned int auiStackID)
            : uiCount(auiCount), pObj(apObj), uiStackID(auiStackID)
        {
        }

        unsigned int uiCount;
        TESBoundObject* pObj;
        unsigned int uiStackID;
    };

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack);
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    BSTArray<Data, BSTArrayHeapAllocator> ItemDataA;
    const BGSInventoryItem* pCurrItem;
    unsigned int uiStackID;
};
}

// The collector's call operators, defined out of the class as the original unit defines them, beside this function;
// their bodies are the game's own copies (0x141269200, 0x141269190). The compiler inlines them here, as in the game.
// Each stack of the current item that holds a power armor battery is gathered with its count and its stack ID.
BSContainer::ForEachResult nsContainerMenu::BatteryCollector::operator()(const BGSInventoryItem::Stack& arStack)
{
    if (PowerArmor::IsPowerArmorBattery(pCurrItem->QObject()))
        ItemDataA.Add(arStack.QCount(), pCurrItem->QObject(), uiStackID);
    ++uiStackID;
    return BSContainer::Continue;
}

BSContainer::ForEachResult nsContainerMenu::BatteryCollector::operator()(const BGSInventoryItem& arItem)
{
    pCurrItem = &arItem;
    uiStackID = 0;
    arItem.ForEachStack(*this);
    return BSContainer::Continue;
}

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name is ours): ForEachInventoryItem's lambda, which loads each container object into the
// scratch item (its object and, on its first stack, its count, at least one) and passes the item to the functor
struct ContainerObjectVisitor
{
    ContainerObjectVisitor(BGSInventoryItem& ritem, nsContainerMenu::BatteryCollector& arFunctor)
        : ritem(ritem), arFunctor(arFunctor)
    {
    }

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const
    {
        if (apContObj)
        {
            ritem.SetBaseObject(apContObj->pObj, BSMAX(1u, static_cast<unsigned int>(apContObj->i_count)));
            return arFunctor(ritem);
        }
        return BSContainer::Continue;
    }

    BGSInventoryItem& ritem;
    nsContainerMenu::BatteryCollector& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's (read from its other instances,
// such as 0x140b0eed0, where the functor can answer Stop). Each container object is passed to the functor; an answer
// other than Continue ends the walk and is returned.
template <>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerObjectVisitor>(
    const ContainerObjectVisitor& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != BSContainer::Continue)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_141268480
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
