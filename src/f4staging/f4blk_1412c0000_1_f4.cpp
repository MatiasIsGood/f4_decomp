// src/f4staging/f4blk_1412c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstring>

// @f4 0x1412c1230
namespace f4m_1412c1230 {
class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        char* GetBuffer() const { return buffer; }

    private:
        char* buffer;
    };
};

int GetUtf8SequenceLength(unsigned int codePoint);

namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** text);
void EncodeChar(char* buffer, __int64* offset, unsigned int codePoint);

inline unsigned long DecodeNextChar(const char** text)
{
    unsigned long codePoint = DecodeNextChar_Advance0(text);
    if (!codePoint)
        --*text;
    return codePoint;
}

inline unsigned long DecodeStringChar(const char*& cursor, int& firstByte)
{
    firstByte = cursor ? *cursor : 0;
    return DecodeNextChar(&cursor);
}
}

namespace GFx {
class Value;
class Movie {
public:
    void CreateString(Value* value, const char* text);
};
}
}

namespace UIUtils {
// src: PC_PDB_2019 0x1412c1230
void CreateManagedString(Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value, const char* text)
{
    const size_t length = std::strlen(text);
    bool valid = true;
    const char* cursor = text;
    int encodedLength = 0;
    if (cursor) {
        int firstByte;
        unsigned long codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
        if (!codePoint && firstByte)
            goto transcode;
        while (valid && codePoint) {
            if (codePoint == 0xfffd)
                valid = false;
            codePoint = Scaleform::UTF8Util::DecodeStringChar(cursor, firstByte);
            if (!codePoint && firstByte)
                goto transcode;
        }
    }
    if (valid)
        goto copyUtf8;
transcode: {
        for (unsigned int i = 0; i < length; ++i) {
            encodedLength += GetUtf8SequenceLength(text[i] & 0xff);
        }
        MemoryManager::AutoScrapBuffer buffer(encodedLength + 1, 8);
        __int64 offset = 0;
        for (unsigned int i = 0; i < length; ++i)
            Scaleform::UTF8Util::EncodeChar(buffer.GetBuffer(), &offset, text[i] & 0xff);
        buffer.GetBuffer()[encodedLength] = '\0';
        movie.CreateString(value, buffer.GetBuffer());
    }
    return;

copyUtf8:
    movie.CreateString(value, text);
}
}
}   // namespace f4m_1412c1230

// @f4 0x1412c13d0
namespace f4m_1412c13d0 {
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

namespace UIUtils {
// UIUtils::SetText  // src: modding community (Buffout 4 PDB)
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool updateSize);

// Sets the text of a text field of a movie.
void SetText(Scaleform::GFx::Value& object, const char* text, bool html, bool updateSize)
{
    Scaleform::GFx::Value args[3] = { text, html, updateSize };
    object.Invoke("SetText", 0, args, 3);
}
}
}   // namespace f4m_1412c13d0
