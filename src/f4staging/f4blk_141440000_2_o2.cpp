// src/f4staging/f4blk_141440000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141442130
namespace f4m_141442130 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442130
template <>
bool NativeFunction4<TESObjectREFR, bool, float, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    return StubHandler<bool, float, float, float, float, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_141442130

// @f4 0x1414422d0
namespace f4m_1414422d0 {
struct Variable_1414422d0 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1414422d0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1414422d0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1414422d0& self,
        void* vm,
        uint32_t stackId,
        Variable_1414422d0& outResult,
        const StackFrame_1414422d0& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_1414422d0* frame);
Variable_1414422d0* __fastcall FUN_142704060(void* parent, const StackFrame_1414422d0* frame, uint32_t idx, uint32_t baseIdx);
void* __fastcall FUN_14139fc50(const Variable_1414422d0* var, void* vm);
void* __fastcall FUN_14139fdd0(const Variable_1414422d0* var, void* vm);
uint32_t __fastcall FUN_1404de1a0(const Variable_1414422d0* var);
bool __fastcall FUN_1414393b0(Variable_1414422d0* self, void* callback, void* a0, uint32_t a1, bool a2, void* a3, void* vm, uint32_t stackId, Variable_1414422d0* outResult);
}

static inline uint32_t UnpackUInt_1414422d0(const Variable_1414422d0* var) {
    if (FUN_1404de1a0(var) == 3) {
        int32_t v = var->intVal;
        return v < 0 ? 0u : static_cast<uint32_t>(v);
    }
    return 0;
}

static inline bool UnpackBool_1414422d0(const Variable_1414422d0* var) {
    if (FUN_1404de1a0(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals 4 script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1414422d0
bool NativeFunction_1414422d0::MarshallAndDispatch(
    Variable_1414422d0& self,
    void* vm,
    uint32_t stackId,
    Variable_1414422d0& outResult,
    const StackFrame_1414422d0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    void* a0;
    if (0 < frame.GetSize()) {
        a0 = FUN_14139fc50(FUN_142704060(frame.GetParent(), &frame, 0, baseIdx), vm);
    } else {
        a0 = 0;
    }

    uint32_t a1;
    if (1 < frame.GetSize()) {
        a1 = UnpackUInt_1414422d0(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx));
    } else {
        a1 = 0;
    }

    bool a2;
    if (2 < frame.GetSize()) {
        a2 = UnpackBool_1414422d0(FUN_142704060(frame.GetParent(), &frame, 2, baseIdx));
    } else {
        a2 = false;
    }

    void* a3;
    if (3 < frame.GetSize()) {
        a3 = FUN_14139fdd0(FUN_142704060(frame.GetParent(), &frame, 3, baseIdx), vm);
    } else {
        a3 = 0;
    }

    return FUN_1414393b0(&self, this->callback, a0, a1, a2, a3, vm, stackId, &outResult);
}
}   // namespace f4m_1414422d0

// @f4 0x141442430
namespace f4m_141442430 {
class TESObjectREFR;
class TESForm;
namespace GameScript {
class FormOrInventoryObj {
public:
    FormOrInventoryObj() {}
    explicit FormOrInventoryObj(uint64_t auiHandle);

    TESForm* pFormOrContainer;
    unsigned short usUniqueID;
};
}

class TESForm;
class TESObjectREFR;
namespace BSStringPool { class Entry; }
class BSFixedString { BSStringPool::Entry* pData; };
template<class T, class U> struct BSTTuple;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { T* pPtr; };

namespace BSScript {
class IComplexType;
class ObjectTypeInfo;
class TypeInfo {
public:
    enum RawType { Integer = 3, Boolean = 5 };
    RawType GetRawType() const;
private:
    union { RawType rawType; IComplexType* complexType; };
};
class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;
};

class IFunction {
public:
    virtual ~IFunction();
private:
    unsigned int uiRefCount;
};

class StackFrame;
class Stack {
public:
    unsigned int GetPageForFrame(const StackFrame*) const;
    Variable& GetStackFrameVariable(const StackFrame*, unsigned int, unsigned int);
};
class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    BSTSmartPointer<IFunction> pOwningFunction;
    BSTSmartPointer<ObjectTypeInfo> pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
};

class IVirtualMachine {};
namespace Internal {
class VirtualMachine : public IVirtualMachine {};
class VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};
}
namespace NF_util {
// Member names inferred from construction and the function metadata accessors.
class NativeFunctionBase : public IFunction {
    BSFixedString functionName;
    BSFixedString objectName;
    BSFixedString stateName;
    TypeInfo returnType;
    Internal::VDescTable variables;
    bool isStatic;
    bool uiUnknown41; // meaning unknown
    bool uiUnknown42; // meaning unknown
    unsigned int userFlags;
    BSFixedString docString;
};
}

template<class T> class TypeTraits {
public:
    static T ExtractFromVariable(const Variable&, IVirtualMachine&);
    static T GetFromStackFrame(const StackFrame& frame, unsigned int index, unsigned int page, IVirtualMachine& vm)
    {
        return index < frame.uiSize
            ? ExtractFromVariable(frame.rkParent.GetStackFrameVariable(&frame, index, page), vm) : T();
    }
};

