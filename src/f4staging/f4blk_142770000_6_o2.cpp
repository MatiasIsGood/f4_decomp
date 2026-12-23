// src/f4staging/f4blk_142770000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427762f0
namespace f4m_1427762f0 {
class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    const char* m_pData;
};

class BSBitReader
{
public:
    unsigned __int64* pPtr;
    unsigned __int64 uiBitOffset;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCountType>
class BSTSmartPointer
{
public:
    T* pObject;
};

namespace BSScript
{

class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend class Internal::CodeTasklet;

public:
    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    volatile long refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    Variable* pElements;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t uiLength;
};

class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
};

class ErrorLogger
{
public:
    enum Severity
    {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };
};

void FormatError(Stack* apStack, const char* apFormat, ErrorLogger::Severity aeSeverity, char* apBuffer, unsigned int auiBufferSize);

namespace ByteCode
{

#pragma pack(push, 1)
class Argument
{
public:
    enum Type
    {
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

    union ValUnion
    {
        ValUnion() : lo(0) {}
        uint32_t lo;
        struct
        {
            uint32_t a;
            uint32_t b;
        } pair;
    };

    Argument() : kType(kTypeEmpty)
    {
        val.lo = 0;
        memset(&val, 0, sizeof(val));
    }

    void Destroy()
    {
        if ((unsigned int)(kType - kTypeString) <= (unsigned int)(kTypeInteger - kTypeString) || kType == kTypeVar)
            reinterpret_cast<BSFixedString*>(&val)->~BSFixedString();
    }

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

namespace Internal
{

class IFuncCallQuery
{
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery
{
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

    void HandleArrayRemoveLastElement(BSBitReader& akArgStream);

private:
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
};

}  // namespace Internal
}  // namespace BSScript

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_142d8dfc8;
extern void* DAT_143081368;

void FUN_142718050(BSScript::Array* apArray);
void FUN_141b0f450(uint64_t* pkHeap, int* puiState);
void FUN_141b0f2e0(uint64_t* pkHeap, void* pvMemory, bool bAligned);
void FUN_14270a120(void* apMessage);
void FUN_14270a140(void* apMessage);
void FUN_141b41ca0(char* apText);
void FUN_141b41e60(char* apText);
void FUN_14270a8f0(void* apLogger, void* apMessage, unsigned int eSeverity);

struct CachedMessage_1427762f0
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

static inline bool IsArrayType_1427762f0(uint32_t auiType)
{
    return (auiType - 0xb) <= 6 || (auiType >= 0x12 && (auiType & 1) != 0);
}

// src: PC_PDB_2019 0x1427762f0
void BSScript::Internal::CodeTasklet::HandleArrayRemoveLastElement(BSBitReader& akArgStream)
{
    char szMessage[0x400];
    ByteCode::Argument kArg;

    if (ByteCode::Argument::ReadBitStream(kArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount))
    {
        Variable* pVar = 0;
        bool bIsState;
        bool bIsSelf;
        if (GetVarForArgument(kArg, bIsState, bIsSelf, pVar))
        {
            if (pVar == 0 || !IsArrayType_1427762f0(pVar->VarType.rawType32))
            {
                ErrorLogger* pLogger = pkErrorLogger;
                void* pCapture = this;
                CachedMessage_1427762f0 kMsg;
                FUN_14270a120(&kMsg);
                kMsg.vtable = &DAT_143081368;
                kMsg.captured = &pCapture;
                FUN_141b41ca0(kMsg.textBuf);
                FUN_14270a8f0(pLogger, &kMsg, 2);
                FUN_141b41e60(kMsg.textBuf);
                FUN_14270a140(&kMsg);
            }
            else
            {
                const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& kRef = pVar->AsArrayReference();
                Array* pArray = 0;
                if (kRef.pObject != 0)
                {
                    pArray = kRef.pObject;
                    _InterlockedIncrement(&pArray->refCount);
                }
                if (pArray != 0)
                {
                    pArray->lock.Lock();
                    uint32_t& ruiLength = pArray->uiLength;
                    if (pArray->uiLength > 0)
                    {
                        uint32_t uiLast = ruiLength - 1;
                        pArray->pElements[uiLast].Cleanup();
                        --ruiLength;
                    }
                    pArray->lock.Unlock();

                    if (_InterlockedDecrement(&pArray->refCount) == 0)
                    {
                        FUN_142718050(pArray);
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        FUN_141b0f2e0(&DAT_1438cc980, pArray, false);
                    }
                }
                else
                {
                    FormatError(pStack, "Cannot remove elements from a None array", ErrorLogger::kSeverityError, szMessage, sizeof(szMessage));
                    ErrorLogger* pLogger = pkErrorLogger;
                    CachedMessage_1427762f0 kMsg;
                    FUN_14270a120(&kMsg);
                    kMsg.vtable = &DAT_142d8dfc8;
                    kMsg.captured = szMessage;
                    FUN_141b41ca0(kMsg.textBuf);
                    FUN_14270a8f0(pLogger, &kMsg, 2);
                    FUN_141b41e60(kMsg.textBuf);
                    FUN_14270a140(&kMsg);
                }
            }
        }
    }
    kArg.Destroy();
}
}   // namespace f4m_1427762f0
