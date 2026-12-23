// src/f4staging/f4blk_1420f0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include <memory>
#include "MemoryManager.h"
#include <string.h>

// @f4 0x1420f0040
namespace f4m_1420f0040 {
namespace Scaleform {
namespace GFx {
struct ASStringNode {
    const char* Data;
    void* Manager;
    void* Lowercase;
    int RefCount;
    unsigned Flags;
    unsigned Size;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) ReleaseNode(); }
};

class ASString {
public:
    ASString(ASStringNode* node) : Node(node) { Node->AddRef(); }
    ~ASString() { Node->Release(); }
    ASString& operator=(const ASString& other) {
        other.Node->AddRef();
        Node->Release();
        Node = other.Node;
        return *this;
    }
    ASStringNode* Node;
};

class ASStringManager {
public:
    ASStringNode* CreateStringNode(const char* data, unsigned __int64 size);
};
}

struct StringData {
    unsigned __int64 SizeAndFlags;
    long RefCount;
    char Data[1];
};

class StringHeap;
extern StringHeap* DAT_146577eb0;
extern const char DAT_142d38004[];
extern const char DAT_142eafc08[];

template<class T, class U>
T& FieldAt(U* object, size_t offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(object) + offset);
}

class String {
public:
    String(const char* data);
    String(const char* data, unsigned __int64 size);
    String operator+(const String& other) const;
    String operator+(const char* other) const;
    ~String() {
        StringData* data = GetData();
        if (_InterlockedDecrement(&data->RefCount) == 0) {
            typedef void (*Free)(StringHeap*, void*);
            StringHeap* heap = DAT_146577eb0;
            FieldAt<Free>(*reinterpret_cast<void**>(heap), 0x60)(heap, data);
        }
    }

    StringData* GetData() const {
        return reinterpret_cast<StringData*>(TaggedData & ~uintptr_t(3));
    }

private:
    uintptr_t TaggedData;
};

namespace GFx {
namespace AS3 {
class Traits;

class Class {
public:
    void toString(ASString& result);
    ASString MakeString(const String& text) {
        ASStringManager* manager = FieldAt<ASStringManager*>(
            FieldAt<void*>(FieldAt<void*>(FieldAt<Traits*>(this, 0x28), 0x80), 0x10), 0x208);
        StringData* data = text.GetData();
        return ASString(manager->CreateStringNode(data->Data, data->SizeAndFlags & 0x7fffffffffffffffULL));
    }
};

// src: PC_PDB_2019 0x1420f0040
void Class::toString(ASString& result) {
    Traits* traits = FieldAt<Traits*>(this, 0x28);
    typedef const ASString& (*GetName)(Traits*, ASString*);
    union NameStorage {
        uintptr_t Alignment;
        char Bytes[sizeof(ASString)];
    } storage;
    ASString* nameStorage = reinterpret_cast<ASString*>(storage.Bytes);
    const ASString& name = FieldAt<GetName>(*reinterpret_cast<void**>(traits), 0x20)(traits, nameStorage);
    {
        const char* data = name.Node->Data;
        unsigned size = name.Node->Size;
        String prefix = String(DAT_142eafc08) + String(data, size);
        result = MakeString(prefix + DAT_142d38004);
    }
    nameStorage->~ASString();
}
}
}
}
}   // namespace f4m_1420f0040

// @f4 0x1420f0290
namespace f4m_1420f0290 {
namespace BSStringPool { class Entry; }

class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const BSFixedStringCS&);
    const char* QString() const;
private:
    BSStringPool::Entry* pData;
};

namespace Scaleform {
class RefCountImplCore
{
public:
    virtual ~RefCountImplCore();
private:
    int RefCount;
};

namespace GFx {
class FunctionHandler : public RefCountImplCore {};
class Value;
class Movie
{
public:
    void CreateFunction(Value*, FunctionHandler*, void* = 0);
};
class MovieImpl : public Movie {};

class Value
{
public:
    enum ValueType {
        TypeUndefined = 0, TypeDisplayObject = 10, ManagedFlag = 0x40, TypeMask = 0x8f
    };
    class ObjectInterface
    {
    public:
        virtual ~ObjectInterface();
        bool HasMember(void*, const char*, bool) const;
        bool GetMember(void*, const char*, Value*, bool) const;
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
        MovieImpl* pMovie;
    };

