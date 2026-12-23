// src/f4staging/f4blk_1401a0000_9_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <utility>

// @f4 0x1401a9550
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1401a9550 {
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one BGSInventoryItem::GetEquippedSlots passes to this ForEachStack instance and the one inside it.
// The shared header's own switch: it declares the allocator functor's virtual destructor and const members, which
// the game's code uses (the functor's vtable reset after each addition).
#define BSTARRAY_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function name; class, base, member, method, parameter, local and enumerator names, the closures'
// members, layouts)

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

class ScrapHeap;

// src: PDB 1.10.155 (members, QAllocSize and QBuffer); a private stand-in until include/ has it
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QAllocSize, Add, AddUninitialized and their
// parameter); the inline members with their bodies as the template defines them, after the game's own copies of this
// instance's Add and AddUninitialized (0x1401aa390, 0x1401aa430)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& amValue)
    {
        unsigned int index = AddUninitialized();
        new (static_cast<T*>(this->QBuffer()) + index) T(std::move(amValue));
        return index;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (base)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Release and its parameter, with the body of the game's own copy 0x1400124b0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the destructor, GetPtr and the dereference); the destructor with the body of the game's
// own copy 0x140010c50
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T& operator*() const { return *pPtr; }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0; the size, 0x10); a private stand-in until include/ has it
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x20); a private stand-in until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

private:
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESObject : public TESForm
{
};

// src: PDB 1.10.155 (base); a private stand-in until include/ has it
class TESBoundObject : public TESObject
{
};

// src: PDB 1.10.155 (members, the constructor from an object and its instance data; the destructor is the compiler's);
// a private stand-in until include/ has it
class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
};

class BGSEquipSlot;

// src: PDB 1.10.155 (GetEquipSlot with an object and a slot index); a private stand-in until include/ has it
class BGSEquipType
{
public:
    static const BGSEquipSlot* GetEquipSlot(const BGSObjectInstance& arObject, unsigned int auiSlotIndex);
};

class TBO_InstanceData;

// src: PDB 1.10.155 (GetInstanceData); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PDB 1.10.155 (member, the constructor, QIndex and the static MAX; MAX's value, three slots, is inferred from the
// game's code)
class BGSInventoryEquipSlotIndex
{
public:
    static const unsigned int MAX = 3;

    BGSInventoryEquipSlotIndex(unsigned int auiSlotIndex) : uiSlotIndex(auiSlotIndex) {}

    unsigned int QIndex() const { return uiSlotIndex; }

private:
    unsigned int uiSlotIndex;
};

// src: PDB 1.10.155 (member, the constructor, QSlot and ForEachEquipSlotIndex with their parameters); QSlot with the
// body of the game's own copy 0x1401aa9c0
class BGSInventoryEquipSlots
{
public:
    BGSInventoryEquipSlots(unsigned int auiSlots) : uiSlots(auiSlots) {}

    bool QSlot(unsigned int auiIndex) const { return (uiSlots & (1 << auiIndex)) != 0; }

    // Each slot index the set holds is passed to the functor; the walk stops early when the functor asks it to.
    template <class SlotFunctor>
    BSContainer::ForEachResult ForEachEquipSlotIndex(const SlotFunctor& arFunctor) const
    {
        for (unsigned int i = 0; i < BGSInventoryEquipSlotIndex::MAX; ++i)
        {
            if (QSlot(i) && arFunctor(BGSInventoryEquipSlotIndex(i)) == BSContainer::Stop)
                return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }

private:
    unsigned int uiSlots;
};

// src: PDB 1.10.155 (members, the nested stack with its virtual destructor, members, flag enumerators, QExtra, QNext,
// GetEquipSlots and IsEquipped, ForEachStack and its parameter); a private stand-in until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        enum Flag
        {
            INV_SLOT_MASK = 7
        };

        virtual ~Stack();

        const ExtraDataList& QExtra() const { return *spExtra; }
        const Stack* QNext() const { return spNextStack.GetPtr(); }

        // the equip slots are the stack's low flag bits, as the game's own copies read them (0x1401a4f10, 0x1401aa5b0)
        BGSInventoryEquipSlots GetEquipSlots() const { return BGSInventoryEquipSlots(usFlags & INV_SLOT_MASK); }
        bool IsEquipped() const { return (usFlags & INV_SLOT_MASK) != 0; }

    private:
        uint8_t unknown008[0x8];
        BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spNextStack;
        BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtra;
        uint8_t unknown020[0x4];
        unsigned short usFlags;
        uint8_t unknown026[0x2];
    };

    TESBoundObject* QObject() const { return pObject; }

    template <class StackFunctor>
    BSContainer::ForEachResult ForEachStack(const StackFunctor& arFunctor) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its
// parameter; the closure's name is ours): the inner lambda of GetEquippedSlots' lambda, which adds the object's equip
// slot for each slot index
struct EquipSlotAdder
{
    EquipSlotAdder(BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray, BGSObjectInstance& object)
        : arEquipSlotArray(arEquipSlotArray), object(object)
    {
    }

    BSContainer::ForEachResult operator()(BGSInventoryEquipSlotIndex aSlotIndex) const
    {
        arEquipSlotArray.Add(BGSEquipType::GetEquipSlot(object, aSlotIndex.QIndex()));
        return BSContainer::Continue;
    }

    BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray;
    BGSObjectInstance& object;
};

// src: PDB 1.10.155 (the closure's members in its order and kind, its constructor, its call operator with its parameter
// and local; the closure's name and the captured item's name are ours): GetEquippedSlots' lambda, which gathers the
// equip slots of every equipped stack
struct EquippedSlotGatherer
{
    EquippedSlotGatherer(const BGSInventoryItem* item, BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray)
        : item(item), arEquipSlotArray(arEquipSlotArray)
    {
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem::Stack& arStack) const
    {
        if (arStack.IsEquipped())
        {
            BGSObjectInstance object(item->QObject(), arStack.QExtra().GetInstanceData());
            arStack.GetEquipSlots().ForEachEquipSlotIndex(EquipSlotAdder(arEquipSlotArray, object));
        }
        return BSContainer::Continue;
    }

    const BGSInventoryItem* item;
    BSScrapArray<const BGSEquipSlot*>& arEquipSlotArray;
};

// The instance is written as its explicit specialization; the body is the template's. Each stack of the item is
// passed to the functor while it answers Continue, and its last answer is returned.
template <>
BSContainer::ForEachResult BGSInventoryItem::ForEachStack<EquippedSlotGatherer>(
    const EquippedSlotGatherer& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (const Stack* stack = spStackData.GetPtr(); result == BSContainer::Continue && stack; stack = stack->QNext())
        result = arFunctor(*stack);
    return result;
}
}   // namespace f4m_1401a9550
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
