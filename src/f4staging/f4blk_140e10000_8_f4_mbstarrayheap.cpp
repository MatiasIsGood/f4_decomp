// src/f4staging/f4blk_140e10000_8_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e18950
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140e18950 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambda is the one PreloadWornItemEnchantsVisitor's call operator (inlined here) passes to
// TESEnchantableForm::ForEachEnchantingOnForm for each worn item.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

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

// The heap allocator's const buffer accessor, which BSTArray.h declares, with the body of the game's own copy
// (0x1400248f0); the game's code inlines it.// src: PDB 1.10.155 (member, the constructors, the destructor, dereference, increment and the comparison with their
// parameters); the copy constructor member-wise and the destructor empty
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

    // Each item is passed to the functor until it answers anything but Continue, which is then returned.
    template <class ItemFunctor>
    BSContainer::ForEachResult ForEach(const ItemFunctor& functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayConstIterator<T> it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::Continue)
                break;
        }
        return result;
    }
};

// src: PDB 1.10.155 (member, GetPtr, operator->)
template <class T>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (the virtual destructor, the base); private stand-ins until include/ has them
class TESForm
{
public:
    virtual ~TESForm();
};

class TESBoundObject : public TESForm
{
};

class TBO_InstanceData;

// src: PDB 1.10.155 (GetInstanceData); a private stand-in until include/ has it
class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

// src: PDB 1.10.155 (members, the nested stack with its extra data, IsEquipped with its parameter); a private stand-in
// until include/ has it
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        uint8_t unknown000[0x18];
        BSTSmartPointer<ExtraDataList> spExtra;  // 18
    };

    bool IsEquipped(unsigned int auiStackID) const;

    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;  // 08
};

// src: PDB 1.10.155 (LockForRead, UnlockRead; the size); a private stand-in until include/ has it
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (Lock and Unlock): the read-lock policy of the shared BSAutoLock; the parameter name is ours
template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

// src: PDB 1.10.155 (members, the member template ForEach (its overload for a const functor) with its parameter); a
// private stand-in until include/ has it
class BGSInventoryList
{
public:
    // Every item is passed to the functor under the list's lock (read).
    template <class ItemFunctor>
    void ForEach(const ItemFunctor& arFunctor) const
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(RWLock);
        DataA.ForEach(arFunctor);
    }

    uint8_t unknown000[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;  // 58
    uint8_t unknown070[0x8];
    mutable BSReadWriteLock RWLock;  // 78
};

// src: PDB 1.10.155 (pInventoryList, the member template ForEachEquippedItem with its parameter); a private stand-in
// until include/ has it
class TESObjectREFR
{
public:
    template <class ItemFunctor>
    void ForEachEquippedItem(ItemFunctor& arFunctor) const;

    uint8_t unknown000[0xF8];
    BGSInventoryList* pInventoryList;  // F8
    uint8_t unknown100[0x10];
};

class EnchantmentItem;

namespace
{
// src: PDB 1.10.155 (the closure (no captures), its call operator with its parameter type; the closure's name and the
// parameter name are ours): PreloadWornItemEnchantsVisitor's lambda over the item's enchantments, passed to
// ForEachEnchantingOnForm, which calls it. With no captures, building the closure stores nothing, as the game's code
// shows; the empty constructor says so.
struct EnchantmentPreloader
{
    EnchantmentPreloader() {}

    BSContainer::ForEachResult operator()(EnchantmentItem* apEnchantment) const;
};
}

// TESEnchantableForm::ForEachEnchantingOnForm<EnchantmentPreloader> (src: PDB 1.10.155, the parameter names): an
// instance over the lambda above, which the shared map does not name, called through its placeholder
void FUN_140e18390(TESForm* apForm, const ExtraDataList* apExtra, const TBO_InstanceData* apData,
                   const EnchantmentPreloader& arFunc);

namespace
{
// src: PDB 1.10.155 (the visitor (no members), its call operator with its parameter type; the parameter name is ours):
// for each worn item, its enchantments are handed to the preloading lambda
class PreloadWornItemEnchantsVisitor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        // the item's instance data first: the game's code reads the stack's extra data again after this call
        const TBO_InstanceData* pdata = arItem.spStackData->spExtra->GetInstanceData();
        FUN_140e18390(arItem.pObject, arItem.spStackData->spExtra.GetPtr(), pdata, EnchantmentPreloader());
        return BSContainer::Continue;
    }
};
}

// The instance is written as its explicit specialization; the body is the template's: every item of the inventory
// that is equipped is passed to the functor.
template <>
void TESObjectREFR::ForEachEquippedItem<PreloadWornItemEnchantsVisitor>(PreloadWornItemEnchantsVisitor& arFunctor) const
{
    if (pInventoryList)
    {
        pInventoryList->ForEach([&arFunctor](const BGSInventoryItem& arItem) -> BSContainer::ForEachResult {
            if (arItem.IsEquipped(0))
                arFunctor(arItem);
            return BSContainer::Continue;
        });
    }
}
}   // namespace f4m_140e18950
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