    Value() : pObjectInterface(0), Type(TypeUndefined) {}
    ~Value()
    {
        if (IsManagedValue())
            ReleaseManagedValue();
    }
    const Value& operator=(const Value&);
    Movie* GetMovie() const { return pObjectInterface->pMovie; }
    bool HasMember(const char* name) const
    {
        return pObjectInterface->HasMember(mValue.pData, name, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* result) const
    {
        return pObjectInterface->GetMember(mValue.pData, name, result, IsDisplayObject());
    }
    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
protected:
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

private:
    bool IsManagedValue() const { return (Type & ManagedFlag) != 0; }
    bool IsDisplayObject() const { return (Type & TypeMask) == TypeDisplayObject; }
    union ValueUnion { void* pData; };
    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    unsigned __int64 DataAux;
};
}
}

class BSGFxFunctionBase;
class BSGFxFunctionHandler : public Scaleform::GFx::FunctionHandler
{
public:
    void InitFunctionHandler(BSGFxFunctionBase&, const BSFixedStringCS&, const Scaleform::GFx::Value&);
private:
    Scaleform::GFx::Value FlashTarget;
    Scaleform::GFx::Value OriginalFunctionDefinition;
    BSFixedStringCS FuncName;
    BSGFxFunctionBase* pOwner;
};

// src: PC_PDB_2019 0x1420f0290
void BSGFxFunctionHandler::InitFunctionHandler(BSGFxFunctionBase& arOwner,
    const BSFixedStringCS& arFuncName, const Scaleform::GFx::Value& arFlashTarget)
{
    FlashTarget = arFlashTarget;
    FuncName = arFuncName;
    Scaleform::GFx::Value gfxNewFunction;
    FlashTarget.GetMovie()->CreateFunction(&gfxNewFunction, this);
    if (FlashTarget.HasMember(arFuncName.QString()))
        FlashTarget.GetMember(arFuncName.QString(), &OriginalFunctionDefinition);
    FlashTarget.SetMember(arFuncName.QString(), gfxNewFunction);
    pOwner = &arOwner;
}
}   // namespace f4m_1420f0290

// @f4 0x1420f07f0
namespace f4m_1420f07f0 {
namespace Scaleform {
namespace GFx {
class Movie;
class Value {
public:
    Value() : pObjectInterface(nullptr), Type(VT_Undefined) {}
    ~Value();

private:
    enum ValueType { VT_Undefined = 0 };
    class ObjectInterface;
    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union ValueUnion {
        const char* string;
        void* object;
        double number;
    } mValue;
    uint64_t DataAux;
};
}
}

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);

class BSGFxFunctionBase;

template <class T, class Allocator>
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

class UsesBSGFXFunctionHandler {
    BSTArray<std::unique_ptr<BSGFxFunctionBase>, BSTArrayHeapAllocator> functions;
};

extern "C" bool FUN_142101df0(const Scaleform::GFx::Movie& movie, Scaleform::GFx::Value* value,
                               const char* path);

class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
public:
    BSGFxObject(const Scaleform::GFx::Movie& movie, const char* path);

protected:
    static Scaleform::GFx::Value AcquireFlashObjectByName(const Scaleform::GFx::Movie& movie, const char* path) {
        Scaleform::GFx::Value object;
        FUN_142101df0(movie, &object, path);
        return object;
    }
};

// src: PC_PDB_2019 0x1420f07f0
BSGFxObject::BSGFxObject(const Scaleform::GFx::Movie& movie, const char* path)
    : Value(AcquireFlashObjectByName(movie, path)) {}
}   // namespace f4m_1420f07f0

