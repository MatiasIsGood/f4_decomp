// src/f4staging/f4blk_142770000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142772050
namespace f4m_142772050 {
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

struct ScrapFrame_142772050;
class Stack;
namespace Internal { class CodeTasklet; }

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

    TypeInfo() {}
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
    friend struct ScrapFrame_142772050;
    friend class Internal::CodeTasklet;

public:
    Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() {}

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

void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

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
    void Init() { pImpl = 0; }
    void Destroy()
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

    Argument() {}

    void Init()
    {
        kType = kTypeEmpty;
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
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

struct ScrapDest_142772050 {
    ScrapDest_142772050() { arg.Init(); }
    ~ScrapDest_142772050() { arg.Destroy(); }
    ByteCode::Argument arg;
};

struct ScrapFrame_142772050 {
    ScrapFrame_142772050()
    {
        srcArg1.Init();
        srcArg2.Init();
    }
    void InitVars()
    {
        ksource1.InitZero();
        ksource2.InitZero();
    }
    ~ScrapFrame_142772050()
    {
        ksource2.Cleanup();
        ksource1.Cleanup();
        srcArg2.Destroy();
        srcArg1.Destroy();
    }
    BSScript::Variable ksource1;
    BSScript::Variable ksource2;
    BSScript::ByteCode::Argument srcArg2;
    BSScript::ByteCode::Argument srcArg1;
};

struct ScrapFuncs_142772050 {
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t1;
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t2;
    BSScript::BSTThreadScrapFunction<void(BSScript::Variable&)> t3;
};

namespace Internal {

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    Stack* pStack;
    unsigned char pad18[8];
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleCompareEQ(BSBitReader& akArgStream);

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

extern const void* const DAT_142d8dfc8[];

struct CachedMessage_142772050 {
    const void* vtable;
    const void* textPtr;
    char textBuf[8];
};

static inline bool IsNullComparable_142772050(const BSScript::Variable& kVar)
{
    BSScript::TypeInfo::RawType eRaw = kVar.VarType.GetRawType();
    if (eRaw == BSScript::TypeInfo::kNone)
        return true;

    uint32_t uiType = kVar.VarType.rawType32;
    if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1)) ||
        eRaw == BSScript::TypeInfo::kObject ||
        (eRaw >= BSScript::TypeInfo::kArray && eRaw <= BSScript::TypeInfo::kStruct)) {
        if (kVar.uiValue != 0)
            return false;
        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x142772050
void BSScript::Internal::CodeTasklet::HandleCompareEQ(BSBitReader& akArgStream)
{
    ScrapDest_142772050 dest;
    ScrapFrame_142772050 vars;

    bool bRead = (ByteCode::Argument::FUN_142789120(dest.arg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::FUN_142789120(vars.srcArg1, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::FUN_142789120(vars.srcArg2, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    vars.InitVars();
    if (bRead && ConvertArgument(vars.srcArg1, vars.ksource1) && ConvertArgument(vars.srcArg2, vars.ksource2)) {
        if (vars.ksource2.VarType != vars.ksource1.VarType) {
            if (TypeInfo(TypeInfo::kNone) == vars.ksource1.VarType || TypeInfo(TypeInfo::kNone) == vars.ksource2.VarType) {
                ScrapFuncs_142772050 sf;
                sf.t2.Init();
                sf.t3.Init();
                sf.t1.Init();
                bool bEqual;
                if (IsNullComparable_142772050(vars.ksource1) && IsNullComparable_142772050(vars.ksource2))
                    bEqual = true;
                else
                    bEqual = false;
                {
                    Variable kResult((TypeInfo(TypeInfo::kBool)));
                    if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                        kResult.uiValue = bEqual ? 1 : 0;
                    FUN_142777850(dest.arg, kResult, false, sf.t1, sf.t3, sf.t2);
                    kResult.Cleanup();
                }
                sf.t1.Destroy();
                sf.t3.Destroy();
                sf.t2.Destroy();
            } else {
                char serrorText[0x400];
                FormatError(pStack, "Cannot compare non-identical types", ErrorLogger::kSeverityError, serrorText, sizeof(serrorText));
                ErrorLogger* pLogger = pkErrorLogger;
                CachedMessage_142772050 kMsg;
                ::new (&kMsg) ICachedErrorMessage();
                kMsg.vtable = DAT_142d8dfc8;
                kMsg.textPtr = serrorText;
                ::new (kMsg.textBuf) BSFixedString();
                pLogger->FUN_14270a8f0(*reinterpret_cast<ICachedErrorMessage*>(&kMsg), ErrorLogger::kSeverityError);
                reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString();
                reinterpret_cast<ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage();
            }
        } else {
            int iCmp = CompareVariables(vars.ksource1, vars.ksource2);
            ScrapFuncs_142772050 sf;
            sf.t1.Init();
            sf.t3.Init();
            sf.t2.Init();
            {
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp == 0);
                FUN_142777850(dest.arg, kResult, false, sf.t2, sf.t3, sf.t1);
                kResult.Cleanup();
            }
            sf.t2.Destroy();
            sf.t3.Destroy();
            sf.t1.Destroy();
        }
    }
}
}   // namespace f4m_142772050

// @f4 0x1427724b0
#pragma push_macro("POST_COMPARE_ERROR_1427724B0")
namespace f4m_1427724b0 {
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

    void HandleCompareLT(BSBitReader& akArgStream);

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

extern const void* const DAT_143080f30[];
extern const void* const DAT_143080f48[];
extern const void* const DAT_143080f60[];
extern const void* const DAT_143080f78[];
extern const void* const DAT_143080f90[];

struct CachedMessage_1427724b0 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_1427724B0(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage_1427724b0 kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x1427724b0
void BSScript::Internal::CodeTasklet::HandleCompareLT(BSBitReader& akArgStream)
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
                POST_COMPARE_ERROR_1427724B0(DAT_143080f30);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_1427724B0(DAT_143080f48);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_1427724B0(DAT_143080f60);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_1427724B0(DAT_143080f78);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_1427724B0(DAT_143080f90);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp < 0);
                FUN_142777850(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace f4m_1427724b0
#pragma pop_macro("POST_COMPARE_ERROR_1427724B0")

// @f4 0x1427728f0
#pragma push_macro("POST_COMPARE_ERROR_1427728F0")
namespace f4m_1427728f0 {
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

    void HandleCompareLTE(BSBitReader& akArgStream);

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

extern const void* const DAT_143080fa8[];
extern const void* const DAT_143080fc0[];
extern const void* const DAT_143080fd8[];
extern const void* const DAT_143080ff0[];
extern const void* const DAT_143081008[];

struct CachedMessage_1427728f0 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_1427728F0(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage_1427728f0 kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x1427728f0
void BSScript::Internal::CodeTasklet::HandleCompareLTE(BSBitReader& akArgStream)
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
                POST_COMPARE_ERROR_1427728F0(DAT_143080fa8);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_1427728F0(DAT_143080fc0);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_1427728F0(DAT_143080fd8);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_1427728F0(DAT_143080ff0);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_1427728F0(DAT_143081008);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp <= 0);
                FUN_142777850(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace f4m_1427728f0
#pragma pop_macro("POST_COMPARE_ERROR_1427728F0")

// @f4 0x142772d30
#pragma push_macro("POST_COMPARE_ERROR_142772D30")
namespace f4m_142772d30 {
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

    void HandleCompareGT(BSBitReader& akArgStream);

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

extern const void* const DAT_143081020[];
extern const void* const DAT_143081038[];
extern const void* const DAT_143081050[];
extern const void* const DAT_143081068[];
extern const void* const DAT_143081080[];

struct CachedMessage_142772d30 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

#define POST_COMPARE_ERROR_142772D30(vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; const void* pCapture = this; CachedMessage_142772d30 kMsg; ::new (&kMsg) BSScript::ICachedErrorMessage(); kMsg.vtable = (vtablePtr); kMsg.captured = &pCapture; ::new (kMsg.textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>(kMsg.textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&kMsg)->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142772d30
void BSScript::Internal::CodeTasklet::HandleCompareGT(BSBitReader& akArgStream)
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
                POST_COMPARE_ERROR_142772D30(DAT_143081020);
            }
        } else {
            uint32_t uiType = ksource1.VarType.rawType32;
            if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1))) {
                POST_COMPARE_ERROR_142772D30(DAT_143081038);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kBool) {
                POST_COMPARE_ERROR_142772D30(DAT_143081050);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kObject) {
                POST_COMPARE_ERROR_142772D30(DAT_143081068);
            } else if (ksource1.VarType.GetRawType() == TypeInfo::kStruct) {
                POST_COMPARE_ERROR_142772D30(DAT_143081080);
            } else {
                int iCmp = CompareVariables(ksource1, ksource2);
                BSTThreadScrapFunction<Variable*(Variable&)> retain;
                BSTThreadScrapFunction<void(Variable&)> cleanup;
                BSTThreadScrapFunction<Variable*(Variable&)> getVar;
                Variable kResult((TypeInfo(TypeInfo::kBool)));
                if (kResult.VarType.GetRawType() == TypeInfo::kBool)
                    kResult.uiValue = (iCmp > 0);
                FUN_142777850(destArg, kResult, false, getVar, cleanup, retain);
            }
        }
    }
}
}   // namespace f4m_142772d30
#pragma pop_macro("POST_COMPARE_ERROR_142772D30")
