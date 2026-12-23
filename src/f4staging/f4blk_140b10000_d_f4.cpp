// src/f4staging/f4blk_140b10000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"
#include "BaseFormComponent.h"

// @f4 0x140b1d660
namespace f4m_140b1d660 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }

    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: PC_PDB_2019 (cbuffer, uiinitFence)
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// The counting policy of a counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    // src: PC_PDB_2019 (bound name)
    const BSTSmartPointer& operator=(T* rhs);
    T* ptr;
};

// The extra data of a reference or a stack.  src: PC_PDB_2019 (class name); size src: reasoned (0x28)
class ExtraDataList {
public:
    // src: PC_PDB_2019 (bound names)
    ExtraDataList();
    void CopyList(const ExtraDataList* source);

    uint8_t pad00[0x28];
};

// The kinds of forms.  src: PC_PDB_2019 (enum name); value src: modding community (CommonLibF4)
enum ENUM_FORM_ID {
    kAMMO = 0x2c,
};

// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x12];
    uint8_t formType;         // +1A
};
class TESBoundObject : public TESForm {
};

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 (bound name)
    const ExtraDataList* GetExtraDataAt(unsigned int index) const;
    // One stack of the item.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
    class Stack {
    public:
        uint8_t pad00[0x18];
        BSTSmartPointer<ExtraDataList> spExtra;   // +18
        unsigned int count;                       // +20
    };

    // Sets the object, the count and the extra data of the item.  src: reasoned
    void Set(TESBoundObject* newObject, unsigned int count, ExtraDataList* extra)
    {
        object = newObject;
        if (stackData) {
            stackData->count = count;
        }
        if (stackData) {
            stackData->spExtra = extra;
        }
    }

    TESBoundObject* object;   // +00
    Stack* stackData;         // +08
};

class InventoryUserUIInterfaceEntry;

// The lambda that adds up the counts of an entry's stacks, written as a class named after its type (lambda types
// cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_2b82c6cd2b376296f24f961b4c377aaf_ {
    unsigned int& count;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned (the
// handle +0, the stack indexes as a small array +8)
class InventoryUserUIInterfaceEntry {
public:
    // The entry's first stack.  src: reasoned
    unsigned int GetFirstStack() const
    {
        const uint16_t* stacks = (stackCapacity & 0x80000000) ? localStacks : heapStacks;
        return stacks[0];
    }
    // InventoryUserUIInterfaceEntry::ForEachEntryStack<lambda>  // src: PC_PDB_2019 0x140b2b9a0
    void FUN_140b2b9a0(_lambda_2b82c6cd2b376296f24f961b4c377aaf_& functor) const;

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t stackCount;                     // +0C
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint8_t pad18[8];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60, a flag at +78)
class InventoryUserUIInterface {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return !updating && index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)]
                                                                            : DAT_145a66bb0;
    }

    uint8_t pad00[0x60];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint32_t pad74;
    bool updating;                            // +78
    uint8_t pad79[7];
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x368];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void CreateModdedInventoryItem();
    int GetSelectedIndex() const;

public:
    InventoryUserUIInterface InvInterface;               // +370  src: PC_PDB_2019 (field names)
    uint8_t pad3F0[0x68];
    BSTSmartPointer<ExtraDataList> spExtraDataList;      // +458
    uint8_t pad460[0xe8];
    BGSInventoryItem ModdedInventoryItem;                // +548
};

// Builds the item the menu modifies from the selected entry: its object, a copy of the first stack's extra data
// and the count (every stack's count for ammunition, otherwise 1).
// src: PC_PDB_2019 0x140b1d660
void ExamineMenu::CreateModdedInventoryItem()
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.handle);
    if (item) {
        void* memory = MemoryManager::GetSingleton().Allocate(sizeof(ExtraDataList), 0, false);
        ExtraDataList* extra = memory ? new (memory) ExtraDataList : 0;
        if (item->GetExtraDataAt(entry.GetFirstStack())) {
            extra->CopyList(item->GetExtraDataAt(entry.GetFirstStack()));
        }
        unsigned int count = 0;
        if (item->object && item->object->formType == kAMMO) {
            count = 0;
            _lambda_2b82c6cd2b376296f24f961b4c377aaf_ lambda = { count };
            entry.FUN_140b2b9a0(lambda);
        } else {
            count = 1;
        }
        ModdedInventoryItem.Set(item->object, count,
            extra ? extra : const_cast<ExtraDataList*>(item->GetExtraDataAt(entry.GetFirstStack())));
    } else {
        ModdedInventoryItem.Set(0, 0, spExtraDataList.ptr);
    }
}
}   // namespace f4m_140b1d660

