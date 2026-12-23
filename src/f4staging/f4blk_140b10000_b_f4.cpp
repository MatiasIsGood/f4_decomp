// src/f4staging/f4blk_140b10000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <limits.h>

// @f4 0x140b1b280
namespace f4m_140b1b280 {
namespace Scaleform {
namespace GFx {

class Value;

class ObjectInterface {
public:
    bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject) const;
    void FUN_1420b9c80(Value* value, void* data);
};

class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f
    };

    __forceinline Value() : objectInterface(0), type(VT_Undefined) {}
    __forceinline ~Value() {
        if (IsManagedValue()) {
            objectInterface->FUN_1420b9c80(this, data);
        }
    }
    __forceinline ValueType GetType() const {
        return static_cast<ValueType>(type & VTC_TypeMask);
    }
    __forceinline bool IsManagedValue() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline bool IsDisplayObject() const {
        return GetType() == VT_DisplayObject;
    }
    __forceinline bool IsInt() const {
        return GetType() == VT_Int;
    }
    __forceinline int32_t GetInt() const {
        return intValue;
    }
    __forceinline bool GetMember(const char* name, Value* value) const {
        return objectInterface->FUN_1420a8060(data, name, value, IsDisplayObject());
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        void* data;
        int32_t intValue;
    };
};

}
}

struct Menu {
    int32_t FUN_140b1b280();

    uint8_t unk000[0x488];
    Scaleform::GFx::Value list;
};

// Returns the list's selectedIndex, or -1.
int32_t Menu::FUN_140b1b280() {
    Scaleform::GFx::Value value;
    list.GetMember("selectedIndex", &value);
    return value.IsInt() ? value.GetInt() : -1;
}
}   // namespace f4m_140b1b280

// @f4 0x140b1b310
namespace f4m_140b1b310 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class First, class Second>
struct BSTTuple
{
    template <class OtherFirst, class OtherSecond>
    BSTTuple(const BSTTuple<OtherFirst, OtherSecond>& arOther) : first(arOther.first), second(arOther.second) {}

    First first;
    Second second;
};

class BGSKeyword;
class BGSObjectInstanceExtra;
class ExamineMenu;
class ExtraDataList;
class NiAVObject;
class TESBoundObject;

namespace Scaleform
{
    namespace GFx
    {
        // src: Scaleform GFx 4 SDK (GFx::Value, 0x20 bytes)
        class Value
        {
        public:
            enum ValueType
            {
                VT_Undefined = 0,
                VT_Null = 1,
                VT_Boolean = 2,
                VT_Int = 3,
                VT_UInt = 4,
                VT_Number = 5,
                VT_String = 6,
                VT_StringW = 7,
                VT_Object = 8,
                VT_Array = 9,
                VT_DisplayObject = 10,
                VTC_ManagedBit = 0x40,
                VTC_ConvertBit = 0x80,
                VTC_TypeMask = VTC_ConvertBit | 0x0f
            };

            // src: Scaleform GFx 4 SDK (GFx::Value::ObjectInterface)
            class ObjectInterface
            {
            public:
                bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
                bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
                bool PushBack(void* pdata, const Value& value);
                bool RemoveElements(void* pdata, unsigned idx, int count);
                unsigned GetArraySize(void* pdata) const;
                void ObjectRelease(Value* val, void* pobj);
            };

            union ValueUnion
            {
                int IValue;
                bool BValue;
                const char* pString;
                void* pData;
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
            Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
            Value(const char* ps) : pObjectInterface(0), Type(VT_String) { mValue.pString = ps; }
            ~Value()
            {
                ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            // The managed bit, read as bit 6 of the type.
            bool IsManagedValue() const { return (static_cast<unsigned char>(static_cast<unsigned int>(Type) >> 6) & 1) != 0; }

            bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject()); }
            bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject()); }
            unsigned GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
            bool PushBack(const Value& val) { return pObjectInterface->PushBack(mValue.pData, val); }
            bool RemoveElements(unsigned idx, int count = -1) { return pObjectInterface->RemoveElements(mValue.pData, idx, count); }
            bool ClearElements() { return RemoveElements(0); }

