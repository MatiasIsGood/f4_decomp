// src/f4staging/f4blk_140b10000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <memory>
#include <new>

// @f4 0x140b110b0
namespace f4m_140b110b0 {
namespace Scaleform {
namespace GFx {
class Movie;
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// The movie's calls into the game.  src: PC_PDB_2019 (class name)
class FunctionHandler {
public:
    // The arguments of one call.  src: PC_PDB_2019 (class name)
    struct Params;
};
}  // namespace GFx
}  // namespace Scaleform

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
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x2b0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad2F0[0x50];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (vtable entry names)
    virtual void UpdateModSlotList();
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);

public:
    uint8_t pad340[0x4d0];
};

// The menu that cooks food.  src: PC_PDB_2019 (class name)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);

private:
    void FindValidRecipesAndCategories();
};

// Registers the menu's parts: the examine menu's, then the recipes and their categories, the slot list, cooking
// mode, and the labels of the category and recipe lists, and the slot mode.
// src: PC_PDB_2019 0x140b110b0
void CookingMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    FindValidRecipesAndCategories();
    UpdateModSlotList();
    menuObj.Invoke("CookingMode");
    Scaleform::GFx::Value gfxlabel("$CATEGORIES");
    menuObj.Invoke("SetModSlotsLabel", 0, &gfxlabel, 1);
    gfxlabel = "$RECIPES";
    menuObj.Invoke("SetModsLabel", 0, &gfxlabel, 1);
    menuObj.Invoke("InventoryModeToSlotsMode");
}
}   // namespace f4m_140b110b0

// @f4 0x140b11330
namespace f4m_140b11330 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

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


class TESBoundObject;

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: the object
// and its stacks)
class BGSInventoryItem {
public:
    BGSInventoryItem() : object(0), stacks(0) {}
    // src: PC_PDB_2019 (bound name)
    ~BGSInventoryItem();
    TESBoundObject* object;
    void* stacks;
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// The item card helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound name)
    void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& infoObj, const BGSInventoryItem& item, unsigned int stack,
        BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> >& compareItems, bool forceArmor);
}

// The movie's names ("InfoObj", "RefreshItemCard").  src: reasoned
extern const char DAT_142d1bc98[];
extern const char DAT_142d1bca0[];

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    BGSInventoryItem* GetModdedInventoryItem();

public:
    uint8_t pad40[0x488];
    Scaleform::GFx::Value ItemInfoList;   // +4C8
    uint8_t pad4E8[0x328];
};

// The cooking menu.  src: PC_PDB_2019 (class name and layout)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateItemCard(bool abCompare);

public:
    uint8_t pad810[0x18];
    bool bFilledModSlots;         // +828
    bool bSelectedValidRecipe;   // +829
};

// Fills the item card with the selected recipe's item, or an empty card, and asks the movie to show it.
// src: PC_PDB_2019 0x140b11330
void CookingMenu::UpdateItemCard(bool abCompare)
{
    BSScrapArray<BSTTuple<const BGSInventoryItem*, unsigned int> > compareItems;
    if (bSelectedValidRecipe && GetModdedInventoryItem()) {
        Scaleform::GFx::Value infoObj;
        ItemInfoList.GetMember(DAT_142d1bc98, &infoObj);
        BGSInventoryItem emptyItem;
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, *GetModdedInventoryItem(), 0, compareItems, false);
        menuObj.Invoke(DAT_142d1bca0);
    } else {
        Scaleform::GFx::Value infoObj;
        ItemInfoList.GetMember(DAT_142d1bc98, &infoObj);
        BGSInventoryItem emptyItem;
        InventoryUserUIUtils::PopulateItemCardInfo_Helper(infoObj, emptyItem, 0, compareItems, false);
        menuObj.Invoke(DAT_142d1bca0);
    }
}
}   // namespace f4m_140b11330