// @f4 0x140b1db00
namespace f4m_140b1db00 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        int IValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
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

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* value);
};
}  // namespace GFx
}  // namespace Scaleform

class TESForm;

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

// A form and a count, as kept in a recipe's component list.  src: PC_PDB_2019 (class name BSTTuple)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// A list of components.  src: reasoned (a BSTArray: data +0, capacity +8, size +10)
struct ComponentArray {
    typedef BSTTuple<TESForm*, unsigned int> value_type;
    value_type* begin() const { return size == 0 ? 0 : data; }
    value_type* end() const { return size == 0 ? 0 : data + size; }
    value_type* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler {
public:
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    Scaleform::GFx::Movie* uiMovie;              // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        uint8_t pad00[0x10];
        ComponentArray* requiredItems;           // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

class ExamineMenu;

// The lambda that adds one required component to the lists, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value* itemArray;
    int* uicount;
    Scaleform::GFx::Value* categoryName;
    BSContainer::ForEachResult operator()(TESForm* form, unsigned int number) { return FUN_140b25290(form, number); }
    // _lambda_a53904bf36f58ee2e3a05f6d6e838a85_::operator()  // src: PC_PDB_2019 0x140b25290
    BSContainer::ForEachResult FUN_140b25290(TESForm* form, unsigned int number);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    void UpdateItemSelectList();

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
    Scaleform::GFx::Value ItemSelectList;        // +5C0  src: PC_PDB_2019 (field name)
};

// Lists the components the selected modification needs and passes them, with the category names and the item
// filter of the selected category, to the item selection list.
// src: PC_PDB_2019 0x140b1db00
void ExamineMenu::UpdateItemSelectList()
{
    if (modChoiceArray.size > 0) {
        int uicount = 0;
        Scaleform::GFx::Value itemArray;
        Scaleform::GFx::Value categoryName;
        uiMovie->CreateArray(&itemArray);
        uiMovie->CreateArray(&categoryName);
        {
            _lambda_a53904bf36f58ee2e3a05f6d6e838a85_ lambda = { this, &itemArray, &uicount, &categoryName };
            if (modChoiceIndex < modChoiceArray.size) {
                ComponentArray* items = modChoiceArray.data[modChoiceIndex].requiredItems;
                if (items) {
                    BSContainer::ForEachResult result = BSContainer::kContinue;
                    ComponentArray::value_type* it = items->begin();
                    ComponentArray::value_type* end = items->end();
                    for (; it != end; ++it) {
                        result = lambda(it->first, it->second);
                        if (result == BSContainer::kStop) {
                            break;
                        }
                    }
                }
            }
        }
        Scaleform::GFx::Value selectedIndex;
        RequirementsList.GetMember("selectedIndex", &selectedIndex);
        Scaleform::GFx::Value filterer;
        ItemSelectList.GetMember("filterer", &filterer);
        int selected = selectedIndex.GetInt();
        int index = 0;
        if (selected >= 0) {
            index = selected;
        }
        filterer.SetMember("itemFilter", Scaleform::GFx::Value(1 << index));
        ItemSelectList.SetMember("filterer", filterer);
        ItemSelectList.SetMember("entryList", itemArray);
        ItemSelectList.SetMember("CategoryNameList", categoryName);
    }
}
}   // namespace f4m_140b1db00

// @f4 0x140b1de10
namespace f4m_140b1de10 {
// src: PC_PDB_2019 0x140b1de10 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, enumerator and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its layout and the members the code uses)
        class Value
        {
        protected:
            enum ValueTypeControl
            {
                VTC_ManagedBit = 0x40,
                VTC_TypeMask = 0x8f
            };

            class ObjectInterface
            {
            public:
                // src: PDB 1.10.155 (class ArrVisitor: the virtual destructor and the visit of one element)
                class ArrVisitor
                {
                public:
                    virtual ~ArrVisitor() {}
                    virtual void Visit(unsigned int auiIndex, const Value& arValue) = 0;
                };

