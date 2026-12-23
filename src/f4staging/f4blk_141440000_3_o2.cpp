// src/f4staging/f4blk_141440000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1414433b0
namespace f4m_1414433b0 {
struct BSFixedString_1414433b0 { const char* data; };

struct Variable_1414433b0 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1414433b0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1414433b0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1414433b0& self,
        void* vm,
        uint32_t stackId,
        Variable_1414433b0& outResult,
        const StackFrame_1414433b0& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_1414433b0* frame);
Variable_1414433b0* __fastcall FUN_142704060(void* parent, const StackFrame_1414433b0* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_1414433b0* __fastcall FUN_1426ef030(const Variable_1414433b0* var);
void __fastcall FUN_141b41d40(BSFixedString_1414433b0* dst, const char* src);
int __fastcall FUN_142936bcc(void (*fn)());
uint32_t __fastcall FUN_1404de1a0(const Variable_1414433b0* var);
void* __fastcall FUN_14139fc50(const Variable_1414433b0* var, void* vm);
bool __fastcall FUN_141433df0(Variable_1414433b0* self, void* callback, const BSFixedString_1414433b0* a0, void* a1, uint32_t a2, bool a3, bool a4, bool a5, bool a6, void* vm, uint32_t stackId, Variable_1414433b0* outResult);
extern BSFixedString_1414433b0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
}

static inline uint32_t UnpackUInt_1414433b0(const Variable_1414433b0* var) {
    if (FUN_1404de1a0(var) == 3) {
        int32_t v = var->intVal;
        return (v < 0) ? 0 : static_cast<uint32_t>(v);
    }
    return 0;
}

static inline bool UnpackBool_1414433b0(const Variable_1414433b0* var) {
    if (FUN_1404de1a0(var) == 5) {
        return var->raw != 0;
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1414433b0
bool NativeFunction_1414433b0::MarshallAndDispatch(
    Variable_1414433b0& self,
    void* vm,
    uint32_t stackId,
    Variable_1414433b0& outResult,
    const StackFrame_1414433b0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    const BSFixedString_1414433b0* a0;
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

    void* a1;
    if (1 < frame.GetSize()) {
        a1 = FUN_14139fc50(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx), vm);
    } else {
        a1 = 0;
    }

    uint32_t a2;
    if (2 < frame.GetSize()) {
        a2 = UnpackUInt_1414433b0(FUN_142704060(frame.GetParent(), &frame, 2, baseIdx));
    } else {
        a2 = 0;
    }

    bool a3;
    if (3 < frame.GetSize()) {
        a3 = UnpackBool_1414433b0(FUN_142704060(frame.GetParent(), &frame, 3, baseIdx));
    } else {
        a3 = false;
    }

    bool a4;
    if (4 < frame.GetSize()) {
        a4 = UnpackBool_1414433b0(FUN_142704060(frame.GetParent(), &frame, 4, baseIdx));
    } else {
        a4 = false;
    }

    bool a5;
    if (5 < frame.GetSize()) {
        a5 = UnpackBool_1414433b0(FUN_142704060(frame.GetParent(), &frame, 5, baseIdx));
    } else {
        a5 = false;
    }

    bool a6;
    if (6 < frame.GetSize()) {
        a6 = UnpackBool_1414433b0(FUN_142704060(frame.GetParent(), &frame, 6, baseIdx));
    } else {
        a6 = false;
    }

    return FUN_141433df0(&self, this->callback, a0, a1, a2, a3, a4, a5, a6, vm, stackId, &outResult);
}
}   // namespace f4m_1414433b0

