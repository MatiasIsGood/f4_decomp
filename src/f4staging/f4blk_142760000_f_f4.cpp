// src/f4staging/f4blk_142760000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <functional>
#include <type_traits>

// @f4 0x14276f080
namespace f4m_14276f080 {
// src: PC_PDB_2019 0x14276f080

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* data;
};

class BSBitReader {
public:
    uint64_t* curWord;
    uint64_t bitPos;
    uint64_t Read(uint64_t count);

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t nextBit = pos + count;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        if (nextBit > 64) {
            val += word[1] << (64 - pos);
        }
        bitPos = nextBit & 0x3f;
        curWord = word + (nextBit >> 6);
        return val & ((1ULL << count) - 1);
    }

    BSBitReader(uint64_t* base, uint64_t bitOffset) : curWord(base + (bitOffset >> 6)), bitPos(bitOffset & 0x3f) {}
};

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

class Variable;
class Stack {
public:
    uint8_t unk00[0x70];
    uint8_t returnValRaw[0x10];
};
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
    Variable(const Variable& rhs) : varType(TypeInfo::kNone) {
        value.u = 0;
        Assign(rhs);
    }
    Variable(const TypeInfo& t) : varType(t) {
        value.u = 0;
    }
    ~Variable() {
        Cleanup();
    }