// @f4 0x140b114b0
namespace f4m_140b114b0 {
class BGSKeyword;
class TESBoundObject;

namespace Scaleform
{
namespace GFx
{
// A Scaleform value: an object interface, a type tag and the data.
class Value
{
public:
    enum ValueType
    {
        VT_Undefined = 0x00,
        VT_Int = 0x03,
        VT_DisplayObject = 0x0a,
        VT_ManagedBit = 0x40,
        VT_TypeMask = 0x8f
    };

    class ObjectInterface
    {
    public:
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, unsigned __int64 nargs, bool isdobj);
        bool RemoveElements(void* pdata, unsigned idx, int count);
        void ObjectRelease(Value* val, void* pobj);
    };

    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(nullptr), Type(VT_Int) { mValue.IValue = v; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    bool IsDisplayObject() const { return (Type & VT_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }
    void SetInt(int v)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Int;
        mValue.IValue = v;
    }
    void SetUndefined()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    bool GetMember(const char* name, Value* pval) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& val)
    {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = nullptr)
    {
        return pObjectInterface->Invoke(mValue.pData, presult, name, nullptr, 0, IsDisplayObject());
    }
    bool ClearElements() { return pObjectInterface->RemoveElements(mValue.pData, 0, -1); }

    ObjectInterface* pObjectInterface;
    unsigned Type;
    union ValueUnion
    {
        int IValue;
        unsigned UIValue;
        void* pData;
    } mValue;
    unsigned __int64 DataAux;
};
}
}

// The filter keywords of a recipe.
class BGSTypedKeywordValueArray9
{
public:
    void* pArray;
    unsigned int uiSize;
};

// A cooking recipe: its created item and its filter keywords.
class BGSConstructibleObject : public TESForm
{
public:
    unsigned char formComponents[0x40];
    TESForm* pCreatedItem;   // 0x60
    BGSKeyword* pBenchKeyword;   // 0x68
    unsigned int uiData;   // 0x70
    BGSTypedKeywordValueArray9 FilterKeywords;   // 0x78
};

class WorkbenchMenuBase
{
public:
    // One entry of the mod list (0x38 bytes).
    struct ModChoiceData
    {
        ~ModChoiceData();

        unsigned char data[0x38];
    };

    virtual ~WorkbenchMenuBase();
};

class CookingMenu;

// Adds the mod choices of one recipe whose filter keyword matches the current slot.
struct AddRecipeModChoices
{
    const BGSKeyword** ppslot;
    BGSConstructibleObject** ppobj;
    TESBoundObject** ppcreated;
    CookingMenu* pmenu;
};

// Adds one mod choice to the menu's entry list.
struct AddModChoiceEntry
{
    CookingMenu* pmenu;
    Scaleform::GFx::Value* pentryList;
    TESBoundObject** pplastBuiltItem;
    unsigned int* puiindex;
};

// Orders the mod choices.
struct ModChoiceLess
{
};

// The out-of-line callees below are template instances over the original source's lambdas, which cannot be spelled
// here, so they keep their placeholder names; the real name of each is on the line above it.
// BGSTypedKeywordValueArray<9>::ForEachKeyword<lambda>
void FUN_140b13630(BGSTypedKeywordValueArray9* pkeywords, AddRecipeModChoices& visitor);
// ArrayPartitionRecursive<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator>
unsigned int FUN_140b12fd0(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& array, const ModChoiceLess& less, unsigned int uiLow, unsigned int uiHigh);
// ArrayQuickSortRecursive<WorkbenchMenuBase::ModChoiceData, lambda, BSTArrayHeapAllocator>
void FUN_140b131e0(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& array, const ModChoiceLess& less, unsigned int uiLow, unsigned int uiHigh);
// the entry-adding lambda's operator() of CookingMenu::UpdateModChoiceList
int FUN_140b121b0(AddModChoiceEntry* visitor, WorkbenchMenuBase::ModChoiceData& choice);