// @f4 0x141443600
namespace f4m_141443600 {
class TESObjectREFR;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
    int integer;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned FUN_142704000(Stack *, const StackFrame *);
extern Variable *FUN_142704060(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned FUN_1404de1a0(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7>
struct NativeFunction8 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
}
typedef BSScript::NativeFunction8<TESObjectREFR, void, float, float, float, float,
                                  float, float, float, float> DispatchFunction;
extern bool FUN_141435950(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);
static inline float readFloat(const Variable *argument) {
  float value;
  if (FUN_1404de1a0(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(FUN_142704060(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = FUN_142704000(frame.parent, &frame);
  float first = unpack(frame, 0, page);
  float second = unpack(frame, 1, page);
  float third = unpack(frame, 2, page);
  float fourth = unpack(frame, 3, page);
  float fifth = unpack(frame, 4, page);
  float sixth = unpack(frame, 5, page);
  float seventh = unpack(frame, 6, page);
  float eighth = unpack(frame, 7, page);
  return FUN_141435950(base, callback, first, second, third, fourth, fifth, sixth,
                       seventh, eighth, vm, stackID, result);
}
}   // namespace f4m_141443600

// @f4 0x1414438c0
namespace f4m_1414438c0 {
// Builds on an earlier contributor's saved attempt (best_2, 2026-12-02); change: result-variable if/else in TypeTraits<float>/<bool>::ExtractFromVariable.

class TESObjectREFR;
class BGSImpactDataSet;

// src: PC_PDB_2019
class BSFixedString
{
public:
    explicit BSFixedString(const char* text) throw(); // Q14: Empty-string construction has no unwind cleanup.

private:
    const void* entry; // src: reasoned name, pooled string entry
};

// src: reasoned names, shared empty string and its initialization state
extern BSFixedString DAT_1458d4170;
extern unsigned int DAT_1458d4178;
extern void FUN_142b57d10();

namespace BSScript
{
    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;

    private:
        uint64_t type;
    };

    class Variable
    {
    public:
        const BSFixedString& AsStringReference() const;

        TypeInfo VarType;
        union
        {
            uint64_t uiValue;
            float floatValue; // src: reasoned name, floating-point payload
        };
    };

    class IFunction;
    class ObjectTypeInfo;
    class StackFrame;

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* frame) const;
        Variable& GetStackFrameVariable(const StackFrame* frame, unsigned int index,
                                        unsigned int page);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        IFunction* pOwningFunction;
        ObjectTypeInfo* pOwningObjectType;
        unsigned int uiIP;
        Variable kSelf;
        unsigned int uiSize;
        bool bInstructionsValid;
    };

    class IVirtualMachine {};

    namespace Internal
    {
        class VirtualMachine : public IVirtualMachine {};
    }

    template <class T>
    struct TypeTraits;

    template <>
    struct TypeTraits<BGSImpactDataSet*>
    {
        static BGSImpactDataSet* ExtractFromVariable(const Variable& variable, IVirtualMachine& vm);
    };

    template <>
    struct TypeTraits<const BSFixedString&>
    {
        static const BSFixedString& ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            return variable.AsStringReference();
        }
    };

    template <>
    struct TypeTraits<float>
    {
        static float ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            float fResult;
            if (variable.VarType.GetRawType() == TypeInfo::kFloat)
                fResult = variable.floatValue;
            else
                fResult = 0.0f;
            return fResult;
        }
    };

    template <>
    struct TypeTraits<bool>
    {
        static bool ExtractFromVariable(const Variable& variable, IVirtualMachine&)
        {
            bool bResult;
            if (variable.VarType.GetRawType() == TypeInfo::kBool)
                bResult = variable.uiValue != 0;
            else
                bResult = false;
            return bResult;
        }
    };

    // src: reasoned names, native function metadata and parameter descriptors
    struct NativeParameterTable
    {
        const void* entries;
        unsigned short parameterCount;
        unsigned short totalCount;
    };

    template <class Self, class Result, class Arg0, class Arg1, class Arg2, class Arg3,
              class Arg4, class Arg5, class Arg6, class Arg7>
    class NativeFunction8
    {
        typedef Result (*Callback)(IVirtualMachine*, unsigned int, Self*, Arg0, Arg1, Arg2,
                                   Arg3, Arg4, Arg5, Arg6, Arg7);

        struct DummyStruct {};

        template <class R, class A0, class A1, class A2, class A3, class A4, class A5,
                  class A6, class A7, int Latent, class Tag>
        struct StubHandler
        {
            static bool CallStub(Variable& self, Callback callback, A0 arg0, A1 arg1, A2 arg2,
                                 A3 arg3, A4 arg4, A5 arg5, A6 arg6, A7 arg7,
                                 Internal::VirtualMachine* vm, unsigned int stackID, Variable& result);
        };

    protected:
        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
                                         unsigned int auiStackID, Variable& arRetVal,
                                         const StackFrame& arStackFrame) const;

    private:
        unsigned int refCount;
        BSFixedString name;
        BSFixedString objectName;
        BSFixedString stateName;
        TypeInfo returnType;
        NativeParameterTable parameters;
        bool isStatic;
        bool isCallableFromTasklets;
        bool isLatent;
        unsigned int userFlags;
        BSFixedString documentation;
        Callback callback;
    };

