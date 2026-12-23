#include "f4_common.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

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

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& kOther) : m_ptr(kOther.m_ptr)
    {
        if (m_ptr)
            _InterlockedIncrement(&m_ptr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->~T();
            GetMemoryManager().Deallocate(ptr, false);
        }
    }

    T* m_ptr;
};

namespace BSScript {

namespace Internal { class CodeTasklet; }

class Struct {
public:
    ~Struct();

    volatile long uiRefCount;
    BSSpinLock kLock;
};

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

    RawType GetRawType() const;

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    const ::BSTSmartPointer<Struct>& AsStructReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;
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

    void GetStringLiteral(BSFixedString& arOut) const;
    static unsigned char FUN_142789120(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

struct ScrapArgs_142777030 {
    ByteCode::Argument memberArg;
    ByteCode::Argument structVarArg;
    ByteCode::Argument destVarArg;
};

}  // namespace BSScript

struct CachedMessage_142777030 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

namespace BSScript {

struct ScrapFrame_142777030 {
    ScrapFrame_142777030()
    {
        args.destVarArg.Init();
        args.structVarArg.Init();
        args.memberArg.Init();
    }
    ~ScrapFrame_142777030()
    {
        args.memberArg.Destroy();
        args.structVarArg.Destroy();
        args.destVarArg.Destroy();
    }

    const char* svarNameBuf;
    Variable* pstructVar;
    const void* pCap;
    ScrapArgs_142777030 args;
    CachedMessage_142777030 kMsg;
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

    void HandleStructGet(BSBitReader& arArgStream);

private:
    bool CastAndSetVariable(const ByteCode::Argument& arDest, const Variable& arValue);
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
    __declspec(noalias) bool GetStructVariable(Variable& arStructVar, const BSFixedString& arMemberName, Variable*& arpOutVar) const;
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_143081440[];


// src: PC_PDB_2019 0x142777030
void BSScript::Internal::CodeTasklet::HandleStructGet(BSBitReader& arArgStream)
{
    Variable* pmemberVar;
    ScrapFrame_142777030 f;

    bool bRead = (ByteCode::Argument::FUN_142789120(f.args.destVarArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::FUN_142789120(f.args.structVarArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    if ((ByteCode::Argument::FUN_142789120(f.args.memberArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead) {
        f.pstructVar = 0;
        bool bisState;
        bool bisSelf;
        if (GetVarForArgument(f.args.structVarArg, bisState, bisSelf, f.pstructVar)) {
            Variable* pStruct = f.pstructVar;
            if (pStruct != 0 && pStruct->VarType.GetRawType() == TypeInfo::kStruct) {
                ::new (&f.svarNameBuf) BSFixedString();
                f.args.memberArg.GetStringLiteral(*reinterpret_cast<BSFixedString*>(&f.svarNameBuf));
                pmemberVar = 0;
                if (GetStructVariable(*pStruct, *reinterpret_cast<BSFixedString*>(&f.svarNameBuf), pmemberVar)) {
                    if (pmemberVar != 0) {
                        ::BSTSmartPointer<Struct> pstruct(pStruct->AsStructReference());
                        pstruct.m_ptr->kLock.Lock();
                        CastAndSetVariable(f.args.destVarArg, *pmemberVar);
                        if (pstruct.m_ptr != 0)
                            pstruct.m_ptr->kLock.Unlock();
                    }
                }
                reinterpret_cast<BSFixedString*>(&f.svarNameBuf)->~BSFixedString();
            } else {
                ErrorLogger* pLogger = pkErrorLogger;
                f.pCap = this;
                ::new (&f.kMsg) ICachedErrorMessage();
                f.kMsg.vtable = DAT_143081440;
                f.kMsg.captured = &f.pCap;
                ::new (f.kMsg.textBuf) BSFixedString();
                pLogger->FUN_14270a8f0(*reinterpret_cast<ICachedErrorMessage*>(&f.kMsg), ErrorLogger::kSeverityError);
                reinterpret_cast<BSFixedString*>(f.kMsg.textBuf)->~BSFixedString();
                reinterpret_cast<ICachedErrorMessage*>(&f.kMsg)->ICachedErrorMessage::~ICachedErrorMessage();
            }
        }
    }
}
