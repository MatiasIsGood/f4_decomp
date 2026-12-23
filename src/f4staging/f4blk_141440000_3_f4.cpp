// src/f4staging/f4blk_141440000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>

// @f4 0x141443180
namespace f4m_141443180 {
namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString(const char* apData);

    BSStringPool::Entry* pData;
};

class TESObjectREFR;

extern uint32_t DAT_1458d4178;
extern uint64_t DAT_1458d4170;
extern "C" void FUN_142b57d10();

namespace BSScript {

class IVirtualMachine;
class Stack;
class StackFrame;

namespace Internal {
class VirtualMachine;
}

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

    RawType GetRawType() const;

    uintptr_t RawTypeData;
};

class Variable {
public:
    const BSFixedString& AsStringReference() const;

    float GetFloat() const {
        if (VarType.GetRawType() == TypeInfo::kFloat) {
            return fValue;
        }
        return 0.0f;
    }

    TypeInfo VarType;
    union {
        uint64_t uiValue;
        float fValue;
    };
};

class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(
        const StackFrame* apFrame,
        unsigned int auiIndex,
        unsigned int auiPageHint);
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

static inline const BSFixedString& GetDefaultString() {
    if ((DAT_1458d4178 & 1u) == 0) {
        DAT_1458d4178 |= 1u;
        new (&DAT_1458d4170) BSFixedString("");
        atexit(FUN_142b57d10);
    }
    return *reinterpret_cast<const BSFixedString*>(&DAT_1458d4170);
}

static inline const BSFixedString& GetStringParam(
    const StackFrame& arStackFrame,
    unsigned int auiPage,
    unsigned int auiIndex) {
    if (arStackFrame.uiSize > auiIndex) {
        return arStackFrame.rkParent
            .GetStackFrameVariable(&arStackFrame, auiIndex, auiPage)
            .AsStringReference();
    }
    return GetDefaultString();
}

static inline float GetFloatParam(
    const StackFrame& arStackFrame,
    unsigned int auiPage,
    unsigned int auiIndex) {
    if (arStackFrame.uiSize > auiIndex) {
        return arStackFrame.rkParent
            .GetStackFrameVariable(&arStackFrame, auiIndex, auiPage)
            .GetFloat();
    }
    return 0.0f;
}

static inline bool GetBoolParam(
    const StackFrame& arStackFrame,
    unsigned int auiPage,
    unsigned int auiIndex) {
    if (arStackFrame.uiSize > auiIndex) {
        const Variable& var = arStackFrame.rkParent.GetStackFrameVariable(
            &arStackFrame, auiIndex, auiPage);
        if (var.VarType.GetRawType() == TypeInfo::kBool) {
            return var.uiValue != 0;
        }
    }
    return false;
}

class IFunction {
public:
    virtual ~IFunction();

    uint32_t uiRefCount;
};

namespace NF_util {

class NativeFunctionBase : public IFunction {
public:
    BSFixedString kName;
    BSFixedString kObjName;
    BSFixedString kStateName;
    TypeInfo kRetType;
    void* pParamData;
    uint64_t uiParamInfo;
    bool bIsStatic;
    bool bIsLatent;
    bool bIsBlocking;
    BSFixedString kDocString;
};

}  // namespace NF_util

template <
    class BaseType,
    class RetType,
    class P1,
    class P2,
    class P3,
    class P4,
    class P5,
    class P6>
class NativeFunction6 : public NF_util::NativeFunctionBase {
public:
    struct DummyStruct {
    };

    typedef RetType (*CallbackType)(
        IVirtualMachine*,
        unsigned int,
        BaseType*,
        P1,
        P2,
        P3,
        P4,
        P5,
        P6);

    template <
        class R,
        class A1,
        class A2,
        class A3,
        class A4,
        class A5,
        class A6,
        bool IsLatent,
        class Dummy>
    struct StubHandler {
        static bool CallStub(
            Variable& arSelf,
            CallbackType apCallback,
            A1 a1,
            A2 a2,
            A3 a3,
            A4 a4,
            A5 a5,
            A6 a6,
            Internal::VirtualMachine* apVM,
            unsigned int auiStackID,
            Variable& arRetVal);
    };

protected:
    virtual bool MarshallAndDispatch(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        unsigned int auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const;

private:
    CallbackType pCallback;
};

// src: PC_PDB_2019 0x141443180
template <>
bool NativeFunction6<
    TESObjectREFR,
    void,
    const BSFixedString&,
    float,
    float,
    float,
    bool,
    bool>::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    unsigned int auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    const BSFixedString& arg0 = GetStringParam(arStackFrame, uiPage, 0);
    float arg1 = GetFloatParam(arStackFrame, uiPage, 1);
    float arg2 = GetFloatParam(arStackFrame, uiPage, 2);
    float arg3 = GetFloatParam(arStackFrame, uiPage, 3);
    bool arg4 = GetBoolParam(arStackFrame, uiPage, 4);
    bool arg5 = GetBoolParam(arStackFrame, uiPage, 5);
    return StubHandler<
        void,
        const BSFixedString&,
        float,
        float,
        float,
        bool,
        bool,
        false,
        DummyStruct>::CallStub(
        arSelf,
        pCallback,
        arg0,
        arg1,
        arg2,
        arg3,
        arg4,
        arg5,
        &arVM,
        auiStackID,
        arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_141443180