    // src: PC_PDB_2019 0x1414438c0
    template <>
    bool NativeFunction8<TESObjectREFR, bool, BGSImpactDataSet*, const BSFixedString&, float,
                         float, float, float, bool, bool>::MarshallAndDispatch(
        Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
        Variable& arRetVal, const StackFrame& arStackFrame) const
    {
        unsigned int page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

        BGSImpactDataSet* impactData = arStackFrame.uiSize > 0
            ? TypeTraits<BGSImpactDataSet*>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, page), arVM)
            : 0;
        const BSFixedString* nodeName;
        if (arStackFrame.uiSize > 1)
        {
            nodeName = &TypeTraits<const BSFixedString&>::ExtractFromVariable(
                arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, page), arVM);
        }
        else
        {
            // Q14: Spell out the one-time construction of the shared empty string.
            unsigned int initializationState = DAT_1458d4178;
            BSFixedString* empty = &DAT_1458d4170;
            if ((initializationState & 1u) == 0)
            {
                DAT_1458d4178 = initializationState | 1u;
                new (empty) BSFixedString("");
                atexit(FUN_142b57d10);
            }
            nodeName = empty;
        }
        float pickDirectionX = arStackFrame.uiSize > 2
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 2, page), arVM)
            : 0.0f;
        float pickDirectionY = arStackFrame.uiSize > 3
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 3, page), arVM)
            : 0.0f;
        float pickDirectionZ = arStackFrame.uiSize > 4
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 4, page), arVM)
            : 0.0f;
        float pickLength = arStackFrame.uiSize > 5
            ? TypeTraits<float>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 5, page), arVM)
            : 0.0f;
        bool applyNodeRotation = arStackFrame.uiSize > 6
            ? TypeTraits<bool>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 6, page), arVM)
            : false;
        bool useNodeLocalRotation = arStackFrame.uiSize > 7
            ? TypeTraits<bool>::ExtractFromVariable(
                  arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 7, page), arVM)
            : false;

        return StubHandler<bool, BGSImpactDataSet*, const BSFixedString&, float, float, float,
                           float, bool, bool, 0, DummyStruct>::CallStub(
            arSelf, callback, impactData, *nodeName, pickDirectionX, pickDirectionY, pickDirectionZ,
            pickLength, applyNodeRotation, useNodeLocalRotation, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace f4m_1414438c0

// @f4 0x141443b70
namespace f4m_141443b70 {
class TESObjectREFR;
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
    float number;
  } value;
};
struct IVirtualMachine;
struct Stack;
struct StackFrame {
  Stack *parent;
  char invocationState[0x30];
  unsigned size;
};
} // namespace BSScript
using BSScript::IVirtualMachine;
using BSScript::Stack;
using BSScript::StackFrame;
using BSScript::Variable;
extern unsigned FUN_142704000(Stack *, const StackFrame *);
extern Variable *FUN_142704060(Stack *, const StackFrame *, unsigned, unsigned);
extern unsigned FUN_1404de1a0(const Variable *);
namespace BSScript {
template <class Base, class Result, class A0, class A1, class A2, class A3,
          class A4, class A5, class A6, class A7, class A8>
struct NativeFunction9 {
  typedef Result (*Callback)(IVirtualMachine *, unsigned, Base *, A0, A1, A2,
                             A3, A4, A5, A6, A7, A8);
  char functionState[0x50];
  Callback callback;
  bool MarshallAndDispatch(Variable &, IVirtualMachine &, unsigned, Variable &,
                           const StackFrame &) const;
};
} // namespace BSScript
typedef BSScript::NativeFunction9<TESObjectREFR, void, float, float, float,
                                  float, float, float, float, float, float>
    DispatchFunction;
