// src/f4staging/f4blk_1413e0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413e40c0
namespace f4m_1413e40c0 {
// src: PC_PDB_2019 0x1413e40c0

namespace BSScript
{
    class StackFrame;
    class Variable;

    class Object
    {
    };

    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kString = 1,
            kObject = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;
    };

    class Variable
    {
    public:
        TypeInfo VarType;   // 0x00
        union
        {
            unsigned __int64 uiValue;
            float fValue;
            int iValue;
        };                  // 0x08
    };

    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* pFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* pFrame, unsigned int uiIndex, unsigned int uiPage);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;              // 0x00
        StackFrame* pPreviousFrame;   // 0x08
        void* pOwningFunction;        // 0x10
        void* pOwningObjectType;      // 0x18
        unsigned int uiIP;            // 0x20
        Variable kSelf;               // 0x28
        unsigned int uiSize;          // 0x38
        bool bInstructionsValid;      // 0x3c
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    namespace NF_util
    {
        class NativeFunctionBase
        {
        public:
            virtual ~NativeFunctionBase();

        private:
            unsigned __int64 m_impl[9];
        };
    }

    template <class T, class R, class A1, class I>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    protected:
        void* pStub;    // 0x50

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
                                         Variable& arRetVal, const StackFrame& arStackFrame) const;
    };
}

bool FUN_1413e1f80(BSScript::Variable* pSelf, void* pStub, float fArg, unsigned int uiArg,
                   BSScript::Internal::VirtualMachine* pVM, unsigned int uiStackID, BSScript::Variable* pRetVal);

template <>
bool BSScript::NativeFunction2<BSScript::Object, void, float, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& arSelf, BSScript::Internal::VirtualMachine& arVM, unsigned int auiStackID,
    BSScript::Variable& arRetVal, const BSScript::StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    float fArg;
    if (arStackFrame.uiSize > 0)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage);
        const bool bIsFloat = rkVar.VarType.GetRawType() == BSScript::TypeInfo::kFloat;
        const float fValue = bIsFloat ? rkVar.fValue : 0.0f;
        fArg = fValue;
    }
    else
    {
        fArg = 0.0f;
    }

    unsigned int uiArg;
    if (arStackFrame.uiSize > 1)
    {
        BSScript::Variable& rkVar = arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage);
        if (rkVar.VarType.GetRawType() == BSScript::TypeInfo::kInt)
        {
            int iValue = rkVar.iValue;
            if (iValue < 0)
                iValue = 0;
            uiArg = (unsigned int)iValue;
        }
        else
        {
            uiArg = 0;
        }
    }
    else
    {
        uiArg = 0;
    }

    return FUN_1413e1f80(&arSelf, this->pStub, fArg, uiArg, &arVM, auiStackID, &arRetVal);
}
}   // namespace f4m_1413e40c0

// @f4 0x1413e41d0
namespace f4m_1413e41d0 {
struct Context_1413e41d0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    void* unk38; 
    void* unk40; 
    void* unk48; 
    void* unk50; 
};

struct Data_1413e41d0
{
    void* unk00; 
    void* unk08; 
    void* unk10; 
    void* unk18; 
    void* unk20; 
    void* unk28; 
    void* unk30; 
    uint32_t unk38; 
};

struct Wrapper_1413e41d0
{
    void* unk00; 
};

struct BSFixedString_1413e41d0
{
    void* unk00; 
};

extern "C" {
extern BSFixedString_1413e41d0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83[];
extern char DAT_142b57d10;

uint32_t FUN_142704000(void* owner, Data_1413e41d0* data);
void* FUN_142704060(void* owner, Data_1413e41d0* data, int slot, uint32_t index);
Wrapper_1413e41d0* FUN_1426ef0f0(void* value);
BSFixedString_1413e41d0* FUN_1426ef030(void* value);
void FUN_141b41d40(BSFixedString_1413e41d0* str, const char* text);
void FUN_142936bcc(char* target);
int FUN_1413e2240(void* a1, void* a2, void* a3, BSFixedString_1413e41d0* a4, void* a5, uint32_t a6, void* a7);
}

