// src/f4staging/f4blk_140b10000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140b1ec30
namespace f4m_140b1ec30 {
// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10fc0(BSTArrayBase* array);

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class ScrapHeap;

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    __forceinline ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    __forceinline void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    T* GetData() const { return static_cast<T*>(data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            BSContainer::ForEachResult result = functor(*it);
            if (result != BSContainer::kContinue) {
                return result;
            }
        }
        return BSContainer::kContinue;
    }
};


class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSSoundDescriptorForm;

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};
typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> RecipeComponentArray;

// The items of a reference.  src: PC_PDB_2019 (class name)
class BGSInventoryList {
public:
    uint8_t pad00[0x80];
};

// The workbench helpers.  src: PC_PDB_2019 (namespace name)
namespace nsWorkbenchUtils {
    // src: PC_PDB_2019 (bound name)
    void GiveSpareChangeToPlayer(RecipeComponentArray* requiredItems,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& usedItems, TESObjectREFR& container, bool silent);
}

// The player.  src: PC_PDB_2019 (PlayerCharacter* pinstanceS)
extern TESObjectREFR* DAT_145aa4388;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name, virtual order and layout)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        const void* mod;                         // +00
        void* recipe;                            // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    // The selected modification, if any.  src: reasoned (it returns the entry of ModChoiceArray at
    // uiModChoiceIndex)
    virtual ModChoiceData* GetCurrentModChoiceData();

    // src: PC_PDB_2019 (bound names)
    bool GenerateBestRecipe(RecipeComponentArray* requiredItems, const BGSInventoryList& inventory,
        BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> >& itemsToUse);
    void QueueCraftingComponent(TESForm* component);
    void StartCraftingSoundLoop(const BGSSoundDescriptorForm* sound);

protected:
    // src: PC_PDB_2019 (bound names)
    void RemoveItemFromWorkshopContainers(TESBoundObject* object, unsigned int count);
    void UpdateOptimizedAutoBuildInv();

public:
    uint8_t pad08[0xe0];
    TESObjectREFR* spWorkbenchContainerRef;     // +E8  (a NiPointer<TESObjectREFR>)
    uint8_t padF0[0x160];
    BGSInventoryList OptimizedAutoBuildInv;     // +250
    uint8_t pad2D0[0x70];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    void ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound);
};

// Uses up the components of the selected recipe: picks the best items for it, gives back the spare change, removes
// the items from the workshop containers, queues the crafting sounds of the components and refreshes the
// auto-build inventory.
// src: PC_PDB_2019 0x140b1ec30
void ExamineMenu::ConsumeSelectedItems(bool abAutobuild, const BGSSoundDescriptorForm* apConsumeSound)
{
    BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > itemsToUse;
    GenerateBestRecipe(GetCurrentModChoiceData()->requiredItems, OptimizedAutoBuildInv, itemsToUse);
    TESObjectREFR* container = spWorkbenchContainerRef ? spWorkbenchContainerRef : DAT_145aa4388;
    nsWorkbenchUtils::GiveSpareChangeToPlayer(GetCurrentModChoiceData()->requiredItems, itemsToUse, *container, false);
    BSTTuple<TESBoundObject*, unsigned int>* it = itemsToUse.begin();
    BSTTuple<TESBoundObject*, unsigned int>* last = itemsToUse.end();
    for (; it != last; ++it) {
        RemoveItemFromWorkshopContainers(it->first, it->second);
    }
    RecipeComponentArray* components = GetCurrentModChoiceData()->requiredItems;
    if (components) {
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* it = components->begin();
        BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>* end = components->end();
        for (; it != end; ++it) {
            QueueCraftingComponent(it->first);
        }
    }
    if (apConsumeSound) {
        StartCraftingSoundLoop(apConsumeSound);
    }
    UpdateOptimizedAutoBuildInv();
}
}   // namespace f4m_140b1ec30

// @f4 0x140b1edc0
namespace f4m_140b1edc0 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(0), Type(0) {}
    ~Value()
    {
        if (IsManagedValue())
            pObjectInterface->ObjectRelease(this, mValue.pData);
    }

    bool IsManagedValue() const { return (Type >> 6) & 1; }
    bool IsNull() const { return (Type & 0x8F) == 1; }
    bool IsDisplayObject() const { return (Type & 0x8F) == 0xA; }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, unsigned __int64 nargs = 0)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        bool BValue;
    } mValue;
    unsigned __int64 DataAux;
};

}
}

class TESBoundObject;

class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t auiFlags);

    volatile long iRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && _InterlockedDecrement(&pPtr->iRefCount) == 0)
            pPtr->DeleteThis(1);
    }

    T* pPtr;
};

template <class T>
class BSTInstanceDataPointer {
public:
    BSTInstanceDataPointer() : pPtr(0) {}
    ~BSTInstanceDataPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->iRefCount) == 0)
            p->DeleteThis(1);
    }

    T* pPtr;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& aHandleID) const;
};

