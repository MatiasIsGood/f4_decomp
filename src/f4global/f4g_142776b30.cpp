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
    T* m_ptr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSScript {

class Stack;
namespace Internal { class CodeTasklet; }

class TypeInfo {
public:
    bool IsArray() const
    {
        return (rawType32 - 0xb) <= 6 || (rawType32 >= 0x12 && (rawType32 & 1) != 0);
    }

    union {
        uint64_t rawType;
        uint32_t rawType32;
    };
};

class Variable {
public:
    const ::BSTSmartPointer<class Array>& AsArrayReference() const;

    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class Array {
public:
    ~Array();

    void ClearElements();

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
    friend class Internal::CodeTasklet;
public:
    enum Severity {
        kSeverityInfo = 0,
        kSeverityWarning = 1,
        kSeverityError = 2
    };

private:
    void PostCachedError(const ICachedErrorMessage& kMessage, Severity eSeverity);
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

    static bool ReadBitStream(Argument& arArg, BSBitReader& arStream, unsigned int auiLocalVarBits, unsigned int auiMemberVarBits);

    Type kType;
    ValUnion val;
};
#pragma pack(pop)

}  // namespace ByteCode

}  // namespace BSScript

struct CachedMessage_142776b30 {
    const void* vtable;
    const void* captured;
    char textBuf[8];
};

namespace BSScript {

#pragma pack(push, 1)
struct ScrapTop_142776b30 {
    ByteCode::Argument arrayArg;
    unsigned int pad0c;
};
#pragma pack(pop)

struct ScrapFrame_142776b30 {
    ScrapFrame_142776b30()
    {
        top.arrayArg.Init();
    }
    ~ScrapFrame_142776b30()
    {
        top.arrayArg.Destroy();
    }

    ScrapTop_142776b30 top;
    CachedMessage_142776b30 kMsgNone;
    CachedMessage_142776b30 kMsgBad;
    const void* pCapBad;
    unsigned __int64 pad48;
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
    ErrorLogger& rkErrorLogger;
    unsigned char pad28[0x15];
    unsigned char ubLocalVarBitCount;
    unsigned char ubMemberVarBitCount;
    unsigned char pad3f[1];
    unsigned int uiInstructionDataBitCount;
    const void* pInstructionDataStart;

    void HandleArrayClearElements(BSBitReader& arArgStream);

private:
    bool GetVarForArgument(const ByteCode::Argument& arArg, bool& arIsState, bool& arIsSelf, Variable*& arpOutVar) const;
};

}  // namespace Internal
}  // namespace BSScript

extern const void* const DAT_142d8dfc8[];
extern const void* const DAT_143081410[];

// src: PC_PDB_2019 0x142776b30
void BSScript::Internal::CodeTasklet::HandleArrayClearElements(BSBitReader& arArgStream)
{
    ScrapFrame_142776b30 f;

    if (!ByteCode::Argument::ReadBitStream(f.top.arrayArg, arArgStream, ubLocalVarBitCount, ubMemberVarBitCount))
        return;

    bool bisState;
    bool bisSelf;
    Variable* parrayVar = 0;
    if (!GetVarForArgument(f.top.arrayArg, bisState, bisSelf, parrayVar))
        return;

    if (parrayVar != 0 && parrayVar->VarType.IsArray()) {
        const ::BSTSmartPointer<Array>& rArr = parrayVar->AsArrayReference();
        Array* parray = 0;
        if (rArr.m_ptr != 0) {
            parray = rArr.m_ptr;
            _InterlockedIncrement(&parray->uiRefCount);
        }

        if (parray != 0) {
            parray->ElementsLock.Lock();
            if (parray->kElements.size > 0)
                parray->ClearElements();
            parray->ElementsLock.Unlock();

            if (_InterlockedDecrement(&parray->uiRefCount) == 0) {
                parray->~Array();
                if (DAT_1438cce00 != 2)
                    MemoryManager::UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
                DAT_1438cc980.Deallocate(parray, false);
            }
        } else {
            FormatError(pStack, "Cannot clear a None array", ErrorLogger::kSeverityError, f.serrorText, sizeof(f.serrorText));
            ErrorLogger& rLogger = rkErrorLogger;
            ::new (&f.kMsgNone) ICachedErrorMessage();
            f.kMsgNone.vtable = DAT_142d8dfc8;
            f.kMsgNone.captured = f.serrorText;
            ::new (f.kMsgNone.textBuf) BSFixedString();
            rLogger.PostCachedError(*reinterpret_cast<const ICachedErrorMessage*>(&f.kMsgNone), ErrorLogger::kSeverityError);
            reinterpret_cast<BSFixedString*>(f.kMsgNone.textBuf)->~BSFixedString();
            reinterpret_cast<ICachedErrorMessage*>(&f.kMsgNone)->ICachedErrorMessage::~ICachedErrorMessage();
        }
    } else {
        ErrorLogger& rLogger = rkErrorLogger;
        f.pCapBad = this;
        ::new (&f.kMsgBad) ICachedErrorMessage();
        f.kMsgBad.vtable = DAT_143081410;
        f.kMsgBad.captured = &f.pCapBad;
        ::new (f.kMsgBad.textBuf) BSFixedString();
        rLogger.PostCachedError(*reinterpret_cast<const ICachedErrorMessage*>(&f.kMsgBad), ErrorLogger::kSeverityError);
        reinterpret_cast<BSFixedString*>(f.kMsgBad.textBuf)->~BSFixedString();
        reinterpret_cast<ICachedErrorMessage*>(&f.kMsgBad)->ICachedErrorMessage::~ICachedErrorMessage();
    }
}
