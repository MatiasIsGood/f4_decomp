// src/f4staging/f4blk_140b10000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include "TESForm.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140b1a7b0
namespace f4m_140b1a7b0 {
namespace Scaleform {
namespace GFx {
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8f,
    };
    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        // src: PC_PDB_2019 (bound names)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        void ObjectRelease(Value* value, void* data);
    };

    Value(const char* value) : pObjectInterface(0), Type(VT_String) { mValue.pString = value; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union ValueUnion {
        const char* pString;
        void* pData;
    } mValue;
    void* DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// What a UI message asks of a menu.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Show = 1,
};

// What a menu did with a message.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_RESULTS {
    kMessageResult_PassOn = 2,
};

class IUIMessageData;

// A message to a menu.  src: PC_PDB_2019 (class name and layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unknown08();
    // The message's data, if any.  src: PC_PDB_2019 (bound name)
    virtual IUIMessageData* QData();

    BSFixedString Menu;           // +08
    UI_MESSAGE_TYPE eType;        // +10
};

// The data of a UI message.  src: PC_PDB_2019 (class name)
class IUIMessageData : public UIMessage {
};

// The handle bits of a reference.  src: PC_PDB_2019 (class name)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int iHandle;
};

// A handle to one kind of object.  src: PC_PDB_2019 (class name)
template <class T, class Untyped = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Untyped {
public:
    BSPointerHandle(const BSPointerHandle& other) { iHandle = other.iHandle; }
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
        // src: PC_PDB_2019 (bound name)
        Handle& operator=(const unsigned int& id);
        unsigned int id;
    };
}
// The id of no item.  src: reasoned
extern const unsigned int DAT_142c5c8e0;

// What the examine menu is opened on.  src: reasoned (the fields the menu reads)
struct ExamineMenuInitData {
    uint32_t unknown00;
    BSPointerHandle<TESObjectREFR> inventorySource;   // +04
    unsigned int modItem;                             // +08
    uint8_t pad0C[0xc];
    unsigned int modStack;                            // +18
    bool inspectMode;                                 // +1C
    bool inspectingSingleItem;                        // +1D
    bool inspectingFeaturedItem;                      // +1E
    bool showFeaturedItemMessage;                     // +1F
};

// The examine menu's message data.  src: reasoned (the start data at +28)
class ExamineMenuMessageData : public IUIMessageData {
public:
    uint8_t pad18[0x10];
    ExamineMenuInitData* initData;               // +28
};

// The game's language.  src: PC_PDB_2019 (bound name)
extern SettingT<INISettingCollection> sLanguage;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name and virtual order)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    virtual void Call(void* params);
    virtual void MapCodeObjectFunctions();
};

// A menu.  src: PC_PDB_2019 (class name and virtual order); layout src: reasoned (the movie object at +20, the flags
// at +58)
class IMenu : public SWFToCodeFunctionHandler {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
    uint8_t pad40[0x18];
    unsigned int menuFlags;          // +58
    uint8_t pad5C[0x84];
};

// The base of the game's menus.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name); layout src: reasoned (two flags the examine menu
// reads)
class WorkbenchMenuBase : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t padE0[0x211];
    bool unknown2F1;                             // +2F1
    bool unknown2F2;                             // +2F2
    uint8_t pad2F3[0x4d];
};

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and layout)
class ExamineMenu : public WorkbenchMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    uint8_t pad340[0x2c];
    BSPointerHandle<TESObjectREFR> InventorySource;   // +36C
    uint8_t pad370[0x80];
    InventoryInterface::Handle hModItem;              // +3F0
    unsigned int ModStack;                            // +3F4
    uint8_t pad3F8[0x1f5];
    bool InspectMode;                                 // +5ED
    bool InspectingSingleItem;                        // +5EE
    bool InspectingFeaturedItem;                      // +5EF
    bool ShowFeaturedItemMessage;                     // +5F0
};

