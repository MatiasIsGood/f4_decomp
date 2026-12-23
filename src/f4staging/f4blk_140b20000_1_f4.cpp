// src/f4staging/f4blk_140b20000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140b211b0
namespace f4m_140b211b0 {
// src: PC_PDB_2019 0x140b211b0
// ExamineMenu::VerifyComponents (Game/Interface/Menus/ExamineMenu.cpp): walks the category list passed from the
// menu script, checking each entry's component counts against the requirements list, then refreshes that list.

namespace Scaleform
{
namespace GFx
{
    class Movie;

    // src: Scaleform GFx 4 SDK (Value, reduced)
    class Value
    {
    public:
        enum ValueTypeControl
        {
            VTC_ManagedBit = 0x40,
            VTC_TypeMask = 0x8F
        };

        enum ValueType
        {
            VT_Undefined = 0x00,
            VT_DisplayObject = 0x0A
        };

        union ValueUnion
        {
            void* pData;
        };

        class ObjectInterface
        {
        public:
            class ArrVisitor
            {
            public:
                virtual ~ArrVisitor() {}
                virtual void Visit(unsigned int idx, const Value& val) = 0;
            };

            void ObjectAddRef(Value* val, void* pobj);
            void ObjectRelease(Value* val, void* pobj);
            bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
            bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
            void VisitElements(void* pdata, ArrVisitor* visitor, unsigned int idx, int count) const;
        };

        Value() : pObjectInterface(0), Type(VT_Undefined) {}

        Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
        {
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }

        ~Value()
        {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = VT_Undefined;
        }

        bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
        ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
        bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }

        bool GetMember(const char* name, Value* pval) const
        {
            return pObjectInterface->GetMember(mValue.pData, name, pval, IsDisplayObject());
        }

        bool Invoke(const char* name, Value* presult = 0, const Value* pargs = 0, size_t nargs = 0)
        {
            return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
        }

        void VisitElements(ObjectInterface::ArrVisitor* visitor, unsigned int idx = 0, int count = -1) const
        {
            pObjectInterface->VisitElements(mValue.pData, visitor, idx, count);
        }

    protected:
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

        ObjectInterface* pObjectInterface;  // 00
        unsigned int Type;                  // 08
        ValueUnion mValue;                  // 10
        size_t DataAux;                     // 18
    };

    // src: Scaleform GFx 4 SDK / PC_PDB_2019 (FunctionHandler::Params)
    class FunctionHandler
    {
    public:
        struct Params
        {
            Value* pRetVal;             // 00
            Movie* pMovie;              // 08
            Value* pThis;               // 10
            Value* pArgsWithThisRef;    // 18
            Value* pArgs;               // 20
            unsigned int ArgCount;      // 28
            void* pUserData;            // 30
        };
    };
}
}

// src: RTTI (`anonymous namespace'::ComponentCountVerifyFunc); its constructor is not bound yet, so the class sits in
// a namespace named after it
namespace FUN_140b2ebb0
{
    class ComponentCountVerifyFunc : public Scaleform::GFx::Value::ObjectInterface::ArrVisitor
    {
    public:
        ComponentCountVerifyFunc(const Scaleform::GFx::Value& arRequirements, const Scaleform::GFx::Value& arEntries);
        virtual void Visit(unsigned int idx, const Scaleform::GFx::Value& val);

        unsigned int uiCount;                       // 08
        Scaleform::GFx::Value RequirementsList;     // 10
        Scaleform::GFx::Value EntryList;            // 30
    };
}
using FUN_140b2ebb0::ComponentCountVerifyFunc;

// src: PC_PDB_2019 (ExamineMenu, reduced to the field this function reads)
class ExamineMenu
{
public:
    void VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams);

    char pad000[0x5a0];
    Scaleform::GFx::Value RequirementsList;     // 5a0
};

// src: PC_PDB_2019 0x140b211b0
void ExamineMenu::VerifyComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    Scaleform::GFx::Value categoryList(arParams.pArgs[0]);
    Scaleform::GFx::Value requirementsEntryList1(arParams.pArgs[1]);
    Scaleform::GFx::Value entryList;
    RequirementsList.GetMember("entryList", &entryList);
    ComponentCountVerifyFunc componentCountVerify1(requirementsEntryList1, entryList);
    categoryList.VisitElements(&componentCountVerify1);
    RequirementsList.Invoke("RefreshList");
}
}   // namespace f4m_140b211b0

