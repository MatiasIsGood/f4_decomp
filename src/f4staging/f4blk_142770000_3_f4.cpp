// src/f4staging/f4blk_142770000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>

// @f4 0x142773170
#pragma push_macro("POST_COMPARE_ERROR_142773170")
namespace f4m_142773170 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

class BSBitReader {
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

namespace BSScript {

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kArray = 6,
        kStruct = 7
    };

    TypeInfo() : rawType(0) {}
    TypeInfo(RawType eType) : rawType(0) { rawType32 = static_cast<uint32_t>(eType); }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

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

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger {
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

    void FUN_14270a8f0(const ICachedErrorMessage& kMessage, Severity eSeverity);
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

    BSTThreadScrapFunction() : pImpl(0) {}
    ~BSTThreadScrapFunction()
    {
        if (pImpl)
            pImpl->DeleteThis(pImpl != reinterpret_cast<ImplBase*>(cStorage));
    }

    char cStorage[0x18];
    ImplBase* pImpl;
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

struct ScrapArgs_1427724b0 {
    ByteCode::Argument srcArg1;
    ByteCode::Argument srcArg2;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[0x10];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareGTE(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    int CompareVariables(const Variable& akLeft, const Variable& akRight) const;
    bool FUN_142777850(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_143081098[];
extern const void* const DAT_1430810b0[];
extern const void* const DAT_1430810c8[];
extern const void* const DAT_1430810e0[];
extern const void* const DAT_1430810f8[];

struct CachedMessage_142773170 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_142773170(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage_142773170 kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142773170
void BSScript::Internal::CodeTasklet::HandleCompareGTE(BSBitReader& akArgStream)
{
    ByteCode::Argument destArg;
    ScrapArgs_1427724b0 args;

    bool bRead = (ByteCode::Argument::FUN_142789120(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::FUN_142789120(args.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::FUN_142789120(args.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable ksource1;
    Variable ksource2;
    if (bRead && ConvertArgument(args.srcArg1, ksource1) && ConvertArgument(args.srcArg2, ksource2)) {
        if (ksource2.VarType != ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == ksource1.VarType || TypeInfo(TypeInfo::kNone) == ksource2.VarType) {
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = 0;
                FUN_142777850(destArg, kResult, false, getVar, cleanup, retain);
            } else {
                POST_COMPARE_ERROR_142773170(DAT_143081098);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_142773170(DAT_1430810b0);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_142773170(DAT_1430810c8);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_142773170(DAT_1430810e0);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_142773170(DAT_1430810f8);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp >= 0);
                FUN_142777850(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace f4m_142773170
#pragma pop_macro("POST_COMPARE_ERROR_142773170")

// @f4 0x142773640
namespace f4m_142773640 {
// src: PC_PDB_2019 0x142773640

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

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        uint64_t nextBit = pos + count;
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
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x09];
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

    void HandleJumpT(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleJumpT(BSBitReader& reader)
{
    ByteCode::Argument arg;
    bool ok = ByteCode::Argument::ReadBitStream(arg, reader, majorVer, minorVer);
    uint64_t target = reader.ReadBits(jumpBits);
    Variable var;
    if (ok && ConvertArgument(arg, var) && IsTrue(var)) {
        reader = BSBitReader(instructionData, target);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142773640

// @f4 0x142773780
namespace f4m_142773780 {
// src: PC_PDB_2019 0x142773780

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

    uint64_t ReadBits(uint64_t count) {
        uint64_t pos = bitPos;
        uint64_t* word = curWord;
        uint64_t val = (*word) >> pos;
        uint64_t nextBit = pos + count;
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
    uint8_t unk28[0x14];
    uint8_t jumpBits;
    uint8_t majorVer;
    uint8_t minorVer;
    uint8_t unk3f[0x09];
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

    void HandleJumpF(BSBitReader& reader);
};

static __forceinline Variable MakeBoolVar(bool v) {
    Variable res((TypeInfo(TypeInfo::kBool)));
    res.SetBool(v);
    return res;
}

void CodeTasklet::HandleJumpF(BSBitReader& reader)
{
    ByteCode::Argument arg;
    bool ok = ByteCode::Argument::ReadBitStream(arg, reader, majorVer, minorVer);
    uint64_t target = reader.ReadBits(jumpBits);
    Variable var;
    if (ok && ConvertArgument(arg, var) && !IsTrue(var)) {
        reader = BSBitReader(instructionData, target);
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142773780

// @f4 0x1427738c0
namespace f4m_1427738c0 {
// BSScript::Internal::CodeTasklet::HandleCall: records the call instruction's bit position in the top frame, asks
// the VM to start the call, then either sets the callee up from the stack or, if the call already finished,
// rewinds the reader to the call and completes it. No exception frame in the game: builds without /EHsc.

class BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            pPtr->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && pObject->DecRef() == 0)
            delete pObject;
    }
    T* pPtr;
};

// src: PC_PDB_2019 (class BSBitReader, 16 bytes)
class BSBitReader
{
public:
    BSBitReader(unsigned __int64* apPtr, unsigned __int64 auiBitOffset) : pPtr(apPtr), uiBitOffset(auiBitOffset) {}
    unsigned int GetBitPosition(const void* apStart) const
    {
        return (unsigned int)((const char*)pPtr - (const char*)apStart) * 8 + (unsigned int)uiBitOffset;
    }
    void SetBitPosition(const void* apStart, unsigned int auiBit)
    {
        *this = BSBitReader((unsigned __int64*)apStart + (auiBit >> 6), auiBit & 0x3f);
    }

    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

namespace BSScript
{
    class Stack;
    class ErrorLogger;

    // Field names guessed except uiIP's offset (the frame's instruction pointer, in bits).
    class StackFrame
    {
    public:
        Stack* pParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        unsigned int uiIP;
    };

    namespace Internal
    {
        class IFuncCallQuery : public BSIntrusiveRefCounted
        {
        public:
            virtual ~IFuncCallQuery();
        };

        class VirtualMachine
        {
        public:
            enum FunctionCallStatus
            {
                kFunctionCallReady = 0,
                kFunctionCallComplete,
                kFunctionCallWaiting
            };

            FunctionCallStatus AttemptFunctionCall(Stack* apStack, const BSTSmartPointer<IFuncCallQuery>& aspQuery, bool abFlag);
        };

        // src: PC_PDB_2019 (class BSScript::Internal::CodeTasklet, 80 bytes)
        class CodeTasklet : public IFuncCallQuery
        {
        public:
            enum ResumeReason
            {
                kNone = 0
            };

            bool HandleCall(BSBitReader& akArgStream);

        private:
            void CompleteFunctionCall(BSBitReader& akArgStream);
            void SetupFromStack(BSBitReader& akArgStream);

            Stack* pStack;
            VirtualMachine& rkVM;
            ErrorLogger& rkErrorLogger;
            ResumeReason eResumeReason;
            StackFrame* pTopFrame;
            unsigned int uiFrameMemoryPage;
            unsigned char ubJumpBitCount;
            unsigned char ubLocalVarBitCount;
            unsigned char ubMemberVarBitCount;
            unsigned int uiInstructionDataBitCount;
            const void* pInstructionDataStart;
        };

        // src: PC_PDB_2019 0x1427738c0
        bool CodeTasklet::HandleCall(BSBitReader& akArgStream)
        {
            unsigned int uiCallIP = akArgStream.GetBitPosition(pInstructionDataStart) - 6;
            pTopFrame->uiIP = uiCallIP;
            // Q14: the status is widened into a 64-bit local and switched on as 32 bits again. The widening makes the
            // copy out of eax a real zero-extension (mov ebx,eax) instead of a plain register copy, which leaves eax
            // free at the release of the temporary smart pointer: VC2012 then releases with or eax,-1 / lock xadd /
            // dec eax and loads the vtable into rax, as the game does (with a plain copy it emits lock dec and r8).
            unsigned __int64 uiStatus = static_cast<unsigned int>(rkVM.AttemptFunctionCall(pStack, BSTSmartPointer<IFuncCallQuery>(this), true));
            switch (static_cast<unsigned int>(uiStatus))
            {
            case VirtualMachine::kFunctionCallReady:
                SetupFromStack(akArgStream);
                break;
            case VirtualMachine::kFunctionCallComplete:
                akArgStream.SetBitPosition(pInstructionDataStart, uiCallIP);
                CompleteFunctionCall(akArgStream);
                break;
            case VirtualMachine::kFunctionCallWaiting:
                return false;
            }
            return true;
        }
    }
}
}   // namespace f4m_1427738c0

// @f4 0x1427739a0
namespace f4m_1427739a0 {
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

private:
    bool HandleReturn(BSBitReader& akArgStream);
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool ReturnFromFunction(const Variable& akValue, BSBitReader& arStream);
};

}  // namespace Internal
}  // namespace BSScript

extern "C" unsigned int DAT_145a69260;
extern "C" BSScript::Variable DAT_145a69250;
extern "C" void DAT_142bd23c0();
extern "C" int atexit(void (*)());

// src: PC_PDB_2019 0x1427739a0
bool BSScript::Internal::CodeTasklet::HandleReturn(BSBitReader& akArgStream)
{
    ByteCode::Argument returnArg;
    Variable returnVar;

    const Variable* pValue;
    bool bRead = (ByteCode::Argument::FUN_142789120(returnArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    if (bRead && ConvertArgument(returnArg, returnVar)) {
        pValue = &returnVar;
    } else {
        uint32_t flags = DAT_145a69260;
        if (!(flags & 1)) {
            new (&DAT_145a69250) Variable();
            DAT_145a69260 = flags | 1;
            atexit(&DAT_142bd23c0);
        }
        pValue = &DAT_145a69250;
    }
    return ReturnFromFunction(*pValue, akArgStream);
}
}   // namespace f4m_1427739a0

// @f4 0x142773a90
namespace f4m_142773a90 {
// src: PC_PDB_2019 0x142773a90

class BSFixedString {
public:
    BSFixedString();
    BSFixedString(const char* s);
    ~BSFixedString();
    uint32_t QLength() const;
    const char* QString() const;
    const char* data;
};

class MemoryManager {
public:
    class AutoScrapBuffer {
    public:
        AutoScrapBuffer(size_t size, size_t alignment);
        ~AutoScrapBuffer();
        void* buf;
    };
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
    const BSFixedString& AsStringReference() const;
    void FromString(const BSFixedString& s);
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

    void HandleStrCat(BSBitReader& reader);
};

static __forceinline Variable MakeStringVar(const BSFixedString& s) {
    Variable res((TypeInfo(TypeInfo::kString)));
    res.FromString(s);
    return res;
}

void CodeTasklet::HandleStrCat(BSBitReader& reader)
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
        if (TypeInfo(TypeInfo::kString) == var1.varType && TypeInfo(TypeInfo::kString) == var2.varType) {
            const BSFixedString& s1 = var1.AsStringReference();
            const BSFixedString& s2 = var2.AsStringReference();
            uint32_t len1 = s1.QLength();
            uint32_t len2 = s2.QLength();
            MemoryManager::AutoScrapBuffer scrap(len1 + len2 + 1, 8);
            char* buf = static_cast<char*>(scrap.buf);
            strcpy_s(buf, len1 + 1, s1.QString());
            strcpy_s(buf + len1, len2 + 1, s2.QString());
            BSFixedString combined(buf);
            SetVariable(dest, MakeStringVar(combined));
        } else {
            char buf[1024];
            FormatError(stack, "Cannot concatenate non-strings", ErrorLogger::kError, buf, sizeof(buf));
            errorLogger->PostError(buf, ErrorLogger::kError);
        }
    }
}

} // namespace Internal
inline void ErrorLogger::PostError(char* msg, Severity severity) {
    PostCachedError(Internal::CachedErrorMessageImpl<char*>(msg), severity);
}
} // namespace BSScript
}   // namespace f4m_142773a90