// Handles a message to the examine menu: after the crafting base, opening the menu takes the container, the item and
// the menu's options from the start data (or the player when there is none) and tells the movie the game's language.
// src: PC_PDB_2019 0x140b1a7b0
UI_MESSAGE_RESULTS ExamineMenu::ProcessMessage(UIMessage& arMessage)
{
    MemoryContextScope context(0x42);
    WorkbenchMenuBase::ProcessMessage(arMessage);
    if (!unknown2F1 && !unknown2F2 && arMessage.eType == kMessage_Show) {
        IUIMessageData* messageData = arMessage.QData();
        ExamineMenuInitData* initData = messageData ? static_cast<ExamineMenuMessageData*>(messageData)->initData : 0;
        InventorySource = initData ? initData->inventorySource : DAT_145aa4388->GetHandle();
        InspectMode = initData ? initData->inspectMode : false;
        InspectingFeaturedItem = initData ? initData->inspectingFeaturedItem : false;
        InspectingSingleItem = initData ? initData->inspectingSingleItem : false;
        ShowFeaturedItemMessage = initData ? initData->showFeaturedItemMessage : false;
        if (InspectMode) {
            menuFlags |= 1;
        }
        if (initData) {
            hModItem = initData->modItem;
        } else {
            hModItem = DAT_142c5c8e0;
        }
        ModStack = initData ? initData->modStack : 0;
        menuObj.SetMember("language", Scaleform::GFx::Value(sLanguage.uValue.str));
    }
    return kMessageResult_PassOn;
}
}   // namespace f4m_140b1a7b0

// @f4 0x140b1aa50
namespace f4m_140b1aa50 {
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
    bool GetBool() const { return mValue.BValue; }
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

// A 2D point.  src: PC_PDB_2019 (class name)
class NiPoint2 {
public:
    float x;
    float y;
};

// What became of an input event.  src: modding community (CommonLibF4 HANDLED_RESULT)
enum HANDLED_RESULT {
    kUnhandled = 0,
    kContinue = 1,
    kStop = 2,
};
// An input event.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class InputEvent {
public:
    virtual ~InputEvent();
    uint32_t device;                 // +08
    int32_t deviceID;                // +0C
    uint32_t eventType;              // +10
    uint32_t pad14;
    InputEvent* next;                // +18
    uint32_t timeCode;               // +20
    mutable HANDLED_RESULT handled;  // +24
};
// An input event with a user event name and a key code.  src: PC_PDB_2019 (class name); layout src: modding
// community (CommonLibF4)
class IDEvent : public InputEvent {
public:
    BSFixedString strUserEvent;      // +28
    uint32_t idCode;                 // +30
    uint32_t pad34;
};
// A thumbstick input.  src: PC_PDB_2019 (class name and field names)
class ThumbstickEvent : public IDEvent {
public:
    // The thumbsticks.  src: modding community (CommonLibF4 BS_BUTTON_CODE)
    enum {
        kLeftThumbstick = 0xb,
        kRightThumbstick = 0xc,
    };
    // The direction a thumbstick points.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DIRECTION_VAL : uint32_t {
        kNone = 0,
    };
    float fXValue;                   // +38
    float fYValue;                   // +3C
    DIRECTION_VAL ePrevDir;          // +40
    DIRECTION_VAL eCurrDir;          // +44
};

// An object that takes input events.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    // src: PC_PDB_2019 (overload name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);
    bool inputEventHandlingEnabled;
    uint8_t pad09[7];
};

// The 3D model of the item a menu shows.  src: PC_PDB_2019 (class name)
class Inventory3DManager : public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    void Pan(const NiPoint2& arDelta);
    uint8_t pad10[0x130];
};

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// A menu.  src: PC_PDB_2019 (class name)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                    // +20
    uint8_t pad40[0xd0];
};

// The base of the crafting menus.  src: PC_PDB_2019 (class name and field names)
class WorkbenchMenuBase : public IMenu {
public:
    Inventory3DManager _3DModelManager;              // +110
    uint8_t pad250[0xf0];
};

// The speed of the model pan.  src: reasoned
extern float DAT_14377d730;
// Set while the left thumbstick moves through the list instead of panning the item.  src: reasoned
extern void* DAT_145a67180;

// The menu that examines and modifies an item.  src: PC_PDB_2019 (class name and field names)
class ExamineMenu : public WorkbenchMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    virtual void HandleEvent(const ThumbstickEvent* apEvent);

    uint8_t pad340[0x220];
    float LastFrameDelta;                            // +560
};