// @f4 0x140b213c0
namespace f4m_140b213c0 {
// A reference-counted object; the low 10 bits of the count are references from handles.  src: PC_PDB_2019 (class
// name)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long refCount;
};
class BSHandleRefObject : public NiRefObject {
public:
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A record of the game's data.  src: PC_PDB_2019 (class name)
class TESForm {
public:
    virtual ~TESForm();
    uint8_t pad08[0x18];
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(const NiPointer& other) : ptr(other.ptr)
    {
        T* object = other.ptr;
        if (object) {
            object->IncRefCount();
        }
        ptr = object;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->DecRefCount();
        }
    }
    T* ptr;
};

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: PC_PDB_2019 0x141b10d00 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: PC_PDB_2019 0x141b10d50 (called by placeholder: BSTArray.h does not declare
// it)
bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
    uint32_t itemSize);
// BSTArrayBase::~BSTArrayBase  // src: PC_PDB_2019 0x141b10fc0 (called by placeholder: BSTArray.h does not declare it)
void FUN_141b10fc0(BSTArrayBase* array);

// A BSTArray in scrap memory.  src: PC_PDB_2019 (class name)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit BSScrapArray(uint32_t count)
    {
        heap = 0;
        data = 0;
        capacity = 0;
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10d50(this, functor, count, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (data) {
            DestructItems(0, size);
            Deallocate();
            size = 0;
        }
        FUN_141b10fc0(this);
    }
    void DestructItems(uint32_t start, uint32_t count)
    {
        T* item = static_cast<T*>(data) + start;
        for (uint32_t i = 0; i < count; ++i, ++item) {
            item->~T();
        }
    }
    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != uint32_t(-1)) {
            new (static_cast<T*>(data) + index) T(value);
        }
    }
};

class BGSKeyword;

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 (class name)
    class Stack;
    // src: PC_PDB_2019 (bound name)
    const Stack* GetStackAt(unsigned int index) const;
};

// The interface helpers.  src: PC_PDB_2019 (namespace name)
namespace UIUtils {
    // src: PC_PDB_2019 (bound name)
    bool ShouldShowModSlot(const BGSKeyword* keyword, const BGSInventoryItem* item, const BGSInventoryItem::Stack* stack,
        const BSScrapArray<NiPointer<TESObjectREFR> >& containers);
}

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

    unsigned int handle;                     // +00
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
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
    uint8_t pad08[0xd8];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    NiPointer<TESObjectREFR> spSharedContainerRef;    // +E0
    uint8_t padE8[0x258];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual bool ShouldShowModSlot(const BGSKeyword* apKeyword);
    int GetSelectedIndex() const;

public:
    uint8_t pad340[0x30];
    InventoryUserUIInterface InvInterface;            // +370  src: PC_PDB_2019 (field name)
};

// Whether the mod slot of a keyword is shown for the selected item, given the shared container.
// src: PC_PDB_2019 0x140b213c0
bool ExamineMenu::ShouldShowModSlot(const BGSKeyword* apKeyword)
{
    const InventoryUserUIInterfaceEntry& entry = InvInterface.GetEntry(GetSelectedIndex());
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry.handle);
    const BGSInventoryItem::Stack* stack = item ? item->GetStackAt(entry.GetFirstStack()) : 0;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.PushBack(spSharedContainerRef);
    return UIUtils::ShouldShowModSlot(apKeyword, item, stack, containerToEvalA);
}
}   // namespace f4m_140b213c0

// @f4 0x140b21660
namespace f4m_140b21660 {
namespace Scaleform {
namespace GFx {

class Value {
public:
    enum ValueTypeControl {
        VTC_ConvertBit = 0x80,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    enum ValueType {
        VT_Undefined = 0x00,
        VT_Null = 0x01,
        VT_Boolean = 0x02,
        VT_Int = 0x03,
        VT_UInt = 0x04,
        VT_Number = 0x05,
        VT_String = 0x06,
        VT_StringW = 0x07,
        VT_Object = 0x08,
        VT_Array = 0x09,
        VT_DisplayObject = 0x0A
    };

    class ObjectInterface {
    public:
        void ObjectRelease(Value* value, void* data);
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool PushBack(void* data, const Value& value);
    };

    union ValueUnion {
        int IValue;
        unsigned int UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(unsigned int value) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = value; }
    Value(bool value) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = value; }
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((static_cast<unsigned int>(Type) >> 6) & 0x01) != 0; }

    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetString(const char* text)
    {
        ChangeType(VT_String);
        mValue.pString = text;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

private:
    void ChangeType(ValueType type)
    {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class Movie;

}  // namespace GFx
}  // namespace Scaleform

// Scaleform::GFx::Movie::CreateObject
void FUN_1420ff480(Scaleform::GFx::Movie* movie, Scaleform::GFx::Value* value, const char* className,
    const Scaleform::GFx::Value* args, unsigned int argCount);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef const T* const_iterator;

