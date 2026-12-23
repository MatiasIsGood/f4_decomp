// src/f4staging/f4blk_140e80000_a_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140e8a690
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140e8a690 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// The lambdas are the one AIProcess::ForEachEquippedWeapon wraps its functor in and AIProcess::GenerateStanceData's.

// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, the closures' members,
// layouts)

// The heap allocator's accessor, which BSTArray.h declares, with the body of the game's own copy (0x1400248f0); the
// game's code inlines it.// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

// src: PDB 1.10.155 (the enumerator used here)
enum ENUM_FORM_ID
{
    WEAP_ID = 0x2B
};

// src: PDB 1.10.155 (the virtual destructor, the form type member and GetFormType; the size, 0x20); a private stand-in
// until include/ has it
class TESForm
{
public:
    virtual ~TESForm();

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }

private:
    uint8_t unknown008[0x12];
    unsigned char cFormType;
    uint8_t unknown01b[0x5];
};

class Actor;
class TESObjectWEAP;
class BGSEquipSlot;

// src: PDB 1.10.155 (members, QObject); a private stand-in until include/ has it
class BGSObjectInstance
{
public:
    TESForm* QObject() const { return pObject; }

    TESForm* pObject;

private:
    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PDB 1.10.155 (member)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PDB 1.10.155 (member, the conversion)
template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PDB 1.10.155 (the class); a private stand-in until include/ has it
class EquippedItemData
{
};

// src: PDB 1.10.155 (base, GenerateFireLocationData and its parameters); a private stand-in until include/ has it
class EquippedWeaponData : public EquippedItemData
{
public:
    void GenerateFireLocationData(const Actor& arActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon,
                                  BGSEquipIndex aEquipIndex);
};

// src: PDB 1.10.155 (members, QItem, QEquipIndex and QData, with the bodies of their copies 0x140012220, 0x1406636d0,
// 0x140663670); a private stand-in until include/ has it
class EquippedItem
{
public:
    const BGSObjectInstance& QItem() const { return Item; }
    BGSEquipIndex QEquipIndex() const { return EquipIndex; }
    EquippedItemData* QData() const { return spData; }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

// src: PDB 1.10.155 (base, QWeapon and QData, with the bodies of their copies 0x140170550, 0x140663680); a private
// stand-in until include/ has it
class EquippedWeapon : public EquippedItem
{
public:
    const BGSObjectInstanceT<TESObjectWEAP>& QWeapon() const
    {
        return static_cast<const BGSObjectInstanceT<TESObjectWEAP>&>(QItem());
    }
    EquippedWeaponData* QData() const { return static_cast<EquippedWeaponData*>(EquippedItem::QData()); }
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the comparison, dereference and increment with their
// parameters); the copy constructor member-wise and the destructor empty
template <class T>
class BSTArrayConstIterator
{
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

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: QEmpty, begin and end); the inline members with
// their bodies as the template defines them; an empty array gives null iterators, as the game's own copies of begin and
// end do
template <class T, class BlockAllocator>
class BSTArray : public BlockAllocator, public BSTArrayBase
{
public:
    // BSTArrayBase's QEmpty in the PDB, which the shared header does not declare, with the body of its copy 0x140014810
    bool QEmpty() const { return size == 0; }

    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(QEmpty() ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }
};

// src: PDB 1.10.155 (members); a private stand-in until include/ has it
class MiddleHighProcessData
{
public:
    uint8_t unknown000[0x280];
    BSSpinLock EquippedItemsLock;
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};

class MiddleLowProcessData;

// src: PDB 1.10.155 (members, GetEquippedItemArrayLock and GetEquippedItemArray with the bodies of their copies
// 0x140e7ace0 and 0x140e7ad00, the member template ForEachEquippedItem and its parameters); a private stand-in until
// include/ has it
class AIProcess
{
public:
    BSSpinLock* GetEquippedItemArrayLock() const { return pMiddleHigh ? &pMiddleHigh->EquippedItemsLock : 0; }
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* GetEquippedItemArray() const
    {
        return pMiddleHigh ? &pMiddleHigh->EquippedItems : 0;
    }

    template <class Filter>
    BSContainer::ForEachResult ForEachEquippedItem(unsigned char aeFormType, const Filter& arFunctor) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor, its call operator with its parameter;
// the closure's name is ours): GenerateStanceData's lambda, which has each equipped weapon's data generate its fire
// location for the actor
struct FireLocationGenerator
{
    FireLocationGenerator(const Actor& arActor) : arActor(arActor) {}

    BSContainer::ForEachResult operator()(const EquippedWeapon& arEquippedWeapon) const
    {
        arEquippedWeapon.QData()->GenerateFireLocationData(arActor, arEquippedWeapon.QWeapon(),
                                                           arEquippedWeapon.QEquipIndex());
        return BSContainer::Continue;
    }

    const Actor& arActor;
};

// src: PDB 1.10.155 (the closure's member in its order and kind, its constructor, its call operator with its parameter;
// the closure's name is ours): the lambda AIProcess::ForEachEquippedWeapon wraps the given functor in, which passes each
// equipped item of the weapon form type on as an equipped weapon
struct EquippedWeaponForwarder
{
    EquippedWeaponForwarder(const FireLocationGenerator& arFunctor) : arFunctor(arFunctor) {}

    BSContainer::ForEachResult operator()(const EquippedItem& arEquippedItem) const
    {
        return arFunctor(static_cast<const EquippedWeapon&>(arEquippedItem));
    }

    const FireLocationGenerator& arFunctor;
};

// The instance is written as its explicit specialization; the body is the template's. Under the equipped item array's
// lock, each equipped item of the given form type is passed to the functor while it answers Continue.
template <>
BSContainer::ForEachResult AIProcess::ForEachEquippedItem<EquippedWeaponForwarder>(
    unsigned char aeFormType, const EquippedWeaponForwarder& arFunctor) const
{
    BSContainer::ForEachResult result = BSContainer::Continue;
    BSAutoLock<BSSpinLock> locker(GetEquippedItemArrayLock());
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>* pitems = GetEquippedItemArray();
    if (pitems)
    {
        for (const EquippedItem& item : *pitems)
        {
            if (item.QItem().QObject()->GetFormType() == aeFormType)
            {
                result = arFunctor(item);
                if (result != BSContainer::Continue)
                    break;
            }
        }
    }
    return result;
}
}   // namespace f4m_140e8a690
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
