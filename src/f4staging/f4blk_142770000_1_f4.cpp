// src/f4staging/f4blk_142770000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x142771250
namespace f4m_142771250 {
// src: PC_PDB_2019 0x142771250

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};



class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool IsTrue(const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleNot(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleNot(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;

    Variable var1;

    if (ok && ConvertArgument(arg1, var1)) {
        SetVariable(dest, MakeBoolVar(!IsTrue(var1)));
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142771250

// @f4 0x142771420
namespace f4m_142771420 {
// src: PC_PDB_2019 0x142771420

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
    bool operator!=(const TypeInfo& rhs) const {
        return data.raw != rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};



class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleINegate(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleINegate(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;

    Variable var1;

    if (ok && ConvertArgument(arg1, var1)) {
        if (TypeInfo(TypeInfo::kInt) != var1.varType) {
            char buf[1024];
            FormatError(stack, "Cannot do integer negation on a non-integer", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        } else {
            int32_t a = var1.GetInt();
            SetVariable(dest, MakeIntVar(-a));
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142771420

// @f4 0x1427716b0
namespace f4m_1427716b0 {
// src: PC_PDB_2019 0x1427716b0

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
    bool operator!=(const TypeInfo& rhs) const {
        return data.raw != rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    float GetFloat() const {
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.f : 0.0f;
    }
    void SetFloat(float v) {
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.u = *reinterpret_cast<uint32_t*>(&v);
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};



class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    uint8_t unk18[0x08];
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleFNegate(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFNegate(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;

    Variable var1;

    if (ok && ConvertArgument(arg1, var1)) {
        if (TypeInfo(TypeInfo::kFloat) != var1.varType) {
            char buf[1024];
            FormatError(stack, "Cannot do float negation on a non-float", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        } else {
            float a = var1.GetFloat();
            SetVariable(dest, MakeFloatVar(-a));
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_1427716b0

// @f4 0x142771b80
namespace f4m_142771b80 {
class BSBitReader {
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

class BSFixedString {
public:
    void* pData;
    ~BSFixedString();
};

template <class F>
class BSTThreadScrapFunction {
public:
    struct ImplBase {
        virtual void unk00() = 0;
        virtual void unk08() = 0;
        virtual void unk10() = 0;
        virtual void unk18() = 0;
        virtual void DeleteThis(bool abFree) = 0;
    };

    BSTThreadScrapFunction() {}

    char cStorage[0x18];
    ImplBase* pImpl;

    void Init() { pImpl = 0; }
    void Release()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }
};

namespace BSScript {

class TypeInfo {
public:
    TypeInfo() : rawType(0) {}

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    Variable()
    {
        VarType.rawType32 = 0;
        uiValue = 0;
    }
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

namespace ByteCode {

#pragma pack(push, 1)
class Argument {
public:
    enum Type {
        kTypeEmpty = 0,
        kTypeString = 1,
        kTypeInteger = 2,
        kTypeFloat = 3,
        kTypeBool = 4,
        kTypeIdentifier = 5,
        kTypeLocalVar = 6,
        kTypeMemberVar = 7,
        kTypeVar = 8
    };

    union ValUnion {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    ~Argument()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static unsigned char FUN_142789120(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs_142771b80 {
    ByteCode::Argument destArg;
    ByteCode::Argument srcArg;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x2d];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCast(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool CastAndSetVariable(const ByteCode::Argument& arDest, const Variable& arValue);
    bool FUN_142777850(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern "C" unsigned int DAT_145a69260;
extern "C" BSScript::Variable DAT_145a69250;
extern "C" void DAT_142bd23c0();
extern "C" int atexit(void (*)());

// src: PC_PDB_2019 0x142771b80
void BSScript::Internal::CodeTasklet::HandleCast(BSBitReader& akArgStream)
{
    ScrapArgs_142771b80 args;

    bool bDest = (ByteCode::Argument::FUN_142789120(args.destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bool bSrc = (ByteCode::Argument::FUN_142789120(args.srcArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    if (bSrc && bDest) {
        Variable ksource;
        if (ConvertArgument(args.srcArg, ksource)) {
            CastAndSetVariable(args.destArg, ksource);
        } else {
            uint32_t flags = DAT_145a69260;
            BSTThreadScrapFunction<Variable*(Variable&)> retain;
            BSTThreadScrapFunction<Variable*(Variable&)> getVar;
            BSTThreadScrapFunction<void(Variable&)> cleanup;
            retain.Init();
            cleanup.Init();
            getVar.Init();
            if (!(flags & 1)) {
                new (&DAT_145a69250) Variable();
                DAT_145a69260 = flags | 1;
                atexit(&DAT_142bd23c0);
            }
            FUN_142777850(args.destArg, DAT_145a69250, false, getVar, cleanup, retain);
            getVar.Release();
            if (DAT_145a69260) {
                cleanup.Release();
            } else {
                cleanup.Release();
            }
            retain.Release();
        }
    }
}
}   // namespace f4m_142771b80

// @f4 0x142771d50
namespace f4m_142771d50 {
// src: PC_PDB_2019 0x142771d50

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader;

template <class Sig>
class BSTThreadScrapFunction {
public:
    struct Impl {
        virtual void f0() = 0;
        virtual void f1() = 0;
        virtual void f2() = 0;
        virtual void f3() = 0;
        virtual void Destroy(bool freeHeap) = 0;
    };
    uint8_t storage[0x18];
    Impl* impl;

    BSTThreadScrapFunction() : impl(0) {}
    ~BSTThreadScrapFunction() {
        if (impl) {
            impl->Destroy(impl != reinterpret_cast<Impl*>(storage));
        }
    }
};

namespace BSScript {

class Stack;
class IVirtualMachine;

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& out) const = 0;
};

class ErrorLogger {
public:
    enum Severity {
        kInfo = 0,
        kWarning = 1,
        kError = 2,
        kFatal = 3
    };
    void PostError(char* msg, Severity severity);
private:
    void PostCachedError(const ICachedErrorMessage& msg, Severity severity);
};

void FormatError(Stack* stack, const char* msg, ErrorLogger::Severity severity, char* outBuf, uint32_t bufSize);
class TypeInfo;
bool StringAsType(const BSFixedString& name, IVirtualMachine& vm, TypeInfo& outType);

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union {
        uint64_t raw;
        RawType rawType;
    } data;

    TypeInfo() {
        data.raw = 0;
        data.rawType = kNone;
    }
    TypeInfo(RawType t) {
        data.raw = 0;
        data.rawType = t;
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& rhs) const {
        return data.raw == rhs.data.raw;
    }
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        float f;
        bool b;
        uint64_t u;
    } value;

    Variable() : varType(TypeInfo::kNone) {
        value.u = 0;
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
public:

    int32_t GetInt() const {
        return (varType.GetRawType() == TypeInfo::kInt) ? value.i : 0;
    }
    void SetBool(bool v) {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.u = v ? 1 : 0;
        }
    }
    void SetInt(int32_t v) {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.u = static_cast<uint32_t>(v);
        }
    }
};

namespace ByteCode {

class __declspec(align(4)) Argument {
public:
    uint32_t type;
    union {
        int32_t i;
        float f;
        bool b;
        uint32_t raw[2];
    };
    Argument() : type(0), i(0) {
        memset(raw, 0, sizeof(raw));
    }
    ~Argument() {
        if (type == 1 || type == 2 || type == 8) {
            reinterpret_cast<BSFixedString*>(raw)->~BSFixedString();
        }
    }
    void GetTypeName(BSFixedString& out) const;
    static bool ReadBitStream(Argument& arg, BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
};
} // namespace ByteCode

namespace Internal {

template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    T msg;
    BSFixedString cached;

    CachedErrorMessageImpl(T m) : msg(m) {}
    virtual void GetErrorMsg(BSFixedString&) const {}
};



class CodeTasklet {
public:
    uint8_t unk00[0x10];
    Stack* stack;
    IVirtualMachine* vm;
    ErrorLogger* errorLogger;
    uint8_t unk28[0x15];
    uint8_t majorVer;
    uint8_t minorVer;

private:
    bool ConvertArgument(const ByteCode::Argument& arg, Variable& out) const;
    bool VarIsType(const TypeInfo& type, const Variable& var) const;
    bool SetVariable(
        const ByteCode::Argument& dest,
        const Variable& val,
        bool unk = false,
        const BSTThreadScrapFunction<Variable*(Variable&)>& fn1 = BSTThreadScrapFunction<Variable*(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn2 = BSTThreadScrapFunction<void(Variable&)>(),
        const BSTThreadScrapFunction<void(Variable&)>& fn3 = BSTThreadScrapFunction<void(Variable&)>());

    void HandleIs(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleIs(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    if (ok) {
        bool result = false;
        Variable var1;
        if (ConvertArgument(arg1, var1)) {
            BSFixedString typeName;
            arg2.GetTypeName(typeName);
            TypeInfo targetType;
            if (StringAsType(typeName, *vm, targetType)) {
                result = VarIsType(targetType, var1);
            } else {
                char buf[1024];
                FormatError(stack, "Type %s unknown, cannot do an is-check, returning false", ErrorLogger::kError, buf, sizeof(buf));
                errorLogger->PostError(buf, ErrorLogger::kError);
            }
        }
        SetVariable(dest, MakeBoolVar(result));
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142771d50
