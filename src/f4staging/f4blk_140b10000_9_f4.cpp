// src/f4staging/f4blk_140b10000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140b195d0
namespace f4m_140b195d0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        const char* pString;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        unsigned int GetArraySize(void* data) const;
        bool PushBack(void* data, const Value& value);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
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

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }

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
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
};
}  // namespace GFx
}  // namespace Scaleform

// The text shown when a modification needs no parts.  src: reasoned
extern const char* DAT_143732c20;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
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
        uint8_t pad00[0x38];
    };

    // The selected modification, if any.  src: reasoned
    virtual ModChoiceData* GetCurrentModChoiceData();

    uint8_t pad48[0x288];
    struct {
        ModChoiceData* data;
        uint32_t capacity;
        uint32_t pad0C;
        uint32_t size;
    } modChoiceArray;                            // +2D0
    uint32_t modChoiceIndex;                     // +2E8
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound names)
    void UpdateRequiredPartsList();
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& entryList);

    uint8_t pad2F0[0x2b0];
    Scaleform::GFx::Value RequirementsList;      // +5A0  src: PC_PDB_2019 (field name)
};

// Fills the list of parts the selected modification needs; when it needs none, the list shows one line of text
// instead. The list is sorted by its text.
// src: PC_PDB_2019 0x140b195d0
void ExamineMenu::UpdateRequiredPartsList()
{
    Scaleform::GFx::Value tmpArray;
    uiMovie->CreateArray(&tmpArray);
    if (GetCurrentModChoiceData()) {
        CreateAutoBuildArray(tmpArray);
        if (tmpArray.GetArraySize() == 0) {
            Scaleform::GFx::Value itemInfo;
            uiMovie->FUN_1420ff480(&itemInfo, 0, 0, 0);
            Scaleform::GFx::Value tmpVal(DAT_143732c20);
            itemInfo.SetMember("text", tmpVal);
            itemInfo.SetMember("isPerk", Scaleform::GFx::Value(true));
            itemInfo.SetMember("hasPerk", Scaleform::GFx::Value(true));
            tmpArray.PushBack(itemInfo);
        }
    }
    RequirementsList.SetMember("sort", Scaleform::GFx::Value("text"));
    RequirementsList.SetMember("entryList", tmpArray);
}
}   // namespace f4m_140b195d0

// @f4 0x140b19860
namespace f4m_140b19860 {
class BGSConstructibleObject;
class TESForm;
class TESBoundObject;
class ScrapHeap;
class ExamineMenu;

namespace Scaleform {
namespace GFx {
class Value;
}
}

namespace BGSTypedFormValuePair {
union SharedVal;
}

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// The shared base declaration does not yet expose these members.
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" void FUN_141b10fc0(BSTArrayBase* array);

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { FUN_141b10d00(this); }

    typedef BSTArrayConstIterator<T> const_iterator;
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }

    const_iterator begin() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data));
    }

    const_iterator end() const
    {
        if (!this->size)
            return const_iterator(nullptr);
        return const_iterator(static_cast<const T*>(this->data) + this->size);
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    ~BSScrapArray()
    {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
        FUN_141b10fc0(this);
    }
};

class BGSInventoryList {
    uint64_t inventoryState[0x80 / sizeof(uint64_t)];
};

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> > RequiredItems;
typedef BSScrapArray<BSTTuple<TESBoundObject*, unsigned int> > AvailableComponents;

class WorkbenchMenuBase {
public:
    bool GenerateBestRecipe(RequiredItems* required, const BGSInventoryList& inventory,
                            AvailableComponents& available);

protected:
    struct ModChoiceData {
        TESForm* result;
        BGSConstructibleObject* recipe;
        RequiredItems* requiredItems;
        uint64_t conditionState[4];
    };

    uint64_t menuState[0x250 / sizeof(uint64_t)];
    BGSInventoryList optimizedAutoBuildInventory;
    BSTArray<ModChoiceData> modChoices;
    unsigned int selectedModChoice;
};

// The out-of-line call operator of the component visitor.
struct AutoBuildVisitor {
    ExamineMenu* menu;
    const AvailableComponents* available;
    unsigned int* satisfiedCount;
    Scaleform::GFx::Value* output;
    bool* visitedComponent;

    BSContainer::ForEachResult operator()(TESForm* form, unsigned int requiredCount) const;
};

extern "C" BSContainer::ForEachResult FUN_140b266d0(const AutoBuildVisitor& visitor, TESForm* form,
                                                     unsigned int requiredCount);

