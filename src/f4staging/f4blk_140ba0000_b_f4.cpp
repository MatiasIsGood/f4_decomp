// src/f4staging/f4blk_140ba0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140bab280
namespace f4m_140bab280 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_Array = 9,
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
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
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

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    int GetInt() const { return mValue.IValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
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

// A pair of values.  src: PC_PDB_2019 (class name)
template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

// A form with a typed value, as kept in a recipe.  src: PC_PDB_2019 (class name)
class BGSTypedFormValuePair {
public:
    // The value of a pair.  src: PC_PDB_2019 (class name)
    union SharedVal {
        unsigned int i;
        float f;
    };
};

// A list of recipe parts.  src: reasoned (a BSTArray: data +0, capacity +8, size +10)
struct RecipeArray {
    typedef BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal> value_type;
    value_type* begin() const { return size == 0 ? 0 : data; }
    value_type* end() const { return size == 0 ? 0 : data + size; }
    value_type* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
};

// Object modifications.  src: PC_PDB_2019 (namespace names)
namespace BGSMod {
    namespace Attachment {
        class Mod;
    }
}

// The robot workbench.  src: PC_PDB_2019 (namespace name)
namespace BuildABot {
    // src: PC_PDB_2019 (bound name)
    void QueuePreviewMod(const BGSMod::Attachment::Mod* newMod, const BGSMod::Attachment::Mod* oldMod);
}

// The robot workbench's tree of mod slots.  src: reasoned (a list of nodes +20, size +30, the current index +48)
class ModTree {
public:
    // The node being shown, if any.  src: reasoned
    void* GetCurrentNode() const { return currentIndex < nodeCount ? nodes[currentIndex] : 0; }

    uint8_t pad00[0x20];
    void** nodes;              // +20
    uint32_t nodeCapacity;
    uint32_t pad2C;
    uint32_t nodeCount;        // +30
    uint8_t pad34[0x14];
    uint32_t currentIndex;     // +48
};
// The mod slot tree.  src: reasoned
extern ModTree* DAT_145a5f8b0;

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;               // +20
    void* uiMovie;                               // +40
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned
class WorkbenchMenuBase : public IMenu {
public:
    // One possible modification.  src: PC_PDB_2019 (class name); layout src: reasoned (0x38 bytes)
    struct ModChoiceData {
        const BGSMod::Attachment::Mod* mod;      // +00
        void* recipe;                            // +08
        RecipeArray* requiredItems;              // +10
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
    uint32_t lastModChoiceIndex;                 // +2EC
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    uint8_t pad2F0[0x1f8];
    Scaleform::GFx::Value ModChoiceList;         // +4E8
};

class RobotModMenu;

// The lambda that adds one recipe part to the robot's preview, written as a class named after its type (lambda
// types cannot be named); it calls its out-of-line body.  src: PC_PDB_2019 (class name)
struct _lambda_4b98dd3bcad6846856d46cea22ab982b_ {
    Scaleform::GFx::Value& aEntryList;
    RobotModMenu* menu;
    BSContainer::ForEachResult operator()(TESForm* form, BGSTypedFormValuePair::SharedVal value)
    {
        return FUN_140bb0180(form, value);
    }
    // _lambda_4b98dd3bcad6846856d46cea22ab982b_::operator()  // src: PC_PDB_2019 0x140bb0180
    BSContainer::ForEachResult FUN_140bb0180(TESForm* form, BGSTypedFormValuePair::SharedVal value);
};

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList);
    void SetCurrentModTreeNode();
};