class ExamineMenu : public WorkbenchMenuBase
{
protected:
    const BGSKeyword* GetCurrentSlotKeyword();
    virtual void UpdateModChoiceList();

public:
    unsigned char menuData[0x2c8];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;   // 0x2d0
    unsigned int uiModChoiceIndex;   // 0x2e8
    unsigned char examineData[0x1fc];
    Scaleform::GFx::Value MenuObj;   // 0x4e8
    unsigned char inventoryData[0x40];
    TESBoundObject* pLastBuiltItem;   // 0x548
    unsigned char lastBuiltData[0x8];
    bool bModChoicesUpdated;   // 0x558
    unsigned char extraData[0x2b7];
};

class CookingMenu : public ExamineMenu
{
protected:
    virtual void UpdateModChoiceList();

public:
    BSTArray<BGSConstructibleObject*, BSTArrayHeapAllocator> AvailableRecipes;   // 0x810
    bool bFilledModSlots;   // 0x828
    bool bSelectedValidRecipe;   // 0x829
};

// The bound object a recipe creates, if it creates one.
// Q14: takes the recipe pointer by const reference so the field is reloaded after the virtual call, as in the game.
inline TESBoundObject* GetCreatedBoundObject(BGSConstructibleObject* const& rpobj)
{
    if (rpobj->pCreatedItem && rpobj->pCreatedItem->IsBoundObject())
        // TESBoundObject is only forward-declared in the shared headers, so the downcast cannot be a static_cast yet.
        return reinterpret_cast<TESBoundObject*>(rpobj->pCreatedItem);
    return nullptr;
}

// Sorts the mod choices (the top level of the game's quick sort, inlined).
inline void SortModChoices(BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& rArray, const ModChoiceLess& less)
{
    unsigned int uiCount = rArray.size;
    if (uiCount > 1)
    {
        unsigned int uiHigh = uiCount - 1;
        if (uiHigh != 0)
        {
            unsigned int uiPivot = FUN_140b12fd0(rArray, less, 0, uiHigh);
            if (uiPivot != 0)
                FUN_140b131e0(rArray, less, 0, uiPivot - 1);
            if (uiPivot < rArray.size - 1)
                FUN_140b131e0(rArray, less, uiPivot + 1, uiHigh);
        }
    }
}

// src: PC_PDB_2019 0x140b114b0
void CookingMenu::UpdateModChoiceList()
{
    TESBoundObject* plastBuiltItem = pLastBuiltItem;
    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator>& rModChoices = ModChoiceArray;  // Q14: one reference keeps the array base in a register

    if (rModChoices.data)
    {
        WorkbenchMenuBase::ModChoiceData* pchoice = static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data);
        unsigned int uiCount = rModChoices.size;  // Q14: count cached before the destructor loop
        for (unsigned int i = 0; i < uiCount; ++i)
            pchoice[i].~ModChoiceData();
        rModChoices.Deallocate();
        rModChoices.size = 0;
    }

    const BGSKeyword* pslot = GetCurrentSlotKeyword();
    if (!pslot)
        return;

    // Q14: begin and end written as the array's inlined begin()/end() pair, which gives the game's out-of-line else blocks
    BGSConstructibleObject** pit = nullptr;
    if (AvailableRecipes.size)
        pit = static_cast<BGSConstructibleObject**>(AvailableRecipes.data);
    BGSConstructibleObject** pend = !AvailableRecipes.size ? nullptr : static_cast<BGSConstructibleObject**>(AvailableRecipes.data) + AvailableRecipes.size;
    for (; pit != pend; ++pit)
    {
        BGSConstructibleObject* apObj = *pit;
        TESBoundObject* pcreatedObj = GetCreatedBoundObject(apObj);
        if (pcreatedObj)
        {
            AddRecipeModChoices visitor = { &pslot, &apObj, &pcreatedObj, this };
            FUN_140b13630(&apObj->FilterKeywords, visitor);
        }
    }

    SortModChoices(rModChoices, ModChoiceLess());  // Q14: comparator passed as a temporary (zeroed byte, shared stack slot)

    Scaleform::GFx::Value gfxselectedIndex(0);
    Scaleform::GFx::Value entryList;
    MenuObj.GetMember("entryList", &entryList);
    entryList.ClearElements();

    unsigned int uiindex = 0;
    uiModChoiceIndex = 0;
    if (pslot)  // Q14: repeated check, kept because the game's code tests pslot again here
    {
        AddModChoiceEntry visitor = { this, &entryList, &plastBuiltItem, &uiindex };
        // Q14: same inlined begin()/end() form as the recipe loop above
        WorkbenchMenuBase::ModChoiceData* pchoice = nullptr;
        if (rModChoices.size)
            pchoice = static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data);
        WorkbenchMenuBase::ModChoiceData* pchoiceEnd = !rModChoices.size ? nullptr : static_cast<WorkbenchMenuBase::ModChoiceData*>(rModChoices.data) + rModChoices.size;
        for (; pchoice != pchoiceEnd; ++pchoice)
        {
            if (FUN_140b121b0(&visitor, *pchoice) != 1)
                break;
        }
    }

    MenuObj.SetMember("entryList", entryList);
    MenuObj.Invoke("InvalidateData");
    gfxselectedIndex.SetInt(uiModChoiceIndex);
    MenuObj.SetMember("selectedIndex", gfxselectedIndex);
    bModChoicesUpdated = true;
    entryList.SetUndefined();
}
}   // namespace f4m_140b114b0