// Sends a new thumbstick direction to the movie (the right stick when the item cannot rotate, the left one when the
// list takes it), pans the item with the left stick otherwise, and passes the rest to the model when it can rotate.
// src: PC_PDB_2019 0x140b1aa50
void ExamineMenu::HandleEvent(const ThumbstickEvent* apEvent)
{
    Scaleform::GFx::Value allowRotate(false);
    menuObj.Invoke("AllowRotate", &allowRotate);
    if (apEvent->idCode == ThumbstickEvent::kRightThumbstick && apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone &&
        !allowRotate.GetBool()) {
        Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
        menuObj.Invoke("onRightThumbstickInput", 0, &directionVal, 1);
    } else if (apEvent->idCode == ThumbstickEvent::kLeftThumbstick) {
        if (DAT_145a67180) {
            if (apEvent->ePrevDir == ThumbstickEvent::kNone && apEvent->eCurrDir != ThumbstickEvent::kNone) {
                Scaleform::GFx::Value directionVal(apEvent->eCurrDir);
                menuObj.Invoke("onLeftThumbstickInput", 0, &directionVal, 1);
            }
        } else {
            NiPoint2 delta;
            delta.x = LastFrameDelta * apEvent->fXValue * DAT_14377d730;
            delta.y = LastFrameDelta * apEvent->fYValue * DAT_14377d730;
            _3DModelManager.Pan(delta);
            apEvent->handled = kStop;
        }
    } else if (allowRotate.GetBool()) {
        _3DModelManager.HandleEvent(apEvent);
    }
}
}   // namespace f4m_140b1aa50