union BGSTypedFormValuePair::SharedVal {
    unsigned int count;
    float value;
};

inline BSContainer::ForEachResult AutoBuildVisitor::operator()(TESForm* form, unsigned int requiredCount) const
{
    return FUN_140b266d0(*this, form, requiredCount);
}

namespace BGSTypedFormValuePair {
template <class Visitor>
void ForEachPair(const Visitor& visitor, const RequiredItems* items)
{
    if (!items)
        return;

    for (const auto& item : *items) {
        if (visitor(item.first, item.second.count) == BSContainer::kStop)
            break;
    }
}
}

class ExamineMenu : public WorkbenchMenuBase {
public:
    unsigned int CreateAutoBuildArray(Scaleform::GFx::Value& output);
};

// src: PC_PDB_2019 0x140b19860
unsigned int ExamineMenu::CreateAutoBuildArray(Scaleform::GFx::Value& output)
{
    unsigned int satisfiedCount = 0;
    if (modChoices[selectedModChoice].recipe) {
        AvailableComponents available;
        GenerateBestRecipe(modChoices[selectedModChoice].requiredItems, optimizedAutoBuildInventory, available);

        bool visitedComponent = false;
        AutoBuildVisitor visitor;
        visitor.menu = this;
        visitor.available = &available;
        visitor.satisfiedCount = &satisfiedCount;
        visitor.visitedComponent = &visitedComponent;
        const RequiredItems* requiredItems = modChoices[selectedModChoice].requiredItems;
        visitor.output = &output;
        BGSTypedFormValuePair::ForEachPair(visitor, requiredItems);
    }
    return satisfiedCount;
}
}   // namespace f4m_140b19860

// @f4 0x140b19a90
namespace f4m_140b19a90 {
// src: PC_PDB_2019 0x140b19a90

struct Source_140b19a90 {
    uint32_t formId;
};

struct Local_140b19a90 {
    uint64_t unk00;
    uint64_t unk08;
};

struct Global_140b19a90 {
    uint8_t unk00[0x1bc];
    uint32_t id;
    uint32_t value;
};

struct Object_140b19a90 {
    uint32_t unk00;
    uint32_t formId;
    uint32_t handle;
    uint8_t unk0c[0xc];
    uint32_t value;
    uint8_t flag1;
    uint8_t flag2;
    uint8_t flag3;
    uint8_t flag4;
};

extern void* DAT_1458d0898;
extern Global_140b19a90* DAT_1459d9dd0;
extern int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern __declspec(thread) uint32_t DAT_146a8c9c0;

void* FUN_14204bd30();
bool FUN_142042160(void* manager, void* handle);
void* FUN_1401a3480(Local_140b19a90* local, void* params);
void FUN_1401a34e0(uint32_t* dest, void* src);
void FUN_1401a3530(void* item);
void FUN_140c1f810(void* global, int value);
void FUN_141b0f450(MemoryManager* heap, int* state);
Object_140b19a90* FUN_140bea090(void* memory);
void* FUN_14204b130();
void FUN_14204fc80(void* context, int flags, Object_140b19a90* object);

struct Scope_140b19a90 {
    uint32_t saved;
    explicit Scope_140b19a90(uint32_t c) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = c; }
    ~Scope_140b19a90() { DAT_146a8c9c0 = saved; }
};

void FUN_140b19a90(Source_140b19a90* source, void* params, uint32_t value,
                   uint8_t flag, uint8_t extra1, uint8_t extra2)
{
    Scope_140b19a90 scope(0x42);
    void* manager = DAT_1458d0898;
    void* handle = FUN_14204bd30();
    if (FUN_142042160(manager, handle)) {
        Global_140b19a90* global = DAT_1459d9dd0;
        Local_140b19a90 local;
        void* item = FUN_1401a3480(&local, params);
        FUN_1401a34e0(&global->id, item);
        global->value = value;
        FUN_1401a3530(item);
        FUN_140c1f810(DAT_1459d9dd0, 3);
    } else {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        void* memory = DAT_1438cc980.Allocate(0x28, 0, false);
        Object_140b19a90* object = memory ? FUN_140bea090(memory) : 0;
        object->formId = source->formId;
        FUN_1401a34e0((uint32_t*)&object->handle, params);
        object->flag3 = extra1;
        object->value = value;
        object->flag1 = 1;
        object->flag2 = flag;
        object->flag4 = extra2;
        void* context = FUN_14204b130();
        FUN_14204fc80(context, 1, object);
    }
}
}   // namespace f4m_140b19a90
