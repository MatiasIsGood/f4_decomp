// src/f4staging/f4blk_142770000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1427742e0
namespace f4m_1427742e0 {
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

struct ScrapFrame_1427742e0;
class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo
{
public:
    enum RawType
    {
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

    union
    {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Array;

class Variable
{
    friend struct ScrapFrame_1427742e0;
    friend class Internal::CodeTasklet;

public:
    Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        uiValue = 0;
        VarType.rawType32 = 0;
    }

    Variable(const TypeInfo& kType) : VarType(kType), uiValue(0) {}
    ~Variable() {}

    const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array
{
public:
    uint32_t refCount;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    BSSpinLock lock;
    uint32_t unk18;
    uint32_t unk1c;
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

    void FUN_14270a8f0(const ICachedErrorMessage& kMessage, Severity eSeverity);
};

template <class F>
class BSTThreadScrapFunction
{
public:
    struct ImplBase
    {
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

struct ScrapFuncs_1427742e0
{
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t1;
    BSScript::BSTThreadScrapFunction<void(BSScript::Variable&)> t2;
    BSScript::BSTThreadScrapFunction<BSScript::Variable*(BSScript::Variable&)> t3;
};

struct ScrapArgs_1427742e0
{
    BSScript::ByteCode::Argument a1;
    BSScript::ByteCode::Argument a2;
};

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

    void HandleArrayLength(BSBitReader& akArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool FUN_142777850(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;
extern void* DAT_143081170;

void FUN_142718050(BSScript::Array* apArray);
void FUN_141b0f450(uint64_t* pkHeap, int* puiState);
void FUN_141b0f2e0(uint64_t* pkHeap, void* pvMemory, bool bAligned);

struct CachedMessage_1427742e0
{
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

void FUN_14270a120(void* apMessage);
void FUN_14270a140(void* apMessage);
void FUN_141b41ca0(char* apText);
void FUN_141b41e60(char* apText);
void FUN_14270a8f0(void* apLogger, void* apMessage, unsigned int eSeverity);

// src: PC_PDB_2019 0x1427742e0
void BSScript::Internal::CodeTasklet::HandleArrayLength(BSBitReader& akArgStream)
{
    ScrapArgs_1427742e0 args;
    ByteCode::Argument& destArg = args.a1;
    ByteCode::Argument& arrayArg = args.a2;

    bool bRead = (ByteCode::Argument::ReadBitStream(destArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::ReadBitStream(arrayArg, akArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    Variable arrayVar;
    arrayVar.InitZero();
    if (bRead && ConvertArgument(arrayArg, arrayVar))
    {
        uint32_t uiType = arrayVar.VarType.rawType32;
        if ((uiType - 0xb) <= 6 || (uiType >= 0x12 && (uiType & 1)))
        {
            Array* pArray = arrayVar.AsArrayReference().pObject;
            if (pArray)
                _InterlockedIncrement(reinterpret_cast<long*>(&pArray->refCount));

            uint32_t uiLength = 0;
            if (pArray)
            {
                pArray->lock.Lock();
                uiLength = pArray->uiLength;
                pArray->lock.Unlock();
            }

            ScrapFuncs_1427742e0 sf;
            sf.t3.Init();
            sf.t2.Init();
            sf.t1.Init();
            Variable kResult((TypeInfo(TypeInfo::kInt)));
            if (kResult.VarType.GetRawType() == TypeInfo::kInt)
                kResult.uiValue = uiLength;
            FUN_142777850(destArg, kResult, false, sf.t1, sf.t2, sf.t3);
            kResult.Cleanup();
            sf.t1.Destroy();
            sf.t2.Destroy();
            sf.t3.Destroy();

            if (pArray)
            {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pArray->refCount)) == 0)
                {
                    FUN_142718050(pArray);
                    if (DAT_1438cce00 != 2)
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    FUN_141b0f2e0(&DAT_1438cc980, pArray, false);
                }
            }
        }
        else
        {
            ErrorLogger* pLogger = pkErrorLogger;
            void* pCapture = this;
            CachedMessage_1427742e0 kMsg;
            FUN_14270a120(&kMsg);
            kMsg.vtable = &DAT_143081170;
            kMsg.captured = &pCapture;
            FUN_141b41ca0(kMsg.textBuf);
            FUN_14270a8f0(pLogger, &kMsg, 2);
            FUN_141b41e60(kMsg.textBuf);
            FUN_14270a140(&kMsg);
        }
    }

    arrayVar.Cleanup();
    arrayArg.Destroy();
    destArg.Destroy();
}
}   // namespace f4m_1427742e0