    const_iterator begin() const
    {
        const T* item = 0;
        if (size)
            item = static_cast<const T*>(this->data);
        return item;
    }
    const_iterator end() const
    {
        if (!size)
            return 0;
        return static_cast<const T*>(this->data) + size;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class TESForm {
public:
    virtual ~TESForm();

    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
    uint64_t unk18;
};

class TESFullName {
public:
    virtual ~TESFullName();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual const char* GetFullName() const;
};

class BGSPerk : public TESForm, public TESFullName {
};

class PipboyPerksData {
public:
    static void GetPerkRankInfo(const BGSPerk* perk, const BGSPerk*& lowestPerkInChain, unsigned int& highestPlayerPerkRank,
        unsigned int& maxPerkRank);
};

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        void* pMod;
        const void* pRecipe;
        void* pRequiredItems;
        BSTArray<BSTTuple<BGSPerk*, unsigned int>, BSTArrayHeapAllocator> RequiredPerksA;
        unsigned char cRank;
        unsigned char Index;
    };

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Scaleform::GFx::Movie* pMovie;
};

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill);
};

// src: PC_PDB_2019 0x140b21660
void ExamineMenu::FillPerkArrayForRecipe(const ModChoiceData& arData, Scaleform::GFx::Value& arArrayToFill)
{
    for (auto perk = arData.RequiredPerksA.begin(), end = arData.RequiredPerksA.end(); perk != end; ++perk) {
        Scaleform::GFx::Value perkInfo;
        FUN_1420ff480(pMovie, &perkInfo, 0, 0, 0);

        Scaleform::GFx::Value tmpVal;
        tmpVal.SetString(perk->first->GetFullName());
        perkInfo.SetMember("perkName", tmpVal);

        unsigned int uihighestPlayerPerkRank = 0;
        unsigned int uimaxPerkRank = 0;
        const BGSPerk* plowestPerkInChain = 0;
        PipboyPerksData::GetPerkRankInfo(perk->first, plowestPerkInChain, uihighestPlayerPerkRank, uimaxPerkRank);

        perkInfo.SetMember("perkLocked", uihighestPlayerPerkRank < perk->second);
        perkInfo.SetMember("perkID", perk->first->formID);
        perkInfo.SetMember("perkRank", perk->second);
        arArrayToFill.PushBack(perkInfo);
        tmpVal.SetUndefined();
    }
}
}   // namespace f4m_140b21660

// @f4 0x140b218f0
namespace f4m_140b218f0 {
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

class TESContainer;
class ExtraDataList;

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : iHandle(other.iHandle) {}
    unsigned int iHandle;
};
// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
};
// The empty handle.  src: reasoned
extern const BSPointerHandle<TESObjectREFR> DAT_1438cce04;

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() const { return static_cast<T*>(this->data); }
    T* begin() const { return size == 0 ? 0 : GetData(); }
    T* end() const { return size == 0 ? 0 : GetData() + size; }

    // Visits each element while the functor goes on.  src: PC_PDB_2019 (template name)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        T* it = begin();
        T* last = end();
        for (; it != last; ++it) {
            if (functor(it->first, it->second) == BSContainer::kStop) {
                return BSContainer::kStop;
            }
        }
        return BSContainer::kContinue;
    }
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

// An item in an inventory.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stacks;
};

// The items of a reference.  src: PC_PDB_2019 (class name and layout)
class BGSInventoryList {
public:
    uint8_t pad00[0x58];
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;   // +58
    uint8_t pad70[0x10];
};

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };
    union ValueUnion {
        void* pData;
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound name)
        void ObjectRelease(Value* value, void* data);
    };
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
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
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // src: PC_PDB_2019 (bound name)
    void CreateArray(Value* pv);
};
}
}
class BGSConstructibleObject;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;          // +40  (a BSTSmartPointer)  src: reasoned
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (the recipe +8, its components
    // +10)
    struct ModChoiceData {
        const void* mod;                         // +00
        BGSConstructibleObject* recipe;          // +08
        RecipeComponentArray* requiredItems;     // +10
        uint8_t pad18[0x20];
    };

    uint8_t pad48[0x288];
    BSTArray<ModChoiceData, BSTArrayHeapAllocator> ModChoiceArray;   // +2D0
    unsigned int uiModChoiceIndex;                                   // +2E8
};

class ExamineMenu;