private:
    void Cleanup();
    void Assign(const Variable& rhs);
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
    static void SkipBitStream(BSBitReader& reader, uint32_t majorVer, uint32_t minorVer);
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
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x01];
    uint32_t numInstructionBits;
    uint8_t unk44[0x04];
    uint64_t* instructionData;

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

    void CompleteFunctionCall(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::CompleteFunctionCall(BSBitReader& reader)
{
    uint32_t bitOffset = static_cast<uint32_t>(
        (reinterpret_cast<uint8_t*>(reader.curWord) - reinterpret_cast<uint8_t*>(instructionData)) * 8 + reader.bitPos);
    if (bitOffset >= numInstructionBits) {
        char buf[1024];
        FormatError(stack, "Instruction pointer went beyond the end of the function after returning from a function call.", ErrorLogger::kError, buf, sizeof(buf));
        errorLogger->PostError(buf, ErrorLogger::kError);
        return;
    }

    int32_t op = static_cast<int32_t>(reader.ReadBits(6));
    ByteCode::Argument dest;
    uint64_t skipArgs = 0;

    bool hasRet = true;
    switch (op) {
    case 0x17:
    case 0x18:
    case 0x19:
        skipArgs = reader.Read(9);
        ByteCode::Argument::SkipBitStream(reader, majorVer, minorVer);
        if (op == 0x17 || op == 0x19) {
            ByteCode::Argument::SkipBitStream(reader, majorVer, minorVer);
        }
        ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer);
        break;
    case 0x1c:
    case 0x1d:
        ByteCode::Argument::SkipBitStream(reader, majorVer, minorVer);
        ByteCode::Argument::SkipBitStream(reader, majorVer, minorVer);
        if (op == 0x1c) {
            ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer);
        } else {
            hasRet = false;
            skipArgs = 1;
        }
        break;
    default: {
        char buf[1024];
        FormatError(stack, "Instruction pointer is invalid after returning from a function call.", ErrorLogger::kError, buf, sizeof(buf));
        errorLogger->PostError(buf, ErrorLogger::kError);
        break;
    }
    }

    if (hasRet) {
        SetVariable(dest, Variable(*reinterpret_cast<const Variable*>(stack->returnValRaw)));
    }

    for (uint32_t i = 0; i < skipArgs; ++i) {
        ByteCode::Argument::SkipBitStream(reader, majorVer, minorVer);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_14276f080

// @f4 0x14276f3d0
namespace f4m_14276f3d0 {
// src: PC_PDB_2019 0x14276f3d0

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

    void HandleIAdd(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleIAdd(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kInt) == var1.varType && TypeInfo(TypeInfo::kInt) == var2.varType) {
            int32_t a = var1.GetInt();
            int32_t b = var2.GetInt();
            SetVariable(dest, MakeIntVar(a + b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do integer addition on non-integers", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_14276f3d0

// @f4 0x14276f710
namespace f4m_14276f710 {
// src: PC_PDB_2019 0x14276f710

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
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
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
        if (varType.GetRawType() == TypeInfo::kFloat) {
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

    void HandleFAdd(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFAdd(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kFloat) == var1.varType && TypeInfo(TypeInfo::kFloat) == var2.varType) {
            float a = var1.GetFloat();
            float b = var2.GetFloat();
            SetVariable(dest, MakeFloatVar(a + b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float addition on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_14276f710

// @f4 0x14276fa90
namespace f4m_14276fa90 {
// src: modding community
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString() throw();

private:
    const char* entry;
};

void FUN_141b41ca0(BSFixedString* string) throw();

inline BSFixedString::BSFixedString()
{
    FUN_141b41ca0(this);
}

namespace BSScript {
namespace ByteCode {

// src: reasoned name for a decoded instruction operand
#pragma pack(push, 4)
struct Operand {
    enum Kind {
        None,
        Identifier,
        String,
        Integer,
        Float,
        Boolean,
        StringArray = 8
    };

    void Reset()
    {
        header = 0;
        memset(&data, 0, sizeof(data));
    }
    void DestroyValue()
    {
        if (kind == Identifier || kind == String || kind == StringArray)
            reinterpret_cast<BSFixedString*>(&data)->~BSFixedString();
    }

    union Data {
        uint64_t bits;
        int32_t integer;
        float real;
        bool boolean;
    };

    union {
        uint64_t header;
        struct {
            Kind kind;
            Data data;
        };
    };
};
#pragma pack(pop)


// src: reasoned name for the operands of a binary instruction
struct BinaryOperands {
    Operand left;
    Operand destination;
    Operand right;

    BinaryOperands()
    {
        destination.Reset();
        left.Reset();
        right.Reset();
    }

    ~BinaryOperands()
    {
        right.DestroyValue();
        left.DestroyValue();
        destination.DestroyValue();
    }
};

class PackedInstructionStream; // src: RTTI

} // namespace ByteCode

// src: modding community
union TypeInfo {
    enum RawType { None, Object, String, Integer };

    TypeInfo(RawType type) : bits(0) { rawType = type; }

    uint64_t bits;
    RawType rawType;
};

struct Variable;
TypeInfo::RawType FUN_1404de1a0(const Variable* value) throw();
void FUN_1426f0960(Variable* value) throw();

// src: modding community
struct Variable {
    Variable() : type(TypeInfo::None), data(0) {}
    explicit Variable(TypeInfo valueType) : type(valueType), data(0) {}
    ~Variable() { FUN_1426f0960(this); }

    int GetInt() const // src: reasoned name
    {
        return FUN_1404de1a0(this) == TypeInfo::Integer ? static_cast<int>(data) : 0;
    }

    void SetInt(int value) // src: reasoned name
    {
        if (FUN_1404de1a0(this) == TypeInfo::Integer)
            data = static_cast<uint32_t>(value);
    }

    TypeInfo type;
    uint64_t data;
};

namespace Internal {

struct CachedErrorMessage;
void FUN_14270a120(CachedErrorMessage* message) throw();
void FUN_14270a140(CachedErrorMessage* message) throw();
extern const void* DAT_142d8dfc8;

// src: reasoned name for the base of a cached diagnostic
struct CachedErrorMessage {
    explicit CachedErrorMessage(const void* table)
    {
        FUN_14270a120(this);
        dispatch = table;
    }

    ~CachedErrorMessage() { FUN_14270a140(this); }

    const void* dispatch;
};

// src: RTTI
template <class Source>
struct CachedErrorMessageImpl : CachedErrorMessage {
    explicit CachedErrorMessageImpl(Source source)
        : CachedErrorMessage(&DAT_142d8dfc8), text(source)
    {
    }

    Source text;
    BSFixedString cachedText;
};

class VirtualMachine; // src: RTTI
class ErrorLogger; // src: reasoned name for the error reporting interface
class CodeTasklet;

enum Severity { Error = 2 }; // src: reasoned name

void FUN_14270ac20(VirtualMachine* vm, const char* message, int operandCount,
    char* buffer, unsigned int bufferSize) throw();
void FUN_14270a8f0(ErrorLogger* logger, CachedErrorMessage* message, Severity severity) throw();
unsigned char FUN_142789120(ByteCode::Operand* operand,
    ByteCode::PackedInstructionStream* instructions, unsigned int operandWidth,
    unsigned int stringWidth) throw();
bool FUN_142778d10(CodeTasklet* tasklet, const ByteCode::Operand* operand, Variable* value) throw();


// src: reasoned name for the inline storage and erased implementation of an assignment callback
template <class Result, class Argument>
class CallbackStorage {
public:
    void Reset() { implementation = nullptr; }
    void Destroy()
    {
        if (implementation)
            implementation->_Delete_this(static_cast<void*>(implementation) != &inlineStorage);
    }

private:
    typedef std::_Func_base<Result, Argument, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil>
        Implementation;

    std::aligned_storage<3 * sizeof(void*), sizeof(void*)>::type inlineStorage;
    Implementation* implementation;
};

typedef CallbackStorage<Variable*, Variable&> OperandResolver; // src: reasoned name
typedef CallbackStorage<void, Variable&> OperandUpdater; // src: reasoned name
typedef CallbackStorage<bool, const Variable&> OperandFilter; // src: reasoned name

void FUN_142777850(CodeTasklet* tasklet, const ByteCode::Operand* destination,
    const Variable* value, bool allowConversion, const OperandResolver& resolve,
    const OperandUpdater& update, const OperandFilter& filter) throw();


// src: reasoned name for the optional assignment callbacks
struct AssignmentCallbacks {
    AssignmentCallbacks()
    {
        filter.Reset();
        update.Reset();
        resolve.Reset();
    }

    ~AssignmentCallbacks()
    {
        resolve.Destroy();
        update.Destroy();
        filter.Destroy();
    }

    OperandUpdater update;
    OperandFilter filter;
    OperandResolver resolve;
};

// src: RTTI
class CodeTasklet {
public:
    void HandleIntegerSubtract(ByteCode::PackedInstructionStream* instructions);

private:
    virtual void Run();
    void* stack;
    VirtualMachine* vm;
    void* frame;
    ErrorLogger* logger;
    void* currentFunction;
    void* instructionData;
    uint32_t instructionOffset;
    uint8_t opcode;
    uint8_t operandWidth;
    uint8_t stringWidth;
};

// src: reasoned name from "Cannot do integer subtraction on non-integers"
void CodeTasklet::HandleIntegerSubtract(ByteCode::PackedInstructionStream* instructions)
{
    ByteCode::BinaryOperands operands;
    bool decoded = FUN_142789120(&operands.destination, instructions, operandWidth, stringWidth) != 0;
    decoded = FUN_142789120(&operands.left, instructions, operandWidth, stringWidth) && decoded;
    decoded = FUN_142789120(&operands.right, instructions, operandWidth, stringWidth) && decoded;

    Variable left;
    Variable right;
    if (decoded && FUN_142778d10(this, &operands.left, &left) &&
        FUN_142778d10(this, &operands.right, &right)) {
        if (TypeInfo(TypeInfo::Integer).bits == left.type.bits &&
            TypeInfo(TypeInfo::Integer).bits == right.type.bits) {
            int minuend = left.GetInt();
            int subtrahend = right.GetInt();
            AssignmentCallbacks callbacks;
            Variable result(TypeInfo::Integer);
            result.SetInt(minuend - subtrahend);
            FUN_142777850(this, &operands.destination, &result, false, callbacks.resolve, callbacks.update, callbacks.filter);
        } else {
            char message[1024];
            FUN_14270ac20(vm, "Cannot do integer subtraction on non-integers", 2, message,
                sizeof(message));
            ErrorLogger* errorLogger = logger;
            CachedErrorMessageImpl<char*> error(message);
            FUN_14270a8f0(errorLogger, &error, Error);
        }
    }
}

} // namespace Internal
} // namespace BSScript
}   // namespace f4m_14276fa90

// @f4 0x14276fdd0
namespace f4m_14276fdd0 {
// src: PC_PDB_2019 0x14276fdd0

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
        return (varType.GetRawType() == TypeInfo::kFloat) ? value.i : 0;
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
        if (varType.GetRawType() == TypeInfo::kFloat) {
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

    void HandleFSubtract(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFSubtract(BSBitReader& reader)
{
    ByteCode::Argument dest;
    ByteCode::Argument arg1;
    ByteCode::Argument arg2;

    bool ok = true;
    ok = ByteCode::Argument::ReadBitStream(dest, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg1, reader, majorVer, minorVer) && ok;
    ok = ByteCode::Argument::ReadBitStream(arg2, reader, majorVer, minorVer) && ok;

    Variable var1;
    Variable var2;

    if (ok && ConvertArgument(arg1, var1) && ConvertArgument(arg2, var2)) {
        if (TypeInfo(TypeInfo::kFloat) == var1.varType && TypeInfo(TypeInfo::kFloat) == var2.varType) {
            float a = var1.GetFloat();
            float b = var2.GetFloat();
            SetVariable(dest, MakeFloatVar(a - b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float subtraction on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_14276fdd0
