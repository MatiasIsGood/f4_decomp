// src/f4staging/f4blk_140bc0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <string.h>
#include <intrin.h>

// @f4 0x140bc94d0
#pragma push_macro("SF_INLINE")
namespace f4m_140bc94d0 {
// Scaleform's own inline marker (Kernel/SF_Types.h: __forceinline under MSVC).  src: modding community (Scaleform SDK)
#define SF_INLINE __forceinline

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
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F,
    };

    union ValueUnion {
        double NValue;
        bool BValue;
        int IValue;
        unsigned int UIValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    // The movie side of a managed value.  src: PC_PDB_2019 (class name)
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();
        // src: PC_PDB_2019 (bound names)
        bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        bool GetElement(void* data, unsigned int index, Value* value) const;
        unsigned int GetArraySize(void* data) const;
        bool RemoveElements(void* data, unsigned int index, int count);
        bool PushBack(void* data, const Value& value);
        bool Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t argCount, bool isDisplayObject);
        // src: PC_PDB_2019 (bound name)
        void ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: PC_PDB_2019 0x1420b9c80
        void ObjectRelease(Value* value, void* data);

        // The movie the values belong to.  src: modding community (Scaleform SDK: pMovieRoot)
        class Movie* pMovieRoot;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(unsigned int v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(const Value& src) : pObjectInterface(0), Type(src.Type), mValue(src.mValue), DataAux(src.DataAux)
    {
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    // src: PC_PDB_2019 (bound name; the game keeps it out of line)
    const Value& operator=(const Value& src);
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

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsBool() const { return GetType() == VT_Boolean; }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool IsString() const { return GetType() == VT_String; }
    bool IsUInt() const { return GetType() == VT_UInt; }
    bool IsInt() const { return GetType() == VT_Int; }
    bool IsNumber() const { return GetType() == VT_Number; }
    bool GetBool() const { return mValue.BValue; }
    int GetInt() const { return mValue.IValue; }
    unsigned int GetUInt() const { return mValue.UIValue; }
    double GetNumber() const { return mValue.NValue; }
    SF_INLINE const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    bool GetElement(unsigned int index, Value* value) const
    {
        return pObjectInterface->GetElement(mValue.pData, index, value);
    }
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(mValue.pData); }
    bool RemoveElements(unsigned int index, int count = -1)
    {
        return pObjectInterface->RemoveElements(mValue.pData, index, count);
    }
    bool RemoveElement(unsigned int index) { return RemoveElements(index, 1); }
    bool PushBack(const Value& value) { return pObjectInterface->PushBack(mValue.pData, value); }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t argCount)
    {
        return pObjectInterface->Invoke(mValue.pData, result, name, args, argCount, IsDisplayObject());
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

// A call from a movie into game code.  src: PC_PDB_2019 (class name and layout)
class FunctionHandler {
public:
    struct Params {
        Value* pRetVal;
        Movie* pMovie;
        Value* pThis;
        Value* pArgsWithThisRef;
        Value* pArgs;
        unsigned int ArgCount;
        void* pUserData;
    };
};

}  // namespace GFx
}  // namespace Scaleform

// A string from the game's string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    const char* QString() const;
    bool empty() const
    {
        const char* string = QString();
        return !string || !*string;
    }
    const char* data;
};

// A terminal.  src: PC_PDB_2019 (class name); layout src: reasoned (the header text at +1D0)
class BGSTerminal {
public:
    uint8_t pad000[0x1d0];
    BGSLocalizedString headerText;   // +1D0
};
// The terminal shown.  src: reasoned
extern BGSTerminal* DAT_145a68c38;

// The header shown when a terminal has none.  src: PC_PDB_2019 (symbol name)
extern SettingT<GameSettingCollection> sTerminalHeader;

// A menu.  src: PC_PDB_2019 (class name and layout)
class IMenu {
public:
    virtual ~IMenu();
    uint8_t pad08[0x18];
    Scaleform::GFx::Value menuObj;   // +20
};

// The terminal menu.  src: PC_PDB_2019 (class name)
class TerminalMenu : public IMenu {
public:
    // The parts of the screen.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum Element {
        kHeader = 0,
    };
    // src: PC_PDB_2019 (bound names)
    void SetElementVisibility(Element element, bool visible);
    void SetHeaderText();
};

// Shows the terminal's header, or the default header when it has none.
// src: PC_PDB_2019 0x140bc94d0
void TerminalMenu::SetHeaderText()
{
    const char* text;
    if (DAT_145a68c38 && DAT_145a68c38->headerText.QString() && !DAT_145a68c38->headerText.empty()) {
        text = DAT_145a68c38->headerText.QString();
    } else {
        text = sTerminalHeader.uValue.str;
    }
    menuObj.SetMember("headerText", Scaleform::GFx::Value(text));
    SetElementVisibility(kHeader, true);
}
}   // namespace f4m_140bc94d0
#pragma pop_macro("SF_INLINE")

