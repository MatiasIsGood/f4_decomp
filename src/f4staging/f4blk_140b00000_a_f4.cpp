// src/f4staging/f4blk_140b00000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b0a3a0
namespace f4m_140b0a3a0 {
class BSFixedString;
class TESObjectREFR;

namespace Scaleform {
namespace GFx {

class Movie;

// A value passed between the game and ActionScript.
class Value {
public:
    enum ValueType {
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
        VT_DisplayObject = 10
    };
    enum { VTC_ConvertBit = 0x80, VTC_ManagedBit = 0x40, VTC_TypeMask = VTC_ConvertBit | 0x0f };

    class ObjectInterface {
    public:
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        void ObjectRelease(Value* val, void* pobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, uint64_t nargs, bool isdobj);
    };

    Value(bool v) : pObjectInterface(nullptr), Type(VT_Boolean) { mValue.BValue = v; }
    Value(const char* ps) : pObjectInterface(nullptr), Type(VT_String) { mValue.pString = ps; }
    ~Value() {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    int GetInt() const { return mValue.IValue; }
    unsigned GetUInt() const { return mValue.UIValue; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    __forceinline void SetUInt(unsigned v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        mValue.UIValue = v;
    }
    __forceinline void SetBoolean(bool v) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    bool SetMember(const char* name, const Value& val) {
        return pObjectInterface->SetMember(mValue.pData, name, val, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult, const Value* pargs, uint64_t nargs) {
        return pObjectInterface->Invoke(mValue.pData, presult, name, pargs, nargs, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* presult = nullptr) { return Invoke(name, presult, nullptr, 0); }

    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = nullptr;
    }

    union ValueUnion {
        int IValue;
        unsigned UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned ArgCount;
        void* pUserData;
    };

    virtual ~FunctionHandler();
    virtual void Call(const Params& params) = 0;

    volatile int RefCount;
};

}  // namespace GFx
}  // namespace Scaleform

namespace UIUtils {
void PlayMenuSound(const char* apSoundID);
}

namespace UserEvents {
const BSFixedString& QCancel();
const BSFixedString& QXButton();
const BSFixedString& QYButton();
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : hHandle(arHandle.hHandle) {}

    Handle hHandle;
};

class ContainerMenuBase;

// Greys out the items the player cannot carry.
class DisableHeavyItemsFunc {
    friend class ContainerMenuBase;

private:
    void FindEncumbrance(BSPointerHandle<TESObjectREFR> ahContainer);

    uint8_t ucData[0x10];
};

// The labels of the sort buttons, by sort type.
extern const char* DAT_14377d220[];

class ContainerMenuBase : public Scaleform::GFx::FunctionHandler {
public:
    // Sorts one of the two item lists.
    class ItemSorter {
    public:
        void IncrementSort();
        const char* GetSortLabel() const { return DAT_14377d220[aSorts[uiCurrentSort]]; }

        int32_t aSorts[14];
        uint32_t uiCurrentSort;
    };

