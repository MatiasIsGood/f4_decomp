#include "f4_common.h"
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

class MemoryManager {
public:
    void Deallocate(void* apMem, bool abAligned);
protected:
    template <class T, class R> friend class BSTSmartPointer;
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;

template <class T, class R>
class BSTSmartPointer {
public:
    BSTSmartPointer() : m_ptr(0) {}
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

namespace BSScript {

struct ScrapTop_142773e80;
struct ScrapBot_142773e80;
namespace Internal { class CodeTasklet; }

class Array {
public:
    ~Array();

    volatile long uiRefCount;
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
    friend struct ScrapTop_142773e80;
    friend struct ScrapBot_142773e80;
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
        kTemp.VarType = VarType;
        VarType = kType;
        kTemp.uiValue = uiValue;
        uiValue = 0;
        kTemp.Cleanup();
    }

    void FromArray(const ::BSTSmartPointer<Array>& arArray);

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

struct ScrapArgs_142773e80 {
    ByteCode::Argument destArg;
    ByteCode::Argument arraySizeArg;
};

}  // namespace BSScript

struct CachedMessage_142773e80 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

struct SizeCapture_142773e80 {
    const void* tasklet;
    int size;
};

namespace BSScript {

struct ScrapTop_142773e80 {
    ScrapTop_142773e80()
    {
        args.destArg.Init();
        args.arraySizeArg.Init();
    }
    ~ScrapTop_142773e80()
    {
        arraySizeVar.Cleanup();
        args.arraySizeArg.Destroy();
        args.destArg.Destroy();
    }

    ScrapArgs_142773e80 args;
    Variable newArrayVar;
    Variable arraySizeVar;
};

struct ScrapBot_142773e80 {
    Variable* ptargetVar;
    TypeInfo intType;
    CachedMessage_142773e80 kMsg4;
    CachedMessage_142773e80 kMsg1;
    CachedMessage_142773e80 kMsg3;
    CachedMessage_142773e80 kMsg2;
    const void* pCap4;
    const void* pCap1;
    SizeCapture_142773e80 kCap2;
    SizeCapture_142773e80 kCap3;
    Variable kTemp;
    BSTThreadScrapFunction<Variable*(Variable&)> sf1;
    BSTThreadScrapFunction<void(Variable&)> sf2;
    BSTThreadScrapFunction<Variable*(Variable&)> sf3;
};

namespace Internal {

class VirtualMachine {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual bool CreateArray(const TypeInfo& arElementType, unsigned int auiSize, ::BSTSmartPointer<Array>& arOutArray) = 0;
};

class IFuncCallQuery {
public:
    void* pad00[2];
};

class CodeTasklet : public IFuncCallQuery {
public:
    unsigned char pad10[8];
    VirtualMachine* pkVM;
    ErrorLogger* pkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayCreate(BSBitReader& arArgStream);

private:
    bool ConvertArgument(const ByteCode::Argument& arSrc, Variable& arDest) const;
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
    bool FUN_142777850(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_143081110[];
extern const void* const DAT_143081128[];
extern const void* const DAT_143081140[];
extern const void* const DAT_143081158[];

#define POST_ERR_THIS_142773E80(kMsgField, pCapField, vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; (pCapField) = this; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(pCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)
#define POST_ERR_SIZE_142773E80(kMsgField, kCapField, vtablePtr, sz) do { (kCapField).tasklet = this; (kCapField).size = (sz); BSScript::ErrorLogger* pLogger = pkErrorLogger; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(kCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142773e80
void BSScript::Internal::CodeTasklet::HandleArrayCreate(BSBitReader& arArgStream)
{
    ScrapTop_142773e80 top;
    ScrapBot_142773e80 bot;

    bool bRead = (ByteCode::Argument::FUN_142789120(top.args.destArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0);
    bRead = (ByteCode::Argument::FUN_142789120(top.args.arraySizeArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) != 0) && bRead;

    top.arraySizeVar.InitZero();
    if (!bRead || !ConvertArgument(top.args.arraySizeArg, top.arraySizeVar))
        return;

    bot.intType.Init(TypeInfo::kInt);
    if (bot.intType != top.arraySizeVar.VarType) {
        POST_ERR_THIS_142773E80(bot.kMsg1, bot.pCap1, DAT_143081110);
        return;
    }

    uint32_t uiArraySize;
    if (top.arraySizeVar.VarType.GetRawType() == TypeInfo::kInt) {
        int iSize = static_cast<int>(top.arraySizeVar.uiValue);
        if (iSize < 0) {
            POST_ERR_SIZE_142773E80(bot.kMsg2, bot.kCap2, DAT_143081128, iSize);
            return;
        }
        if (static_cast<uint32_t>(iSize) > 0x80) {
            POST_ERR_SIZE_142773E80(bot.kMsg3, bot.kCap3, DAT_143081140, iSize);
            return;
        }
        uiArraySize = static_cast<uint32_t>(iSize);
    } else {
        uiArraySize = 0;
    }

    bot.ptargetVar = 0;
    bool bisState;
    bool bisSelf;
    TypeInfo arrayType;
    bool bSet = GetVarForArgument(top.args.destArg, bisState, bisSelf, bot.ptargetVar);
    top.newArrayVar.InitZero();
    if (bSet) {
        if (bot.ptargetVar != 0) {
            arrayType = bot.ptargetVar->VarType;
            uint32_t uiRaw = arrayType.rawType32;
            if ((uiRaw - 0xb) <= 6 || (uiRaw >= 0x12 && (uiRaw & 1))) {
                ::BSTSmartPointer<Array> pnewArray;
                if (pkVM->CreateArray(arrayType, uiArraySize, pnewArray) && pnewArray.m_ptr != 0) {
                    bSet = true;
                    top.newArrayVar.AssignTypeAndClear(arrayType, bot.kTemp);
                    top.newArrayVar.FromArray(pnewArray);
                } else {
                    bSet = false;
                }
            } else {
                POST_ERR_THIS_142773E80(bot.kMsg4, bot.pCap4, DAT_143081158);
                bSet = false;
            }
        }
        if (bSet) {
            bot.sf3.Init();
            bot.sf2.Init();
            bot.sf1.Init();
            FUN_142777850(top.args.destArg, top.newArrayVar, false, bot.sf1, bot.sf2, bot.sf3);
            bot.sf1.Destroy();
            bot.sf2.Destroy();
            bot.sf3.Destroy();
        }
    }
    top.newArrayVar.Cleanup();
}