// @f4 0x140bc9a10
namespace f4m_140bc9a10 {
// TerminalMenu::UpdateBackButtonText

enum UI_MESSAGE_TYPE
{
    MESSAGE_TYPE_6 = 6
};

class BSFixedString
{
public:
    BSFixedString(const char* text);
    ~BSFixedString();
private:
    void* m_data;
};

class BSUIMessageData
{
public:
    static void SendUIStringBoolMessage(const BSFixedString& menu,
                                        UI_MESSAGE_TYPE type,
                                        const BSFixedString& field,
                                        bool value);
};

struct TerminalMenu
{
    char reserved0[0x1e0];
    int  state;   // +0x1e0
    char reserved1[0x5c];
    unsigned int mode;   // +0x240
};

void FUN_140bc9a10(TerminalMenu* menu)
{
    bool value;
    unsigned int mode = menu->mode;
    if (mode < 4 || mode > 5)
        value = menu->state != 0;
    else
        value = true;

    BSUIMessageData::SendUIStringBoolMessage(BSFixedString("TerminalMenuButtons"),
                                             MESSAGE_TYPE_6,
                                             BSFixedString("SetExitButtonText"),
                                             value);
}
}   // namespace f4m_140bc9a10

// @f4 0x140bc9e00
namespace f4m_140bc9e00 {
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

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:

};

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie;
}
}

namespace UIUtils {
// UIUtils::CreateManagedString  // src: modding community (Buffout 4 PDB)
void FUN_1412c1230(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* out, const char* text);
}

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // The parts of the screen.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Element {
        ELEMENT_0,
        ELEMENT_1,
        ELEMENT_DISPLAY_TEXT,
        ELEMENT_3,
        ELEMENT_LIST
    };

    // TerminalMenu::SetElementVisibility  // src: modding community (Buffout 4 PDB)
    void FUN_140bc93e0(Element element, bool visible);

    // TerminalMenu::ActivateList  // src: modding community (Buffout 4 PDB)
    void ActivateList(bool active);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;  // src: reasoned (+0x40)
    uint8_t pad048[0x118];  // src: reasoned (the list object starts at +0x160)
    BSGFxObject list;
};

// Shows or hides the list; an inactive list also stops taking input.
void TerminalMenu::ActivateList(bool active)
{
    FUN_140bc93e0(ELEMENT_LIST, active);
    if (!active) {
        list.SetMember("disableInput", Scaleform::GFx::Value(true));
    }
}
}   // namespace f4m_140bc9e00

// @f4 0x140bc9ea0
namespace f4m_140bc9ea0 {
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

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // What the terminal shows.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Mode {
        MODE_0,
        MODE_1,
        MODE_2,
        MODE_3
    };

    // TerminalMenu::SetDisplayMode  // src: modding community (Buffout 4 PDB)
    void FUN_140bc9ea0(Mode mode);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
};

// Tells the movie which display mode to use (only modes 1 and 3 are passed on).  src: modding community (Buffout 4 PDB)
void TerminalMenu::FUN_140bc9ea0(Mode mode)
{
    Scaleform::GFx::Value arg;
    switch (mode) {
    case MODE_1:
    case MODE_3:
        arg.SetBoolean(mode == MODE_1);
        menuObj.Invoke("SetDisplayMode", 0, &arg, 1);
        break;
    }
}
}   // namespace f4m_140bc9ea0

// @f4 0x140bc9f40
namespace f4m_140bc9f40 {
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

// A Scaleform object the game holds.  src: modding community (Buffout 4 PDB)
class BSGFxObject : public Scaleform::GFx::Value {
public:

};

namespace Scaleform {
namespace GFx {
// A loaded Flash movie.  src: modding community (Buffout 4 PDB)
class Movie;
}
}

namespace UIUtils {
// UIUtils::CreateManagedString  // src: modding community (Buffout 4 PDB)
void FUN_1412c1230(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* out, const char* text);
}

// The terminal screen.  src: RTTI
class TerminalMenu {
public:
    // The parts of the screen.  src: modding community (Buffout 4 PDB, name); values src: reasoned
    enum Element {
        ELEMENT_0,
        ELEMENT_1,
        ELEMENT_DISPLAY_TEXT,
        ELEMENT_3,
        ELEMENT_LIST
    };

    // TerminalMenu::SetElementVisibility  // src: modding community (Buffout 4 PDB)
    void FUN_140bc93e0(Element element, bool visible);

    // TerminalMenu::SetDisplayText  // src: modding community (Buffout 4 PDB)
    void SetDisplayText(const char* text);