    virtual void Call(const Params& params);
    virtual void MenuSlot02();
    virtual void MenuSlot03();
    virtual void MenuSlot04();
    virtual void MenuSlot05();
    virtual void MenuSlot06();
    virtual void MenuSlot07();
    virtual void MenuSlot08();
    virtual void MenuSlot09();
    virtual void MenuSlot10();
    virtual void MenuSlot11();
    virtual void MenuSlot12();
    virtual void MenuSlot13();
    virtual void MenuSlot14();
    virtual void OnUserEvent(const BSFixedString& arEvent);
    virtual void MenuSlot16();
    virtual void MenuSlot17();
    virtual void MenuSlot18();
    virtual void MenuSlot19();
    virtual void OnAccept();
    virtual void TransferItem(uint32_t auiIndex, uint32_t auiCount, bool abFromContainer);
    virtual void MenuSlot22();
    virtual bool CanTransfer(int aiIndex, bool abFromContainer);
    virtual bool IsItemEquipped(int aiIndex, bool abFromContainer);
    virtual void SelectItem(int aiIndex, bool abFromContainer);
    virtual uint32_t GetItemValue(int aiIndex, bool abFromContainer);
    virtual void MenuSlot27();
    virtual void MenuSlot28();
    virtual void MenuSlot29();
    virtual void MenuSlot30();
    virtual void SetItemCount(int aiIndex, bool abFromContainer, uint32_t auiCount);
    virtual void UpdateList(bool abContainer);

protected:
    void UpdatePlayerHasJunk();
    void ShowCurrent3D(int aiIndex, bool abFromContainer);
    void InspectItem();

public:
    uint8_t ucMenuData10[0x10];
    Scaleform::GFx::Value menuObj;
    uint8_t ucMenuData40[0xb0];
    ItemSorter ContainerItemSorter;
    ItemSorter PlayerItemSorter;
    uint8_t ucData168[0x2b0];
    DisableHeavyItemsFunc DisableHeavyFunc;
    BSPointerHandle<TESObjectREFR> hContainerRef;
    bool Suppressed;
    bool bMenuOpening;
};

// Handles the calls the menu's ActionScript makes into the game.
// src: PC_PDB_2019 0x140b0a3a0
void ContainerMenuBase::Call(const Params& params) {
    switch (static_cast<int>(reinterpret_cast<uint64_t>(params.pUserData))) {
    case 0:
        if (params.ArgCount == 1 && params.pArgs[0].GetType() == Scaleform::GFx::Value::VT_String) {
            UIUtils::PlayMenuSound(params.pArgs[0].GetString());
        }
        break;
    case 1:
        menuObj.SetMember("playFocusSounds", false);
        if (params.pArgs[1].IsInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetInt(), params.pArgs[2].GetBool());
        } else if (params.pArgs[1].IsUInt()) {
            TransferItem(params.pArgs[0].GetUInt(), params.pArgs[1].GetUInt(), params.pArgs[2].GetBool());
        }
        DisableHeavyFunc.FindEncumbrance(hContainerRef);
        menuObj.SetMember("playFocusSounds", true);
        UpdatePlayerHasJunk();
        break;
    case 2:
        bMenuOpening = false;
        break;
    case 3:
        ShowCurrent3D(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 4:
        OnUserEvent(UserEvents::QCancel());
        break;
    case 5:
    case 12:
        OnUserEvent(UserEvents::QXButton());
        break;
    case 13:
        OnUserEvent(UserEvents::QYButton());
        break;
    case 6:
        params.pRetVal->SetUInt(GetItemValue(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 7:
        SetItemCount(params.pArgs[0].GetInt(), params.pArgs[1].GetBool(), params.pArgs[2].GetUInt());
        break;
    case 8:
        params.pRetVal->SetBoolean(CanTransfer(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 9:
        params.pRetVal->SetBoolean(IsItemEquipped(params.pArgs[0].GetInt(), params.pArgs[1].GetBool()));
        break;
    case 10:
        SelectItem(params.pArgs[0].GetInt(), params.pArgs[1].GetBool());
        break;
    case 11:
        OnAccept();
        break;
    case 16: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        const bool bIncrement = params.pArgs[2].GetBool();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        if (bIncrement) {
            rSorter.IncrementSort();
        }
        UpdateList(bContainer);
        menuObj.Invoke("InvalidateLists");
        break;
    }
    case 17:
        InspectItem();
        break;
    case 15: {
        const bool bContainer = params.pArgs[0].GetBool();
        const uint32_t uiSort = params.pArgs[1].GetUInt();
        ItemSorter& rSorter = bContainer ? ContainerItemSorter : PlayerItemSorter;
        rSorter.uiCurrentSort = uiSort;
        menuObj.SetMember("sortButtonLabel", rSorter.GetSortLabel());
        break;
    }
    default:
        break;
    }
}
}   // namespace f4m_140b0a3a0

// @f4 0x140b0ab50
namespace f4m_140b0ab50 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Array = 9,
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
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        void ObjectAddRef(Value* value, void* data);
        void ObjectRelease(Value* value, void* data);
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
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
    bool IsArray() const { return GetType() == VT_Array; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;
};

// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // Scaleform::GFx::Movie::CreateObject  // src: PC_PDB_2019 0x1420ff480 (the shared symbol map does not bind its
    // decorated name)
    void FUN_1420ff480(Value* value, const char* className, const Value* args, unsigned int argCount);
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

// What happened to a list of inventory entries.  src: PC_PDB_2019 (class name); layout src: reasoned
struct InvInterfaceStateChangeEvent {
    // The kinds of changes.  src: reasoned
    enum Type {
        kAdded = 0,
        kRemoved = 1,
    };
    Type eType;                // +00  src: PC_PDB_2019 (field names)
    unsigned int uiItemIndex;  // +04
};

// Whether a sink wants more events.  src: PC_PDB_2019 (enum name)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,   // src: reasoned
};

// A source of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSource {
public:
    uint8_t pad00[0x58];
};
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// An inventory entry as the menus show it (0x20 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
class InventoryUserUIInterfaceEntry {
public:
    uint8_t pad00[0x20];
};
// The entry used for an index out of range.  src: reasoned
extern InventoryUserUIInterfaceEntry DAT_145a66bb0;

// The entries of one inventory as a menu lists them.  src: PC_PDB_2019 (class name); layout src: reasoned (the
// entries at +60)
class InventoryUserUIInterface : public BSTEventSource<InvInterfaceStateChangeEvent> {
public:
    // The entry at an index, or the empty one.  src: reasoned
    const InventoryUserUIInterfaceEntry& GetEntry(int index) const
    {
        return index >= 0 && unsigned int(index) < entryCount ? entries[unsigned int(index)] : DAT_145a66bb0;
    }

