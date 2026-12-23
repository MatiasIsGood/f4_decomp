// src/f4staging/f4blk_140b90000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140b92800
namespace f4m_140b92800 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* FUN_140b856d0(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(long v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->FUN_140b856d0(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<long>(member->value)));
}
}   // namespace f4m_140b92800

// @f4 0x140b92890
namespace f4m_140b92890 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* FUN_140b8ad80(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->FUN_140b8ad80(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace f4m_140b92890

// @f4 0x140b92920
namespace f4m_140b92920 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* FUN_1409fc280(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->FUN_1409fc280(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace f4m_140b92920

// @f4 0x140b929b0
namespace f4m_140b929b0 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* FUN_1409fc310(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->FUN_1409fc310(memberName);
    out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
}
}   // namespace f4m_140b929b0

// @f4 0x140b92a40
namespace f4m_140b92a40 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* FUN_140b8ad80(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->FUN_140b8ad80(memberName);
    if (member) {
        out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
    }
}
}   // namespace f4m_140b92a40

// @f4 0x140b92ad0
namespace f4m_140b92ad0 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* FUN_1409fc280(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->FUN_1409fc280(memberName);
    if (member) {
        out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<double>(member->value)));
    }
}
}   // namespace f4m_140b92ad0

// @f4 0x140b92b70
namespace f4m_140b92b70 {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* FUN_141b42900() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* FUN_1409fc310(const BSFixedString& name);
};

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
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void FUN_1420b9c80(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->FUN_1420b9c80(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->FUN_1420d05e0(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->FUN_1409fc310(memberName);
    if (member) {
        out.SetMember(fieldName.FUN_141b42900(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
    }
}
}   // namespace f4m_140b92b70