                void ObjectAddRef(Value* apValue, void* apData);
                void ObjectRelease(Value* apValue, void* apData);
                bool GetMember(void* apData, const char* apName, Value* apValue, bool abDisplayObject) const;
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abDisplayObject);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs, unsigned __int64 auiArgCount,
                            bool abDisplayObject);
                bool GetElement(void* apData, unsigned int auiIndex, Value* apValue) const;
                void VisitElements(void* apData, ArrVisitor* apVisitor, unsigned int auiIndex, int aiCount) const;
            };

        public:
            enum ValueType
            {
                VT_Undefined = 0x00,
                VT_UInt = 0x04,
                VT_DisplayObject = 0x0a
            };

            // our own name for the library's public alias of the element visitor class
            typedef ObjectInterface::ArrVisitor ElementVisitor;

            Value() : pObjectInterface(0), Type(VT_Undefined) {}

            Value(const Value& arSource) : pObjectInterface(0), Type(arSource.Type)
            {
                mValue = arSource.mValue;
                DataAux = arSource.DataAux;
                if (arSource.IsManagedValue()) AcquireManagedValue(arSource);
            }

            ~Value()
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = VT_Undefined;
            }

            __forceinline ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            __forceinline bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            __forceinline long GetInt() const { return mValue.IValue; }
            __forceinline unsigned long GetUInt() const { return mValue.UIValue; }

            __forceinline void SetUInt(unsigned long auiValue)
            {
                ChangeType(VT_UInt);
                mValue.UIValue = auiValue;
            }

            __forceinline bool GetMember(const char* apName, Value* apValue) const
            {
                return pObjectInterface->GetMember(mValue.pData, apName, apValue, IsDisplayObject());
            }

            __forceinline bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            __forceinline bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

            __forceinline bool GetElement(unsigned int auiIndex, Value* apValue) const
            {
                return pObjectInterface->GetElement(mValue.pData, auiIndex, apValue);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor, unsigned int auiIndex, int aiCount = -1) const
            {
                return pObjectInterface->VisitElements(mValue.pData, apVisitor, auiIndex, aiCount);
            }

            __forceinline void VisitElements(ElementVisitor* apVisitor) const { VisitElements(apVisitor, 0); }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            ValueType Type;
            ValueUnion mValue;
            unsigned __int64 DataAux;

            __forceinline bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            __forceinline void ChangeType(ValueType aeType)
            {
                if (IsManagedValue()) ReleaseManagedValue();
                Type = aeType;
            }

            void AcquireManagedValue(const Value& arSource)
            {
                pObjectInterface = arSource.pObjectInterface;
                pObjectInterface->ObjectAddRef(this, mValue.pData);
            }

            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }
        };

        class Movie;

        // src: PDB 1.10.155 (class FunctionHandler and its Params: the arguments of a call from the script)
        class FunctionHandler
        {
        public:
            struct Params
            {
                Value* pRetVal;
                Movie* pMovie;
                Value* pThis;
                Value* pArgsWithThisRef;
                Value* pArgs;
                unsigned int ArgCount;
                void* pUserData;
            };
        };
    }
}

// src: PC_PDB_2019 0x140152c90 (GetFormByNumericID); src: PDB 1.10.155 (base; the size, 0x20). A private stand-in: the shared
// TESForm header declares no static member yet.
class TESForm : public BaseFormComponent
{
public:
    static TESForm* GetFormByNumericID(unsigned int aiSearchID);

    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class SWFToCodeFunctionHandler
{
public:
    virtual ~SWFToCodeFunctionHandler();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (the virtual destructor; the size, 0x10)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (bases; the size, 0x70)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser
{
public:
    uint8_t unknown020[0x50];
};

// src: PDB 1.10.155 (base; the size, 0xE0)
class GameMenuBase : public IMenu
{
public:
    uint8_t unknown070[0x70];
};

// src: PC_PDB_2019 0x140beafb0 (PlayCraftingUseSound); src: PDB 1.10.155 (base; the size, 0x340)
class WorkbenchMenuBase : public GameMenuBase
{
public:
    void PlayCraftingUseSound(TESForm* apComponent, bool abIsFinalSound);

    uint8_t unknown0E0[0x260];
};

// src: PC_PDB_2019 0x140b1de10; src: PDB 1.10.155 (base, members; the size, 0x810)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    void ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams);

public:
    uint8_t unknown340[0x260];
    Scaleform::GFx::Value RequirementsList;  // 5A0
    Scaleform::GFx::Value ItemSelectList;  // 5C0
    uint8_t unknown5E0[0x230];
};

namespace
{
    // src: PC_PDB_2019 0x140b2ebb0 (the constructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x50)
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        ComponentCountVerifyFunc(Scaleform::GFx::Value& aCategoryList, Scaleform::GFx::Value& aComponentsEntryList);

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        unsigned int uiComponentSatisfiedCount;
        Scaleform::GFx::Value CategoryList;
        Scaleform::GFx::Value ComponentsEntryList;
    };