            void ReleaseManagedValue()
            {
                if (IsManagedValue())
                {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
            }

            ObjectInterface* pObjectInterface;   // 0x00
            ValueType Type;                      // 0x08
            ValueUnion mValue;                   // 0x10
            unsigned __int64 DataAux;            // 0x18
        };

        // src: Scaleform GFx 4 SDK (GFx::Movie)
        class Movie
        {
        public:
            void FUN_1420ff480(Value* pval, const char* className, const Value* pargs, unsigned nargs);   // creates an object
        };
    }
}

// src: PC_PDB_2019 (BGSTypedKeywordValueArray)
template <int kType>
class BGSTypedKeywordValueArray
{
public:
    template <class F>
    void ForEachKeyword(F& arFunctor) const;
};

// src: PC_PDB_2019 (BGSAttachParentArray: a form component, its keywords at 0x8)
class BGSAttachParentArray
{
public:
    virtual ~BGSAttachParentArray();

    BGSTypedKeywordValueArray<2> kKeywords;
};

enum
{
    ATTACH_PARENT_ARRAY_COMPONENT = 0x41505041,   // 'APPA'
};

BGSAttachParentArray* FUN_140154b60(TESBoundObject* apForm, unsigned int auiType);   // TESForm::GetFormComponent

// The sort lambda in ExamineMenu.cpp: orders slot entries by their keywords.
struct SlotSortLambda
{
};

// Inserts the slots of a keyword into the menu's sorted slot list.
struct KeywordNodeClosure
{
    ExamineMenu* pMenu;
    SlotSortLambda* pSort;
};

// The lambdas of the instance extra walk, innermost capture first.
struct ModKeywordLambda
{
    BGSAttachParentArray** ppArray;
    KeywordNodeClosure* pSortedInsertFunctor;
};

struct ModDataLambda
{
    bool* pbFound;
    ModKeywordLambda* pKeywordLambda;
};

struct ModIndexLambda
{
    ModDataLambda* pDataLambda;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra)
class BGSObjectInstanceExtra
{
public:
    void FUN_140b2cc70(ModIndexLambda& arFunctor);   // BGSObjectInstanceExtra::ForEachModIndexData<lambda>
};

// The lambda in ExamineMenu.cpp that adds one slot to the entry list: what it captures, and its call operator.
struct SlotEntryLambda
{
    SlotEntryLambda(ExamineMenu* apMenu, const BGSKeyword*& arpNullModKeyword, Scaleform::GFx::Value& arEntryList)
        : pMenu(apMenu), ppNullModKeyword(&arpNullModKeyword), pEntryList(&arEntryList)
    {
    }

    BSContainer::ForEachResult FUN_140b23180(const BSTTuple<const NiAVObject*, const BGSKeyword*>& arSlot) const;   // its operator()
    BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const { return FUN_140b23180(arSlot); }

    ExamineMenu* pMenu;
    const BGSKeyword** ppNullModKeyword;
    Scaleform::GFx::Value* pEntryList;
};

extern const char DAT_142d1a378[];   // "text"
extern const char DAT_142d1a3c0[];   // "filterFlag"
extern const char DAT_142d1bcb0[];   // "entryList"
extern const char DAT_142d1bcd0[];   // "noScroll"
extern const char DAT_142d1cb94[];   // "$None"
extern const char DAT_142d1cba0[];   // "filterer"
extern const char DAT_142d1cbb0[];   // "itemFilter"
extern const BGSKeyword* DAT_1458e2fe0;   // the keyword of the "no mod" entry

// src: PC_PDB_2019 (WorkbenchMenuBase: its movie at 0x40)
class WorkbenchMenuBase
{
public:
    virtual ~WorkbenchMenuBase();
    virtual void unresolved_vfunc_1(); virtual void unresolved_vfunc_2(); virtual void unresolved_vfunc_3(); virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5(); virtual void unresolved_vfunc_6(); virtual void unresolved_vfunc_7(); virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9(); virtual void unresolved_vfunc_10(); virtual void unresolved_vfunc_11(); virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13(); virtual void unresolved_vfunc_14(); virtual void unresolved_vfunc_15(); virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17(); virtual void unresolved_vfunc_18(); virtual void unresolved_vfunc_19(); virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21(); virtual void unresolved_vfunc_22(); virtual void unresolved_vfunc_23(); virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25(); virtual void unresolved_vfunc_26(); virtual void unresolved_vfunc_27(); virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29(); virtual void unresolved_vfunc_30();