// Switches the robot's selected modification: remembers the one now equipped, selects the one at the index (or the
// first), queues the robot's preview of the change and goes through the new one's recipe parts.
// src: PC_PDB_2019 0x140bab280
void RobotModMenu::SwitchMod(int aiIndex, Scaleform::GFx::Value& aEntryList)
{
    SetCurrentModTreeNode();
    Scaleform::GFx::Value entryList;
    ModChoiceList.GetMember("entryList", &entryList);
    unsigned int equipped = unsigned int(-1);
    if (entryList.IsArray()) {
        for (unsigned int i = 0; equipped == unsigned int(-1) && i < entryList.GetArraySize(); ++i) {
            Scaleform::GFx::Value element;
            Scaleform::GFx::Value equipState;
            entryList.GetElement(i, &element);
            element.GetMember("equipState", &equipState);
            if (equipState.IsInt() && equipState.GetInt() > 0) {
                equipped = i;
            }
        }
    }
    if (equipped == unsigned int(-1)) {
        equipped = modChoiceIndex;
    }
    lastModChoiceIndex = equipped;
    if (aiIndex >= 0 && aiIndex < int(modChoiceArray.size)) {
        modChoiceIndex = aiIndex;
    } else {
        modChoiceIndex = 0;
    }
    if (modChoiceIndex < modChoiceArray.size) {
        const BGSMod::Attachment::Mod* oldMod =
            DAT_145a5f8b0 && !DAT_145a5f8b0->GetCurrentNode() ? 0 : modChoiceArray.data[equipped].mod;
        BuildABot::QueuePreviewMod(modChoiceArray.data[modChoiceIndex].mod, oldMod);
        _lambda_4b98dd3bcad6846856d46cea22ab982b_ lambda = { aEntryList, this };
        if (modChoiceArray.data[modChoiceIndex].recipe) {
            RecipeArray* items = modChoiceArray.data[modChoiceIndex].requiredItems;
            if (items) {
                RecipeArray::value_type* it = items->begin();
                RecipeArray::value_type* end = items->end();
                for (; it != end; ++it) {
                    if (lambda(it->first, it->second) == BSContainer::kStop) {
                        break;
                    }
                }
            }
        }
    }
}
}   // namespace f4m_140bab280