template<> inline int TypeTraits<int>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
{
    int iResult;
    if (arVar.VarType.GetRawType() == TypeInfo::Integer)
        iResult = static_cast<int>(arVar.uiValue);
    else
        iResult = 0;
    return iResult;
}
template<> inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
{
    bool bResult;
    if (arVar.VarType.GetRawType() == TypeInfo::Boolean)
        bResult = arVar.uiValue != 0;
    else
        bResult = false;
    return bResult;
}
template<> class TypeTraits<GameScript::FormOrInventoryObj> {
public:
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame&, unsigned int, unsigned int,
                                                            IVirtualMachine&);
};

template<class Self, class R, class A, class B, class C, class D>
class NativeFunction4 : public NF_util::NativeFunctionBase {
protected:
    virtual bool MarshallAndDispatch(Variable&, Internal::VirtualMachine&, unsigned int,
                                     Variable&, const StackFrame&) const;
private:
    typedef R (*Callback)(IVirtualMachine*, unsigned int, Self*, A, B, C, D);
    Callback callback; // Name inferred from its use by CallStub.
    struct DummyStruct;
    template<class Result, class A1, class A2, class A3, class A4, int Kind, class Tag>
    struct StubHandler {
        static bool CallStub(Variable&, Callback, A1, A2, A3, A4,
                             Internal::VirtualMachine*, unsigned int, Variable&);
    };
};

// src: PC_PDB_2019 0x141442430
template<> bool NativeFunction4<TESObjectREFR, bool, GameScript::FormOrInventoryObj, int, bool,
                                TESObjectREFR*>::MarshallAndDispatch(
    Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const unsigned int page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    GameScript::FormOrInventoryObj p1;
    {
        GameScript::FormOrInventoryObj kTmp = TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(arStackFrame, 0, page, arVM);
        p1 = kTmp;
    }
    int p2 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 1, page, arVM);
    bool p3 = TypeTraits<bool>::GetFromStackFrame(arStackFrame, 2, page, arVM);
    TESObjectREFR* p4 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 3, page, arVM);

    typedef StubHandler<bool, GameScript::FormOrInventoryObj, int, bool, TESObjectREFR*,
                        0, DummyStruct> Handler;
    return Handler::CallStub(arSelf, callback, p1, p2, p3, p4, &arVM, auiStackID, arRetVal);
}
}
}   // namespace f4m_141442430

// @f4 0x141442590
namespace f4m_141442590 {
class TESForm;
class TESObjectREFR;

namespace GameScript {
    class RefrOrInventoryObj;
} // namespace GameScript

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
int32_t FUN_1404de1a0(const BSScript::Variable* var);
TESForm* FUN_14139fc50(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141434030(BSScript::Variable& baseValue, void* callback, TESForm* arg1, unsigned int arg2, bool arg3, bool arg4, bool arg5, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 {
public:
    virtual ~NativeFunction5() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction5<GameScript::RefrOrInventoryObj, TESObjectREFR*, TESForm*, unsigned int, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 1, page)) : 0u;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    bool arg4 = 3 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 3, page)) : false;
    bool arg5 = 4 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 4, page)) : false;
    return FUN_141434030(baseValue, callback, arg1, arg2, arg3, arg4, arg5, vm, stackID, result);
}
}   // namespace f4m_141442590

// @f4 0x141442730
namespace f4m_141442730 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    FormOrInventoryObj();

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

class Variable;

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& a_rhs) {
        TypeInfo tmpType = varType;
        varType = a_rhs.varType;
        a_rhs.varType = tmpType;
        uint64_t tmpVal = value.raw;
        value.raw = a_rhs.value.raw;
        a_rhs.value.raw = tmpVal;
        return *this;
    }

    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;

private:
    void Cleanup();
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<GameScript::RefrOrInventoryObj> {
    static GameScript::RefrOrInventoryObj ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static GameScript::RefrOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        return (auiArg < arFrame.uiSize)
            ? ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM)
            : GameScript::RefrOrInventoryObj();
    }
};

}  // namespace BSScript

extern "C" BSScript::Variable* FUN_1413c6270(BSScript::Variable* apOut, Actor* akValue, BSScript::IVirtualMachine& arVM);

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
        static __forceinline bool Dispatch(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue) {
            return CallStub(arSelf, apStub, a1, a2, a3, a4, a5, &arVM, auiStackID, arResultValue);
        }
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442730
template <>
bool NativeFunction5<GameScript::RefrOrInventoryObj, bool, GameScript::RefrOrInventoryObj, float, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    GameScript::RefrOrInventoryObj arg1 = TypeTraits<GameScript::RefrOrInventoryObj >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<bool, GameScript::RefrOrInventoryObj, float, float, float, bool, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_141442730

