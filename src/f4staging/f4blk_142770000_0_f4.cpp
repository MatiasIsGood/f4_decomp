// src/f4staging/f4blk_142770000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x142770150
namespace f4m_142770150 {
// src: PC_PDB_2019 0x142770150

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

    void HandleIMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeIntVar(int32_t v) {
    Variable res((TypeInfo(TypeInfo::kInt)));
    res.SetInt(v);
    return res;
}

void CodeTasklet::HandleIMultiply(BSBitReader& reader)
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
            SetVariable(dest, MakeIntVar(a * b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do integer multiplication on non-integers", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142770150

// @f4 0x142770490
namespace f4m_142770490 {
// src: PC_PDB_2019 0x142770490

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

    void HandleFMultiply(BSBitReader& reader);
};

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFMultiply(BSBitReader& reader)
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
            SetVariable(dest, MakeFloatVar(a * b));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float multiplication on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142770490

// @f4 0x142770810
namespace f4m_142770810 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

class BSBitReader;
namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void FUN_1426f0960(BSScript::Variable *);
inline BSScript::Variable::~Variable() { FUN_1426f0960(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void FUN_14270ac20(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void FUN_14270a8f0(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIDivide(BSBitReader &);
};

// src: PC_PDB_2019 0x142770810
void CodeTasklet::HandleIDivide(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend / divisor),
                    false);
      } else {
        char serrorText[1024];
        FUN_14270ac20(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        FUN_14270a8f0(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      FUN_14270ac20(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      FUN_14270a8f0(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142770810

// @f4 0x142770b60
namespace f4m_142770b60 {
// src: PC_PDB_2019 0x142770b60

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

    void HandleFDivide(BSBitReader& reader);
};

static __forceinline float abs_f(float x) {
    return _mm_cvtss_f32(_mm_and_ps(_mm_set_ss(x), _mm_castsi128_ps(_mm_set1_epi32(0x7fffffff))));
}

static __forceinline Variable MakeFloatVar(float v) {
    Variable res((TypeInfo(TypeInfo::kFloat)));
    res.SetFloat(v);
    return res;
}

void CodeTasklet::HandleFDivide(BSBitReader& reader)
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
            if (!(abs_f(b) >= 0.0001f)) {
                char buf[1024];
                FormatError(stack, "Cannot divide by zero", ErrorLogger::kError, buf, sizeof(buf));
                errorLogger->PostError(buf, ErrorLogger::kError);
            } else {
                SetVariable(dest, MakeFloatVar(a / b));
            }
        } else {
            char buf[1024];
            FormatError(stack, "Cannot do float division on non-floats", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142770b60

// @f4 0x142770f00
namespace f4m_142770f00 {
struct BSFixedString;
void FUN_141b41ca0(BSFixedString *);
void FUN_141b41e60(BSFixedString *);

struct BSFixedString {
  const char *entry;
  BSFixedString() { FUN_141b41ca0(this); }
  ~BSFixedString() { FUN_141b41e60(this); }
};

namespace BSScript {
class ICachedErrorMessage;

} // namespace BSScript

void FUN_14270a120(BSScript::ICachedErrorMessage *);
void FUN_14270a140(BSScript::ICachedErrorMessage *);
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() { FUN_14270a120(this); }
  virtual ~ICachedErrorMessage() { FUN_14270a140(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};

namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  BSFixedString cache;

public:
  explicit CachedErrorMessageImpl(T text) : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
} // namespace BSScript

class BSBitReader;
namespace BSScript {
class Stack;
class StackFrame;
class ErrorLogger;
namespace ByteCode {
class Argument {
public:
  enum Type {
    None,
    Identifier,
    String,
    Integer,
    Float,
    Boolean,
    Local,
    Member,
    Property
  };
  Type kType;
  __declspec(align(4)) unsigned char cValBuffer[8];
  static bool ReadBitStream(Argument &, BSBitReader &, unsigned, unsigned);
  Argument() : kType(None) {
    memset(cValBuffer, 0, sizeof(cValBuffer));
    ::new (cValBuffer) int(0);
  }
  ~Argument() {
    if (kType == Identifier || kType == String || kType == Property)
      reinterpret_cast<BSFixedString __unaligned *>(cValBuffer)
          ->~BSFixedString();
  }
};
} // namespace ByteCode
class TypeInfo {
public:
  enum RawType { None, Integer = 3 };
  union {
    size_t bits;
    RawType raw;
  } uData;
  TypeInfo(RawType value = None) {
    uData.bits = 0;
    uData.raw = value;
  }
  bool operator==(const TypeInfo &other) const {
    return uData.bits == other.uData.bits;
  }
  RawType GetRawType() const;
};
class Variable {
public:
  TypeInfo VarType;
  size_t uiValue;
  Variable() : uiValue(0) {}
  Variable(const TypeInfo &type, int value) : VarType(type), uiValue(0) {
    if (VarType.GetRawType() == TypeInfo::Integer)
      uiValue = static_cast<unsigned>(value);
  }
  int GetInt() const {
    return VarType.GetRawType() == TypeInfo::Integer ? int(uiValue) : 0;
  }
  ~Variable();
};
} // namespace BSScript
extern void FUN_1426f0960(BSScript::Variable *);
inline BSScript::Variable::~Variable() { FUN_1426f0960(this); }
template <class Signature> class BSTThreadScrapFunction {
public:
  struct Callable {
    struct Methods {
      void *slots[4];
      void (*destroy)(Callable *, bool);
    } *methods;
  };
  void *storage[3];
  Callable *callable;
  BSTThreadScrapFunction() : callable(0) {}
  ~BSTThreadScrapFunction() {
    if (callable)
      callable->methods->destroy(
          callable, callable != reinterpret_cast<Callable *>(storage));
  }
};

extern void FUN_14270ac20(BSScript::Stack *, const char *, int, char *,
                          unsigned);
extern void FUN_14270a8f0(BSScript::ErrorLogger *,
                          const BSScript::ICachedErrorMessage &, int);
namespace BSScript {
namespace Internal {
class VirtualMachine;
class CodeTasklet {
  void *queryState[2];
  Stack *pStack;
  VirtualMachine &rkVM;
  ErrorLogger &rkErrorLogger;
  unsigned eResumeReason;
  StackFrame *pTopFrame;
  unsigned uiFrameMemoryPage;
  unsigned char ubJumpBitCount, ubLocalVarBitCount, ubMemberVarBitCount;
  bool ConvertArgument(const ByteCode::Argument &, Variable &) const;
  typedef BSTThreadScrapFunction<Variable *(Variable &)> GetDestVar;
  typedef BSTThreadScrapFunction<void(Variable &)> LockFunc;
  bool SetVariable(const ByteCode::Argument &, const Variable &, bool,
                   const GetDestVar & = GetDestVar(),
                   const LockFunc & = LockFunc(),
                   const LockFunc & = LockFunc());
  void HandleIMod(BSBitReader &);
};

// src: PC_PDB_2019 0x142770f00
void CodeTasklet::HandleIMod(BSBitReader &akArgStream) {
  ByteCode::Argument destArg, srcArg1, srcArg2;
  bool ok = true;
  ok = ByteCode::Argument::ReadBitStream(
           destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  ok = ByteCode::Argument::ReadBitStream(
           srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) &&
       ok;
  Variable ksource1, ksource2;
  if (ok && ConvertArgument(srcArg1, ksource1) &&
      ConvertArgument(srcArg2, ksource2)) {

    if (TypeInfo(TypeInfo::Integer) == ksource1.VarType &&
        TypeInfo(TypeInfo::Integer) == ksource2.VarType) {
      int dividend = ksource1.GetInt();
      int divisor = ksource2.GetInt();
      if (divisor) {
        SetVariable(destArg, Variable(TypeInfo::Integer, dividend % divisor),
                    false);
      } else {
        char serrorText[1024];
        FUN_14270ac20(pStack, "Cannot divide by zero", 2, serrorText,
                      sizeof(serrorText));
        ErrorLogger &logger = rkErrorLogger;
        FUN_14270a8f0(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
      }
    } else {
      char serrorText[1024];
      FUN_14270ac20(pStack, "Cannot do integer division on non-integers", 2,
                    serrorText, sizeof(serrorText));
      ErrorLogger &logger = rkErrorLogger;
      FUN_14270a8f0(&logger, CachedErrorMessageImpl<char *>(serrorText), 2);
    }
  }
}
} // namespace Internal
} // namespace BSScript
}   // namespace f4m_142770f00
