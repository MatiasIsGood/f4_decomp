// src/f4staging/f4blk_1413c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>

// @f4 0x1413ce130
namespace f4m_1413ce130 {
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
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce130
template <>
bool NativeFunction5<StaticFunctionTag, TESObjectREFR*, TESForm*, float, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESForm* arg1 = TypeTraits<TESForm* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    float arg5 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<TESObjectREFR*, TESForm*, float, float, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413ce130

// @f4 0x1413ce300
namespace f4m_1413ce300 {
class TESObjectREFR;

namespace BSScript
{
class Variable;
class IVirtualMachine;
struct StaticFunctionTag;
namespace Internal { class VirtualMachine; }
}

// The stub handler's CallStub (NativeFunction5<...>::StubHandler<...>::CallStub).
bool FUN_1413cb940(BSScript::Variable& arSelf, void (*apStub)(BSScript::IVirtualMachine*, unsigned int, BSScript::StaticFunctionTag*, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*),
    TESObjectREFR* aArg1, unsigned int aArg2, TESObjectREFR* aArg3, TESObjectREFR* aArg4, TESObjectREFR* aArg5, BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript::Variable& arRetVal);

namespace BSScript
{

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
} // namespace Internal

class StackFrame;

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    TypeInfo varType;
    union
    {
        int i;
        float f;
        bool b;
        unsigned __int64 u;
    } value;
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<TESObjectREFR*>
{
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static TESObjectREFR* GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM)
    {
        if (auiIndex < akFrame.uiSize) {
            Variable& v = akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint);
            return ExtractFromVariable(v, arVM);
        }
        return 0;
    }
};

template <> struct TypeTraits<unsigned int>
{
    static unsigned int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
        {
            int i = arVar.value.i;
            return i < 0 ? 0 : i;
        }
        return 0;
    }
    static unsigned int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction5)
template <class Self, class R, class A1, class A2, class A3, class A4, class A5> class NativeFunction5
{
public:
    struct DummyStruct
    {
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4, A5);
};

// src: PC_PDB_2019 0x1413ce300
template <>
bool NativeFunction5<StaticFunctionTag, void, TESObjectREFR*, unsigned int, TESObjectREFR*, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    Stack* pStack = arStackFrame.pParent;
    unsigned int uiPage = pStack->GetPageForFrame(&arStackFrame);
    TESObjectREFR* p1 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    unsigned int p2 = TypeTraits<unsigned int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    TESObjectREFR* p3 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    TESObjectREFR* p4 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    TESObjectREFR* p5 = TypeTraits<TESObjectREFR*>::GetFromStackFrame(arStackFrame, 4, uiPage, arVM);
    return FUN_1413cb940(arSelf, pStub, p1, p2, p3, p4, p5, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_1413ce300

// @f4 0x1413ce490
namespace f4m_1413ce490 {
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
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3, A4, A5);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, class P4, class P5, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, P4 a4, P5 a5, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413ce490
template <>
bool NativeFunction5<StaticFunctionTag, void, bool, bool, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    float arg4 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    bool arg5 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 4, page, arVM);
    return StubHandler<void, bool, bool, float, float, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, arg5, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413ce490

// @f4 0x1413ce660
namespace f4m_1413ce660 {
struct BSFixedString_1413ce660 { const char* data; };

struct Variable_1413ce660 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413ce660 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1413ce660 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413ce660& self,
        void* vm,
        uint32_t stackId,
        Variable_1413ce660& outResult,
        const StackFrame_1413ce660& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_1413ce660* frame);
Variable_1413ce660* __fastcall FUN_142704060(void* parent, const StackFrame_1413ce660* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_1413ce660* __fastcall FUN_1426ef030(const Variable_1413ce660* var);
void __fastcall FUN_141b41d40(BSFixedString_1413ce660* dst, const char* src);
int __fastcall FUN_142936bcc(void (*fn)());
uint32_t __fastcall FUN_1404de1a0(const Variable_1413ce660* var);
bool __fastcall FUN_1413cbdd0(Variable_1413ce660* self, void* callback, const BSFixedString_1413ce660* a0, bool a1, bool a2, bool a3, bool a4, bool a5, void* vm, uint32_t stackId, Variable_1413ce660* outResult);
extern BSFixedString_1413ce660 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
}

