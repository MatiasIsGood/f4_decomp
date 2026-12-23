// src/f4staging/f4blk_1420f0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1420f1020
namespace f4m_1420f1020 {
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
        VT_DisplayObject = 10,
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::GetMemberFloat  // src: modding community (Buffout 4 PDB)
    float FUN_1420f1020(const char* name);
};

// Reads a number member of the object as a float.  src: modding community (Buffout 4 PDB)
float BSGFxObject::FUN_1420f1020(const char* name)
{
    Scaleform::GFx::Value value;
    GetMember(name, &value);
    float result;
    uint32_t type = value.Type & VTC_TypeMask;
    if (type == VT_Int) {
        result = static_cast<float>(value.mValue.IValue);
    } else if (type == VT_UInt) {
        result = static_cast<float>(value.mValue.UIValue);
    } else {
        result = static_cast<float>(value.mValue.NValue);
    }
    return result;
}
}   // namespace f4m_1420f1020

// @f4 0x1420f10c0
namespace f4m_1420f10c0 {
class Value;

class ObjectInterface
{
public:
    bool FUN_1420d05e0(void* data, const char* name, const Value& value, bool isDisplayObject);
    void FUN_1420b9c80(Value* value, void* data);
};

class Value
{
public:
    ObjectInterface* objectInterface;
    uint32_t type;
    uint32_t unk0C;
    union
    {
        void* data;
        const char* string;
    } value;

    Value(const char* text) : objectInterface(0), type(6)
    {
        value.string = text;
    }
    ~Value()
    {
        if (IsManagedValue())
            objectInterface->FUN_1420b9c80(this, value.data);
    }

    bool IsManagedValue() const { return (type >> 6) & 1; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0xa; }

    bool SetMember(const char* name, const Value& member) const
    {
        return objectInterface->FUN_1420d05e0(value.data, name, member, IsDisplayObject());
    }

    void FUN_1420f10c0(const char* name, const char* text);
};

void Value::FUN_1420f10c0(const char* name, const char* text)
{
    SetMember(name, Value(text));
}
}   // namespace f4m_1420f10c0

// @f4 0x1420f1130
namespace f4m_1420f1130 {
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
        VT_DisplayObject = 10,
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberBool  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1130(const char* name, bool value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::FUN_1420f1130(const char* name, bool value)
{
    SetMember(name, Scaleform::GFx::Value(value));
}
}   // namespace f4m_1420f1130

// @f4 0x1420f11a0
namespace f4m_1420f11a0 {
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
        VT_DisplayObject = 10,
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberInt  // src: modding community (Buffout 4 PDB)
    void FUN_1420f11a0(const char* name, int32_t value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::FUN_1420f11a0(const char* name, int32_t value)
{
    SetMember(name, Scaleform::GFx::Value(value));
}
}   // namespace f4m_1420f11a0

// @f4 0x1420f1280
namespace f4m_1420f1280 {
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
        VT_DisplayObject = 10,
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
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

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
    // BSGFxObject::SetMemberFloat  // src: modding community (Buffout 4 PDB)
    void FUN_1420f1280(const char* name, float value);
};

// Sets a member of the object.  src: modding community (Buffout 4 PDB)
void BSGFxObject::FUN_1420f1280(const char* name, float value)
{
    SetMember(name, Scaleform::GFx::Value(static_cast<double>(value)));
}
}   // namespace f4m_1420f1280

// @f4 0x1420f1300
namespace f4m_1420f1300 {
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

    Value(const Value& other);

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
    // BSGFxObject::GetElement  // src: modding community (Buffout 4 PDB)
    Scaleform::GFx::Value GetElement(uint32_t index);
};

// Writes formatted text into a buffer.  src: modding community (Buffout 4 PDB)
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

// The format of an element's name ("%u").  src: reasoned
extern const char DAT_142c4bde0[];

// An element of the object: from the array, or else the member named by the index.
Scaleform::GFx::Value BSGFxObject::GetElement(uint32_t index)
{
    Scaleform::GFx::Value result;
    if (IsArray()) {
        Value::GetElement(index, &result);
    } else {
        char name[11];
        FormatTextBuffer(name, sizeof(name), DAT_142c4bde0, index);
        GetMember(name, &result);
    }
    return result;
}
}   // namespace f4m_1420f1300

// @f4 0x1420f13b0
namespace f4m_1420f13b0 {
int FormatTextBuffer(char* a_buffer, unsigned __int64 a_size, const char* a_format, ...);

// Scaleform GFx::Value as laid out in the game: object interface, type, payload, aux data.
namespace Scaleform { namespace GFx {
class Value
{
public:
    class ObjectInterface;

    enum
    {
        kTypeMask = 0x8F,
        kDisplayObject = 0x0A,
        kManagedBit = 0x40
    };

