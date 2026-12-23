// src/f4staging/f4blk_1413d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1413d6020
namespace f4m_1413d6020 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d6020(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413d6020

// @f4 0x1413d6080
namespace f4m_1413d6080 {
// FUN_1413d6080: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool DAT_1438cc980;
extern PoolState DAT_1438cce00;

void FUN_141b0f450(InstancePool* a_pool, PoolState* a_state);
void FUN_141b0f2e0(InstancePool* a_pool, void* a_block, int a_unk);

class CombatValueNode
{
public:
    virtual CombatValueNode* FUN_1413d6080(unsigned int a_flags);

    void FUN_14270dc70();
};

CombatValueNode* CombatValueNode::FUN_1413d6080(unsigned int a_flags)
{
    FUN_14270dc70();
    if (a_flags & 1) {
        if (DAT_1438cce00.state != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_1413d6080

// @f4 0x1413d60e0
namespace f4m_1413d60e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413d60e0(void* apArg1, int apArg2)
{
    FUN_14270dc70(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1413d60e0

// @f4 0x1413d6140
namespace f4m_1413d6140 {
// src: PC_PDB_2019 BSScript::Variable
struct Variable;

struct TypeFields_1413d6140 {
    uint32_t rawType;                     
    uint32_t unk04;                       
};

union TypeInfo_1413d6140 {
    uint64_t bits;                        
    TypeFields_1413d6140 fields;          
};

struct Variable_1413d6140 {
    TypeInfo_1413d6140 type;              
    uint64_t value;                       
};

extern uint32_t FUN_1404de1a0(const TypeInfo_1413d6140* info);
void FUN_1426f0960(Variable*);

typedef int (*StubProc_1413d6140)(void* vm, uint32_t stackId, void* unused, float arg);

// src: PC_PDB_2019 0x1413d6140
bool FUN_1413d6140(
    void* formal,
    StubProc_1413d6140 stub,
    float p1,
    void* vm,
    uint32_t stackId,
    Variable_1413d6140* retValue)
{
    int result = stub(vm, stackId, 0, p1);

    TypeInfo_1413d6140 info = {};
    info.fields.rawType = 3;
    Variable_1413d6140 local;
    local.type = info;
    (&local.value)[0] = 0;

    uint64_t packed;
    if (FUN_1404de1a0(&local.type) == 3)
        packed = (uint32_t)result;
    else
        packed = local.value;

    uint64_t oldType = retValue->type.bits;
    retValue->type.bits = local.type.bits;
    uint64_t oldValue = retValue->value;
    local.type.bits = oldType;
    local.value = oldValue;
    retValue->value = packed;
    FUN_1426f0960((Variable*)&local);

    return true;
}
}   // namespace f4m_1413d6140

// @f4 0x1413d6300
namespace f4m_1413d6300 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d6300(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d6300

// @f4 0x1413d6310
namespace f4m_1413d6310 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d6310(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d6310

// @f4 0x1413d6320
namespace f4m_1413d6320 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413d6320(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413d6320

// @f4 0x1413d6330
namespace f4m_1413d6330 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_1413d6140(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, int, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413d6140(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, int, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d6330

// @f4 0x1413d63d0
namespace f4m_1413d63d0 {
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } value;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    uint64_t selfType;
    uint64_t selfValue;
    uint32_t size;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    Callback callback;
};

}  // namespace BSScript

uint32_t FUN_142704000(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* FUN_142704060(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const BSScript::Variable* variable);

inline float UnpackFloat(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 4 ? variable->value.f : 0.0f;
}

bool FUN_1413d61d0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, float, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413d61d0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, float, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413d63d0

// @f4 0x1413d6470
namespace f4m_1413d6470 {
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

template <class Base, class R, class A1, class A2>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, Base*, A1, A2);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413d6470 (StaticFunctionTag float specialization; stub dispatch bound by address)
extern "C" bool FUN_1413d6260(Variable& arSelf, void* apStub, float a1, float a2,
                               Internal::VirtualMachine* apVM, uint32_t auiStackID,
                               Variable& arResultValue);

template <>
bool NativeFunction2<StaticFunctionTag, float, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    float arg1 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    return FUN_1413d6260(arSelf, pStub, arg1, arg2, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413d6470

// @f4 0x1413d6600
namespace f4m_1413d6600 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413d6600(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413d6600

// @f4 0x1413d6650
namespace f4m_1413d6650 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413d6650(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413d6650

// @f4 0x1413d6830
namespace f4m_1413d6830 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4(unsigned char);
};

extern unsigned char DAT_142da2f68[];
extern unsigned char DAT_1438cc980[];
extern unsigned char DAT_1438cce00[];
extern unsigned char DAT_1458d3308[];
extern "C" void FUN_141375930(__int64, __int64, __int64, __int64, int);
__int64 FUN_141b0e470(__int64);
void FUN_141b0f2e0(__int64, __int64, int);
void FUN_141b0f450(__int64, __int64);
__int64 FUN_141b13f70(__int64, int, int);
void FUN_141b41d70(__int64, __int64);
void FUN_141b41e60(__int64);
void FUN_1426ebfa0(__int64);
void FUN_1426ed160(__int64);
int FUN_1426ed210(__int64);
unsigned char FUN_1426f0960(__int64);

static inline void Help_1(__int64& v1069, __int64& v1060, __int64& v1023, __int64& v1005)
{
    v1069 = (__int64)((__int64)DAT_142da2f68);
    *(__int64*)((char*)(v1060)) = (__int64)(v1069);
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1023);
    *(__int64*)((char*)(v1060) + 16) = (__int64)(v1005);
}

unsigned char FUN_1413d6830(__int64 a0, int a1, __int64 a2, __int64 a3, __int64 a4)
{
    __int64 v1009;
    struct { __int64 q[4]; } lframe;
    __int64 v1005;
    unsigned int v1006;
    __int64 v1007;
    __int64 v1008;
    
    __declspec(align(16)) int v_lh0;
    __int64 v1023;
    __int64 v1024;
    __int64 v1025;
    __int64 v1039;
    __int64 v1044;
    unsigned int v1053;
    unsigned int v1054;
    __int64 v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1084;
    __int64 v1085;
    __int64 v1086;
    __int64 v1087;
    __int64 v1101;
    __int64 v1102;
    unsigned int v1107;
    __int64 v1116;
    __int64 v1130;
    __int64 v1131;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1147;
    __int64 v1161;
    __int64 v1162;
    __int64 v1163;
    unsigned char v1164;
    __int64 v1178;
    __int64 v1192;
    unsigned char v1197;
    unsigned char v1209;
    v1005 = (__int64)((__int64)(a0));
    v1006 = (unsigned int)((unsigned int)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (__int64)((__int64)(a3));
    v1009 = (__int64)((__int64)(a2));
    v_lh0 = (int)((int)0);
    FUN_141b41d70((__int64)(v1007), (__int64)(v1008));
    v1023 = (__int64)((__int64)(a4));
    if ((int)(*(int*)DAT_1438cce00) != (int)2) {
        v1024 = (__int64)((__int64)DAT_1438cce00);
        v1025 = (__int64)((__int64)DAT_1438cc980);
        FUN_141b0f450((__int64)(v1025), (__int64)(v1024));
    }
    v1039 = (__int64)((__int64)DAT_1438cc980);
    v1044 = (__int64)FUN_141b0e470((__int64)(v1039));
    v1053 = (unsigned int)((int)32);
    v1054 = (unsigned int)(v1053 + (unsigned int)(-24));
    v1055 = (__int64)(v1044);
    v1060 = (__int64)FUN_141b13f70((__int64)(v1055), (int)((int)(v1053)), (int)((int)(v1054)));
    if (v1060 != (__int64)0) {
        Help_1(v1069, v1060, v1023, v1005);
    }
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1060);
    a4 = (__int64)(v1009);
    if (v1009 != (__int64)0) {
        v1070 = (__int64)(v1009);
        FUN_1426ed160((__int64)(v1070));
    }
    v1084 = (__int64)((__int64)(*(__int64*)DAT_1458d3308));
    v1085 = (__int64)((__int64)&lframe);
    v1086 = (__int64)((__int64)&v_lh0);
    v1087 = (__int64)((__int64)&a4);
    FUN_141375930((__int64)(v1084), (__int64)(v1087), (__int64)(v1086), (__int64)(v1085), (int)((int)(v1006)));
    v1101 = (__int64)((__int64)(a4));
    if (v1101 != (__int64)0) {
        v1102 = (__int64)(v1101);
        v1107 = (int)FUN_1426ed210((__int64)(v1102));
        if (v1107 == (unsigned int)0) {
            v1116 = (__int64)(v1101);
            FUN_1426ebfa0((__int64)(v1116));
            if ((int)(*(int*)DAT_1438cce00) != (int)2) {
                v1130 = (__int64)((__int64)DAT_1438cce00);
                v1131 = (__int64)((__int64)DAT_1438cc980);
                FUN_141b0f450((__int64)(v1131), (__int64)(v1130));
            }
            v1145 = (__int64)((__int64)DAT_1438cc980);
            v1146 = (unsigned int)((unsigned int)0);
            v1147 = (__int64)(v1101);
            FUN_141b0f2e0((__int64)(v1145), (__int64)(v1147), (int)((int)(v1146)));
        }
    }
    v1161 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
    if (v1161 != (__int64)0) {
        v1162 = (__int64)(*(__int64*)((char*)(v1161)));
        v1163 = (__int64)((__int64)&lframe);
        v1164 = (unsigned char)(v1161 != v1163);
        ((vc0*)(v1161))->s4((unsigned char)(v1164));
    }
    v1178 = (__int64)((__int64)&v_lh0);
    FUN_141b41e60((__int64)(v1178));
    v1192 = (__int64)(v1023);
    v1197 = (unsigned char)FUN_1426f0960((__int64)(v1192));
    v1209 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1209);
}
}   // namespace f4m_1413d6830

// @f4 0x1413d69b0
namespace f4m_1413d69b0 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_1413d69b0(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413d69b0

// @f4 0x1413d6bf0
namespace f4m_1413d6bf0 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void FUN_1413dde40(void* first, void* second, void* third);

bool FUN_1413d6bf0(Holder* holder, void* value)
{
    FUN_1413dde40(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1413d6bf0

// @f4 0x1413d6c30
namespace f4m_1413d6c30 {
struct BSFixedString {
    const char* data;
};

struct Object {
    void* first;
    void* second;
};

struct Frame {
    char message[0x400];
    const char* volatile data;
    volatile uint32_t len;
    uint32_t reserved;
    char name[0x400];
};

void FUN_1426ec040(void* a, void* buf, int size, int flag);
const char* FUN_141b41fe0(void* a);
void FUN_140550b00(void* out, const char* fmt, const char* name, void* extra);
BSFixedString* FUN_141b41e70(BSFixedString* self, const char* str);

extern const char DAT_142d93050[];
extern const char DAT_142c4bb83[];

void FUN_1413d6c30(Object* obj, BSFixedString* out)
{
    Frame f;
    FUN_1426ec040(obj->first, f.name, 0x400, 0);
    f.data = 0;
    f.len = 0;
    const char* fn = FUN_141b41fe0(obj->second);
    FUN_140550b00(f.message, DAT_142d93050, fn, f.name);
    const char* value = f.data;
    FUN_141b41e70(out, value ? value : DAT_142c4bb83);
}
}   // namespace f4m_1413d6c30

// @f4 0x1413d6cd0
namespace f4m_1413d6cd0 {
extern void* DAT_1459da230;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1426ed160(void* object);
int FUN_1426ed210(void* object);
void FUN_1426ebfa0(void* object);
void FUN_14146de50(void* handler, unsigned int timerID, void** object);
void FUN_141b0f450(char* manager, int* state);
void FUN_141b0f2e0(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void FUN_1413d6cd0(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        FUN_1426ed160(object);
    }
    FUN_14146de50(DAT_1459da230, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (FUN_1426ed210(heldObject) == 0) {
            FUN_1426ebfa0(heldObject);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, heldObject, false);
        }
    }
}
}   // namespace f4m_1413d6cd0

// @f4 0x1413d6d60
namespace f4m_1413d6d60 {
extern void* DAT_1459da230;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1426ed160(void* object);
int FUN_1426ed210(void* object);
void FUN_1426ebfa0(void* object);
void FUN_14146e290(void* handler, unsigned int timerID, void** object);
void FUN_141b0f450(char* manager, int* state);
void FUN_141b0f2e0(char* manager, void* memory, bool release);

// Papyrus native body: cancels a timer through the timer handler and drops the object references it took.
void FUN_1413d6d60(void* virtualMachine, unsigned int stackId, void* self, int timerID)
{
    void* object = self;
    if (object != nullptr) {
        FUN_1426ed160(object);
    }
    FUN_14146e290(DAT_1459da230, timerID, &object);
    void* heldObject = object;
    if (heldObject != nullptr) {
        if (FUN_1426ed210(heldObject) == 0) {
            FUN_1426ebfa0(heldObject);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, heldObject, false);
        }
    }
}
}   // namespace f4m_1413d6d60

// @f4 0x1413d6f80
namespace f4m_1413d6f80 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, uint32_t* initState) throw();

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager() throw()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

// A pooled, shared string.  src: modding community
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    void* data;
};

class ScriptObject;
void FUN_1426ed160(ScriptObject* object) throw();
uint32_t FUN_1426ed210(ScriptObject* object) throw();
void FUN_1426ebfa0(ScriptObject* object) throw();

// A script object that is counted and freed through the engine's heap.
class ScriptObject {
public:
    ~ScriptObject() throw() { FUN_1426ebfa0(this); }

    void IncRef() throw() { FUN_1426ed160(this); }
    uint32_t DecRef() throw() { return FUN_1426ed210(this); }

    void operator delete(void* memory) throw() { GetMemoryManager()->Deallocate(memory, false); }
};

// Holds one reference to a script object.
struct ScriptObjectPointer {
    ScriptObjectPointer(ScriptObject* object) throw() : object(object)
    {
        if (this->object) {
            this->object->IncRef();
        }
    }
    ~ScriptObjectPointer() throw()
    {
        ScriptObject* current = object;
        if (current && current->DecRef() == 0) {
            delete current;
        }
    }

    ScriptObject* object;
};

struct ScriptHandler;
struct VirtualMachine;
void FUN_141375c80(ScriptHandler* handler, ScriptObjectPointer* object, const BSFixedString* name, uint32_t stackId) throw();

extern ScriptHandler* DAT_1458d3308;

// Hands the object and the name to the script handler for the given stack; always succeeds.
bool FUN_1413d6f80(VirtualMachine* machine, uint32_t stackId, ScriptObject* object, const BSFixedString& name)
{
    BSFixedString nameCopy(name);
    ScriptObjectPointer pointer(object);
    FUN_141375c80(DAT_1458d3308, &pointer, &nameCopy, stackId);
    return true;
}
}   // namespace f4m_1413d6f80
