// src/f4staging/f4blk_141440000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141441000
namespace f4m_141441000 {
// src: PC_PDB_2019 0x141441000
class Actor;
class TESNPC;
class BGSEncounterZone;
namespace GameScript { class RefrOrInventoryObj; }

namespace BSScript {

class IVirtualMachine;
namespace Internal { class VirtualMachine; }

class TypeInfo
{
public:
    enum RawType { kNone = 0, kObject = 1, kString = 2, kInt = 3 };
    RawType GetRawType() const;
    unsigned __int64 uiData;
};

class Variable
{
public:
    TypeInfo kType;  // +0x00
    int iValue;      // +0x08
    int pad0c;
};

class StackFrame;
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
public:
    Stack* pParent;          // +0x00
    char pad08[0x30];
    unsigned int uiArgCount; // +0x38
};

class NativeFunctionBase
{
public:
    virtual ~NativeFunctionBase();
    char pad08[0x48];
};

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NativeFunctionBase
{
public:
    struct DummyStruct {};
    typedef R (*Function)(IVirtualMachine*, unsigned int, Base*, A1, A2, A3);
    template <class R2, class B1, class B2, class B3, int I, class D>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, R2 (*apFunc)(IVirtualMachine*, unsigned int, Base*, B1, B2, B3), B1 aArg1, B2 aArg2, B3 aArg3,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetVal);
    };
protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
public:
    Function pFunction; // +0x50
};

}

// BSScript::TypeTraits<TESNPC*>::ExtractFromVariable / TypeTraits<BGSEncounterZone*>::ExtractFromVariable
TESNPC* FUN_1413f6e70(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);
BGSEncounterZone* FUN_1413a7eb0(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM);

template <class T> struct TypeTraits_141441000;
template <> struct TypeTraits_141441000<TESNPC*>
{
    static TESNPC* ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM) { return FUN_1413f6e70(arVar, arVM); }
};
template <> struct TypeTraits_141441000<BGSEncounterZone*>
{
    static BGSEncounterZone* ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine& arVM) { return FUN_1413a7eb0(arVar, arVM); }
};
template <> struct TypeTraits_141441000<unsigned int>
{
    static unsigned int ExtractFromVariable(const BSScript::Variable& arVar, BSScript::Internal::VirtualMachine&)
    {
        if (arVar.kType.GetRawType() != BSScript::TypeInfo::kInt)
            return 0;
        int iValue = arVar.iValue;
        return iValue < 0 ? 0 : iValue;
    }
};
template <class T> inline T ExtractArg_141441000(const BSScript::StackFrame& arFrame, unsigned int auiIndex, unsigned int auiPage, BSScript::Internal::VirtualMachine& arVM)
{
    if (arFrame.uiArgCount > auiIndex)
        return TypeTraits_141441000<T>::ExtractFromVariable(arFrame.pParent->GetStackFrameVariable(&arFrame, auiIndex, auiPage), arVM);
    return T();
}

namespace BSScript {

template <>
bool NativeFunction3<GameScript::RefrOrInventoryObj, Actor*, TESNPC*, unsigned int, BGSEncounterZone*>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    TESNPC* pArg1 = ExtractArg_141441000<TESNPC*>(arStackFrame, 0, uiPage, arVM);
    unsigned int uiArg2 = ExtractArg_141441000<unsigned int>(arStackFrame, 1, uiPage, arVM);
    BGSEncounterZone* pArg3 = ExtractArg_141441000<BGSEncounterZone*>(arStackFrame, 2, uiPage, arVM);
    return StubHandler<Actor*, TESNPC*, unsigned int, BGSEncounterZone*, 0, DummyStruct>::CallStub(arSelf, pFunction, pArg1, uiArg2, pArg3, &arVM, auiStackID, arRetVal);
}

}
}   // namespace f4m_141441000