int FUN_1413e41d0(Context_1413e41d0* ctx, void* arg2, void* arg3, uint32_t arg4, void* arg5, Data_1413e41d0* data)
{
    uint32_t index = FUN_142704000(data->unk00, data);

    void* first;
    if (data->unk38 > 0)
        first = FUN_1426ef0f0(FUN_142704060(data->unk00, data, 0, index))->unk00;
    else
        first = 0;

    BSFixedString_1413e41d0* second;
    if (data->unk38 > 1)
    {
        second = FUN_1426ef030(FUN_142704060(data->unk00, data, 1, index));
    }
    else
    {
        second = &DAT_1458d4170;
        uint32_t flags = DAT_1458d4178;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(second, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }

    return FUN_1413e2240(arg2, ctx->unk50, first, second, arg3, arg4, arg5);
}
}   // namespace f4m_1413e41d0

// @f4 0x1413e42e0
namespace f4m_1413e42e0 {
namespace BSScript {

class Object;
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
BSScript::Object** FUN_1426ef0f0(const BSScript::Variable* var);
bool FUN_1413e2330(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, BSScript::Object*, BSScript::Object*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 1, page)) : nullptr;
    return FUN_1413e2330(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e42e0

// @f4 0x1413e43c0
namespace f4m_1413e43c0 {
class Actor;
class TESObjectREFR;

namespace BSScript {

class Object;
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
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e2070(BSScript::Variable& baseValue, void* callback, Actor* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, Actor*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    Actor* arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413e2070(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e43c0

// @f4 0x1413e44a0
namespace f4m_1413e44a0 {
struct Container_1413e44a0
{
    uint8_t unk00[0x50]; 
    void* unk50;         
};

struct ProviderState_1413e44a0
{
    void* unk00;         
    uint8_t unk08[0x30]; 
    uint32_t unk38;      
};

struct BSFixedString_1413e44a0
{
    void* unk00; 
};

extern "C" uint32_t DAT_1458d4178;
extern "C" BSFixedString_1413e44a0 DAT_1458d4170;
extern "C" BSFixedString_1413e44a0 DAT_142b57d10;
extern "C" const char DAT_142c4bb83[];

extern "C" uint32_t FUN_142704000(void* provider, ProviderState_1413e44a0* state);
extern "C" void* FUN_142704060(void* provider, ProviderState_1413e44a0* state, uint32_t mode, uint32_t index);
extern "C" void* FUN_14139fdd0(void* object, void* value);
extern "C" void* FUN_1426ef030(void* object);
extern "C" void FUN_141b41d40(BSFixedString_1413e44a0* self, const char* text);
extern "C" void FUN_142936bcc(BSFixedString_1413e44a0* name);
extern "C" void FUN_1413e2850(void* self, void* parent, void* first, void* second, void* value, uint32_t number, uint64_t size);

extern "C" void FUN_1413e44a0(Container_1413e44a0* container, void* self, void* value, uint32_t number, uint64_t size, ProviderState_1413e44a0* state)
{
    const uint32_t count = FUN_142704000(state->unk00, state);

    void* first;
    if (state->unk38 > 0)
        first = FUN_14139fdd0(FUN_142704060(state->unk00, state, 0, count), value);
    else
        first = 0;

    void* second;
    if (state->unk38 > 1)
    {
        second = FUN_1426ef030(FUN_142704060(state->unk00, state, 1, count));
    }
    else
    {
        const uint32_t flags = DAT_1458d4178;
        BSFixedString_1413e44a0* defaultName = &DAT_1458d4170;
        if ((flags & 1) == 0)
        {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(defaultName, DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
        second = defaultName;
    }

    FUN_1413e2850(self, container->unk50, first, second, value, number, size);
}
}   // namespace f4m_1413e44a0

// @f4 0x1413e45b0
namespace f4m_1413e45b0 {
class TESObjectREFR;

namespace BSScript {

class Object;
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
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413e2940(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BSScript::Object, void, TESObjectREFR*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_1413e2940(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413e45b0

// @f4 0x1413e4690
namespace f4m_1413e4690 {
struct BSFixedString_1413e4690 {
    const char* text;                 
    uint32_t flags;                   
};

struct Builder_1413e4690 {
    uint64_t unk00;                   
    uint64_t unk08;                   
};

struct Result_1413e4690 {
    union {
        uint64_t all;                 
        struct {
            uint32_t lo;              
            uint32_t hi;              
        } halves;                     
    } unk00;                          
    uint64_t unk08;                   
};

struct Owner_1413e4690 {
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

struct ParseState_1413e4690 {
    void* context;                    
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    uint64_t unk20;                   
    uint64_t unk28;                   
    uint64_t unk30;                   
    uint32_t count;                   
};

extern "C" {
extern BSFixedString_1413e4690 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern char DAT_142c4bb83;
extern char DAT_142b57d10;

void FUN_141b41d40(BSFixedString_1413e4690* str, const char* text);
void FUN_142936bcc(void* global);
uint32_t FUN_142704000(void* context, ParseState_1413e4690* state);
void* FUN_142704060(void* context, ParseState_1413e4690* state, int zero, uint32_t length);
BSFixedString_1413e4690* FUN_1426ef030(void* ptr);
void FUN_1413e33b0(Builder_1413e4690* builder, ParseState_1413e4690* state, int flag, uint32_t length, void* context);
void FUN_1426f0fb0(Result_1413e4690* result, Builder_1413e4690* builder);
bool FUN_1413e2cd0(void* target, void* source, BSFixedString_1413e4690* name, Result_1413e4690* result, void* context, int flags, void* extra);
void FUN_1426f0960(Builder_1413e4690* builder);
}

bool FUN_1413e4690(Owner_1413e4690* owner, void* target, void* context, int flags, void* extra, ParseState_1413e4690* state)
{
    uint32_t length = FUN_142704000(state->context, state);
    BSFixedString_1413e4690* name;

    if (state->count > 0)
    {
        void* raw = FUN_142704060(state->context, state, 0, length);
        name = FUN_1426ef030(raw);
    }
    else
    {
        name = &DAT_1458d4170;
        uint32_t value = DAT_1458d4178;
        if ((value & 1) == 0)
        {
            DAT_1458d4178 = value | 1;
            FUN_141b41d40(name, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }

    Builder_1413e4690 builder;
    FUN_1413e33b0(&builder, state, 1, length, context);

    Result_1413e4690 result;
    result.unk00.all = 0;
    result.unk08 = 0;
    result.unk00.halves.lo = 0;
    FUN_1426f0fb0(&result, &builder);

    bool succeeded = FUN_1413e2cd0(target, owner->unk50, name, &result, context, flags, extra);
    FUN_1426f0960(&builder);
    return succeeded;
}
}   // namespace f4m_1413e4690

// @f4 0x1413e4970
namespace f4m_1413e4970 {
struct Context_1413e4970
{
    void* unk00;                
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint32_t unk38;             
};

struct Owner_1413e4970
{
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

struct TextValue_1413e4970
{
    uint64_t unk00;             
};

extern uint32_t DAT_1458d4178;
extern TextValue_1413e4970 DAT_1458d4170;
extern char DAT_142c4bb83;
extern uint8_t DAT_142b57d10;

extern "C" {
uint32_t FUN_142704000(void* object, Context_1413e4970* context);
void* FUN_142704060(void* object, Context_1413e4970* context, uint32_t index, uint32_t count);
void** FUN_1426ef0f0(void* item);
void* FUN_1426ef030(void* item);
void FUN_142936bcc(void* registry);
void FUN_141b41d40(TextValue_1413e4970* text, const char* value);
void FUN_1413e2f00(void* receiver, void* field, void* first, void* second, void* payload, uint32_t flags, void* reserved);
}

void FUN_1413e4970(Owner_1413e4970* owner, void* receiver, void* payload, uint32_t flags, void* reserved, Context_1413e4970* context)
{
    uint32_t count = FUN_142704000(context->unk00, context);

    void* first;
    if (context->unk38 > 0)
    {
        void* item = FUN_142704060(context->unk00, context, 0, count);
        first = *FUN_1426ef0f0(item);
    }
    else
    {
        first = 0;
    }

    void* second;
    if (context->unk38 > 1)
    {
        void* item = FUN_142704060(context->unk00, context, 1, count);
        second = FUN_1426ef030(item);
    }
    else
    {
        second = &DAT_1458d4170;
        uint32_t state = DAT_1458d4178;
        if ((state & 1) == 0)
        {
            DAT_1458d4178 = state | 1;
            FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
            FUN_142936bcc(&DAT_142b57d10);
        }
    }

    FUN_1413e2f00(receiver, owner->unk50, first, second, payload, flags, reserved);
}
}   // namespace f4m_1413e4970

// @f4 0x1413e4a80
namespace f4m_1413e4a80 {
struct BSFixedString_1413e4a80 { const char* data; };

struct Variable_1413e4a80 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413e4a80 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413e4a80 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413e4a80& self,
        void* vm,
        uint32_t stackId,
        Variable_1413e4a80& outResult,
        const StackFrame_1413e4a80& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_1413e4a80* frame);
const Variable_1413e4a80* FUN_142704060(void* parent, const StackFrame_1413e4a80* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413e4a80 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_1413e4a80* FUN_1426ef030(const Variable_1413e4a80* var);
void FUN_141b41d40(BSFixedString_1413e4a80* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void* FUN_14139fdd0(const Variable_1413e4a80* var, void* vm);
bool FUN_1413e2fe0(Variable_1413e4a80* self, void* callback, void* a0, const BSFixedString_1413e4a80* a1, void* vm, uint32_t stackId, Variable_1413e4a80* outResult);
}

static inline const BSFixedString_1413e4a80* UnpackString_1413e4a80(const StackFrame_1413e4a80& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline void* UnpackObj_FUN_14139fdd0_1413e4a80(const StackFrame_1413e4a80& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return FUN_14139fdd0(FUN_142704060(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4a80
bool NativeFunction_1413e4a80::MarshallAndDispatch(
    Variable_1413e4a80& self,
    void* vm,
    uint32_t stackId,
    Variable_1413e4a80& outResult,
    const StackFrame_1413e4a80& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_1413e4a80(frame, 0, baseIdx, vm);
    const BSFixedString_1413e4a80* a1 = UnpackString_1413e4a80(frame, 1, baseIdx);
    return FUN_1413e2fe0(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace f4m_1413e4a80

// @f4 0x1413e4b90
namespace f4m_1413e4b90 {
namespace BSScript {

class Object;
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
BSScript::Object** FUN_1426ef0f0(const BSScript::Variable* var);
bool FUN_1413e2420(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, float arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 4 ? v->value.f : 0.0f;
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
bool BSScript::NativeFunction3<BSScript::Object, void, BSScript::Object*, BSScript::Object*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 1, page)) : nullptr;
    float arg3 = 2 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 2, page)) : 0.0f;
    return FUN_1413e2420(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413e4b90

// @f4 0x1413e4ca0
namespace f4m_1413e4ca0 {
class TESForm;

namespace BSScript {

class Object;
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
BSScript::Object** FUN_1426ef0f0(const BSScript::Variable* var);
bool FUN_1413e2660(BSScript::Variable& baseValue, void* callback, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3, bool arg4, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction4<BSScript::Object, void, BSScript::Object*, BSScript::Object*, TESForm*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BSScript::Object* arg1 = 0 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 0, page)) : nullptr;
    BSScript::Object* arg2 = 1 < frame.size ? *FUN_1426ef0f0(FUN_142704060(frame.parent, &frame, 1, page)) : nullptr;
    TESForm* arg3 = 2 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 2, page), vm) : nullptr;
    bool arg4 = 3 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 3, page)) : false;
    return FUN_1413e2660(baseValue, callback, arg1, arg2, arg3, arg4, vm, stackID, result);
}
}   // namespace f4m_1413e4ca0

// @f4 0x1413e4df0
namespace f4m_1413e4df0 {
struct BSFixedString_1413e4df0 { const char* data; };

struct Variable_1413e4df0 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413e4df0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413e4df0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413e4df0& self,
        void* vm,
        uint32_t stackId,
        Variable_1413e4df0& outResult,
        const StackFrame_1413e4df0& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_1413e4df0* frame);
const Variable_1413e4df0* FUN_142704060(void* parent, const StackFrame_1413e4df0* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413e4df0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_1413e4df0* FUN_1426ef030(const Variable_1413e4df0* var);
void FUN_141b41d40(BSFixedString_1413e4df0* dst, const char* src);
int FUN_142936bcc(void (*fn)());
void* FUN_14139fdd0(const Variable_1413e4df0* var, void* vm);
bool FUN_1413e2a30(Variable_1413e4df0* self, void* callback, void* a0, void* a1, const BSFixedString_1413e4df0* a2, const BSFixedString_1413e4df0* a3, void* vm, uint32_t stackId, Variable_1413e4df0* outResult);
}

static inline const BSFixedString_1413e4df0* UnpackString_1413e4df0(const StackFrame_1413e4df0& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline void* UnpackObj_FUN_14139fdd0_1413e4df0(const StackFrame_1413e4df0& frame, uint32_t idx, uint32_t baseIdx, void* vm) {
    if (idx < frame.size) {
        return FUN_14139fdd0(FUN_142704060(frame.parent, &frame, idx, baseIdx), vm);
    }
    return 0;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413e4df0
bool NativeFunction_1413e4df0::MarshallAndDispatch(
    Variable_1413e4df0& self,
    void* vm,
    uint32_t stackId,
    Variable_1413e4df0& outResult,
    const StackFrame_1413e4df0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    void* a0 = UnpackObj_FUN_14139fdd0_1413e4df0(frame, 0, baseIdx, vm);
    void* a1 = UnpackObj_FUN_14139fdd0_1413e4df0(frame, 1, baseIdx, vm);
    const BSFixedString_1413e4df0* a2 = UnpackString_1413e4df0(frame, 2, baseIdx);
    const BSFixedString_1413e4df0* a3 = UnpackString_1413e4df0(frame, 3, baseIdx);
    return FUN_1413e2a30(&self, this->callback, a0, a1, a2, a3, vm, stackId, &outResult);
}
}   // namespace f4m_1413e4df0

// @f4 0x1413e4f90
namespace f4m_1413e4f90 {
class TESForm;
namespace BSScript {
class Object;
}
namespace BSScript {
struct Variable {
  unsigned __int64 type;
  union {
    unsigned __int64 raw;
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
using BSScript::Object;
typedef BSScript::NativeFunction9<Object, void, Object *, Object *, TESForm *,
                                  TESForm *, int, int, int, int, bool>
    DispatchFunction;
extern Object *const &FUN_1426ef0f0(const Variable *);
extern TESForm *FUN_14139fc50(const Variable *, IVirtualMachine &);
extern bool FUN_1413e2520(Variable &, DispatchFunction::Callback, Object *,
                          Object *, TESForm *, TESForm *, int, int, int, int,
                          bool, IVirtualMachine &, unsigned, Variable &);

static inline Object *extractObject(Variable *arg) {
  return FUN_1426ef0f0(arg);
}
static inline Object *readObject(const StackFrame &frame, unsigned index,
                                 unsigned page) {
  if (index < frame.size)
    return extractObject(FUN_142704060(frame.parent, &frame, index, page));
  return 0;
}
static inline TESForm *extractForm(Variable *arg, IVirtualMachine &vm) {
  return FUN_14139fc50(arg, vm);
}
static inline TESForm *readForm(const StackFrame &frame, unsigned index,
                                unsigned page, IVirtualMachine &vm) {
  if (index < frame.size)
    return extractForm(FUN_142704060(frame.parent, &frame, index, page), vm);
  return 0;
}
static inline int extractInteger(Variable *arg) {
  if (FUN_1404de1a0(arg) == 3)
    return arg->value.integer;
  return 0;
}
static inline int readInteger(const StackFrame &frame, unsigned index,
                              unsigned page) {
  if (index < frame.size)
    return extractInteger(FUN_142704060(frame.parent, &frame, index, page));
  return 0;
}
static inline bool extractBoolean(Variable *arg) {
  if (FUN_1404de1a0(arg) == 5)
    return arg->value.raw != 0;
  return false;
}
static inline bool readBoolean(const StackFrame &frame, unsigned index,
                               unsigned page) {
  if (index < frame.size)
    return extractBoolean(FUN_142704060(frame.parent, &frame, index, page));
  return false;
}
// src: RTTI, native dispatch slot 22 of the Object specialization.
template <>
bool DispatchFunction::MarshallAndDispatch(Variable &base, IVirtualMachine &vm,
                                           unsigned stackID, Variable &result,
                                           const StackFrame &frame) const {
  unsigned page = FUN_142704000(frame.parent, &frame);
  Object *first = readObject(frame, 0, page);
  Object *second = readObject(frame, 1, page);
  TESForm *third = readForm(frame, 2, page, vm);
  TESForm *fourth = readForm(frame, 3, page, vm);
  int fifth = readInteger(frame, 4, page);
  int sixth = readInteger(frame, 5, page);
  int seventh = readInteger(frame, 6, page);
  int eighth = readInteger(frame, 7, page);
  bool ninth = readBoolean(frame, 8, page);
  return FUN_1413e2520(base, callback, first, second, third, fourth, fifth,
                       sixth, seventh, eighth, ninth, vm, stackID, result);
}
}   // namespace f4m_1413e4f90
