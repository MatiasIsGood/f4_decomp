#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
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

namespace BSScript { namespace Internal { class CodeTasklet; } }

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    template <class T, class R> friend class BSTSmartPointer;
    friend class BSScript::Internal::CodeTasklet;
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
    BSTSmartPointer(const BSTSmartPointer& kOther)
    {
        m_ptr = kOther.m_ptr;
        if (m_ptr)
            _InterlockedIncrement(&m_ptr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* ptr = m_ptr;
        if (ptr && _InterlockedDecrement(&ptr->uiRefCount) == 0) {
            ptr->~T();
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
            DAT_1438cc980.Deallocate(ptr, false);
        }
    }

    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSScript {

struct ScrapFrame_142775d60;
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
    void Init(RawType eType)
    {
        rawType = 0;
        rawType32 = static_cast<uint32_t>(eType);
    }

    RawType GetRawType() const;

    bool operator==(const TypeInfo& kOther) const { return rawType == kOther.rawType; }
    bool operator!=(const TypeInfo& kOther) const { return rawType != kOther.rawType; }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
    friend struct ScrapFrame_142775d60;
    friend class Internal::CodeTasklet;

public:
    Variable() {}
    ~Variable() {}

    void InitZero()
    {
        VarType.rawType = 0;
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    void AssignTypeAndClear(const TypeInfo& kType, Variable& kTemp)
    {
        TypeInfo kOld = VarType;
        TypeInfo kNew = kType;
        kTemp.VarType = kOld;
        VarType = kNew;
        kTemp.uiValue = uiValue;
        uiValue = 0;
        kTemp.Cleanup();
    }

    const ::BSTSmartPointer<class Array>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class Array {
public:
    ~Array();

    void AddElement(Variable&& arValue);
    void InsertElement(unsigned int auiIndex, Variable&& arValue);

    volatile long uiRefCount;
    unsigned int pad04;
    TypeInfo kElementType;
    BSSpinLock ElementsLock;
    BSTArray<Variable, BSTArrayHeapAllocator> kElements;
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

}  // namespace BSScript

struct CachedMessage_142775d60 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

struct InsCap_142775d60 {
    unsigned int* pInsertIndex;
    unsigned int* pCount;
    const void* tasklet;
};

namespace BSScript {

#pragma pack(push, 1)
struct ScrapTop_142775d60 {
    unsigned int uiarrayElementCount;
    ByteCode::Argument arrayArg;
    Variable newItemVar;
    unsigned int uiinsertIndex;
    ByteCode::Argument indexArg;
    ByteCode::Argument newItemArg;
    unsigned int pad3c;
    Variable indexVar;
};
#pragma pack(pop)

struct ScrapFrame_142775d60 {
    ScrapFrame_142775d60()
    {
        top.arrayArg.Init();
        top.indexArg.Init();
        top.newItemArg.Init();
    }
    ~ScrapFrame_142775d60()
    {
        top.newItemVar.Cleanup();
        top.indexVar.Cleanup();
        top.newItemArg.Destroy();
        top.indexArg.Destroy();
        top.arrayArg.Destroy();
    }

    ScrapTop_142775d60 top;
    TypeInfo intType;
    Variable* parrayVar;
    CachedMessage_142775d60 kMsg6;
    CachedMessage_142775d60 kMsg2;
    CachedMessage_142775d60 kMsg5;
    CachedMessage_142775d60 kMsg3;
    CachedMessage_142775d60 kMsg1;
    CachedMessage_142775d60 kMsg4;
    const void* pCap1;
    const void* pCap6;
    const void* pCap2;
    const void* pCap3;
    Variable kTemp;
    InsCap_142775d60 insCap;
    unsigned __int64 pad68;
    char serrorText[0x400];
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

    void HandleArrayInsertElement(BSBitReader& arArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
    bool ValidateType(const ByteCode::Argument& arArg, const TypeInfo& arElemType, const TypeInfo& arValueType, bool abAllowNone, bool& arChanged);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_142d8dfc8[];
extern const void* const DAT_1430812f0[];
extern const void* const DAT_143081308[];
extern const void* const DAT_143081320[];
extern const void* const DAT_143081338[];
extern const void* const DAT_143081350[];

#define POST_ERR_THIS_142775d60(kMsgField, pCapField, vtablePtr) do { (pCapField) = this; BSScript::ErrorLogger* pLogger = pkErrorLogger; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(pCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142775d60
void BSScript::Internal::CodeTasklet::HandleArrayInsertElement(BSBitReader& arArgStream)
{
    ScrapFrame_142775d60 f;

    bool bRead = (ByteCode::Argument::FUN_142789120(f.top.arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::FUN_142789120(f.top.newItemArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;
    bRead = (ByteCode::Argument::FUN_142789120(f.top.indexArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    f.top.indexVar.InitZero();
    f.top.newItemVar.InitZero();
    if (!bRead ||
        !ConvertArgument(f.top.indexArg, f.top.indexVar) ||
        !ConvertArgument(f.top.newItemArg, f.top.newItemVar))
        return;

    f.intType.Init(TypeInfo::kInt);
    if (f.intType != f.top.indexVar.VarType) {
        POST_ERR_THIS_142775d60(f.kMsg1, f.pCap1, DAT_1430812f0);
        return;
    }

    f.parrayVar = 0;
    bool bisState;
    bool bisSelf;
    if (!GetVarForArgument(f.top.arrayArg, bisState, bisSelf, f.parrayVar))
        return;

    Variable* pArrVar = f.parrayVar;
    if (pArrVar != 0 && ((pArrVar->VarType.rawType32 - 0xb) <= 6 || (pArrVar->VarType.rawType32 >= 0x12 && (pArrVar->VarType.rawType32 & 1)))) {
        unsigned int uiinsertIndex;
        if (f.top.indexVar.VarType.GetRawType() == TypeInfo::kInt) {
            int iInsertIndex = static_cast<int>(f.top.indexVar.uiValue);
            if (iInsertIndex < 0) {
                POST_ERR_THIS_142775d60(f.kMsg2, f.pCap2, DAT_143081320);
                return;
            }
            uiinsertIndex = static_cast<unsigned int>(iInsertIndex);
        } else {
            uiinsertIndex = 0;
        }

        const ::BSTSmartPointer<Array>& rArr = pArrVar->AsArrayReference();
        Array* parray = 0;
        if (rArr.m_ptr != 0) {
            parray = rArr.m_ptr;
            _InterlockedIncrement(&parray->uiRefCount);
        }

        if (parray != 0) {
            parray->ElementsLock.Lock();
            unsigned int uiCount = parray->kElements.size;
            f.top.uiinsertIndex = uiinsertIndex;
            f.top.uiarrayElementCount = uiCount;
            if (uiCount >= 0x80) {
                POST_ERR_THIS_142775d60(f.kMsg3, f.pCap3, DAT_143081338);
            } else if (uiinsertIndex > uiCount) {
                f.insCap.pInsertIndex = &f.top.uiinsertIndex;
                f.insCap.pCount = &f.top.uiarrayElementCount;
                f.insCap.tasklet = this;
                ErrorLogger* pLogger = pkErrorLogger;
                ::new (&f.kMsg4) ICachedErrorMessage();
                f.kMsg4.vtable = DAT_143081350;
                f.kMsg4.captured = &f.insCap;
                ::new (f.kMsg4.textBuf) BSFixedString();
                pLogger->FUN_14270a8f0(*reinterpret_cast<ICachedErrorMessage*>(&f.kMsg4), ErrorLogger::kSeverityError);
                reinterpret_cast<BSFixedString*>(f.kMsg4.textBuf)->~BSFixedString();
                reinterpret_cast<ICachedErrorMessage*>(&f.kMsg4)->ICachedErrorMessage::~ICachedErrorMessage();
            } else {
                bool bforceNone = false;
                if (ValidateType(f.top.arrayArg, parray->kElementType, f.top.newItemVar.VarType, true, bforceNone)) {
                    if (bforceNone)
                        f.top.newItemVar.AssignTypeAndClear(parray->kElementType, f.kTemp);
                    if (f.top.uiinsertIndex == f.top.uiarrayElementCount)
                        parray->AddElement(static_cast<Variable&&>(f.top.newItemVar));
                    else
                        parray->InsertElement(f.top.uiinsertIndex, static_cast<Variable&&>(f.top.newItemVar));
                }
            }
            parray->ElementsLock.Unlock();

            if (_InterlockedDecrement(&parray->uiRefCount) == 0) {
                parray->~Array();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                DAT_1438cc980.Deallocate(parray, false);
            }
        } else {
            FormatError(pStack, "Cannot insert elements into a None array", ErrorLogger::kSeverityError, f.serrorText, sizeof(f.serrorText));
            ErrorLogger* pLogger = pkErrorLogger;
            ::new (&f.kMsg5) ICachedErrorMessage();
            f.kMsg5.vtable = DAT_142d8dfc8;
            f.kMsg5.captured = f.serrorText;
            ::new (f.kMsg5.textBuf) BSFixedString();
            pLogger->FUN_14270a8f0(*reinterpret_cast<ICachedErrorMessage*>(&f.kMsg5), ErrorLogger::kSeverityError);
            reinterpret_cast<BSFixedString*>(f.kMsg5.textBuf)->~BSFixedString();
            reinterpret_cast<ICachedErrorMessage*>(&f.kMsg5)->ICachedErrorMessage::~ICachedErrorMessage();
        }
    } else {
        POST_ERR_THIS_142775d60(f.kMsg6, f.pCap6, DAT_143081308);
    }
}