// The lambda that checks one component of the recipe, written as a class named after its type (lambda types cannot
// be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_ee5c3f3a072bf1ad020746a6838daccb_ {
    ExamineMenu* menu;
    Scaleform::GFx::Value& itemArray;
    unsigned int& uicount;
    unsigned int& showTagButton;
    BSContainer::ForEachResult operator()(TESForm* form, BGSTypedFormValuePair::SharedVal value)
    {
        return FUN_140b27840(form, value);
    }
    // _lambda_ee5c3f3a072bf1ad020746a6838daccb_::operator()  // src: PC_PDB_2019 0x140b27840
    BSContainer::ForEachResult FUN_140b27840(TESForm* form, BGSTypedFormValuePair::SharedVal value);
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
protected:
    // src: PC_PDB_2019 (bound name)
    unsigned int ShouldShowTagForSearchButton();
};

// Tells whether the selected recipe has components the player can tag for search, checking each component.
// src: PC_PDB_2019 0x140b218f0
unsigned int ExamineMenu::ShouldShowTagForSearchButton()
{
    unsigned int showTagButton = 0;
    if (uiModChoiceIndex < ModChoiceArray.size && ModChoiceArray.GetData()[uiModChoiceIndex].recipe) {
        unsigned int uicount = 0;
        Scaleform::GFx::Value itemArray;
        uiMovie->CreateArray(&itemArray);
        _lambda_ee5c3f3a072bf1ad020746a6838daccb_ lambda = { this, itemArray, uicount, showTagButton };
        RecipeComponentArray* requiredItems = ModChoiceArray.GetData()[uiModChoiceIndex].requiredItems;
        if (requiredItems) {
            requiredItems->ForEach(lambda);
        }
    }
    return showTagButton;
}
}   // namespace f4m_140b218f0

// @f4 0x140b21c70
namespace f4m_140b21c70 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies (0x20 bytes).  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VTC_ManagedBit = 0x40,
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);
    };

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = 0;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    void* pData;
    void* DataAux;
};

}  // namespace GFx
}  // namespace Scaleform

// The game's handle on a movie value.  src: PC_PDB_2019 (class name)
class GFxValue : public Scaleform::GFx::Value {
public:
    GFxValue() {}
};

// GetChildElement  // src: PC_PDB_2019 0x1420f0dc0
GFxValue* GetChildElement(GFxValue* parent, GFxValue& child, const char* name);

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject : public GFxValue {
public:
    // BSGFxObject::GetMemberObjectByPath  // src: PC_PDB_2019 0x1420f0e00
    Scaleform::GFx::Value GetMemberObjectByPath(const char* path) const;
    // BSGFxObject::SetMemberBool  // src: PC_PDB_2019 0x1420f1130
    void SetMemberBool(const char* name, bool value);
};

// A display object of a movie.  src: PC_PDB_2019 (class name); layout src: reasoned (the vtable store at +0, the
// movie object at +8)
class BSGFxDisplayObject : public BSGFxObject {
public:
    virtual ~BSGFxDisplayObject();
    uint8_t pad28[0x28];
};

struct ApplyColorUpdateEvent;
template <class Event> class BSTEventSource;
enum BSEventNotifyControl {
    kContinue = 0,
};

// A receiver of one event type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

enum BackgroundColorTypes {
    kBackgroundColorDefault = 0,
    kBackgroundColorStandard = 1,
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const T& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(data)[index]) T(item);
        }
        return index;
    }
    uint32_t Add(T&& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(static_cast<T&&>(item));
        return index;
    }
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: shaderFXObjects at +0x90)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    // BSGFxShaderFXTarget::BSGFxShaderFXTarget  // src: PC_PDB_2019 0x1420f1770
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& value);
    virtual ~BSGFxShaderFXTarget();
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

    // BSGFxShaderFXTarget::EnableShadedBackground  // src: PC_PDB_2019 0x1420f1c20
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

    uint8_t pad58[0x38];
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;  // +90
    uint8_t padA8[0x8];
};

// A source of one event, registered by the site under its address.  src: PC_PDB_2019 (bound name)
class EventSource_140b2ea10 {
public:
    // EventSource_140b2ea10::EventSource_140b2ea10  // src: PC_PDB_2019 0x140b2ea10
    EventSource_140b2ea10();
    void* unk00;  // src: reasoned (the member is 8-byte aligned)
    uint8_t pad08[0x50];
};