extern BGSInventoryInterface* DAT_1458d4980;

template <class T, uint32_t N>
class BSTSmallArray {
public:
    const T* QBuffer() const
    {
        if (uiLocal & 0x80000000)
            return (const T*)&Buffer;
        return Buffer.pData;
    }
    const T& operator[](uint32_t i) const { return QBuffer()[i]; }

    uint32_t uiLocal;
    union {
        T* pData;
        T Local[N];
    } Buffer;
    uint32_t uiSize;
};

struct InventoryUserUIInterfaceEntry {
    uint32_t HandleID;
    BSTSmallArray<uint16_t, 4> StackIndex;
};

extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

template <class A, class B>
struct BSTTuple {
    BSTTuple(A a, B b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
    }
    ~BSScrapArray()
    {
        if (data)
        {
            BSScrapArrayAllocator::Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void push_back(const T& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF)
        {
            T* p = (T*)data + index;
            if (p)
                new (p) T(item);
        }
    }

    static void FUN_141b10d00(BSTArrayBase* apArray);
    static void FUN_141b10fc0(BSTArrayBase* apArray);
};

namespace InventoryUserUIUtils {
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arInfoObj, const BGSInventoryItem& arItem, uint32_t auiStackIndex, BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> >& arComparisonItems, bool abForceUpdate);
}

void FUN_14003dba0(const void* apObject, TESBoundObject* apBase, void* apOut);

class ExamineMenu {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0a();
    virtual void Unk0b();
    virtual void Unk0c();
    virtual void Unk0d();
    virtual void Unk0e();
    virtual void Unk0f();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1a();
    virtual void Unk1b();
    virtual void Unk1c();
    virtual void Unk1d();
    virtual void Unk1e();
    virtual void Unk1f();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual const void* GetCurrentObjectExtra();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void UpdateModdedInventoryItem();

protected:
    virtual void UpdateItemCard(bool abCompare);

    int GetSelectedIndex() const;
    bool GetCurrentModSelected();
    void GetInitialInstanceData(BSTSmartPointer<TBO_InstanceData>& arspData);

    const BGSInventoryItem* GetModdedInventoryItem()
    {
        if (!ModdedInventoryItem.pObject)
            UpdateModdedInventoryItem();
        return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
    }

public:
    char pad08[0x18];
    Scaleform::GFx::Value MenuObj;
    char pad40[0x2f8 - 0x40];
    void* pCompareItem;
    char pad300[0x3d0 - 0x300];
    InventoryUserUIInterfaceEntry* pEntries;
    uint32_t uiCapacity;
    uint32_t uiPad3dc;
    uint32_t uiEntryCount;
    uint32_t uiPad3e4;
    bool bEntriesLocked;
    char pad3e9[0x4c8 - 0x3e9];
    Scaleform::GFx::Value ItemInfoList;
    char pad4e8[0x548 - 0x4e8];
    BGSInventoryItem ModdedInventoryItem;
};

void ExamineMenu::UpdateItemCard(bool abCompare)
{
    bool bCompare = abCompare;
    if (!pCompareItem)
        bCompare = false;
    Scaleform::GFx::Value infoObj;
    ItemInfoList.GetMember("InfoObj", &infoObj);
    int iIndex = GetSelectedIndex();
    const InventoryUserUIInterfaceEntry* pEntry;
    if (!bEntriesLocked && iIndex >= 0 && (uint32_t)iIndex < uiEntryCount)
        pEntry = &pEntries[(uint32_t)iIndex];
    else
        pEntry = &DAT_145a66bb0;
    const BGSInventoryItem* pItem = DAT_1458d4980->RequestInventoryItem(pEntry->HandleID);
    bool bModSelected = GetCurrentModSelected();
    BSTInstanceDataPointer<TBO_InstanceData> spcurrentExtra;
    const void* pExtra = GetCurrentObjectExtra();
    const BGSInventoryItem* pModded = GetModdedInventoryItem();
    if (pExtra && pModded)
        FUN_14003dba0(pExtra, pModded->pObject, &spcurrentExtra);
    BSTSmartPointer<TBO_InstanceData> spinitialExtra;
    GetInitialInstanceData(spinitialExtra);
    const BGSInventoryItem* pCurrent = GetModdedInventoryItem();
    if (!infoObj.IsNull() && pCurrent && pItem)
    {
        BSScrapArray<BSTTuple<const BGSInventoryItem*, uint32_t> > comparisonItems;
        if (bCompare && !bModSelected)
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pItem, pEntry->StackIndex[0]));
        else
            comparisonItems.push_back(BSTTuple<const BGSInventoryItem*, uint32_t>(pCurrent, 0));
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, *GetModdedInventoryItem(), 0, comparisonItems, true);
    }
    MenuObj.Invoke("RefreshItemCard");
}
}   // namespace f4m_140b1edc0