    // src: PC_PDB_2019 0x140b2f010, 0x140b2f6f0 (the constructor and the destructor); src: PDB 1.10.155 (base, members, the visit; the size, 0x58)
    class RemoveUsedCountFunc : public Scaleform::GFx::Value::ElementVisitor
    {
    public:
        RemoveUsedCountFunc(Scaleform::GFx::Value& arCategoryObject, Scaleform::GFx::Value& aEntryList, unsigned int auiFormID,
                            unsigned int auiCurrentlyProvided, int aiFilter)
            : CategoryObj(arCategoryObject), EntryList(aEntryList), uiFormID(auiFormID), uiCurrentlyProvided(auiCurrentlyProvided),
              iFilter(aiFilter)
        {
        }

        virtual void Visit(unsigned int, const Scaleform::GFx::Value&);

        Scaleform::GFx::Value CategoryObj;
        Scaleform::GFx::Value EntryList;
        unsigned int uiFormID;
        unsigned int uiCurrentlyProvided;
        int iFilter;
    };
}

void ExamineMenu::ItemSelect(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value entryList(arParams.pArgs[0]);
    Scaleform::GFx::Value selectedIndex(arParams.pArgs[1]);
    Scaleform::GFx::Value categoryList(arParams.pArgs[2]);
    Scaleform::GFx::Value categoryIndex(arParams.pArgs[3]);
    Scaleform::GFx::Value filter(arParams.pArgs[4]);

    Scaleform::GFx::Value selectedItem, categoryObj, formID;
    entryList.GetElement(selectedIndex.GetUInt(), &selectedItem);
    categoryList.GetElement(categoryIndex.GetUInt(), &categoryObj);

    Scaleform::GFx::Value invCount, usedCount, componentCountA, providedComponents;
    Scaleform::GFx::Value componentCount, requiredCount;

    Scaleform::GFx::Value requirementsEntryList1;
    RequirementsList.GetMember("entryList", &requirementsEntryList1);
    ComponentCountVerifyFunc componentCountVerify1(categoryList, requirementsEntryList1);
    entryList.VisitElements(&componentCountVerify1);

    if (selectedItem.GetMember("invCount", &invCount) && selectedItem.GetMember("usedCount", &usedCount) &&
        selectedItem.GetMember("componentCountA", &componentCountA) && categoryObj.GetMember("accountedFor", &componentCount) &&
        categoryObj.GetMember("requiredCount", &requiredCount) && componentCountA.GetElement(categoryIndex.GetUInt(), &providedComponents) &&
        categoryObj.GetMember("componentFormID", &formID))
    {
        if (invCount.GetUInt() > 0)
        {
            if (componentCount.GetUInt() >= requiredCount.GetUInt())
            {
                RemoveUsedCountFunc removeUsedCount(categoryObj, entryList, formID.GetUInt(), providedComponents.GetUInt() * usedCount.GetUInt(),
                                                    filter.GetInt());
                entryList.VisitElements(&removeUsedCount);

                invCount.SetUInt(invCount.GetUInt() + usedCount.GetUInt() - 1);
                usedCount.SetUInt(1);
            }
            else
            {
                invCount.SetUInt(invCount.GetUInt() - 1);
                usedCount.SetUInt(usedCount.GetUInt() + 1);
            }

            const unsigned int uiProvided = providedComponents.GetUInt();
            componentCount.SetUInt(componentCount.GetUInt() + uiProvided);
            selectedItem.SetMember("usedCount", usedCount);
            selectedItem.SetMember("invCount", invCount);
            categoryObj.SetMember("accountedFor", componentCount);
            TESForm* pComponentForm = TESForm::GetFormByNumericID(formID.GetUInt());
            PlayCraftingUseSound(pComponentForm, false);
        }
    }

    Scaleform::GFx::Value requirementsEntryList;
    RequirementsList.GetMember("entryList", &requirementsEntryList);
    ComponentCountVerifyFunc componentCountVerify(categoryList, requirementsEntryList);
    entryList.VisitElements(&componentCountVerify);

    ItemSelectList.Invoke("RefreshList");
}
}   // namespace f4m_140b1de10