    char cMenuHead[0x38];
    Scaleform::GFx::Movie* pMovie;
    char cMenuBody[0x340 - 0x48];
};

// src: PC_PDB_2019 (ExamineMenu: its fields up to InspectMode)
class ExamineMenu : public WorkbenchMenuBase
{
protected:
    virtual void FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList);   // slot 31 (+0xf8)
    virtual void unresolved_vfunc_32(); virtual void unresolved_vfunc_33(); virtual void unresolved_vfunc_34(); virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36(); virtual void unresolved_vfunc_37();
    virtual BGSObjectInstanceExtra* unresolved_vfunc_38();   // slot 38 (+0x130): the instance extra of the examined item
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();   // slot 40 (+0x140): highlights the current slot object

public:
    // Looks for the slot of a keyword and counts the slots before it.
    struct FindSlotFunctor
    {
        BSContainer::ForEachResult operator()(const BSTTuple<NiAVObject*, const BGSKeyword*>& arSlot) const
        {
            if (arSlot.second == pKeyword)
                return BSContainer::Stop;
            ++pMenu->uiSlotObjectIndex;
            return BSContainer::Continue;
        }

        ExamineMenu* pMenu;
        const BGSKeyword* pKeyword;
    };

    char ComponentFunctor[0x28];                                        // 0x340
    int eInspectModeState;                                              // 0x368
    unsigned int InventorySource;                                       // 0x36c
    char InvInterface[0x80];                                            // 0x370
    unsigned int hModItem;                                              // 0x3f0
    unsigned int ModStack;                                              // 0x3f4
    char ScrappableItemsMap[0x30];                                      // 0x3f8
    BSTArray<BSTTuple<TESBoundObject*, unsigned int> > ScrappingArrayA; // 0x428
    BSTArray<BSTTuple<NiAVObject*, const BGSKeyword*> > SlotObjects;    // 0x440
    ExtraDataList* spExtraDataList;                                     // 0x458
    unsigned int uiSlotObjectIndex;                                     // 0x460
    Scaleform::GFx::Value ButtonAnimBase;                               // 0x468
    Scaleform::GFx::Value ItemList;                                     // 0x488
    Scaleform::GFx::Value ItemNameTextField;                            // 0x4a8
    Scaleform::GFx::Value ItemInfoList;                                 // 0x4c8
    Scaleform::GFx::Value ModChoiceList;                                // 0x4e8
    Scaleform::GFx::Value ModSlotList;                                  // 0x508
    Scaleform::GFx::Value CurrentModsList;                              // 0x528
    void* ModdedInventoryItem[2];                                       // 0x548
    bool bQueueItemHighlight;                                           // 0x558
    float ZoomDistance;                                                 // 0x55c
    float LastFrameDelta;                                               // 0x560
    float MenuCursorLeftPct;                                            // 0x564
    float MenuCursorRightPct;                                           // 0x568
    float MenuCursorTopPct;                                             // 0x56c
    float MenuCursorBottomPct;                                          // 0x570
    BSTArray<void*> QueuedSoundArray;                                   // 0x578
    void* hattachPointSource3D;                                         // 0x590
    const void* pNullMod;                                               // 0x598
    Scaleform::GFx::Value RequirementsList;                             // 0x5a0
    Scaleform::GFx::Value ItemSelectList;                               // 0x5c0
    const BGSKeyword* pKeyword;                                         // 0x5e0
    bool bQueueChangeCameraPosition;                                    // 0x5e8
    bool bReturnToInspect;                                              // 0x5e9
    bool bHighlightStoredItem;                                          // 0x5ea
    bool bTextEntry;                                                    // 0x5eb
    bool bVirtualKeyboardPendingEvt;                                    // 0x5ec
    bool InspectMode;                                                   // 0x5ed
};