// @f4 0x1420f08d0
namespace f4m_1420f08d0 {
namespace Scaleform {
namespace UTF8Util {
unsigned long DecodeNextChar_Advance0(const char** putf8Buffer);
void EncodeChar(char* pbuffer, __int64* pindex, unsigned long ucsCharacter);
int GetEncodeCharSize(unsigned long ucsCharacter);

// Decodes the next character without moving past a terminating null (Scaleform's inline from SF_UTF8Util.h)
inline unsigned long DecodeNextChar(const char** putf8Buffer)
{
    unsigned long ch = DecodeNextChar_Advance0(putf8Buffer);
    if (ch == 0)
        (*putf8Buffer)--;
    return ch;
}
}

namespace GFx {
class Value;

class Movie {
public:
    void CreateString(Value* pvalue, const char* pstring);
};

class MovieImpl : public Movie {
};

// src: Scaleform GFx (Kernel/SF_GFx_Player.h): the object interface pointer, the type, the value, the aux data
class Value {
public:
    class ObjectInterface {
    public:
        virtual ~ObjectInterface();

        MovieImpl* pMovieRoot;   // 0x08
    };

    enum ValueType {
        VT_Undefined = 0x00
    };

    union ValueUnion {
        const char* pString;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}

    ObjectInterface* pObjectInterface;   // 0x00
    ValueType Type;                      // 0x08
    ValueUnion mValue;                   // 0x10
    unsigned __int64 DataAux;            // 0x18
};
}
}

// src: PC_PDB_2019 (BSGFxObject : Scaleform::GFx::Value)
class BSGFxObject : public Scaleform::GFx::Value {
public:
    Scaleform::GFx::Value CreateManagedString(const char* apInputString);
};

// src: PC_PDB_2019 0x1420f08d0
Scaleform::GFx::Value BSGFxObject::CreateManagedString(const char* apInputString)
{
    Scaleform::GFx::Value kResult;
    const size_t uiLength = strlen(apInputString);
    int iSize = 0;
    bool bValidUTF8 = true;
    const char* pUTFTest = apInputString;
    if (pUTFTest) {
        int iCurrent = *pUTFTest;
        unsigned long uiChar = Scaleform::UTF8Util::DecodeNextChar(&pUTFTest);
        // Q14: the decoded character is tested before the source byte (the game's test order)
        if (!uiChar && iCurrent)
            bValidUTF8 = false;
        while (bValidUTF8 && uiChar) {
            if (uiChar == 0xfffd)
                bValidUTF8 = false;
            iCurrent = pUTFTest ? *pUTFTest : 0;
            uiChar = Scaleform::UTF8Util::DecodeNextChar(&pUTFTest);
            if (!uiChar && iCurrent)
                bValidUTF8 = false;
        }
    }
    if (!bValidUTF8) {
        // Not UTF-8: re-encode every byte as its own character.
        for (unsigned int i = 0; i < uiLength; ++i)
            iSize += Scaleform::UTF8Util::GetEncodeCharSize(apInputString[i] & 0xff);
        MemoryManager::AutoScrapBuffer UTFString(iSize + 1, 8);
        __int64 ioffset = 0;
        for (unsigned int i = 0; i < uiLength; ++i)
            Scaleform::UTF8Util::EncodeChar(static_cast<char*>(UTFString.pPtr), &ioffset, apInputString[i] & 0xff);
        static_cast<char*>(UTFString.pPtr)[iSize] = 0;
        pObjectInterface->pMovieRoot->CreateString(&kResult, static_cast<char*>(UTFString.pPtr));
    } else {
        pObjectInterface->pMovieRoot->CreateString(&kResult, apInputString);
    }
    return kResult;
}
}   // namespace f4m_1420f08d0

// @f4 0x1420f0e30
namespace f4m_1420f0e30 {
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
    // BSGFxObject::GetMemberString  // src: modding community (Buffout 4 PDB)
    const char* FUN_1420f0e30(const char* name);
};

// Reads a string member of the object.  src: modding community (Buffout 4 PDB)
const char* BSGFxObject::FUN_1420f0e30(const char* name)
{
    Scaleform::GFx::Value value;
    GetMember(name, &value);
    return value.GetString();
}
}   // namespace f4m_1420f0e30
