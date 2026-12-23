// src/f4staging/f4blk_140b00000_f_f4_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTEventSink.h"

// @f4 0x140b0fab0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_140b0fab0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140b0fab0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    unsigned char unknown020[0x48];
};

template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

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

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer())); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(QBuffer()) + size); }
};

template <class TEvent>
class BSTEventSource
{
private:
    BSSpinLock mLock;  // 00
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;  // 08
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;  // 20
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;  // 38
    unsigned char cNotifying;  // 50
};

struct InvInterfaceStateChangeEvent;
struct InventoryUserUIInterfaceEntry;

struct BSPointerHandleStandIn
{
    unsigned int iBits;
};

namespace ContainerMenuBase
{
    class IValidFunc
    {
    public:
        virtual bool operator()(const TESBoundObject* apObject) const = 0;
    };
    class ItemSorter;
}

namespace InventoryUserUIUtils
{
    bool ShouldPerformPartialUpdate(const TESBoundObject* apObject, const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, bool abUpdateWeaponData, bool abUpdateArmorData);
}

class InventoryUserUIInterface;

// The first lambda of UpdateInventory_Partial (no captures) as a closure at namespace scope; its call operator is declared only.
// Its RemoveEntries instance has no shared-map name, so it is reached through the non-template overload FUN_140b0f990.
struct RemoveMissingObjects
{
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const;
};

// The second and third lambdas as closures named as the shared map names the game's lambda types, with the captures the game builds on its stack;
// their call operators are declared only (they run inside the called RemoveEntries / AddEntries instances).
class lambda_1726fa33ba5fe02f2861e3f0136c0e87
{
public:
    bool operator()(const InventoryUserUIInterfaceEntry& arEntry) const;
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA;
    bool& weapon;
    bool& armor;
    lambda_1726fa33ba5fe02f2861e3f0136c0e87(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& aItems, bool& abWeapon, bool& abArmor) : arUpdateItemsA(aItems), weapon(abWeapon), armor(abArmor) {}
};

class lambda_7fe1c1d2ea0b83bb8783bb95b160ac89
{
public:
    bool operator()(const TESBoundObject* apObject) const;
    const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA;
    bool& weapon;
    bool& armor;
    const ContainerMenuBase::IValidFunc& arValidationFunc;
    lambda_7fe1c1d2ea0b83bb8783bb95b160ac89(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& aItems, bool& abWeapon, bool& abArmor, const ContainerMenuBase::IValidFunc& aValid) : arUpdateItemsA(aItems), weapon(abWeapon), armor(abArmor), arValidationFunc(aValid) {}
};

class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent>
{
public:
    template <class TValidFunc, class TSortFunc>
    void UpdateInventory_Partial(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, const TValidFunc& arValidationFunc, const TSortFunc& arSortingFunc);

    template <class TPredicate>
    void RemoveEntries(const TPredicate& arPredicate);

    void FUN_140b0f990(const RemoveMissingObjects& arPredicate);

    template <class TPredicate, class TSortFunc>
    void AddEntries(const TPredicate& arPredicate, const TSortFunc& arSortingFunc);

    BSPointerHandleStandIn hInventoryRef;  // 58
    BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator> StackedEntriesA;  // 60
    bool bEntriesInvalid;  // 78
};

template <>
void InventoryUserUIInterface::UpdateInventory_Partial<ContainerMenuBase::IValidFunc, ContainerMenuBase::ItemSorter>(const BSTArray<const TESBoundObject*, BSTArrayHeapAllocator>& arUpdateItemsA, const ContainerMenuBase::IValidFunc& arValidationFunc, const ContainerMenuBase::ItemSorter& arSortingFunc)
{
    bool shouldUpdateWeaponData = false;
    bool shouldUpdateArmorData = false;
    for (BSTArrayConstIterator<const TESBoundObject*> iter = arUpdateItemsA.begin(), iterEnd = arUpdateItemsA.end(); iter != iterEnd; ++iter)
    {
        if (*iter)
        {
            shouldUpdateWeaponData = shouldUpdateWeaponData || (*iter)->cFormType == 0x2b || (*iter)->cFormType == 0x1d;
            shouldUpdateArmorData = shouldUpdateArmorData || (*iter)->cFormType == 0x1d;
        }
    }

    FUN_140b0f990(RemoveMissingObjects());
    RemoveEntries(lambda_1726fa33ba5fe02f2861e3f0136c0e87(arUpdateItemsA, shouldUpdateWeaponData, shouldUpdateArmorData));
    AddEntries(lambda_7fe1c1d2ea0b83bb8783bb95b160ac89(arUpdateItemsA, shouldUpdateWeaponData, shouldUpdateArmorData, arValidationFunc), arSortingFunc);
    bEntriesInvalid = false;
}
}   // namespace f4m_140b0fab0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