// @f4 0x140b11810
namespace f4m_140b11810 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        bool RemoveElements(void* data, unsigned int index, int count);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value& operator=(const Value& src)
    {
        if (this != &src) {
            if (IsManagedValue()) {
                ReleaseManagedValue();
            }
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue()) {
                AcquireManagedValue(src);
            }
        }
        return *this;
    }
    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result = 0) { return Invoke(name, result, 0, 0); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The kinds of forms.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kARMO = 0x1d,
    kMISC = 0x23,
    kWEAP = 0x2b,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(data) + size; }
};

class NiAVObject;
class BGSKeyword;
class BGSComponent;

// A form and a count.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    A first;
    B second;
};


// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                                     // +20
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public IMenu {
public:
    uint8_t pad40[0x400];
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;   // +440
    uint8_t pad458[0xb0];
    Scaleform::GFx::Value ModSlotList;                                 // +508
    uint8_t pad528[0x2e8];
};

class CookingMenu;

// The lambda that adds one modification slot to the list, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_a56343be926347fb7db98628a45fd6f6_ {
    CookingMenu* menu;
    Scaleform::GFx::Value& entryList;
    BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& slot)
    {
        return FUN_140b125d0(slot);
    }
    // _lambda_a56343be926347fb7db98628a45fd6f6_::operator()  // src: PC_PDB_2019 0x140b125d0
    BSContainer::ForEachResult FUN_140b125d0(BSTTuple<NiAVObject*, const BGSKeyword*> slot);
};

// The cooking station menu.  src: PC_PDB_2019 (class name)
class CookingMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateModSlotList();

public:
    uint8_t pad810[0x18];
    bool bFilledModSlots;                                              // +828  src: PC_PDB_2019 (field name)
};

// Fills the cooking station's slot list once: one entry for each slot object, then selects the first and redraws
// the list.
// src: PC_PDB_2019 0x140b11810
void CookingMenu::UpdateModSlotList()
{
    if (!bFilledModSlots) {
        Scaleform::GFx::Value entryList;
        if (ModSlotList.GetMember("entryList", &entryList)) {
            entryList.RemoveElements(0);
            {
                _lambda_a56343be926347fb7db98628a45fd6f6_ lambda = { this, entryList };
                BSContainer::ForEachResult result = BSContainer::kContinue;
                BSTTuple<NiAVObject*, const BGSKeyword*>* it = SlotObjects.begin();
                BSTTuple<NiAVObject*, const BGSKeyword*>* end = SlotObjects.end();
                for (; it != end; ++it) {
                    result = lambda(*it);
                    if (result != BSContainer::kContinue) {
                        break;
                    }
                }
            }
            ModSlotList.SetMember("entryList", entryList);
            ModSlotList.SetMember("selectedIndex", Scaleform::GFx::Value(0));
            ModSlotList.Invoke("InvalidateData");
        }
        bFilledModSlots = true;
    }
}
}   // namespace f4m_140b11810