static inline bool UnpackBool_1413ce660(const Variable_1413ce660* var) {
    if (FUN_1404de1a0(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413ce660
bool NativeFunction_1413ce660::MarshallAndDispatch(
    Variable_1413ce660& self,
    void* vm,
    uint32_t stackId,
    Variable_1413ce660& outResult,
    const StackFrame_1413ce660& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    const BSFixedString_1413ce660* a0;
    if (0 < frame.GetSize()) {
        a0 = FUN_1426ef030(FUN_142704060(frame.GetParent(), &frame, 0, baseIdx));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
        }
        a0 = &DAT_1458d4170;
    }

    bool a1;
    if (1 < frame.GetSize()) {
        a1 = UnpackBool_1413ce660(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx));
    } else {
        a1 = false;
    }

    bool a2;
    if (2 < frame.GetSize()) {
        a2 = UnpackBool_1413ce660(FUN_142704060(frame.GetParent(), &frame, 2, baseIdx));
    } else {
        a2 = false;
    }

    bool a3;
    if (3 < frame.GetSize()) {
        a3 = UnpackBool_1413ce660(FUN_142704060(frame.GetParent(), &frame, 3, baseIdx));
    } else {
        a3 = false;
    }

    bool a4;
    if (4 < frame.GetSize()) {
        a4 = UnpackBool_1413ce660(FUN_142704060(frame.GetParent(), &frame, 4, baseIdx));
    } else {
        a4 = false;
    }

    bool a5;
    if (5 < frame.GetSize()) {
        a5 = UnpackBool_1413ce660(FUN_142704060(frame.GetParent(), &frame, 5, baseIdx));
    } else {
        a5 = false;
    }

    return FUN_1413cbdd0(&self, this->callback, a0, a1, a2, a3, a4, a5, vm, stackId, &outResult);
}
}   // namespace f4m_1413ce660

// @f4 0x1413ce880
namespace f4m_1413ce880 {
extern char* DAT_145aa4278;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_1413ce880()
{
    char* v1 = DAT_145aa4278;
    *reinterpret_cast<uint8_t*>((v1 + 0x25)) = 0x1;
}
}   // namespace f4m_1413ce880

// @f4 0x1413ce890
namespace f4m_1413ce890 {
class Counted_1413ce890
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;      // 0x08
};

struct Variant_1413ce890
{
    explicit Variant_1413ce890(uint32_t t) : raw(0) { type = t; }
    Variant_1413ce890(const Variant_1413ce890& o) : raw(o.raw) {}
    union
    {
        uint64_t raw;
        uint32_t type;
    };
};

class Source_1413ce890
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual bool Get(uint32_t id, Counted_1413ce890** out);
};

Variant_1413ce890 FUN_1426fcb40(Counted_1413ce890** holder, uint32_t flag);

Variant_1413ce890 FUN_1413ce890(Source_1413ce890* source)
{
    Counted_1413ce890* held = 0;
    bool ok = source->Get(0x62, &held);
    Variant_1413ce890 result = ok ? FUN_1426fcb40(&held, 0) : Variant_1413ce890(1);
    Counted_1413ce890* p = held;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace f4m_1413ce890

// @f4 0x1413ceb50
namespace f4m_1413ceb50 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413ceb50_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413ceb50_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413ceb50(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x62, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413ceb50

// @f4 0x1413cebb0
namespace f4m_1413cebb0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413cebb0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cebb0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cebb0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x63, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cebb0

// @f4 0x1413cec10
namespace f4m_1413cec10 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413cec10_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cec10_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cec10(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x5e, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cec10

// @f4 0x1413cec70
namespace f4m_1413cec70 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413cec70_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413cec70_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413cec70(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x84, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413cec70

// @f4 0x1413cece0
namespace f4m_1413cece0 {
extern void* DAT_1458d0898;

void FUN_142042160(void*, void*);
void* FUN_14204bdf0();

void FUN_1413cece0()
{
    void* value = DAT_1458d0898;
    FUN_142042160(value, FUN_14204bdf0());
}
}   // namespace f4m_1413cece0

// @f4 0x1413ced10
namespace f4m_1413ced10 {
// src: STRING "Ingredient" (the script object type name it passes); reasoned name. It forwards the type id 0x21 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413ced10(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x21, "Ingredient");
}
}   // namespace f4m_1413ced10

// @f4 0x1413ced30
namespace f4m_1413ced30 {
class IngredientItem;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142d9f3a8, DAT_142d9f468, DAT_142d9f538, DAT_142d9f608;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

extern bool FUN_1413cf020(PapyrusVM*, unsigned, IngredientItem*);
extern void FUN_1413cf040(PapyrusVM*, unsigned, IngredientItem*, unsigned);
extern unsigned FUN_1413cf060(PapyrusVM*, unsigned, IngredientItem*);
extern void FUN_1413cf070(PapyrusVM*, unsigned, IngredientItem*);

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<unsigned> { enum { id = 3 }; };
template <> struct ScriptType<bool> { enum { id = 5 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
template <class Base, class Result, class Arg>
class NativeFunction1 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*, Arg);
    Callback callback;
public:
    NativeFunction1(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 1) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        parameters.entries[0].type = ParameterType(ScriptType<Arg>::id);
        context.restore();
    }
};
}

void FUN_1413ced30(PapyrusVM** machine)
{
    using namespace BSScript;
    MemoryContext registration(NativeRegistration);
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, bool>("IsHostile", "Ingredient", FUN_1413cf020, DAT_142d9f3a8));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction1<IngredientItem, void, unsigned>("LearnEffect", "Ingredient", FUN_1413cf040, DAT_142d9f468));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, unsigned>("LearnNextEffect", "Ingredient", FUN_1413cf060, DAT_142d9f538));
    (*machine)->methods->bindNativeMethod(*machine,
        new NativeFunction0<IngredientItem, void>("LearnAllEffects", "Ingredient", FUN_1413cf070, DAT_142d9f608));
    registration.restore();
}
}   // namespace f4m_1413ced30
