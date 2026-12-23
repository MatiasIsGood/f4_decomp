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

struct ScrapBot_142776d80;
namespace Internal { class CodeTasklet; }

class Struct {
public:
    ~Struct();

    volatile long uiRefCount;
};

class StructTypeInfo {
public:
    unsigned char pad00[0x10];
    BSFixedString kName;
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

    StructTypeInfo* GetStructTypeInfo() const;

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
    friend struct ScrapBot_142776d80;
    friend class VariableRaw;
    friend class Internal::CodeTasklet;

public:
    Variable()
    {
        VarType.rawType = 0;
        VarType.rawType32 = 0;
        uiValue = 0;
    }

    ~Variable() { Cleanup(); }

    void AssignTypeAndClear(const TypeInfo& kType, Variable& kTemp)
    {
        kTemp.VarType = VarType;
        VarType = kType;
        kTemp.uiValue = uiValue;
        uiValue = 0;
        kTemp.Cleanup();
    }

    void FromStruct(const ::BSTSmartPointer<Struct>& arStruct);

    TypeInfo VarType;
    unsigned __int64 uiValue;

private:
    void Cleanup();
};

class VariableRaw {
public:
    VariableRaw() {}
    ~VariableRaw() {}

    void Cleanup()
    {
        reinterpret_cast<Variable*>(this)->Cleanup();
    }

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

}  // namespace BSScript

struct CachedMessage_142776d80 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

namespace BSScript {

struct ScrapBot_142776d80 {
    TypeInfo structType;
    Variable* ptarget;
    CachedMessage_142776d80 kMsg;
    const void* pCap;
    VariableRaw kTemp;
    BSTThreadScrapFunction<void(Variable&)> sf2;
    BSTThreadScrapFunction<Variable*(Variable&)> sf1;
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
    virtual bool CreateStruct(const BSFixedString& arStructName, ::BSTSmartPointer<Struct>& arOutStruct) = 0;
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

    void HandleStructCreate(BSBitReader& arArgStream);

private:
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
    bool FUN_142777850(const ByteCode::Argument& arDest, const Variable& arValue, bool abForce,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arGetVariable,
        const BSTThreadScrapFunction<void(Variable&)>& arCleanup,
        const BSTThreadScrapFunction<Variable*(Variable&)>& arRetain);
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_143081428[];

#define POST_ERR_THIS_142776D80(kMsgField, pCapField, vtablePtr) do { BSScript::ErrorLogger* pLogger = pkErrorLogger; (pCapField) = this; ::new (&(kMsgField)) BSScript::ICachedErrorMessage(); (kMsgField).vtable = (vtablePtr); (kMsgField).captured = &(pCapField); ::new ((kMsgField).textBuf) BSFixedString(); pLogger->FUN_14270a8f0(*reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField)), BSScript::ErrorLogger::kSeverityError); reinterpret_cast<BSFixedString*>((kMsgField).textBuf)->~BSFixedString(); reinterpret_cast<BSScript::ICachedErrorMessage*>(&(kMsgField))->ICachedErrorMessage::~ICachedErrorMessage(); } while (0)

// src: PC_PDB_2019 0x142776d80
void BSScript::Internal::CodeTasklet::HandleStructCreate(BSBitReader& arArgStream)
{
    ByteCode::Argument destStructArg;
    if (ByteCode::Argument::FUN_142789120(destStructArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount) == 0)
        return;

    ScrapBot_142776d80 bot;
    bot.ptarget = 0;
    bool bisState;
    bool bisSelf;
    bool bSet = GetVarForArgument(destStructArg, bisState, bisSelf, bot.ptarget);
    Variable newStructVar;
    if (bSet) {
        if (bot.ptarget != 0) {
            bot.structType = bot.ptarget->VarType;
            StructTypeInfo* pkStructTypeInfo = bot.structType.GetStructTypeInfo();
            if (pkStructTypeInfo) {
                ::BSTSmartPointer<Struct> pnewStruct;
                if (pkVM->CreateStruct(pkStructTypeInfo->kName, pnewStruct) && pnewStruct.m_ptr != 0) {
                    bSet = true;
                    newStructVar.AssignTypeAndClear(bot.structType, *reinterpret_cast<Variable*>(&bot.kTemp));
                    newStructVar.FromStruct(pnewStruct);
                } else {
                    bSet = false;
                }
            } else {
                POST_ERR_THIS_142776D80(bot.kMsg, bot.pCap, DAT_143081428);
                return;
            }
        }
        if (bSet) {
            bot.sf3.Init();
            bot.sf2.Init();
            bot.sf1.Init();
            FUN_142777850(destStructArg, newStructVar, false, bot.sf1, bot.sf2, bot.sf3);
            bot.sf1.Destroy();
            bot.sf2.Destroy();
            bot.sf3.Destroy();
        }
    }
}