// @f4 0x140b11fb0
namespace f4m_140b11fb0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b11fb0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESForm;
class TESBoundObject;
class TESObjectREFR;
class BGSConstructibleObject;
class BGSPerk;
class BSGFxShaderFXTarget;
class ButtonHintBar;
class ExtraDataList;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

namespace Scaleform {
namespace GFx {
class Movie;

// A value passed between the game and a Flash movie.  src: PC_PDB_2019 Scaleform::GFx::Value (layout)
class Value {
public:
    class ObjectInterface;

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uint64_t DataAux;
};
}
}

// A keyword form.  src: PC_PDB_2019 BGSKeyword
class BGSKeyword {
public:
    enum KeywordType {
        KT_NONE = 0
    };

    static BGSKeyword* GetTypedKeywordByIndex(KeywordType aeType, uint16_t ausIndex);
};

// A BSTArray on the heap allocator whose items this function never reaches.
struct Unknown140b11fb0HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    const void* const* vtable;
    bool InputEventHandlingEnabled;
};

// The Flash callback part of a menu.  src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler {
public:
    const void* const* vtable;
    void* pRefCountImpl;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown140b11fb0HUDMode {
    const char* Value;
    bool bHasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    Unknown140b11fb0HeapArray ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    Unknown140b11fb0HeapArray CachedColorFXInfosA;
    Unknown140b11fb0HeapArray CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown140b11fb0HUDMode MenuHUDMode;
};

// A 2-float point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

// A 3x3 rotation.  src: PC_PDB_2019 NiMatrix3
struct NiMatrix3 {
    NiPoint3 entry[3];
};

// A rotation quaternion.  src: PC_PDB_2019 NiQuaternion
struct NiQuaternion {
    float w;
    float x;
    float y;
    float z;
};

// One item of an inventory.  src: PC_PDB_2019 BGSInventoryItem (layout)
struct BGSInventoryItem {
    TESBoundObject* pObject;
    void* spStackData;
};

// A set of strings in a scatter table.  src: PC_PDB_2019 BSTSet<BSFixedString> (layout)
struct Unknown140b11fb0StringSet {
    uint64_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    uint64_t uiAllocSize;
    void* pEntries;
};

// Shows the 3D model of the selected item of a menu.  src: PC_PDB_2019 Inventory3DManager (layout)
class Inventory3DManager : public BSInputEventUser {
public:
    uint8_t bUseBoundForScale : 1;
    uint8_t bStartedZoomThisFrame : 1;
    uint8_t bUseStoredModelPosition : 1;
    uint8_t bRotating : 1;
    uint8_t bModelPositionInScreenCoords : 1;
    uint8_t bCenterOnBoundCenter : 1;
    NiPoint3 ModelPosition;
    float ModelScale;
    __declspec(align(16)) Unknown140b11fb0HeapArray LoadedModelsA;
    NiPoint3 InitialPosition;
    NiPoint3 StoredPostion;
    NiMatrix3 InitialRotation;
    __declspec(align(16)) NiQuaternion StoredRotation;
    NiPoint2 PreviousInput;
    void* spLoadTask;
    TESObjectREFR* pTempRef;
    ExtraDataList* spOriginalExtra;
    const char* str3DRendererName;
    BGSInventoryItem QueuedDisplayItem;
    uint32_t uiItemExtraIndex;
    TESForm* pItemBase;
    uint8_t DisableInputUserCount;
    Unknown140b11fb0StringSet DisableRendererUsers;
    float fStoredXRotation;
    float fZoomDirection;
    float fZoomProgress;
    float MinZoomModifier;
    float MaxZoomModifier;
    uint32_t uiHightlightedPart;
    bool bQueueShowItem;
    bool bMouseRotation;
    bool bPrevUsesCursorFlag;
    bool bPrevUpdateUsesCursorFlag;
    bool AddedLightsToScene;
};