// @f4 0x141442940
namespace f4m_141442940 {
class Actor;
class BGSEncounterZone;
class BGSKeyword;
class BGSLocation;
class BGSSoundOutput;
class TESForm;
class TESNPC;
class TESObjectCELL;
class TESObjectREFR;

namespace GameScript {

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

}  // namespace GameScript

namespace BSScript {

struct StaticFunctionTag {};

template <class T>
class ArrayWrapper {
public:
    uint64_t data;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {};
}  // namespace Internal

class Stack;

class TypeInfo {
public:
    enum RawType : int32_t {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;
    uint64_t data;
};

class Variable {
public:
    TypeInfo varType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    Variable kSelf;
    uint32_t uiSize;
    bool bInstructionsValid;
};

class Stack {
public:
    uint32_t GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
};

class IFunction {
public:
    virtual ~IFunction();
    uint64_t unk08;
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arResultValue, const StackFrame& arStackFrame) const = 0;
public:
    void* sName;
    void* sObjName;
    void* sStateName;
    TypeInfo kRetType;
    void* pEntries;
    uint64_t descCounts;
    uint64_t flagsAndUser;
    void* sDocString;
};
}  // namespace NF_util

template <class T>
struct TypeTraits {
    static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static T GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM) {
        if (auiArg < arFrame.uiSize) {
            return ExtractFromVariable(arFrame.rkParent.GetStackFrameVariable(&arFrame, auiArg, auiPage), arVM);
        }
        return T();
    }
};

template <>
inline float TypeTraits<float>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kFloat) {
        return arVar.value.f;
    }
    return 0.0f;
}

template <>
inline bool TypeTraits<bool>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kBool) {
        return arVar.value.raw != 0;
    }
    return false;
}

template <>
inline int32_t TypeTraits<int32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i;
    }
    return 0;
}

template <>
inline uint32_t TypeTraits<uint32_t>::ExtractFromVariable(const Variable& arVar, IVirtualMachine&) {
    if (arVar.varType.GetRawType() == TypeInfo::kInt) {
        return arVar.value.i < 0 ? 0U : static_cast<uint32_t>(arVar.value.i);
    }
    return 0U;
}

template <>
struct TypeTraits<GameScript::FormOrInventoryObj> {
    static GameScript::FormOrInventoryObj GetFromStackFrame(const StackFrame& arFrame, uint32_t auiArg, uint32_t auiPage, IVirtualMachine& arVM);
};

template <class Base, class R, class A1, class A2, class A3, class A4, class A5>
class NativeFunction5 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x141442940
template <>
bool NativeFunction5<TESObjectREFR, void, float, float, BGSSoundOutput*, bool, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    BGSSoundOutput* arg3 = TypeTraits<BGSSoundOutput* >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    bool arg4 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<void, float, float, BGSSoundOutput*, bool, bool, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_141442940

// @f4 0x141442cf0
namespace f4m_141442cf0 {
struct BSFixedString_141442cf0 { const char* data; };

struct Variable_141442cf0 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141442cf0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141442cf0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141442cf0& self,
        void* vm,
        uint32_t stackId,
        Variable_141442cf0& outResult,
        const StackFrame_141442cf0& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141442cf0* frame);
const Variable_141442cf0* FUN_142704060(void* parent, const StackFrame_141442cf0* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141442cf0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141442cf0* FUN_1426ef030(const Variable_141442cf0* var);
void FUN_141b41d40(BSFixedString_141442cf0* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void* FUN_14139fdd0(const Variable_141442cf0* var, void* vm);
bool FUN_1414380c0(Variable_141442cf0* self, void* callback, const BSFixedString_141442cf0* a0, const BSFixedString_141442cf0* a1, void* a2, const BSFixedString_141442cf0* a3, const BSFixedString_141442cf0* a4, void* vm, uint32_t stackId, Variable_141442cf0* outResult);
}

static inline const BSFixedString_141442cf0* UnpackString_141442cf0(const StackFrame_141442cf0& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        return FUN_1426ef030(FUN_142704060(frame.parent, &frame, idx, baseIdx));
    }
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
    }
    return &DAT_1458d4170;
}

static inline void* UnpackObj_FUN_14139fdd0_141442cf0(const StackFrame_141442cf0& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return FUN_14139fdd0(FUN_142704060(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141442cf0
bool NativeFunction_141442cf0::MarshallAndDispatch(
    Variable_141442cf0& self,
    void* vm,
    uint32_t stackId,
    Variable_141442cf0& outResult,
    const StackFrame_141442cf0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_141442cf0* a0 = UnpackString_141442cf0(frame, 0, baseIdx);
    const BSFixedString_141442cf0* a1 = UnpackString_141442cf0(frame, 1, baseIdx);
    void* a2 = UnpackObj_FUN_14139fdd0_141442cf0(frame, 2, baseIdx, vm);
    const BSFixedString_141442cf0* a3 = UnpackString_141442cf0(frame, 3, baseIdx);
    const BSFixedString_141442cf0* a4 = UnpackString_141442cf0(frame, 4, baseIdx);
    return FUN_1414380c0(&self, this->callback, a0, a1, a2, a3, a4, vm, stackId, &outResult);
}
}   // namespace f4m_141442cf0