// The alpha of a shaded background (1.0).  src: reasoned
extern const float DAT_142c48d60;
// A movie path.  src: reasoned
extern const char DAT_142d1c9f0[];
// "InventoryBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9b8[];
// "PerkPanel0_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9d0[];
// "PerkPanel1_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1c9e0[];
// "ItemName_tf"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca28[];
// "LegendaryItemDescription_tf"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca38[];
// "InventoryBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca58[];
// "ModSlotBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca70[];
// "ModBracketBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1ca88[];
// "ItemCardList_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1caa0[];
// "CurrentModsBase_mc"  src: reasoned (the movie clip name)
extern const char DAT_142d1cab0[];
// "visible"  src: reasoned (the movie clip name)
extern const char DAT_142d15540[];


namespace ExamineMenu {
    // The examine menu's movie root.  src: PC_PDB_2019 (class name); layout src: reasoned (the constructor's stores)
    class FXExamineMenu : public BSGFxShaderFXTarget {
    public:
        // The menu's item list part.  src: PC_PDB_2019 (class name)
        class FXExamineSubMenu : public BSGFxShaderFXTarget {
        public:
            // ExamineMenu::FXExamineMenu::FXExamineSubMenu::FXExamineSubMenu  // src: PC_PDB_2019 0x140b225b0
            FXExamineSubMenu(const Scaleform::GFx::Value& value);
            uint8_t padB0[0xb0];
        };

        // A zeroed record.  src: reasoned (two dwords and a byte, stored as a qword and a byte)
        struct Slot {
            Slot() : first(0), second(0), set(false) {}
            uint32_t first;
            uint32_t second;
            bool set;
        };

        FXExamineMenu(const Scaleform::GFx::Value& value);
        BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent& event, BSTEventSource<ApplyColorUpdateEvent>* source);

        FXExamineSubMenu inventoryBase;          // +0B0
        BSGFxShaderFXTarget perkPanel0;          // +210
        BSGFxShaderFXTarget perkPanel1;          // +2C0
        BSGFxShaderFXTarget perkPanelPath;       // +370
        BSGFxShaderFXTarget itemName;            // +420
        BSGFxShaderFXTarget legendaryItemDescription;  // +4D0
        BSGFxShaderFXTarget inventoryBracketBase;      // +580
        BSGFxShaderFXTarget modSlotBracketBase;        // +630
        BSGFxShaderFXTarget modBracketBase;            // +6E0
        BSGFxShaderFXTarget itemCardList;              // +790
        BSGFxShaderFXTarget currentModsBase;           // +840
        Slot slots[3];                                  // +8F0
        EventSource_140b2ea10 events;                  // +918
    };
}

// Builds the menu's movie parts from the movie's named clips, then registers them for the shader effects.
// src: PC_PDB_2019 0x140b21c70
ExamineMenu::FXExamineMenu::FXExamineMenu(const Scaleform::GFx::Value& value)
    : BSGFxShaderFXTarget(value),
      inventoryBase(*GetChildElement(this, GFxValue(), DAT_142d1c9b8)),
      perkPanel0(*GetChildElement(this, GFxValue(), DAT_142d1c9d0)),
      perkPanel1(*GetChildElement(this, GFxValue(), DAT_142d1c9e0)),
      perkPanelPath(GetMemberObjectByPath(DAT_142d1c9f0)),
      itemName(*GetChildElement(this, GFxValue(), DAT_142d1ca28)),
      legendaryItemDescription(*GetChildElement(this, GFxValue(), DAT_142d1ca38)),
      inventoryBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca58)),
      modSlotBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca70)),
      modBracketBase(*GetChildElement(this, GFxValue(), DAT_142d1ca88)),
      itemCardList(*GetChildElement(this, GFxValue(), DAT_142d1caa0)),
      currentModsBase(*GetChildElement(this, GFxValue(), DAT_142d1cab0))
{
    BSGFxShaderFXTarget* sub = &inventoryBase;
    shaderFXObjects.Add(sub);
    const float alpha = DAT_142c48d60;
    perkPanel0.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanel1.EnableShadedBackground(kBackgroundColorStandard, alpha);
    perkPanelPath.EnableShadedBackground(kBackgroundColorStandard, alpha);
    shaderFXObjects.Add(&perkPanel0);
    shaderFXObjects.Add(&perkPanel1);
    shaderFXObjects.Add(&perkPanelPath);
    shaderFXObjects.Add(&itemName);
    shaderFXObjects.Add(&legendaryItemDescription);
    shaderFXObjects.Add(&inventoryBracketBase);
    shaderFXObjects.Add(&modSlotBracketBase);
    shaderFXObjects.Add(&modBracketBase);
    shaderFXObjects.Add(&itemCardList);
    shaderFXObjects.Add(&currentModsBase);
    perkPanelPath.SetMemberBool(DAT_142d15540, false);
}
}   // namespace f4m_140b21c70