    uint8_t pad58[8];
    InventoryUserUIInterfaceEntry* entries;   // +60
    uint32_t entryCapacity;
    uint32_t pad6C;
    uint32_t entryCount;                      // +70
    uint8_t pad74[0xc];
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
    Scaleform::GFx::Movie* uiMovie;           // +40
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
public:
    uint8_t pad48[0x98];
};

// The base of the container and barter menus.  src: PC_PDB_2019 (class name and virtual order)
class ContainerMenuBase : public GameMenuBase, public BSTEventSink<InvInterfaceStateChangeEvent> {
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

    // src: PC_PDB_2019 (bound name)
    virtual BSEventNotifyControl ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
        BSTEventSource<InvInterfaceStateChangeEvent>* apSource);

    uint8_t padE8[0xb8];
    InventoryUserUIInterface PlayerInv;            // +1A0  src: PC_PDB_2019 (field names)
    InventoryUserUIInterface ContainerInv;         // +220
    uint8_t pad2A0[0x188];
    BSPointerHandle<TESObjectREFR> hContainerRef;  // +428
};

// Keeps the menu's lists in step with the inventories: adds a new entry's object to the player's or the container's
// list, or removes the entry at an index.
// src: PC_PDB_2019 0x140b0ab50
BSEventNotifyControl ContainerMenuBase::ProcessEvent(const InvInterfaceStateChangeEvent& arEvent,
    BSTEventSource<InvInterfaceStateChangeEvent>* apSource)
{
    bool isPlayer = apSource == &PlayerInv;
    InventoryUserUIInterface* inventory = isPlayer ? &PlayerInv : &ContainerInv;
    BSPointerHandle<TESObjectREFR> owner = isPlayer ? DAT_145aa4388->GetHandle() : hContainerRef;
    Scaleform::GFx::Value listArray;
    if (menuObj.GetMember(isPlayer ? "playerListArray" : "containerListArray", &listArray) && listArray.IsArray()) {
        switch (arEvent.eType) {
        case InvInterfaceStateChangeEvent::kAdded: {
            const InventoryUserUIInterfaceEntry& entry = inventory->GetEntry(static_cast<int>(arEvent.uiItemIndex));
            Scaleform::GFx::Value newItemObj;
            uiMovie->FUN_1420ff480(&newItemObj, 0, 0, 0);
            PopulateMenuObj(owner, entry, newItemObj);
            Scaleform::GFx::Value spliceParams[3] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(0u), newItemObj };
            listArray.Invoke("splice", 0, spliceParams, 3);
            break;
        }
        case InvInterfaceStateChangeEvent::kRemoved: {
            Scaleform::GFx::Value spliceParams[2] = { Scaleform::GFx::Value(static_cast<int>(arEvent.uiItemIndex)),
                Scaleform::GFx::Value(1u) };
            listArray.Invoke("splice", 0, spliceParams, 2);
            break;
        }
        }
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140b0ab50

// @f4 0x140b0ae40
namespace f4m_140b0ae40 {
class GFxValue;

class ObjectInterface {
public:
    void FUN_1420b9c80(GFxValue* value, void* data);
};

class GFxValue {
public:
    __forceinline explicit GFxValue(bool value) : objectInterface(0), type(2) {
        data.boolean = value;
    }
    __forceinline bool IsManaged() const {
        return ((type >> 6) & 1) != 0;
    }
    __forceinline ~GFxValue() {
        if (IsManaged()) {
            objectInterface->FUN_1420b9c80(this, data.pointer);
        }
    }

    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t pad0c;
    union {
        bool boolean;
        void* pointer;
    } data;
};

class MovieView {
public:
    bool FUN_1420d05e0(void* path, const char* name, const GFxValue& value, bool immediate);
};

struct MessageMenu {
    void FUN_140b0ae40(bool active);

    uint8_t unk00[0x20];
    MovieView* movie;
    uint32_t flags;
    uint32_t pad2c;
    void* root;
};

// Publishes whether the message box is active to the movie.
void MessageMenu::FUN_140b0ae40(bool active) {
    GFxValue value(active);
    movie->FUN_1420d05e0(root, "messageBoxIsActive", value, (flags & 0x8f) == 0xa);
}
}   // namespace f4m_140b0ae40