    uint8_t pad000[0x20];  // src: reasoned (the menu object starts at +0x20)
    Scaleform::GFx::Value menuObj;
    Scaleform::GFx::Movie* uiMovie;  // src: reasoned (+0x40)
    uint8_t pad048[0x118];  // src: reasoned (the list object starts at +0x160)
    BSGFxObject list;
};

// Puts the text on the screen; the text part is shown only when there is text.
void TerminalMenu::SetDisplayText(const char* text)
{
    if (text) {
        Scaleform::GFx::Value value;
        UIUtils::FUN_1412c1230(*uiMovie, &value, text);
        menuObj.SetMember("displayText", value);
    }
    FUN_140bc93e0(ELEMENT_DISPLAY_TEXT, text != 0);
}
}   // namespace f4m_140bc9f40

// @f4 0x140bc9fe0
namespace f4m_140bc9fe0 {
class BSFixedString {
  const char *pString;

public:
  unsigned int QLength() const;
  const char *QString() const;
  BSFixedString &operator=(const BSFixedString &aRhs);
  operator const char *() const { return QString(); }
};

class NiTexture {
public:
  virtual ~NiTexture();
  virtual void DeleteThis();
  volatile long m_uiRefCount;
  BSFixedString m_kName;
  void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
  void DecRefCount() {
    long lCount = _InterlockedDecrement(&m_uiRefCount);
    if (lCount == 0)
      DeleteThis();
  }
};

template <class T> class NiPointer {
  T *m_pObject;

public:
  NiPointer(T *apObject = 0) : m_pObject(apObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() {
    T *pObject = m_pObject;
    if (pObject)
      pObject->DecRefCount();
  }
  operator T *() const { return m_pObject; }
  T *operator->() const { return m_pObject; }
};

extern int FUN_141c963b0(char const *apNameText, NiPointer<NiTexture> &arResult,
                         bool abAllowSearch, bool abIsCubeMap,
                         unsigned int auiLoadLevel, bool abReplicateCubeMap,
                         bool abIsSRGB, bool aAllowDegrade);
extern void FUN_1420b9c80(void *self, void *val, void *pobj);
extern bool FUN_1420b1d20(void *self, void *pdata, void *presult,
                          char const *name, void *pargs, unsigned __int64 nargs,
                          bool isdobj);

class Value {
public:
  void *pObjectInterface;
  unsigned Type;
  union {
    void *pData;
    const char *pString;
  };
  unsigned __int64 dataAux;
  Value() : pObjectInterface(0), Type(0) {}
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
  }
  bool IsManagedValue() const { return (Type & 0x40) != 0; }
  void ReleaseManagedValue() {
    FUN_1420b9c80(pObjectInterface, this, pData);
    pObjectInterface = 0;
  }
  void SetString(const char *s) {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = 6;
    pString = s;
  }
  bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
  bool Invoke(const char *name, const Value *args, unsigned __int64 n) {
    return FUN_1420b1d20(pObjectInterface, pData, 0, name,
                         const_cast<Value *>(args), n, IsDisplayObject());
  }
};

class BSScaleformExternalTexture {
public:
  bool LoadPNG(const BSFixedString &arTexturePath);
  bool SetTexture(NiTexture *apNewTexture);
  const char *GetTextureName() const;
  char data[24];
};

class TerminalMenu {
public:
  enum Element { ELEMENT_DISPLAY_IMAGE = 5 };
  char base[0x20];
  Value menuObj;
  char rest[0x220 - 0x40];
  BSScaleformExternalTexture DisplayImage;

  void SetElementVisibility(Element aeElement, bool abVisible);
  void SetDisplayImage(const BSFixedString &arstrFilePath);
};

// src: PC_PDB_2019 0x140bc9fe0
void TerminalMenu::SetDisplayImage(const BSFixedString &arstrFilePath) {
  bool bLoaded = false;
  if (arstrFilePath.QLength()) {
    if (arstrFilePath.QLength() > 3 &&
        !_stricmp("PNG", (const char *)arstrFilePath + (arstrFilePath.QLength() - 3))) {
      bLoaded = DisplayImage.LoadPNG(arstrFilePath);
    } else {
      NiPointer<NiTexture> sptexture;
      if (FUN_141c963b0(arstrFilePath.QString(), sptexture, true, false, 0,
                        false, false, true) == 0 &&
          sptexture) {
        if (!sptexture->m_kName.QLength())
          sptexture->m_kName = arstrFilePath;
        DisplayImage.SetTexture(sptexture);
        bLoaded = true;
      }
    }
    if (bLoaded) {
      Value param;
      param.SetString(DisplayImage.GetTextureName());
      menuObj.Invoke("LoadDisplayImage", &param, 1);
    }
  }
  SetElementVisibility(ELEMENT_DISPLAY_IMAGE, bLoaded);
}
}   // namespace f4m_140bc9fe0