// Collects the mod slots of an object and fills the mod list of the menu with them.
// src: PC_PDB_2019 0x140b1b310
void ExamineMenu::FindWeaponMods(TESBoundObject* apObj, Scaleform::GFx::Value& arModList)
{
    SlotSortLambda lambda;
    KeywordNodeClosure sortedInsertFunctor = { this, &lambda };
    BGSAttachParentArray* parray = FUN_140154b60(apObj, ATTACH_PARENT_ARRAY_COMPONENT);
    if (parray)
        parray->kKeywords.ForEachKeyword(sortedInsertFunctor);
    BGSObjectInstanceExtra* pextra = unresolved_vfunc_38();
    if (pextra)
    {
        bool bfound = false;
        ModKeywordLambda keywordLambda = { &parray, &sortedInsertFunctor };
        ModDataLambda dataLambda = { &bfound, &keywordLambda };
        ModIndexLambda indexLambda = { &dataLambda };
        pextra->FUN_140b2cc70(indexLambda);
    }

    if (pKeyword && bHighlightStoredItem)
    {
        uiSlotObjectIndex = 0;
        FindSlotFunctor find = { this, pKeyword };
        SlotObjects.ForEach(find);
        if (uiSlotObjectIndex >= SlotObjects.size)
            uiSlotObjectIndex = 0;
        if (SlotObjects.size)
            unresolved_vfunc_40();
        bHighlightStoredItem = false;
        pKeyword = 0;
    }
    else if (SlotObjects.size > uiSlotObjectIndex)
    {
        unresolved_vfunc_40();
    }

    const BGSKeyword* pinspectMenuNullModKeyword = InspectMode ? DAT_1458e2fe0 : 0;
    Scaleform::GFx::Value entryList;
    if (arModList.GetMember(DAT_142d1bcb0, &entryList))
    {
        entryList.ClearElements();
        SlotObjects.ForEach(SlotEntryLambda(this, pinspectMenuNullModKeyword, entryList));
        if (InspectMode && entryList.GetArraySize() == 0)
        {
            Scaleform::GFx::Value obj;
            pMovie->FUN_1420ff480(&obj, 0, 0, 0);
            obj.SetMember(DAT_142d1a378, DAT_142d1cb94);
            obj.SetMember(DAT_142d1bcd0, !InspectMode);
            obj.SetMember(DAT_142d1a3c0, 1);
            entryList.PushBack(obj);
        }
    }

    Scaleform::GFx::Value filterer;
    arModList.GetMember(DAT_142d1cba0, &filterer);
    filterer.SetMember(DAT_142d1cbb0, 1);
    arModList.SetMember(DAT_142d1bcb0, entryList);
}
}   // namespace f4m_140b1b310

// @f4 0x140b1b7e0
namespace f4m_140b1b7e0 {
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
        void ObjectRelease(Value* value, void* data);
        bool RemoveElements(void* data, unsigned int index, int count);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    bool RemoveElements(unsigned int index = 0, int count = -1)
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


// A record of the game's data.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// An object that can be placed in the world.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef T value_type;
    // Empties the array and frees its block.  src: reasoned
    void clear()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }
    T* begin() const { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() const { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
    A first;
    B second;
};

// Forms with typed values, as kept in a recipe.  src: PC_PDB_2019 (namespace name)
namespace BGSTypedFormValuePair {
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
    // Calls the functor on each pair of the list.  src: PC_PDB_2019 (bound name)
    template <class F>
    void ForEachPair(const F& functor, const BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* list);
}

// A miscellaneous item.  src: PC_PDB_2019 (class name); layout src: reasoned (the components at +158)
class TESObjectMISC : public TESBoundObject {
public:
    uint8_t pad20[0x138];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* componentData;   // +158
};

// The engine's containers.  src: PC_PDB_2019 (namespace name)
namespace BSContainer {
    // Whether a visit goes on.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum ForEachResult {
        kStop = 0,
        kContinue = 1,
    };
}

class BGSComponent;

// The 3D view of the inventory item.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound name)
    void HighlightPart(unsigned int part);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: PC_PDB_2019
class WorkbenchMenuBase : public IMenu {
public:
    uint8_t pad40[0xd0];
    Inventory3DManager _3DModelManager;      // +110
    uint8_t pad111[0x22f];
};

class ExamineMenu;