// The event source of an inventory list.  src: PC_PDB_2019 BSTEventSource<BGSInventoryListEvent::Event> (layout)
struct Unknown140b11fb0EventSource {
    BSSpinLock mLock;
    Unknown140b11fb0HeapArray pSinksA;
    Unknown140b11fb0HeapArray pPendingRegistersA;
    Unknown140b11fb0HeapArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// A list of inventory items.  src: PC_PDB_2019 BGSInventoryList (layout)
class BGSInventoryList : public Unknown140b11fb0EventSource {
public:
    Unknown140b11fb0HeapArray DataA;
    float fCachedWeight;
    uint32_t hOwner;
    BSReadWriteLock RWLock;
};

// The base of the workbench menus.  src: PC_PDB_2019 WorkbenchMenuBase (layout)
class WorkbenchMenuBase : public GameMenuBase {
public:
    // One mod or object the menu offers.  src: PC_PDB_2019 WorkbenchMenuBase::ModChoiceData
    struct ModChoiceData {
        ModChoiceData(BGSConstructibleObject* apRecipe, TESBoundObject* apObj, uint8_t aucIndex);
        ModChoiceData(const ModChoiceData& aCopy);
        ~ModChoiceData();

        union {
            BGSMod::Attachment::Mod* pMod;
            TESBoundObject* pObj;
        };
        const BGSConstructibleObject* pRecipe;
        void* pRequiredItems;
        Unknown140b11fb0HeapArray RequiredPerksA;
        uint8_t cRank;
        uint8_t Index;
    };

    // A BSTArray<ModChoiceData> on the heap allocator.
    struct ModChoiceDataArray {
        void Add(const ModChoiceData& item)
        {
            Unknown140b11fb0Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &allocator;
            uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(ModChoiceData));
            functor.vtable = DAT_142c496c8;
            if (index != 0xffffffff) {
                ModChoiceData* slot = static_cast<ModChoiceData*>(allocator.data) + index;
                if (slot) {
                    new (slot) ModChoiceData(item);
                }
            }
        }

        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    };

    TESObjectREFR* spSharedContainerRef;
    TESObjectREFR* spWorkbenchContainerRef;
    Unknown140b11fb0HeapArray SharedContainersA;
    Inventory3DManager _3DModelManager;
    BGSInventoryList OptimizedAutoBuildInv;
    ModChoiceDataArray ModChoiceArray;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(Inventory3DManager) == 320, "Inventory3DManager");
static_assert(sizeof(BGSInventoryList) == 128, "BGSInventoryList");
static_assert(sizeof(WorkbenchMenuBase::ModChoiceData) == 56, "ModChoiceData");
static_assert(offsetof(WorkbenchMenuBase, ModChoiceArray) == 720, "ModChoiceArray");


namespace BSContainer {
// What a ForEach callback asks for next.  src: PC_PDB_2019 BSContainer::ForEachResult
enum ForEachResult {
    kStop,
    kContinue
};
}

// The cooking menu's lambda: adds a mod choice for the object when the keyword is the one it looks for.
// src: PC_PDB_2019 0x140b11fb0
struct Unknown140b11fb0Lambda {
    BSContainer::ForEachResult FUN_140b11fb0(BGSKeyword* apKeyword) const;

    BGSKeyword** ppKeyword;
    BGSConstructibleObject** ppRecipe;
    TESBoundObject** ppObject;
    WorkbenchMenuBase* pMenu;
};

BSContainer::ForEachResult Unknown140b11fb0Lambda::FUN_140b11fb0(BGSKeyword* apKeyword) const
{
    bool added = false;
    if (apKeyword == *ppKeyword) {
        WorkbenchMenuBase::ModChoiceData kdata(*ppRecipe, *ppObject, 0);
        pMenu->ModChoiceArray.Add(kdata);
        added = true;
    }
    return added ? BSContainer::kStop : BSContainer::kContinue;
}
}   // namespace f4m_140b11fb0