    Value() : objectInterface(0), type(0) {}
    Value(const Value& other);
    ~Value();
    Value& operator=(const Value& other);

    bool IsManaged() const { return (type & kManagedBit) != 0; }
    bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }

    ObjectInterface* objectInterface;  // 00
    uint32_t type;                     // 08
    union ValueUnion { void* data; double number; } value;  // 10
    uint64_t dataAux;                  // 18
};
} }

void FUN_1420b9c30(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);
void FUN_1420b9c80(Scaleform::GFx::Value::ObjectInterface* objectInterface, Scaleform::GFx::Value* value, void* data);
bool FUN_1420a8060(Scaleform::GFx::Value::ObjectInterface* objectInterface, void* data, const char* name, Scaleform::GFx::Value* result, bool isDisplayObject);

inline Scaleform::GFx::Value::Value(const Value& other) :
    objectInterface(0),
    type(other.type),
    value(other.value),
    dataAux(other.dataAux)
{
    if (other.IsManaged()) {
        objectInterface = other.objectInterface;
        FUN_1420b9c30(objectInterface, this, value.data);
    }
}

inline Scaleform::GFx::Value::~Value()
{
    if (IsManaged()) {
        FUN_1420b9c80(objectInterface, this, value.data);
        objectInterface = 0;
    }
}

inline Scaleform::GFx::Value& Scaleform::GFx::Value::operator=(const Value& other)
{
    if (this != &other) {
        if (IsManaged()) {
            FUN_1420b9c80(objectInterface, this, value.data);
            objectInterface = 0;
        }
        type = other.type;
        value = other.value;
        dataAux = other.dataAux;
        if (other.IsManaged()) {
            objectInterface = other.objectInterface;
            FUN_1420b9c30(objectInterface, this, value.data);
        }
    }
    return *this;
}

// Walks a dotted member path (for example "a.b.c") starting at root and returns the final member.
Scaleform::GFx::Value FUN_1420f13b0(const Scaleform::GFx::Value& root, const char* path)
{
    Scaleform::GFx::Value result;
    Scaleform::GFx::Value current(root);
    char buffer[260];
    FormatTextBuffer(buffer, 260, "%s.", path);
    char* context = 0;
    for (char* token = strtok_s(buffer, ".", &context); token; token = strtok_s(0, ".", &context)) {
        FUN_1420a8060(current.objectInterface, current.value.data, token, &result, current.IsDisplayObject());
        current = result;
    }
    return result;
}
}   // namespace f4m_1420f13b0

// @f4 0x1420f1770
namespace f4m_1420f1770 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* DAT_146577df0;
extern unsigned char DAT_146577e00[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1770
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject)
    : BSGFxDisplayObject(), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!DAT_146577df0) {
        DAT_146577df0 = new (DAT_146577e00) ColorUpdateSource(&DAT_1458cec18->shutdownSource);
    }
    DAT_146577df0->source.RegisterSink(this);
}
}   // namespace f4m_1420f1770

// @f4 0x1420f1890
namespace f4m_1420f1890 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* DAT_146577df0;
extern unsigned char DAT_146577e00[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1890
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name)
    : BSGFxDisplayObject(parent, name), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!DAT_146577df0) {
        DAT_146577df0 = new (DAT_146577e00) ColorUpdateSource(&DAT_1458cec18->shutdownSource);
    }
    DAT_146577df0->source.RegisterSink(this);
}
}   // namespace f4m_1420f1890

// @f4 0x1420f19b0
namespace f4m_1420f19b0 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* DAT_146577df0;
extern unsigned char DAT_146577e00[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f19b0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name)
    : BSGFxDisplayObject(movie, name), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!DAT_146577df0) {
        DAT_146577df0 = new (DAT_146577e00) ColorUpdateSource(&DAT_1458cec18->shutdownSource);
    }
    DAT_146577df0->source.RegisterSink(this);
}
}   // namespace f4m_1420f19b0

// @f4 0x1420f1ad0
namespace f4m_1420f1ad0 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    bool IsDisplayObject() const { return (Type & 0x8f) == 10; }
    ~Value();

private:
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union ValueUnion {
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray() {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~BSTArray();

private:
    Allocator allocator;
    BSTArrayBase base;
};

class BSGFxFunctionBase;
class UsesBSGFXFunctionHandler {
    BSTArray<BSGFxFunctionBase*> functions;
};

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    bool HasMember(const char* name) const;
    bool GetMemberBool(const char* name) const;
};