// @f4 0x141441120
namespace f4m_141441120 {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct VMState {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t FUN_142704000(VMArgList* argList, VMState* state);
VMValue* FUN_142704060(VMArgList* argList, VMState* state, uint32_t index, uint32_t offset);
uint32_t FUN_1404de1a0(VMValue* value);
bool FUN_141438530(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(VMState* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = FUN_142704060(state->argList, state, index, offset);
        float result;
        if (FUN_1404de1a0(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool FUN_141441120(NativeBinding* binding, void* context, void* extra, uint32_t mode, void* argument, VMState* state)
{
    uint32_t offset = FUN_142704000(state->argList, state);
    float first = ReadFloatArgument(state, 0, offset);
    float second = ReadFloatArgument(state, 1, offset);
    float third = ReadFloatArgument(state, 2, offset);
    return FUN_141438530(context, binding->target, first, second, third, extra, mode, argument);
}
}   // namespace f4m_141441120

// @f4 0x141441270
namespace f4m_141441270 {
struct BSFixedString_141441270 { const char* data; };

struct Variable_141441270 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141441270 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141441270 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141441270& self,
        void* vm,
        uint32_t stackId,
        Variable_141441270& outResult,
        const StackFrame_141441270& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141441270* frame);
const Variable_141441270* FUN_142704060(void* parent, const StackFrame_141441270* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141441270 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141441270* FUN_1426ef030(const Variable_141441270* var);
void FUN_141b41d40(BSFixedString_141441270* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void* FUN_14139fdd0(const Variable_141441270* var, void* vm);
bool FUN_141439640(Variable_141441270* self, void* callback, void* a0, const BSFixedString_141441270* a1, const BSFixedString_141441270* a2, void* vm, uint32_t stackId, Variable_141441270* outResult);
}

static inline const BSFixedString_141441270* UnpackString_141441270(const StackFrame_141441270& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline void* UnpackObj_FUN_14139fdd0_141441270(const StackFrame_141441270& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return FUN_14139fdd0(FUN_142704060(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441270
bool NativeFunction_141441270::MarshallAndDispatch(
    Variable_141441270& self,
    void* vm,
    uint32_t stackId,
    Variable_141441270& outResult,
    const StackFrame_141441270& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_141441270(frame, 0, baseIdx, vm);
    const BSFixedString_141441270* a1 = UnpackString_141441270(frame, 1, baseIdx);
    const BSFixedString_141441270* a2 = UnpackString_141441270(frame, 2, baseIdx);
    return FUN_141439640(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace f4m_141441270

// @f4 0x1414413f0
namespace f4m_1414413f0 {
struct VMArgList;

// Value cell in the frame: the type tag, then the numeric payload at +0x08.
struct VMValue {
    uint64_t tag;
    float number;
};

// Argument frame: the argument list at +0x00 and the argument count at +0x38.
struct VMState {
    VMArgList* argList;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint32_t numArgs;
};

// Binding object whose pointer field at +0x50 is passed on to the implementation.
struct NativeBinding {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    void* target;
};

uint32_t FUN_142704000(VMArgList* argList, VMState* state);
VMValue* FUN_142704060(VMArgList* argList, VMState* state, uint32_t index, uint32_t offset);
uint32_t FUN_1404de1a0(VMValue* value);
bool FUN_141435840(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

// Reads one float argument; zero when the argument is missing or not a number.
static inline float ReadFloatArgument(VMState* state, uint32_t index, uint32_t offset)
{
    if (state->numArgs > index) {
        VMValue* cell = FUN_142704060(state->argList, state, index, offset);
        float result;
        if (FUN_1404de1a0(cell) == 4) {
            result = cell->number;
        } else {
            result = 0.0f;
        }
        return result;
    }
    return 0.0f;
}

// Forwards three optional float arguments from the frame to the bound implementation.
bool FUN_1414413f0(NativeBinding* binding, void* context, void* extra, uint32_t mode, void* argument, VMState* state)
{
    uint32_t offset = FUN_142704000(state->argList, state);
    float first = ReadFloatArgument(state, 0, offset);
    float second = ReadFloatArgument(state, 1, offset);
    float third = ReadFloatArgument(state, 2, offset);
    return FUN_141435840(context, binding->target, first, second, third, extra, mode, argument);
}
}   // namespace f4m_1414413f0

// @f4 0x141441540
namespace f4m_141441540 {
struct BSFixedString_141441540 { const char* data; };

struct Variable_141441540 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141441540 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_141441540 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141441540& self,
        void* vm,
        uint32_t stackId,
        Variable_141441540& outResult,
        const StackFrame_141441540& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_141441540* frame);
Variable_141441540* __fastcall FUN_142704060(void* parent, const StackFrame_141441540* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_141441540* __fastcall FUN_1426ef030(const Variable_141441540* var);
void __fastcall FUN_141b41d40(BSFixedString_141441540* dst, const char* src);
int __fastcall FUN_142936bcc(void (*fn)());
void* __fastcall FUN_14139fdd0(const Variable_141441540* var, void* vm);
bool __fastcall FUN_1414381c0(Variable_141441540* self, void* callback, const BSFixedString_141441540* a0, void* a1, const BSFixedString_141441540* a2, void* vm, uint32_t stackId, Variable_141441540* outResult);
extern BSFixedString_141441540 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441540
bool NativeFunction_141441540::MarshallAndDispatch(
    Variable_141441540& self,
    void* vm,
    uint32_t stackId,
    Variable_141441540& outResult,
    const StackFrame_141441540& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    const BSFixedString_141441540* a0;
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
        a1 = FUN_14139fdd0(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx), vm);
    } else {
        a1 = 0;
    }

    const BSFixedString_141441540* a2;
    if (2 < frame.GetSize()) {
        a2 = FUN_1426ef030(FUN_142704060(frame.GetParent(), &frame, 2, baseIdx));
    } else {
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(reinterpret_cast<void (*)()>(&DAT_142b57d10));
        }
        a2 = &DAT_1458d4170;
    }

    return FUN_1414381c0(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace f4m_141441540

// @f4 0x1414416c0
namespace f4m_1414416c0 {
struct Container_141440070;
struct Item_141440070;
struct Object_141440070;

extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern char DAT_142b57d10;

struct Object_1414416c0 {
    void* unk00;                     
};

extern Object_141440070 DAT_1458d4170;

struct Element_1414416c0 {
    uint64_t unk00;                  
    union {
        void* pointer;               
        float number;                
    } unk08;                         
};

struct Data_1414416c0 {
    void* unk00;                     
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    uint64_t unk20;                  
    uint64_t unk28;                  
    uint64_t unk30;                  
    uint32_t count;                  
};

struct Source_1414416c0 {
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
    void* unk50;                     
};
uint32_t FUN_142704000(void*, Container_141440070*);
Item_141440070* FUN_142704060(void*, Container_141440070*, uint32_t, uint32_t);
Object_141440070* FUN_1426ef030(Item_141440070*);
uint32_t FUN_1404de1a0(Item_141440070*);
void FUN_141b41d40(Object_141440070*, const char*);
void FUN_142936bcc(void* global);
void FUN_1414382a0(void* receiver, void* value, Object_1414416c0* name,
                   bool flag, float number, void* context, uint32_t mode, void* extra);

void FUN_1414416c0(Source_1414416c0* source, void* receiver, void* context,
                   uint32_t mode, void* extra, Data_1414416c0* data)
{
    int index = FUN_142704000(data->unk00, reinterpret_cast<Container_141440070*>(data));

    Object_1414416c0* name;
    if (data->count > 0) {
        name = reinterpret_cast<Object_1414416c0*>(FUN_1426ef030(reinterpret_cast<Item_141440070*>(reinterpret_cast<Element_1414416c0*>(FUN_142704060(data->unk00, reinterpret_cast<Container_141440070*>(data), 0, index)))));
    } else {
        name = reinterpret_cast<Object_1414416c0*>(&DAT_1458d4170);
        if ((DAT_1458d4178 & 1) == 0) {
            DAT_1458d4178 |= 1;
            FUN_141b41d40(reinterpret_cast<Object_141440070*>(name), reinterpret_cast<const char*>(DAT_142c4bb83));
            FUN_142936bcc(reinterpret_cast<uint8_t*>(&DAT_142b57d10));
        }
    }

    bool flag;
    if (data->count > 1) {
        Element_1414416c0* second = reinterpret_cast<Element_1414416c0*>(FUN_142704060(data->unk00, reinterpret_cast<Container_141440070*>(data), 1, index));
        if (FUN_1404de1a0(reinterpret_cast<Item_141440070*>(second)) == 5) {
            flag = second->unk08.pointer != 0;
        } else {
            flag = false;
        }
    } else {
        flag = false;
    }

    float number;
    if (data->count > 2) {
        Element_1414416c0* third = reinterpret_cast<Element_1414416c0*>(FUN_142704060(data->unk00, reinterpret_cast<Container_141440070*>(data), 2, index));
        number = FUN_1404de1a0(reinterpret_cast<Item_141440070*>(third)) == 4 ? third->unk08.number : 0.0f;
    } else {
        number = 0.0f;
    }

    FUN_1414382a0(receiver, source->unk50, name, flag, number, context, mode, extra);
}
}   // namespace f4m_1414416c0

// @f4 0x141441820
namespace f4m_141441820 {
struct BSFixedString_141441820 { const char* data; };

struct Variable_141441820 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_141441820 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_141441820 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_141441820& self,
        void* vm,
        uint32_t stackId,
        Variable_141441820& outResult,
        const StackFrame_141441820& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_141441820* frame);
const Variable_141441820* FUN_142704060(void* parent, const StackFrame_141441820* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_141441820 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_141441820* FUN_1426ef030(const Variable_141441820* var);
void FUN_141b41d40(BSFixedString_141441820* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void* FUN_14139fdd0(const Variable_141441820* var, void* vm);
bool FUN_1414397d0(Variable_141441820* self, void* callback, void* a0, const BSFixedString_141441820* a1, const BSFixedString_141441820* a2, void* vm, uint32_t stackId, Variable_141441820* outResult);
}

static inline const BSFixedString_141441820* UnpackString_141441820(const StackFrame_141441820& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline void* UnpackObj_FUN_14139fdd0_141441820(const StackFrame_141441820& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return FUN_14139fdd0(FUN_142704060(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x141441820
bool NativeFunction_141441820::MarshallAndDispatch(
    Variable_141441820& self,
    void* vm,
    uint32_t stackId,
    Variable_141441820& outResult,
    const StackFrame_141441820& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_141441820(frame, 0, baseIdx, vm);
    const BSFixedString_141441820* a1 = UnpackString_141441820(frame, 1, baseIdx);
    const BSFixedString_141441820* a2 = UnpackString_141441820(frame, 2, baseIdx);
    return FUN_1414397d0(&self, this->callback, a0, a1, a2, vm, stackId, &outResult);
}
}   // namespace f4m_141441820

// @f4 0x1414419a0
namespace f4m_1414419a0 {
class BGSComponent;
class TESObjectREFR;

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
BGSComponent* FUN_1413fb170(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414388a0(BSScript::Variable& baseValue, void* callback, BGSComponent* arg1, unsigned int arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESObjectREFR, bool, BGSComponent*, unsigned int, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSComponent* arg1 = 0 < frame.size ? FUN_1413fb170(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    uint32_t arg2 = 1 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 1, page)) : 0u;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    return FUN_1414388a0(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1414419a0

// @f4 0x141441ad0
namespace f4m_141441ad0 {
class BGSKeyword;
class BGSLocation;
class BGSMessage;
class TESObjectREFR;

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
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* FUN_1413a90c0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSMessage* FUN_1413b0970(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141438cf0(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSMessage* arg2, BGSLocation* arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 {
public:
    virtual ~NativeFunction3() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction3<TESObjectREFR, bool, BGSKeyword*, BGSMessage*, BGSLocation*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    BGSMessage* arg2 = 1 < frame.size ? FUN_1413b0970(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    BGSLocation* arg3 = 2 < frame.size ? FUN_1413a90c0(FUN_142704060(frame.parent, &frame, 2, page), vm) : nullptr;
    return FUN_141438cf0(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_141441ad0

// @f4 0x141441bf0
namespace f4m_141441bf0 {
// src: PC_PDB_2019 0x141441bf0

class TESObjectREFR;

namespace GameScript
{
class FormOrInventoryObj
{
public:
    void* pForm;
    void* pInventory;
    ~FormOrInventoryObj() {}
} __declspec(align(16));
}

namespace BSScript
{

class Variable;
class StackFrame;
class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject,
        kString,
        kInt,
        kFloat,
        kBool
    };

    RawType GetRawType() const;

private:
    unsigned __int64 uiRaw;
};

class Variable
{
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
};

class Stack
{
public:
    unsigned int GetPageForFrame(StackFrame const* apFrame) const;
    Variable& GetStackFrameVariable(StackFrame const* apFrame, unsigned int auiIndex, unsigned int auiPage);
};

class StackFrame
{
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

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<GameScript::FormOrInventoryObj>
{
    static GameScript::FormOrInventoryObj GetFromStackFrame(StackFrame const& arFrame, unsigned int auiIndex,
                                                            unsigned int auiPage, IVirtualMachine& arVM);
};

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};
}

namespace NF_util
{
class NativeFunctionBase
{
public:
    virtual ~NativeFunctionBase();

private:
    unsigned char aucBase[72];
};
}

template <class T1, class T2, class T3, class T4, class T5>
class NativeFunction3 : public NF_util::NativeFunctionBase
{
public:
    typedef bool (*StubFn)(IVirtualMachine*, unsigned int, T1*, T3, T4, T5);

    struct DummyStruct
    {
    };

    template <class Ret, class A1, class A2, class A3, int N, class Dummy>
    struct StubHandler
    {
        static bool CallStub(Variable& arSelf, StubFn apStub, A1 a1, A2 a2, A3 a3,
                             Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue);
    };

    StubFn pStub;

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
                                     Variable& arRetVal, StackFrame const& arStackFrame) const;
};

template <class T1, class T2, class T3, class T4, class T5>
bool NativeFunction3<T1, T2, T3, T4, T5>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
                                                             unsigned int auiStackID, Variable& arRetVal,
                                                             StackFrame const& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    __declspec(align(16)) unsigned char buf[16];
    {
        GameScript::FormOrInventoryObj tmp = TypeTraits<GameScript::FormOrInventoryObj>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
        memcpy(buf, &tmp, 16);
    }
    GameScript::FormOrInventoryObj& p1 = *(GameScript::FormOrInventoryObj*)buf;
    unsigned int p2;
    if (arStackFrame.uiSize > 1)
    {
        Variable& rVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage);
        if (rVar.VarType.GetRawType() == TypeInfo::kInt)
            p2 = ((int)rVar.uiValue < 0) ? 0 : (unsigned int)rVar.uiValue;
        else
            p2 = 0;
    }
    else
    {
        p2 = 0;
    }

    bool p3;
    if (arStackFrame.uiSize > 2)
    {
        Variable& rVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 2, uiPage);
        if (rVar.VarType.GetRawType() == TypeInfo::kBool)
            p3 = rVar.uiValue != 0;
        else
            p3 = false;
    }
    else
    {
        p3 = false;
    }

    return StubHandler<T2, T3, T4, T5, 0, DummyStruct>::CallStub(arSelf, pStub, p1, p2, p3, &arVM, auiStackID,
                                                                arRetVal);
}

template class NativeFunction3<TESObjectREFR, bool, GameScript::FormOrInventoryObj, unsigned int, bool>;
}
}   // namespace f4m_141441bf0

// @f4 0x141441d10
namespace f4m_141441d10 {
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

// src: PC_PDB_2019 0x141441d10
template <>
bool NativeFunction4<TESObjectREFR, void, TESObjectREFR*, float, float, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESObjectREFR* arg1 = TypeTraits<TESObjectREFR* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    bool arg4 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 3, page, arVM);
    return StubHandler<void, TESObjectREFR*, float, float, bool, 0, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, arg4, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_141441d10

// @f4 0x141441e90
namespace f4m_141441e90 {
class Actor;
class BGSKeyword;
class TESObjectREFR;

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
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSKeyword* FUN_14139f590(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141436280(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, Actor* arg2, bool arg3, TESObjectREFR* arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<TESObjectREFR, void, BGSKeyword*, Actor*, bool, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSKeyword* arg1 = 0 < frame.size ? FUN_14139f590(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    Actor* arg2 = 1 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    TESObjectREFR* arg4 = 3 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 3, page), vm) : nullptr;
    return FUN_141436280(baseValue, callback, arg1, arg2, arg3, arg4, vm, stackID, result);
}
}   // namespace f4m_141441e90

// @f4 0x141441fe0
namespace f4m_141441fe0 {
class Actor;
class TESObjectREFR;
class TESTopic;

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
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESTopic* FUN_14143b3d0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1414374d0(BSScript::Variable& baseValue, void* callback, TESTopic* arg1, Actor* arg2, bool arg3, TESObjectREFR* arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
}

namespace BSScript {

template <class Base, class R, class A1, class A2, class A3, class A4>
class NativeFunction4 {
public:
    virtual ~NativeFunction4() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction4<TESObjectREFR, void, TESTopic*, Actor*, bool, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESTopic* arg1 = 0 < frame.size ? FUN_14143b3d0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    Actor* arg2 = 1 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    TESObjectREFR* arg4 = 3 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 3, page), vm) : nullptr;
    return FUN_1414374d0(baseValue, callback, arg1, arg2, arg3, arg4, vm, stackID, result);
}
}   // namespace f4m_141441fe0
