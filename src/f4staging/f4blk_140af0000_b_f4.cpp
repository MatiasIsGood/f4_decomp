// src/f4staging/f4blk_140af0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x140afb270
namespace f4m_140afb270 {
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

    // MemoryManager::Allocate  src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool GetBool() const { return mValue.BValue; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The confirmation text of an investment.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sInvestConfirm;

// src: PC_PDB_2019 (bound name)
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// An object that counts its own references.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    unsigned int refCount;
};
// What a message box calls back with the button pressed.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4: a BSIntrusiveRefCounted, the count at +08)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback();
};

// How a message box warns.  src: PC_PDB_2019 (enum name); value src: reasoned
enum WARNING_TYPES {
    kWarning_Barter = 0x1a,
};

// Shows the game's message boxes.  src: PC_PDB_2019 (class name)
class MessageMenuManager {
public:
    // src: PC_PDB_2019 (bound name)
    void Create(const char* title, const char* body, IMessageBoxCallback* callback, WARNING_TYPES type,
        const char* button1, const char* button2, const char* button3, const char* button4, bool flag);
};
// The message menu manager.  src: PC_PDB_2019 (MessageMenuManager* pinstanceS)
extern MessageMenuManager* DAT_1458d0ae8;
// The title of the box (empty).  src: reasoned
extern const char DAT_142c4bb83[];
// The confirm button.  src: reasoned ("$OK")
extern const char DAT_142d1aa70[];

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};
// The base of the container and barter menus.  src: PC_PDB_2019 (class name)
class ContainerMenuBase : public IMenu {
public:
    // src: PC_PDB_2019 (bound name)
    void SetMessageBoxMode(bool messageBoxMode);
};

class BarterMenu;
// The barter menu's helpers.  src: PC_PDB_2019 (namespace name)
namespace nsBarterMenu {
    // Invests the caps if the player confirms.  src: PC_PDB_2019 (class name); layout src: reasoned
    class ConfirmInvestmentCallback : public IMessageBoxCallback {
    public:
        static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
        static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
        ConfirmInvestmentCallback(BarterMenu* menu, unsigned int caps) : pBarterMenu(menu), uiCaps(caps) {}
        virtual ~ConfirmInvestmentCallback();
        BarterMenu* pBarterMenu;   // +10
        unsigned int uiCaps;       // +18
    };
}

// The barter menu.  src: PC_PDB_2019 (class name)
class BarterMenu : public ContainerMenuBase {
private:
    // src: PC_PDB_2019 (bound names)
    virtual void ConfirmInvestment();
    unsigned int GetInvestableCaps() const;
};

// Asks the player to confirm investing the caps the perks allow, when the movie says the vendor takes investments.
// src: PC_PDB_2019 0x140afb270
void BarterMenu::ConfirmInvestment()
{
    Scaleform::GFx::Value result;
    menuObj.GetMember("canInvest", &result);
    if (result.GetBool()) {
        unsigned int caps = GetInvestableCaps();
        if (caps) {
            char message[0x104];
            FormatTextBuffer(message, 0x104, sInvestConfirm.uValue.str, caps);
            DAT_1458d0ae8->Create(DAT_142c4bb83, message, new nsBarterMenu::ConfirmInvestmentCallback(this, caps),
                kWarning_Barter, DAT_142d1aa70, "$Cancel", 0, 0, false);
            SetMessageBoxMode(true);
        }
    }
}
}   // namespace f4m_140afb270

// @f4 0x140afbd00
namespace f4m_140afbd00 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        bool BValue;
        unsigned int UIValue;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool SetArraySize(void* data, unsigned int size);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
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
    bool SetArraySize(unsigned int size) { return pObjectInterface->SetArraySize(mValue.pData, size); }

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

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    bool operator!=(const BSUntypedPointerHandle& other) const { return handle != other.handle; }
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class TESForm;
class TESObjectREFR;
class TBO_InstanceData;
// The player's handle.  src: reasoned
extern BSPointerHandle<TESObjectREFR> DAT_145aa4390;

// The weight of a form.  src: PC_PDB_2019 (class name)
class TESWeightForm {
public:
    // src: PC_PDB_2019 (bound name)
    static float GetFormWeight(const TESForm* form, const TBO_InstanceData* instance);
};

class InventoryUserUIInterfaceEntry;

// The lambda that puts one stack number into the array (inlined into the visit below; its type name is not in the
// symbols).  src: reasoned
struct AddStackFunctor {
    Scaleform::GFx::Value& stackArray;
    unsigned int& i;
};
// The lambda that visits the item's stacks and adds the entry's ones, written as a class named after its type
// (lambda types cannot be named).  src: PC_PDB_2019 (class name)
struct _lambda_3ca9dff32adc78148e2b1e6de2a3d79e_ {
    const InventoryUserUIInterfaceEntry& arEntry;
    unsigned int& entryIndex;
    unsigned int& stackIndex;
    AddStackFunctor& addStack;
};

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
    // BGSInventoryItem::ForEachStack<lambda>  // src: PC_PDB_2019 0x140b01200
    void FUN_140b01200(_lambda_3ca9dff32adc78148e2b1e6de2a3d79e_& functor) const;
    // src: PC_PDB_2019 (bound name)
    TBO_InstanceData* GetInstanceData(unsigned int stack) const;

    TESForm* object;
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

    unsigned int hInvHandle;                 // +00  src: PC_PDB_2019 (field names)
    uint32_t pad04;
    uint32_t stackCapacity;                  // +08  high bit: the indexes are stored here
    uint32_t pad0C;
    union {
        uint16_t* heapStacks;
        uint16_t localStacks[4];
    };                                       // +10  (usStackIndexA: a BSTSmallArray<unsigned short,4> at +08)
    uint32_t stackCount;                     // +18
    uint32_t pad1C;
};