// @f4 0x140babbd0
namespace f4m_140babbd0 {
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags, formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, class Handle> class BSPointerHandle;
template <class T> class NiPointer;
extern bool FUN_14000ac90(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) throw();
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  template <class H> explicit NiPointer(const H &h) : m_pObject(0) { FUN_14000ac90(h, *this); }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle(const BSPointerHandle &h) { this->value = h.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern ObjectRefHandle FUN_1409e7980() throw();
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static NiPointer<T> GetSmartPointer(const ObjectRefHandle &aHandle) throw() {
    NiPointer<T> sp;
    FUN_14000ac90(aHandle, sp);
    return sp;
  }
};

extern void FUN_141b111f0(BSTArrayHeapAllocator *self) throw();

struct BSTArrayIteratorBase {
  ~BSTArrayIteratorBase() throw() {}
};
template <class T> struct BSTArrayIterator : BSTArrayIteratorBase {
  T *current;
  explicit BSTArrayIterator(T *p) throw() : current(p) {}
  T &operator*() const throw() { return *current; }
  BSTArrayIterator &operator++() throw() {
    ++current;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const throw() { return current != other.current; }
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T *pbegin() {
    T *p = 0;
    if (size != 0)
      p = static_cast<T *>(data);
    return p;
  }
  T *pend() { return size == 0 ? 0 : static_cast<T *>(data) + size; }
  typedef BSTArrayIterator<T> iterator;
  iterator begin() throw() {
    T *first = 0;
    if (size)
      first = static_cast<T *>(data);
    return iterator(first);
  }
  iterator end() throw() {
    T *last;
    if (!size)
      last = 0;
    else
      last = static_cast<T *>(data) + size;
    return iterator(last);
  }
  void range(T *&b, T *&e) {
    b = pbegin();
    e = pend();
  }
  void clear() {
    T *items = static_cast<T *>(data);
    if (items) {
      unsigned count = size;
      if (count != 0) {
        unsigned long long n = count;
        do {
          items->~T();
          ++items;
          --n;
        } while (n != 0);
      }
      FUN_141b111f0(this);
      size = 0;
    }
  }
};

namespace BuildABot {
class ModTreeNode {
public:
  char pad[0x20];
  BSTArray<ModTreeNode *> children; // 0x20
  char pad38[0x48 - 0x38];
  unsigned uiCurrentChild; // 0x48
  ModTreeNode *GetCurrentChild() {
    return uiCurrentChild < children.size ? static_cast<ModTreeNode **>(children.data)[uiCurrentChild] : 0;
  }
};
} // namespace BuildABot
using BuildABot::ModTreeNode;
extern bool FUN_1409e8510(ModTreeNode *self) throw();
extern ModTreeNode *DAT_145a5f8b0;

class WorkbenchMenuBase {
public:
  struct ModChoiceData {
    ~ModChoiceData() throw();
    char raw[0x38];
  };
};

class BGSConstructibleObject;
struct DataHandler {
  char pad[0xdd0];
  BSTArray<BGSConstructibleObject *> recipes;
};
extern DataHandler *DAT_1458cf080;

class RobotModMenu;
struct AddModChoices {
  RobotModMenu *self;
  NiPointer<TESObjectREFR> *sprobot;
  ModTreeNode **pcurrentSelectedMod;
  TESBoundObject **apObj;
};
struct ForEachRecipe {
  RobotModMenu *self;
  NiPointer<TESObjectREFR> *sprobot;
  ModTreeNode **pcurrentSelectedMod;
  TESBoundObject **apObj;
};
extern void FUN_140baea90(AddModChoices *self, ModTreeNode *apNode) throw();
extern int FUN_140baecd0(ForEachRecipe *self, BGSConstructibleObject *apRecipe) throw();

class ExamineMenu {
public:
  virtual ~ExamineMenu();

protected:
  void SortModChoiceArray() throw();

public:
  char pad08[0x2d0 - 8];
  BSTArray<WorkbenchMenuBase::ModChoiceData> ModChoiceArray; // 0x2d0
};

class RobotModMenu : public ExamineMenu {
public:
  virtual void BuildPossibleModList(TESBoundObject *apObj);
};

// src: PC_PDB_2019 0x140babbd0
void RobotModMenu::BuildPossibleModList(TESBoundObject *apObj) {
  NiPointer<TESObjectREFR> sprobot(FUN_1409e7980());
  ModChoiceArray.clear();
  if (DAT_145a5f8b0)
    FUN_1409e8510(DAT_145a5f8b0);
  ModTreeNode *pcurrentSelectedMod = DAT_145a5f8b0 ? DAT_145a5f8b0->GetCurrentChild() : 0;
  if (DAT_145a5f8b0) {
    AddModChoices addModChoices = {this, &sprobot, &pcurrentSelectedMod, &apObj};
    ModTreeNode **it;
    ModTreeNode **e;
    DAT_145a5f8b0->children.range(it, e);
    for (; it != e; ++it)
      if (*it)
        FUN_140baea90(&addModChoices, *it);
  } else {
    ForEachRecipe forEachRecipe = {this, &sprobot, &pcurrentSelectedMod, &apObj};
    for (BGSConstructibleObject *pRecipe : DAT_1458cf080->recipes)
      if (pRecipe && !FUN_140baecd0(&forEachRecipe, pRecipe))
        break;
  }
  SortModChoiceArray();
}
}   // namespace f4m_140babbd0

// @f4 0x140babe10
namespace f4m_140babe10 {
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
    bool bRepairing;                                  // +2F0
    bool bQueueHide;                                  // +2F1
    bool bHiding;                                     // +2F2
    uint8_t pad2F3[0x4d];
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

// The menu that modifies a robot.  src: PC_PDB_2019 (class name)
class RobotModMenu : public ExamineMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    virtual void RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& params);
    void ShowBaseBotConfirm(bool abShow);

public:
    uint8_t pad810[0x58];
    bool bHeadTracking;                               // +868  src: PC_PDB_2019 (field names)
    bool bBotInitialized;                             // +869
    bool bBaseBotBuilt;                               // +86A  src: PC_PDB_2019 (field name)
    uint8_t pad86B[5];
};

// Registers the menu's parts: the examine menu's, then the robot's mod slots, the labels of the build button, the
// slot list and the mod list, and the slot mode; asks for a base robot when none is being made yet.
// src: PC_PDB_2019 0x140babe10
void RobotModMenu::RegisterMenuComponents(const Scaleform::GFx::FunctionHandler::Params& arParams)
{
    ExamineMenu::RegisterMenuComponents(arParams);
    UpdateModSlotList();
    Scaleform::GFx::Value str("$BUILD");
    menuObj.SetMember("BuildOverrideText", str);
    Scaleform::GFx::Value gfxlabel("$MOD SLOTS");
    menuObj.Invoke("SetModSlotsLabel", 0, &gfxlabel, 1);
    gfxlabel = "$InventoryCategoryMods";
    menuObj.Invoke("SetModsLabel", 0, &gfxlabel, 1);
    menuObj.Invoke("InventoryModeToSlotsMode");
    if (!bBaseBotBuilt && !bQueueHide && !bHiding) {
        ShowBaseBotConfirm(false);
    }
}
}   // namespace f4m_140babe10
