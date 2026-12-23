// src/f4staging/f4blk_140b00000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <memory>
#include <intrin.h>

// @f4 0x140b0b840
namespace f4m_140b0b840 {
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
        unsigned int UIValue;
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
    unsigned int GetUInt() const { return mValue.UIValue; }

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

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

// A placed object.  src: PC_PDB_2019 (class name)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    BSPointerHandle<TESObjectREFR> GetHandle();
};
// The player.  src: reasoned
extern TESObjectREFR* DAT_145aa4388;

// The game's inventory lists.  src: PC_PDB_2019 (namespace name)
namespace InventoryInterface {
    // An item in the inventory lists.  src: PC_PDB_2019 (class name); layout src: reasoned (4 bytes)
    class Handle {
    public:
        unsigned int id;
    };
}

class BGSInventoryItem;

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

    InventoryInterface::Handle hInvHandle;   // +00  src: PC_PDB_2019 (field names)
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

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name)
class ExamineMenu {
public:
    // src: PC_PDB_2019 (bound name)
    static void ShowInspectMenu(BSPointerHandle<TESObjectREFR> inventorySource, const InventoryInterface::Handle& item,
        unsigned int stack, bool inspectMode, bool featuredItem, bool showFeaturedMessage);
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

    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public IMenu {
protected:
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    // The entry at an index of the container's or the player's list.  src: reasoned
    virtual const InventoryUserUIInterfaceEntry* GetEntry(bool container, unsigned int index);
    virtual void VirtualSlot28();
    // src: PC_PDB_2019 (vtable entry name)
    virtual void SetMenuSuppressed(bool suppressed);

    // src: PC_PDB_2019 (bound names)
    static bool GetPlayerOwnsItem(const BGSInventoryItem& item);
    void InspectItem();

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Opens the inspect view of the selected entry: hides this menu and shows the item, from the player's inventory or
// from the container's.
// src: PC_PDB_2019 0x140b0b840
void ContainerMenuBase::InspectItem()
{
    Scaleform::GFx::Value inContainer;
    Scaleform::GFx::Value selectedIndex;
    menuObj.GetMember("containerIsSelected", &inContainer);
    menuObj.GetMember("selectedIndex", &selectedIndex);
    const InventoryUserUIInterfaceEntry* entry = GetEntry(inContainer.GetBool(), selectedIndex.GetUInt());
    if (entry) {
        const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(entry->hInvHandle.id);
        if (item) {
            SetMenuSuppressed(true);
            ExamineMenu::ShowInspectMenu(GetPlayerOwnsItem(*item) ? DAT_145aa4388->GetHandle() : hContainerRef,
                entry->hInvHandle, entry->GetFirstStack(), true, false, true);
        }
    }
}
}   // namespace f4m_140b0b840

// @f4 0x140b0bca0
namespace f4m_140b0bca0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Boolean = 2,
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
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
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

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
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

// An item in an inventory.  src: PC_PDB_2019 (class name)
class BGSInventoryItem {
public:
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

    uint8_t pad08[0x408];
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
    // src: PC_PDB_2019 (vtable entry name)
    virtual void PopulateMenuObj(BSPointerHandle<TESObjectREFR> owner, const InventoryUserUIInterfaceEntry& entry,
        Scaleform::GFx::Value& menuObject);

    uint8_t pad410[8];
    DisableHeavyItemsFunc DisableHeavyFunc;  // +418  src: PC_PDB_2019 (field name)
};

// Fills the movie's object of one entry: the shared fields and item card, whether the item fits in the other side's
// carrying capacity, and whether it is in the container.
// src: PC_PDB_2019 0x140b0bca0
void ContainerMenuBase::PopulateMenuObj(BSPointerHandle<TESObjectREFR> ahInventoryRef,
    const InventoryUserUIInterfaceEntry& arEntry, Scaleform::GFx::Value& arMenuObj)
{
    const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(arEntry.hInvHandle);
    if (item) {
        InventoryUserUIUtils::PopulateMenuObj(ahInventoryRef, arEntry, arMenuObj);
        InventoryUserUIUtils::PopulateItemCardInfo(arEntry, arMenuObj);
        bool inContainer = ahInventoryRef != DAT_145aa4390;
        unsigned int stack = arEntry.GetFirstStack();
        float weight = inContainer ? DisableHeavyFunc.containerWeight : DisableHeavyFunc.playerWeight;
        float capacity = inContainer ? DisableHeavyFunc.containerCapacity : DisableHeavyFunc.playerCapacity;
        TESForm* object = item->object;
        float itemWeight = TESWeightForm::GetFormWeight(object, item->GetInstanceData(stack));
        bool tooHeavy = itemWeight > 0.0f && itemWeight + weight > capacity;
        arMenuObj.SetMember("enabled", Scaleform::GFx::Value(!tooHeavy));
        arMenuObj.SetMember("inContainer", Scaleform::GFx::Value(ahInventoryRef != DAT_145aa4390));
    }
}
}   // namespace f4m_140b0bca0

// @f4 0x140b0be70
namespace f4m_140b0be70 {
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
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };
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


// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound name)
    void SetBackgroundEnabled(bool abEnabled);
};

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager {
public:
    // src: PC_PDB_2019 (bound names)
    void DisableRendering(const BSFixedString& arName);
    void EnableRendering(const BSFixedString& arName);
    uint8_t pad00[0x140];
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0x10];
    BSFixedString menuName;                           // +50
    uint8_t pad58[0x110];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and field names)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void SetMenuSuppressed(bool aSuppressed);

public:
    std::unique_ptr<BSGFxShaderFXTarget> pPlayerBracketBackground_mc;     // +168
    std::unique_ptr<BSGFxShaderFXTarget> pContainerBracketBackground_mc;  // +170
    uint8_t pad178[0x128];
    Inventory3DManager _3DModelManager;               // +2A0
    uint8_t pad3E0[0x4c];
    bool Suppressed;                                  // +42C
};

// Hides or shows the menu: its movie, the item model and the list backgrounds; tells the movie when the inspect
// view ends.  src: PC_PDB_2019 0x140b0be70
void ContainerMenuBase::SetMenuSuppressed(bool aSuppressed)
{
    bool visible = !aSuppressed;
    menuObj.SetMember("visible", Scaleform::GFx::Value(visible));
    if (aSuppressed) {
        _3DModelManager.DisableRendering(menuName);
    } else {
        _3DModelManager.EnableRendering(menuName);
    }
    pPlayerBracketBackground_mc->SetBackgroundEnabled(visible);
    pContainerBracketBackground_mc->SetBackgroundEnabled(visible);
    Suppressed = aSuppressed;
    if (!aSuppressed) {
        menuObj.Invoke("onEndInspect");
    }
}
}   // namespace f4m_140b0be70

// @f4 0x140b0bf90
namespace f4m_140b0bf90 {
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
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value& operator=(bool v)
    {
        SetBoolean(v);
        return *this;
    }
    Value& operator=(int v)
    {
        SetInt(v);
        return *this;
    }
    Value& operator=(unsigned int v)
    {
        SetUInt(v);
        return *this;
    }
    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }
    void SetInt(int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Int;
        mValue.IValue = v;
    }
    void SetUInt(unsigned int v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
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
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The handle of a pointer, split into an index and an age.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int handle;
};
// A handle to an object of one type.  src: PC_PDB_2019 (class name)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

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
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }
};

// A placed object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4: BSHandleRefObject at
// +20)
class TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    unsigned int GetGoldAmount() const;

    virtual ~TESObjectREFR();
    uint8_t pad08[0x18];
    BSHandleRefObject handleRef;   // +20
};
// The player.  src: PC_PDB_2019 (class name)
class PlayerCharacter : public TESObjectREFR {
public:
    // src: PC_PDB_2019 (bound name)
    void GetInventoryEncumbrance(float& current, float& max);
};
// The player.  src: reasoned
extern PlayerCharacter* DAT_145aa4388;

// A counted pointer to a scene object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer() : ptr(0) {}
    NiPointer(NiPointer&& other) : ptr(other.ptr) { other.ptr = 0; }
    NiPointer& operator=(NiPointer&& other)
    {
        if (this != &other) {
            if (ptr) {
                ptr->handleRef.DecRefCount();
            }
            ptr = other.ptr;
            other.ptr = 0;
        }
        return *this;
    }
    ~NiPointer()
    {
        if (ptr) {
            ptr->handleRef.DecRefCount();
        }
    }
    T* operator->() const { return ptr; }
    operator T*() const { return ptr; }
    T* ptr;
};

class HandleManager;
// Finds objects by handle.  src: PC_PDB_2019 (class name)
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // src: PC_PDB_2019 (bound name)
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& object);
};

// A menu.  src: PC_PDB_2019 (class name)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;            // +20
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and layout)
class ContainerMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound name)
    virtual void UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential);

    uint8_t pad40[0x3e8];
    BSPointerHandle<TESObjectREFR> hContainerRef;   // +428
};

// Shows the weight and caps of the player, or the caps of the container, with the change to come.
// src: PC_PDB_2019 0x140b0bf90
void ContainerMenuBase::UpdateEncumbranceAndCaps(bool abInContainer, int aCapsDifferential)
{
    float fcurrenc = 0.0f;
    float fmaxenc = 0.0f;
    unsigned int caps = 0;
    if (!abInContainer) {
        DAT_145aa4388->GetInventoryEncumbrance(fcurrenc, fmaxenc);
        caps = DAT_145aa4388->GetGoldAmount();
    } else {
        NiPointer<TESObjectREFR> spcontainer;
        {
            NiPointer<TESObjectREFR> found;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hContainerRef, found);
            spcontainer = static_cast<NiPointer<TESObjectREFR>&&>(found);
        }
        if (spcontainer) {
            caps = spcontainer->GetGoldAmount();
        }
    }
    Scaleform::GFx::Value params[5];
    params[0] = abInContainer;
    params[1] = unsigned int(fcurrenc);
    params[2] = unsigned int(fmaxenc);
    params[3] = caps;
    params[4] = aCapsDifferential;
    menuObj.Invoke("UpdateEncumbranceAndCaps", 0, params, 5);
}
}   // namespace f4m_140b0bf90