class BSGFxDisplayObject {
public:
    struct DisplayObjectInit;
    BSGFxDisplayObject();
    BSGFxDisplayObject(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxDisplayObject(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxDisplayObject(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    virtual ~BSGFxDisplayObject();

protected:
    BSGFxObject FlashObject;

private:
    BSGFxDisplayObject* parent;
    float width;
    float height;
};

enum BSEventNotifyControl { kContinue, kStop };

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<Event>* sink);
};

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

class BSTGlobalEvent {
public:
    struct KillSDMEvent;
    class KillSDMEventSource : public BSTEventSource<KillSDMEvent> {};

    template <class Event>
    class EventSource : public BSTEventSink<KillSDMEvent> {
    public:
        explicit EventSource(KillSDMEventSource* shutdownSource);
        BSEventNotifyControl ProcessEvent(const KillSDMEvent&, BSTEventSource<KillSDMEvent>*) override;

    private:
        void* singletonRegistration;

    public:
        BSTEventSource<Event> source;

    private:
        unsigned char eventSourceStorage[0x57];
    };

    void* singletonState[2];
    KillSDMEventSource shutdownSource;
};

struct ApplyColorUpdateEvent;
extern BSTGlobalEvent* DAT_1458cec18;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* DAT_146577df0;
extern unsigned char DAT_146577e00[];

enum HUDColorTypes { kNoHUDColor };
enum BackgroundColorTypes { kNoBackgroundColor, kShadedBackground };

struct UIShaderColors {
    UIShaderColors()
        : horizontalRange(0), verticalRange(0), backgroundRedGreen(0), backgroundBlueAlpha(0),
          multiplierRedGreen(0), multiplierBlueAlpha(0), alpha(1.0f), flags(0) {}

    uint64_t horizontalRange;
    uint64_t verticalRange;
    uint64_t backgroundRedGreen;
    uint64_t backgroundBlueAlpha;
    uint64_t multiplierRedGreen;
    uint64_t multiplierBlueAlpha;
    float alpha;
    unsigned int flags;
};

class BSGFxShaderFXTarget : public BSGFxDisplayObject, public BSTEventSink<ApplyColorUpdateEvent> {
public:
    explicit BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& parent, const char* name);
    BSGFxShaderFXTarget(const Scaleform::GFx::Movie& movie, const char* name);
    BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init);
    ~BSGFxShaderFXTarget() override;
    BSEventNotifyControl ProcessEvent(const ApplyColorUpdateEvent&, BSTEventSource<ApplyColorUpdateEvent>*) override;
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);

private:
    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    HUDColorTypes eHUDColorType;
    BackgroundColorTypes eBackgroundColorType;
};

// src: PC_PDB_2019 0x1420f1ad0
BSGFxShaderFXTarget::BSGFxShaderFXTarget(BSGFxDisplayObject& parent, const DisplayObjectInit& init)
    : BSGFxDisplayObject(parent, init), eHUDColorType(kNoHUDColor), eBackgroundColorType(kNoBackgroundColor) {
    if (FlashObject.IsDisplayObject() && FlashObject.HasMember("bUseShadedBackground") &&
        FlashObject.GetMemberBool("bUseShadedBackground")) {
        EnableShadedBackground(kShadedBackground, 1.0f);
    }

    typedef BSTGlobalEvent::EventSource<ApplyColorUpdateEvent> ColorUpdateSource;
    if (!DAT_146577df0) {
        DAT_146577df0 = new (DAT_146577e00) ColorUpdateSource(&DAT_1458cec18->shutdownSource);
    }
    DAT_146577df0->source.RegisterSink(this);
}
}   // namespace f4m_1420f1ad0

// @f4 0x1420f1f40
namespace f4m_1420f1f40 {
struct ColorSettings {
    float values[24];
};

struct SendFlag {
    uint8_t value;
};

struct EventSinkList {
    uint8_t state[0x10];
};

namespace BSTGlobalEvent {
template <class Event>
struct EventSource {
    EventSource(void* owner);
    void* operator new(size_t, void* where) { return where; }
    void operator delete(void*, void*) {}
    uint8_t unk00[0x10];
    EventSinkList sinks;        // +0x10
};
}

struct ApplyColorUpdateEvent;

extern __declspec(align(16)) ColorSettings DAT_146577d90;
extern BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* DAT_146577df0;
extern uint8_t DAT_146577e00[];
extern uint8_t* DAT_1458cec18;
void FUN_1420f3e40(EventSinkList* sinks, SendFlag* flag);


void FUN_1420f1f40(const ColorSettings* settings)
{
    SendFlag flag = SendFlag();
    DAT_146577d90 = *settings;
    BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>* source = DAT_146577df0;
    if (!source) {
        source = new (DAT_146577e00) BSTGlobalEvent::EventSource<ApplyColorUpdateEvent>(DAT_1458cec18 + 0x10);
        DAT_146577df0 = source;
    }
    FUN_1420f3e40(&source->sinks, &flag);
}
}   // namespace f4m_1420f1f40