// The inventories of all objects.  src: PC_PDB_2019 (class name)
class BGSInventoryInterface {
public:
    // src: PC_PDB_2019 (bound name)
    const BGSInventoryItem* RequestInventoryItem(const unsigned int& handle) const;
};
// The inventory interface singleton.  src: PC_PDB_2019 (BGSInventoryInterface* pinstanceS)
extern BGSInventoryInterface* DAT_1458d4980;

// The menus' inventory helpers.  src: PC_PDB_2019 (namespace name)
namespace InventoryUserUIUtils {
    // src: PC_PDB_2019 (bound names)
    void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);
    void PopulateItemCardInfo(const InventoryUserUIInterfaceEntry& entry, Scaleform::GFx::Value& menuObject);
}

// Tells whether an item is too heavy for the side it would go to.  src: PC_PDB_2019 (class name); layout src:
// reasoned (the weights and capacities of the container and the player)
class DisableHeavyItemsFunc {
public:
    float containerWeight;                   // +00
    float containerCapacity;                 // +04
    float playerWeight;                      // +08
    float playerCapacity;                    // +0C
};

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

    uint8_t pad08[0x38];
    Scaleform::GFx::Movie* uiMovie;          // +40
    uint8_t pad48[0x3c8];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
public:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
protected:
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);

public:

    uint8_t pad410[8];
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// The barter menu.  src: PC_PDB_2019 (class name)
class BarterMenu : public ContainerMenuBase {
protected:
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef, const InventoryUserUIInterfaceEntry& arEntry,
        Scaleform::GFx::Value& arMenuObj);
};

// Fills the movie's object of one entry: the base menu's fields, the entry's handle, and the array of the item's
// stack numbers that belong to the entry.
// src: PC_PDB_2019 0x140afbd00
void BarterMenu::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    ContainerMenuBase::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
    if (DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle)) {
        arMenuObj.SetMember("handle", Scaleform::GFx::Value(arEntry.hInvHandle));
        Scaleform::GFx::Value stackArray;
        uiMovie->CreateArray(&stackArray);
        stackArray.SetArraySize(arEntry.stackCount);
        {
            unsigned int i = 0;
            AddStackFunctor addStack = { stackArray, i };
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
            if (item) {
                unsigned int entryIndex = 0;
                unsigned int stackIndex = 0;
                _lambda_3ca9dff32adc78148e2b1e6de2a3d79e_ lambda = { arEntry, entryIndex, stackIndex, addStack };
                item->FUN_140b01200(lambda);
            }
        }
        arMenuObj.SetMember("stackArray", stackArray);
    }
}
}   // namespace f4m_140afbd00

// @f4 0x140afbed0
namespace f4m_140afbed0 {
class TESForm;
class TESObjectREFR;
class BarterMenu;

extern void FUN_1420b9c80(void *self, void *val, void *pobj) throw();
extern bool FUN_1420b1d20(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj) throw();

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *pData;
    int iValue;
    unsigned uiValue;
    bool bValue;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, pData);
    pObjectInterface = 0;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = 0;
  }
  Value(int v) : pObjectInterface(0), Type(3) { iValue = v; }
  Value(unsigned v) : pObjectInterface(0), Type(4) { uiValue = v; }
  Value(bool v) : pObjectInterface(0), Type(2) { bValue = v; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return FUN_1420b1d20(pObjectInterface, pData, 0, name,
                         const_cast<Value *>(args), n, IsDisplayObject());
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() { _InterlockedIncrement(&refCount); }
  void DecRef() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};

class TESForm {
public:
  virtual ~TESForm();
  char formData[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  unsigned int GetGoldAmount() const throw();
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};

template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRef();
  }
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  T *operator->() const { return ptr; }
};

extern PlayerCharacter *DAT_145aa4388;
extern TESObjectREFR *DAT_1458d31b8;

class ContainerMenuBase {
protected:
  char menuBase[0x18];
  Value menuObj;
  char inventory[0x430 - 0x40];
  virtual void UpdateEncumbranceAndCaps(bool abInContainer,
                                        int aCapsDifferential);
};

struct BarterMap {
  void *mapState;
  unsigned flags, capacity, freeCount, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};

class BarterMenu : public ContainerMenuBase {
  BarterMap BarteredItems;
  int GetCapsOwedByPlayer() const;

protected:
  virtual void UpdateEncumbranceAndCaps(bool abInContainer,
                                        int aCapsDifferential);
};

// src: PC_PDB_2019 0x140afbed0
void BarterMenu::UpdateEncumbranceAndCaps(bool abInContainer,
                                          int aCapsDifferential) {
  int capsOwed = GetCapsOwedByPlayer();
  ContainerMenuBase::UpdateEncumbranceAndCaps(abInContainer,
                                              abInContainer ? capsOwed : -capsOwed);
  bool bHasBarteredItems = !BarteredItems.empty();
  NiPointer<TESObjectREFR> spvendorContainer(DAT_1458d31b8);
  Value params[4] = {Value(capsOwed), Value(DAT_145aa4388->GetGoldAmount()),
                     Value(spvendorContainer->GetGoldAmount()),
                     Value(bHasBarteredItems)};
  menuObj.Invoke("UpdateTransferCaps", params, 4);
}
}   // namespace f4m_140afbed0