// The lambda that adds one component to the slot list, written as a class named after its type (lambda types
// cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& entryList;
    BSContainer::ForEachResult operator()(const BSTTuple<BGSComponent*, unsigned char>& part)
    {
        return FUN_140b22b50(part);
    }
    // _lambda_889f7d8b20ef4d2199d8513aac8e41c8_::operator()  // src: PC_PDB_2019 0x140b22b50
    BSContainer::ForEachResult FUN_140b22b50(BSTTuple<BGSComponent*, unsigned char> part);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // Collects the components of a recipe.  src: PC_PDB_2019 (class name); layout src: reasoned
    struct ComponentBuilderFunctor {
        BSTArray<BSTTuple<BGSComponent*, unsigned char>, BSTArrayHeapAllocator> components;   // +00
        TESBoundObject* object;                                                                // +18
        unsigned int partCount;                                                                // +20

        // Starts a new collection for the object.  src: reasoned
        void Reset(TESBoundObject* newObject)
        {
            object = newObject;
            partCount = 0;
            components.clear();
        }
    };

protected:
    // src: PC_PDB_2019 (bound name)
    void FindMiscItemComponents(TESBoundObject* apObj);

public:
    ComponentBuilderFunctor ComponentFunctor;                          // +340
    uint8_t pad368[0x1a0];
    Scaleform::GFx::Value ModSlotList;                                 // +508
};

// The name of the list member of a Scaleform list ("entryList").  src: reasoned
extern const char DAT_142d1bcb0[];

// Fills the slot list with the components of a misc item: collects them from its recipe, highlights the last
// part on the 3D model and adds one list entry for each component.
// src: PC_PDB_2019 0x140b1b7e0
void ExamineMenu::FindMiscItemComponents(TESBoundObject* apObj)
{
    ComponentFunctor.Reset(apObj);
    TESObjectMISC* misc = static_cast<TESObjectMISC*>(apObj);
    if (misc->componentData) {
        BGSTypedFormValuePair::ForEachPair(ComponentFunctor, misc->componentData);
    }
    if (ComponentFunctor.components.size > 0) {
        _3DModelManager.HighlightPart(ComponentFunctor.components[ComponentFunctor.partCount - 1].second);
        Scaleform::GFx::Value entryList;
        if (ModSlotList.GetMember(DAT_142d1bcb0, &entryList)) {
            entryList.RemoveElements();
            _lambda_889f7d8b20ef4d2199d8513aac8e41c8_ lambda = { this, entryList };
            BSTTuple<BGSComponent*, unsigned char>* it = ComponentFunctor.components.begin();
            BSTTuple<BGSComponent*, unsigned char>* end = ComponentFunctor.components.end();
            for (; it != end; ++it) {
                if (lambda(*it) != BSContainer::kContinue) {
                    break;
                }
            }
        }
    }
}
}   // namespace f4m_140b1b7e0

// @f4 0x140b1bda0
namespace f4m_140b1bda0 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(MemoryManager *, int *) throw();
extern void FUN_141b0f2e0(MemoryManager *, void *, bool) throw();

class TESBoundObject;
class BGSObjectInstanceExtra;

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};

class DynamicMemoryManagementPol;
template <class T, int Max, class Policy> class BSStringT {
public:
  bool Set(const char *, unsigned __int64);
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
  BSStringT(const char *s) : pString(0), sLen(0), sMaxLen(0) { Set(s, 0); }
  ~BSStringT() {
    char *buffer = pString;
    if (buffer) {
      if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
      FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
      pString = 0;
    }
  }
  unsigned Length() const {
    unsigned n;
    if (sLen == 0xffff) {
      unsigned __int64 k = (unsigned __int64)-1;
      do
        ++k;
      while (pString[k]);
      n = (unsigned)k;
    } else {
      n = sLen;
    }
    return n;
  }
  char *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
};

typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
namespace BGSMod {
namespace Property {
class BridgeI;
}
} // namespace BGSMod
using BGSMod::Property::BridgeI;
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
template <class T> class BSScrapArray;
class ExamineMenu {
public:
  struct PropertyModInfo;
  typedef BSTTuple<BSString, PropertyModInfo> ModTuple;

protected:
  void CreatePropertyModList(BGSObjectInstanceExtra *, const BridgeI *,
                             BSScrapArray<ModTuple> &, TESBoundObject *, bool);

public:
  struct PropertyModInfo {
    PropertyModInfo() : Label(""), Value("") {}
    ~PropertyModInfo();
    BSString Label;
    BSString Value;
    int iValue;
    float fValue;
    float fMultBy;
    bool bMult;
  };
};