extern bool FUN_141435ab0(Variable &, DispatchFunction::Callback, float, float,
                          float, float, float, float, float, float, float,
                          IVirtualMachine &, unsigned, Variable &);

static inline float readFloat(const Variable *argument) {
  float value;
  if (FUN_1404de1a0(argument) == 4)
    value = argument->value.number;
  else
    value = 0.0f;
  return value;
}
static inline float unpack(const StackFrame &frame, unsigned index,
                           unsigned page) {
  return index < frame.size
             ? readFloat(FUN_142704060(frame.parent, &frame, index, page))
             : 0.0f;
}
// src: RTTI, native dispatch slot 22 of the TESObjectREFR specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = FUN_142704000(frame.parent, &frame);
  float first = unpack(frame, 0, page);
  float second = unpack(frame, 1, page);
  float third = unpack(frame, 2, page);
  float fourth = unpack(frame, 3, page);
  float fifth = unpack(frame, 4, page);
  float sixth = unpack(frame, 5, page);
  float seventh = unpack(frame, 6, page);
  float eighth = unpack(frame, 7, page);
  float ninth = unpack(frame, 8, page);
  return FUN_141435ab0(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_141443b70

// @f4 0x141443e70
namespace f4m_141443e70 {
extern "C" {
    void FUN_141b10d10(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}





void FUN_141443e70(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);
    
    
    
    
    
    
    
    
    
    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    FUN_141b10d10(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace f4m_141443e70

// @f4 0x141443ea0
namespace f4m_141443ea0 {
struct GameScript_Anonymous_namespace_FadeStatus;  // GameScript::`anonymous_namespace'::FadeStatus

// BSTArray<GameScript::`anonymous_namespace'::FadeStatus, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_FadeStatusArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_Anonymous_namespace_FadeStatusArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(GameScript::`anonymous_namespace'::FadeStatus) */);
}
}   // namespace f4m_141443ea0

// @f4 0x141443f70
namespace f4m_141443f70 {
class BGSLocationRefType;

struct BSTSmartPointerIntrusiveRefCount {
};

// Counted pointer (no destructor here; released by hand).
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}

    void Release()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }

    T* pObject;
};

namespace BSScript {

class ObjectTypeInfo {
public:
    virtual void* DeleteThis(uint32_t flags);

    volatile long uiRefCount;   // 0x08
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& arTypeInfo);   // 0x48
};

class TypeInfo {
public:
    enum RawType {
        kObject = 1,
        kFirstArray = 11,
        kLastArray = 17,
        kFirstComplex = 18
    };

    TypeInfo(RawType type) { uData.raw = 0; uData.type = type; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& arType, bool abArray);

    bool IsSimpleArray() const { return uData.type >= kFirstArray && uData.type <= kLastArray; }
    bool IsComplex() const { return uData.type >= kFirstComplex; }

    // Turns the type into an array of itself.
    void SetArray()
    {
        if (!IsSimpleArray()) {
            if (IsComplex()) {
                if (!(uData.raw & 1))
                    uData.raw |= 1;
            } else {
                uData.type = IsSimpleArray() ? uData.type : uData.type + 10;
            }
        }
    }

    union {
        uint64_t raw;
        uint32_t type;
    } uData;
};

template <class T>
class ArrayWrapper {
public:
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}  // namespace BSScript

// src: PC_PDB_2019 0x141443f70
// The script type of an array of BGSLocationRefType objects.
template <>
BSScript::TypeInfo BSScript::ArrayWrapper<BGSLocationRefType*>::QTypeInfo(BSScript::IVirtualMachine& arVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    TypeInfo elementType = arVM.GetScriptObjectType(5, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
    spTypeInfo.Release();
    TypeInfo result = elementType;
    result.SetArray();
    return result;
}
}   // namespace f4m_141443f70