// @f4 0x140b1adb0
namespace f4m_140b1adb0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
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
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a8060(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool FUN_1420b1d20(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool FUN_1420a5b50(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c30(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->FUN_1420b9c30(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->FUN_1420b9c80(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->FUN_1420b1d20(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->FUN_1420a5b50(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->FUN_1420a8060(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// The game's input mapping.  src: modding community (Buffout 4 PDB)
class ControlMap {
public:
    // ControlMap::SetTextEntryMode  // src: modding community (Buffout 4 PDB)
    void FUN_141b28970(bool on);
};

// The input mapping.  src: reasoned
extern ControlMap* DAT_1459da210;

// The workbench menu.  src: RTTI
class ExamineMenu {
public:
    // ExamineMenu::OnVirtualKeyboardCancel  // src: modding community (Buffout 4 PDB)
    void OnVirtualKeyboardCancel();

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    uint8_t pad040[0x5ab];  // src: reasoned (the flag is at +0x5eb)
    bool virtualKeyboardOpen;
    uint8_t pad5ec[0x109];  // src: reasoned (the name is at +0x6f5)
    char editName[1];
};

// Ends the name edit after the virtual keyboard was cancelled.
void ExamineMenu::OnVirtualKeyboardCancel()
{
    Scaleform::GFx::Value arg(static_cast<const char*>(editName));
    menuObj.Invoke("CancelVirtualKeyboardNameEdit", 0, &arg, 1);
    virtualKeyboardOpen = false;
    DAT_1459da210->FUN_141b28970(false);
}
}   // namespace f4m_140b1adb0

// @f4 0x140b1ae60
namespace f4m_140b1ae60 {
namespace Scaleform {
namespace GFx {
class Value;

class ObjectInterface {
public:
  virtual ~ObjectInterface();
};

bool FUN_1420d05e0(ObjectInterface *, void *, const char *, const Value &,
                   bool);
void FUN_1420b9c80(ObjectInterface *self, Value *value, void *data);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_Int = 3,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };

  union ValueUnion {
    double NValue;
    bool BValue;
    int32_t IValue;
    uint32_t UValue;
    const char *pString;
    void *pData;
  };

  Value(const char *s) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = s;
  }
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }

  bool IsManagedValue() const {
    return ((static_cast<uint32_t>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return FUN_1420d05e0(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  uint64_t DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;
class BSString {
public:
  char *pString;
  unsigned short sLen, sMaxLen;
  BSString() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSString() {
    char *buffer = pString;
    if (buffer)
      MemoryManager::Instance().Deallocate(buffer, false);
  }
  unsigned Length() const {
    return sLen == 0xffff ? static_cast<unsigned>(strlen(pString)) : sLen;
  }
};
class TESBoundObject : public TESForm {};
class TESObjectARMA;
struct ArmorAddon {
  unsigned short usIndex;
  TESObjectARMA *pArmorAddon;
};
struct ModelArray : BSTArrayHeapAllocator, BSTArrayBase {
  ArmorAddon &operator[](unsigned i) const {
    return static_cast<ArmorAddon *>(data)[i];
  }
};
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class TESObjectARMO : public TESBoundObject {
public:
  struct InstanceData : TBO_InstanceData {
    char modifiers[0x56 - 0x10];
    unsigned short usIndex;
  };
  char armorFields[0x250 - 0x20];
  InstanceData data;
  ModelArray ModelArrayData;
};
class InstancePtr {
public:
  TESObjectARMO::InstanceData *ptr;
  InstancePtr() : ptr(0) {}
  ~InstancePtr() {
    TESObjectARMO::InstanceData *data = ptr;
    if (data && !_InterlockedDecrement(&data->refCount))
      delete data;
  }
};
class ExtraDataList;
class BGSInventoryItem {
public:
  TESBoundObject *pObject;
  void *spStackData;
  const ExtraDataList *GetExtraDataAt(unsigned) const;
};
struct ModelHandle {
  void *pEntry;
};
class Actor;
extern Actor *DAT_145aa4388;
extern int FUN_140d74610(const Actor *);
extern const char *FUN_14032f130(TESObjectARMA *, int);
class BGSObjectInstanceExtra;
extern void FUN_14003dba0(const BGSObjectInstanceExtra *,
                          const TESBoundObject *, InstancePtr &);
namespace BSModelDB {
struct ArgsType {
  unsigned eLODFadeMult, uiLoadLevel;
  bool bPrepareAfterLoad : 1, bFaceGenModel : 1, bUseErrorMarker : 1,
      bPerformProcess : 1, bCreateFadeNode : 1, bLoadTextures : 1;
  ArgsType()
      : eLODFadeMult(0), uiLoadLevel(0), bPrepareAfterLoad(true),
        bFaceGenModel(false), bUseErrorMarker(true), bPerformProcess(true),
        bCreateFadeNode(false), bLoadTextures(true) {}
};
} // namespace BSModelDB
extern void FUN_141c8de20(const char *, ModelHandle &,
                          const BSModelDB::ArgsType &, unsigned);
extern void *FUN_140195840(ModelHandle *, void *);
extern int FUN_1400431d0(char *, size_t, const char *, ...);
class Inventory3DManager {
public:
  void QueueLoad3D(const BGSInventoryItem &, unsigned, TESForm *);
};
extern void FUN_1412c13d0(Value &, const char *, bool, bool);
class TESDescription {};
class BGSMessage : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
class LegendaryMod : public TESForm {
public:
  char nameData[0x10];
  TESDescription description;
};
extern BGSMessage *FUN_140049c00(TESForm *);
extern LegendaryMod *FUN_140089f10(const ExtraDataList *);
extern void FUN_14014faf0(const TESDescription *, BSString &, const TESForm *);
class ExamineMenu {
public:
  virtual void MenuSlot0();
  virtual void MenuSlot1();
  virtual void MenuSlot2();
  virtual void MenuSlot3();
  virtual void MenuSlot4();
  virtual void MenuSlot5();
  virtual void MenuSlot6();
  virtual void MenuSlot7();
  virtual void MenuSlot8();
  virtual void MenuSlot9();
  virtual void MenuSlot10();
  virtual void MenuSlot11();
  virtual void MenuSlot12();
  virtual void MenuSlot13();
  virtual void MenuSlot14();
  virtual void MenuSlot15();
  virtual void MenuSlot16();
  virtual void MenuSlot17();
  virtual void MenuSlot18();
  virtual void MenuSlot19();
  virtual void MenuSlot20();
  virtual void MenuSlot21();
  virtual void MenuSlot22();
  virtual void MenuSlot23();
  virtual void MenuSlot24();
  virtual void MenuSlot25();
  virtual void MenuSlot26();
  virtual void MenuSlot27();
  virtual void MenuSlot28();
  virtual void MenuSlot29();
  virtual TESBoundObject *GetSelectedObject();
  virtual void MenuSlot31();
  virtual void MenuSlot32();
  virtual void MenuSlot33();
  virtual void MenuSlot34();
  virtual void MenuSlot35();
  virtual void MenuSlot36();
  virtual void MenuSlot37();
  virtual const BGSObjectInstanceExtra *GetInstanceExtra();
  virtual void MenuSlot39();
  virtual void MenuSlot40();
  virtual void MenuSlot41();
  virtual void CreateModdedInventoryItem();
  virtual void MenuSlot43();
  virtual const char *GetItemName();
  char menuHeader[0x20 - 8];
  Value MenuObj;
  char inputData[0x110 - 0x40];
  Inventory3DManager _3DModelManager;
  char inventoryViews[0x4a8 - 0x111];
  Value ItemNameTextField;
  char modViews[0x548 - 0x4c8];
  BGSInventoryItem ModdedInventoryItem;
  bool bQueueItemHighlight;
  float ZoomDistance;
  char cameraData[0x590 - 0x560];
  ModelHandle hattachPointSource3D;
  char inspectState[0x5ef - 0x598];
  bool InspectingFeaturedItem, ShowFeaturedItemMessage;
  BGSInventoryItem *GetModdedItem() {
    if (!ModdedInventoryItem.pObject)
      CreateModdedInventoryItem();
    return ModdedInventoryItem.pObject ? &ModdedInventoryItem : 0;
  }

protected:
  virtual void ShowCurrent3D();
};
// src: PC_PDB_2019 0x140b1ae60
void ExamineMenu::ShowCurrent3D() {
  ZoomDistance = 0;
  FUN_140195840(&hattachPointSource3D, 0);
  BGSInventoryItem *item = GetModdedItem();
  if (item) {
    TESBoundObject *base = GetSelectedObject();
    if (base && base->cFormType == 0x1d) {
      TESObjectARMO *armor = static_cast<TESObjectARMO *>(base);
      InstancePtr spcurrentExtra;
      const BGSObjectInstanceExtra *extra = GetInstanceExtra();
      BGSInventoryItem *modded = GetModdedItem();
      if (extra && modded)
        FUN_14003dba0(extra, modded->pObject, spcurrentExtra);
      unsigned id = spcurrentExtra.ptr ? spcurrentExtra.ptr->usIndex
                                       : armor->data.usIndex;
      ModelArray *addons = &armor->ModelArrayData;
      if (addons && addons->size) {
        unsigned index = ~0u;
        for (unsigned i = 0; i < addons->size; ++i) {
          if ((*addons)[i].usIndex == id)
            index = i;
        }
        if (index == ~0u) {
          char assertBuf[260];
          unsigned formID = armor->iFormID;
          FUN_1400431d0(
              assertBuf, sizeof(assertBuf),
              "No armor model index in '%s' (%08X) for addon index %u.",
              armor->GetFormEditorID(), formID, id);
          index = 0;
        }
        BSModelDB::ArgsType args;
        TESObjectARMA *addon = (*addons)[index].pArmorAddon;
        const char *model = FUN_14032f130(addon, FUN_140d74610(DAT_145aa4388));
        FUN_141c8de20(model, hattachPointSource3D, args, 1);
      }
    }
    _3DModelManager.QueueLoad3D(*item, 0, 0);
  }
  FUN_1412c13d0(ItemNameTextField, GetItemName(), false, false);
  BSString description;

  const bool validItem = item && item->pObject;
  if (validItem) {
    if (InspectingFeaturedItem && ShowFeaturedItemMessage) {
      BGSMessage *message = FUN_140049c00(item->pObject);
      if (message)
        FUN_14014faf0(&message->description, description, 0);
    }
    if (!description.Length()) {
      LegendaryMod *mod = FUN_140089f10(item->GetExtraDataAt(0));
      if (mod)
        FUN_14014faf0(&mod->description, description, 0);
    }
  }
  const char *text =
      validItem && description.pString ? description.pString : "";
  MenuObj.SetMember("legendaryItemDescription", text);
  bQueueItemHighlight = true;
}
}   // namespace f4m_140b1ae60