typedef ExamineMenu::ModTuple ModTuple;

struct SpData {
  SpData() : ptr(0) {}
  ~SpData() {
    TBO_InstanceData *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
  TBO_InstanceData *ptr;
};

struct PropValue {
  unsigned type;
  union {
    float f;
    int i;
    const char *s;
    void *p;
  } v;
};

namespace BGSMod {
namespace Property {
class BridgeI {
public:
  struct Methods {
    unsigned (*GetCount)(const BridgeI *);
    void *slots1And2[2];
    const char *(*GetName)(const BridgeI *, unsigned);
    void *slot4;
    float (*GetScale)(const BridgeI *, unsigned);
    void *slots6Through9[4];
    bool (*GetValue)(const BridgeI *, unsigned, TBO_InstanceData *,
                     PropValue &);
  };
  const Methods *methods;
};
} // namespace Property
} // namespace BGSMod

typedef BSScrapArray<ModTuple> ScrapArray;
extern unsigned FUN_140b304c0(ScrapArray *self, const ModTuple &aValue);

struct PropertyDataVisitor {
  ExamineMenu *self;
  TBO_InstanceData **ppdata;
};
struct ModOnlyVisitor {
  bool *pFlag;
  PropertyDataVisitor *a;
};
struct ModVisitor {
  ModOnlyVisitor *b;
};
struct PropertyListVisitor {
  TBO_InstanceData **ppdata;
  const BridgeI **ppbridge;
  ScrapArray *arr;
};
extern void FUN_140b2cab0(BGSObjectInstanceExtra *self, ModVisitor *fn);
extern void FUN_140b2d440(BGSObjectInstanceExtra *self, PropertyListVisitor *fn,
                          TESBoundObject *apObject, bool abFlag);
extern void FUN_14003dba0(BGSObjectInstanceExtra *self,
                          TESBoundObject *apObject, SpData &arpInstanceData);

// src: PC_PDB_2019 0x140b1bda0
void ExamineMenu::CreatePropertyModList(BGSObjectInstanceExtra *pmodextra,
                                        const BridgeI *pbridge,
                                        ScrapArray &tmpArray,
                                        TESBoundObject *apObject,
                                        bool abModOnly) {
  if (abModOnly) {
    TBO_InstanceData *pmod = 0;
    if (pmodextra) {
      PropertyDataVisitor a = {this, &pmod};
      ModOnlyVisitor b = {&abModOnly, &a};
      ModVisitor c = {&b};
      abModOnly = false;
      FUN_140b2cab0(pmodextra, &c);
      if (pmod) {
        PropertyListVisitor d = {&pmod, &pbridge, &tmpArray};
        FUN_140b2d440(pmodextra, &d, apObject, true);
      }
    }
  } else if (pmodextra) {
    SpData spdata;
    FUN_14003dba0(pmodextra, apObject, spdata);
    unsigned count = pbridge->methods->GetCount(pbridge);
    for (unsigned i = 0; i < count; ++i) {
      PropValue kvalue;
      kvalue.type = 0xff;
      kvalue.v.p = 0;
      if (!pbridge->methods->GetValue(pbridge, i, spdata.ptr, kvalue))
        continue;
      ModTuple modInfo;
      const BridgeI::Methods *methods = pbridge->methods;
      modInfo.second.iValue = INT_MAX;
      modInfo.second.fValue = FLT_MAX;
      modInfo.second.fMultBy = FLT_MAX;
      modInfo.second.bMult = false;
      modInfo.first.Set(methods->GetName(pbridge, i), 0);
      float scale = pbridge->methods->GetScale(pbridge, i);
      int type = kvalue.type;
      switch (type) {
      case 0:
        modInfo.second.fValue = kvalue.v.f * scale;
        break;
      case 1:
        modInfo.second.fValue = (float)kvalue.v.i * scale;
        break;
      case 2:
        modInfo.second.Value.Set(kvalue.v.s, 0);
        break;
      default:
        continue;
      }
      if (modInfo.first.Length() != 0)
        FUN_140b304c0(&tmpArray, modInfo);
    }
  }
}
}   // namespace f4m_140b1bda0
