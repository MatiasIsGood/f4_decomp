// src/f4staging/f4blk_1413c0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413cd050
namespace f4m_1413cd050 {
class Actor;
namespace BSScript {
struct StaticFunctionTag;
}

namespace BSScript {

class Variable;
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

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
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
Actor* FUN_14139f290(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413cb730(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::Callback callback, Actor* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413cb730(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, void, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cd050

// @f4 0x1413cd0f0
namespace f4m_1413cd0f0 {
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

bool FUN_1413cbeb0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BSScript::StaticFunctionTag, bool, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413cbeb0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BSScript::StaticFunctionTag, bool, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413cd0f0

// @f4 0x1413cd190
namespace f4m_1413cd190 {
struct BSFixedString_1413cd190 { const char* data; };

struct Variable_1413cd190 {
    uint64_t type;
    union {
        int32_t intVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413cd190 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413cd190 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413cd190& self,
        void* vm,
        uint32_t stackId,
        Variable_1413cd190& outResult,
        const StackFrame_1413cd190& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_1413cd190* frame);
const Variable_1413cd190* FUN_142704060(void* parent, const StackFrame_1413cd190* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413cd190 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_1413cd190* FUN_1426ef030(const Variable_1413cd190* var);
void FUN_141b41d40(BSFixedString_1413cd190* dst, const char* src);
int FUN_142936bcc(void (*fn)());
uint32_t FUN_1404de1a0(const Variable_1413cd190* var);
void FUN_1413c6040(Variable_1413cd190* out, void* obj, void* vm);
void FUN_1426f0960(Variable_1413cd190* var);
}

static inline const BSFixedString_1413cd190* UnpackString_1413cd190(const StackFrame_1413cd190& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline uint32_t UnpackUInt_1413cd190(const StackFrame_1413cd190& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable_1413cd190* v = FUN_142704060(frame.parent, &frame, idx, baseIdx);
        if (FUN_1404de1a0(v) == 3) {
            int32_t raw = v->intVal;
            return raw < 0 ? 0 : static_cast<uint32_t>(raw);
        }
    }
    return 0;
}

typedef void* (*CbFn_1413cd190)(void*, uint32_t, void*, uint32_t, const BSFixedString_1413cd190*);
static inline bool CallDirectObj_1413cd190(
    CbFn_1413cd190 fn,
    uint32_t a0,
    const BSFixedString_1413cd190* a1,
    void* vm,
    uint32_t stackId,
    Variable_1413cd190& outResult)
{
    void* ret = fn(vm, stackId, 0, a0, a1);
    Variable_1413cd190 tmp;
    FUN_1413c6040(&tmp, ret, vm);
    uint64_t t0 = outResult.type;
    outResult.type = tmp.type;
    tmp.type = t0;
    uint64_t t1 = tmp.raw;
    tmp.raw = outResult.raw;
    outResult.raw = t1;
    FUN_1426f0960(&tmp);
    return true;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd190
bool NativeFunction_1413cd190::MarshallAndDispatch(
    Variable_1413cd190& self,
    void* vm,
    uint32_t stackId,
    Variable_1413cd190& outResult,
    const StackFrame_1413cd190& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    uint32_t a0 = UnpackUInt_1413cd190(frame, 0, baseIdx);
    const BSFixedString_1413cd190* a1 = UnpackString_1413cd190(frame, 1, baseIdx);
    return CallDirectObj_1413cd190(reinterpret_cast<CbFn_1413cd190>(this->callback), a0, a1, vm, stackId, outResult);
}
}   // namespace f4m_1413cd190

// @f4 0x1413cd2d0
namespace f4m_1413cd2d0 {
struct Context_1413cd2d0 {
    void* node;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t count;
};

struct SourceObject_1413cd2d0 {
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

struct ResultObject_1413cd2d0 {
    uint64_t unk00;
    uint32_t value;
};

extern unsigned char DAT_1458d4170[];
extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern void DAT_142b57d10();
extern "C" int __cdecl atexit(void (*)(void));

uint32_t FUN_142704000(void* node, Context_1413cd2d0* ctx);
void* FUN_142704060(void* node, Context_1413cd2d0* ctx, uint32_t index, uint32_t value);
void* FUN_1426ef030(void* obj);
void FUN_141b41d40(void* str, const char* text);
uint32_t FUN_1404de1a0(void* obj);
bool FUN_1413cb1a0(void* target, void* field, void* text, uint32_t extra, uint64_t third, uint32_t fourth, void* fifth);

bool FUN_1413cd2d0(SourceObject_1413cd2d0* source, void* target, uint64_t third, uint32_t fourth, void* fifth, Context_1413cd2d0* ctx)
{
    uint32_t index = FUN_142704000(ctx->node, ctx);
    void* text;
    if (ctx->count > 0) {
        text = FUN_1426ef030(FUN_142704060(ctx->node, ctx, 0, index));
    } else {
        uint32_t flags = DAT_1458d4178;
        text = DAT_1458d4170;
        if ((flags & 1) == 0) {
            DAT_1458d4178 = flags | 1;
            FUN_141b41d40(text, (const char*)DAT_142c4bb83);
            atexit(DAT_142b57d10);
        }
    }
    uint32_t extra;
    if (ctx->count > 1) {
        ResultObject_1413cd2d0* obj = (ResultObject_1413cd2d0*)FUN_142704060(ctx->node, ctx, 1, index);
        if (FUN_1404de1a0(obj) == 3) {
            extra = obj->value;
        } else {
            extra = 0;
        }
    } else {
        extra = 0;
    }
    return FUN_1413cb1a0(target, source->unk50, text, extra, third, fourth, fifth);
}
}   // namespace f4m_1413cd2d0

// @f4 0x1413cd3e0
namespace f4m_1413cd3e0 {
struct Holder_1413cd3e0
{
    uint8_t unk00[0x50];
    void* unk50;
};

struct State_1413cd3e0
{
    void* unk00;
    uint8_t unk08[0x30];
    uint32_t count;
};

struct Item_1413cd3e0
{
    uint64_t unk00;
    float unk08;
};

extern "C" {
extern uint8_t DAT_1458d4170[];
extern int DAT_1458d4178;
extern const char DAT_142c4bb83[];
extern uint8_t DAT_142b57d10[];

uint32_t FUN_142704000(void* object, State_1413cd3e0* state);
void* FUN_142704060(void* object, State_1413cd3e0* state, uint32_t flag, uint32_t index);
void* FUN_1426ef030(void* item);
uint32_t FUN_1404de1a0(void* item);
void FUN_142936bcc(void* data);
void FUN_141b41d40(void* str, const char* text);
void FUN_1413cb250(void* a, void* b, void* c, float d, uint64_t e, uint32_t f, uint64_t g);
}

extern "C" void FUN_1413cd3e0(Holder_1413cd3e0* first, void* second, void* third, uint32_t fourth, uint64_t fifth, State_1413cd3e0* state)
{
    uint32_t base = FUN_142704000(state->unk00, state);
    void* name;
    if (state->count > 0)
    {
        void* entry = FUN_142704060(state->unk00, state, 0, base);
        name = FUN_1426ef030(entry);
    }
    else
    {
        int flag = DAT_1458d4178;
        name = DAT_1458d4170;
        if ((flag & 1) == 0)
        {
            DAT_1458d4178 = flag | 1;
            FUN_141b41d40(name, DAT_142c4bb83);
            FUN_142936bcc(DAT_142b57d10);
        }
    }

    float value;
    if (state->count > 1)
    {
        Item_1413cd3e0* item = (Item_1413cd3e0*)FUN_142704060(state->unk00, state, 1, base);
        if (FUN_1404de1a0(item) == 4)
            value = item->unk08;
        else
            value = 0.0f;
    }
    else
    {
        value = 0.0f;
    }

    FUN_1413cb250(second, first->unk50, name, value, (uint64_t)third, fourth, fifth);
}
}   // namespace f4m_1413cd3e0

// @f4 0x1413cd4f0
namespace f4m_1413cd4f0 {
struct BSFixedString_1413cd4f0 { const char* data; };

struct Variable_1413cd4f0 {
    uint64_t type;
    union {
        int32_t intVal;
        uint32_t uintVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413cd4f0 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;

    uint32_t GetSize() const { return size; }
    void* GetParent() const { return parent; }
};

struct NativeFunction_1413cd4f0 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413cd4f0& self,
        void* vm,
        uint32_t stackId,
        Variable_1413cd4f0& outResult,
        const StackFrame_1413cd4f0& frame) const;
};

extern "C" {
uint32_t __fastcall FUN_142704000(void* parent, const StackFrame_1413cd4f0* frame);
Variable_1413cd4f0* __fastcall FUN_142704060(void* parent, const StackFrame_1413cd4f0* frame, uint32_t idx, uint32_t baseIdx);
const BSFixedString_1413cd4f0* __fastcall FUN_1426ef030(const Variable_1413cd4f0* var);
void __fastcall FUN_141b41d40(BSFixedString_1413cd4f0* dst, const char* src);
int __fastcall FUN_142936bcc(void (*fn)());
void* __fastcall FUN_1413cc290(const Variable_1413cd4f0* var, void* vm);
bool __fastcall FUN_1413cb300(Variable_1413cd4f0* self, void* callback, const BSFixedString_1413cd4f0* a0, void* a1, void* vm, uint32_t stackId, Variable_1413cd4f0* outResult);
extern BSFixedString_1413cd4f0 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413cd4f0
bool NativeFunction_1413cd4f0::MarshallAndDispatch(
    Variable_1413cd4f0& self,
    void* vm,
    uint32_t stackId,
    Variable_1413cd4f0& outResult,
    const StackFrame_1413cd4f0& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.GetParent(), &frame);

    const BSFixedString_1413cd4f0* a0;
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
        a1 = FUN_1413cc290(FUN_142704060(frame.GetParent(), &frame, 1, baseIdx), vm);
    } else {
        a1 = 0;
    }

    return FUN_1413cb300(&self, this->callback, a0, a1, vm, stackId, &outResult);
}
}   // namespace f4m_1413cd4f0

// @f4 0x1413cd600
namespace f4m_1413cd600 {
struct Entry_1413cd600
{
	char pad[8];
	union {
		int32_t intValue;
		uint64_t rawValue;
	};
};

struct Args_1413cd600
{
	void* vm;               // 0x00
	char pad08[0x38 - 8];
	uint32_t count;         // 0x38
};

struct Owner_1413cd600
{
	char pad[0x50];
	void* target;           // 0x50
	void FUN_1413cd600(void* a, void* b, uint32_t c, void* d, Args_1413cd600* args);
};

uint32_t FUN_142704000(void* vm, Args_1413cd600* args);
Entry_1413cd600* FUN_142704060(void* vm, Args_1413cd600* args, uint32_t index, uint32_t base);
int FUN_1404de1a0(Entry_1413cd600* entry);
void FUN_1413cb510(void* a, void* target, uint32_t first, bool second, void* b, uint32_t c, void* d);

void Owner_1413cd600::FUN_1413cd600(void* a, void* b, uint32_t c, void* d, Args_1413cd600* args)
{
	uint32_t base = FUN_142704000(args->vm, args);
	uint32_t first;
	if (args->count > 0) {
		Entry_1413cd600* e = FUN_142704060(args->vm, args, 0, base);
		if (FUN_1404de1a0(e) == 3) {
			int32_t v = e->intValue;
			first = v < 0 ? 0 : v;
		} else
			first = 0;
	} else
		first = 0;
	bool second;
	if (args->count > 1) {
		Entry_1413cd600* e = FUN_142704060(args->vm, args, 1, base);
		if (FUN_1404de1a0(e) == 5)
			second = e->rawValue != 0;
		else
			second = false;
	} else
		second = false;
	FUN_1413cb510(a, target, first, second, b, c, d);
}
}   // namespace f4m_1413cd600

// @f4 0x1413cd700
namespace f4m_1413cd700 {
class ActorValueInfo;

namespace BSScript {

struct StaticFunctionTag;
class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        void* p;
    } value;
};

struct StackFrame {
    Stack* parent;
    uint8_t unk08[0x30];
    uint32_t argCount;
};

template <class Base, class Result, class Arg0, class Arg1> class NativeFunction2 {
public:
    typedef Result (*Callback)(Base*, Arg0, Arg1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue,
                             const StackFrame& frame) const;

    uint8_t unk00[0x50];
    Callback callback;
};

}  // namespace BSScript

using namespace BSScript;

uint32_t FUN_142704000(Stack* stack, const StackFrame& frame);
Variable* FUN_142704060(Stack* stack, const StackFrame& frame, uint32_t index, uint32_t offset);
ActorValueInfo* FUN_1413cc050(Variable* variable, IVirtualMachine& vm);
int FUN_1404de1a0(Variable* variable);
bool FUN_1413cb7e0(Variable& baseValue, NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::Callback callback,
                   ActorValueInfo* arg0, uint32_t arg1, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue);

inline uint32_t UnpackUInt(Variable* variable) {
    if (FUN_1404de1a0(variable) == 3) {
        int32_t number = variable->value.i;
        return number < 0 ? 0 : number;
    }
    return 0;
}

// src: RTTI
template <>
bool NativeFunction2<StaticFunctionTag, void, ActorValueInfo*, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& resultValue, const StackFrame& frame) const {
    uint32_t offset = FUN_142704000(frame.parent, frame);
    ActorValueInfo* arg0 = frame.argCount > 0 ? FUN_1413cc050(FUN_142704060(frame.parent, frame, 0, offset), vm) : 0;
    uint32_t arg1 = frame.argCount > 1 ? UnpackUInt(FUN_142704060(frame.parent, frame, 1, offset)) : 0;

    return FUN_1413cb7e0(baseValue, callback, arg0, arg1, vm, stackID, resultValue);
}
}   // namespace f4m_1413cd700

// @f4 0x1413cd7f0
namespace f4m_1413cd7f0 {
class BGSCameraShot;
class TESObjectREFR;

namespace BSScript
{
    struct StaticFunctionTag;
    class Variable;
    class IVirtualMachine;
    namespace Internal
    {
        class VirtualMachine;
    }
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
        Stack& rkParent;          // 00
        char pad08[0x30];         // 08
        unsigned int uiSize;      // 38
    };

    template <typename T>
    struct TypeTraits
    {
        static T ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    };

    template <typename Tag, typename Ret, typename A1, typename A2>
    class NativeFunction2
    {
    public:
        struct DummyStruct;
        typedef Ret (*StubFn)(IVirtualMachine*, unsigned int, void*, A1, A2);

        template <typename R, typename B1, typename B2, int N, typename D>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, Ret (*apStub)(IVirtualMachine*, unsigned int, void*, B1, B2), B1 a1, B2 a2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetVal);
        };

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

        char pad08[0x48];         // 08
        StubFn pStub;             // 50
    };
}

// src: PC_PDB_2019 0x1413cd7f0
bool BSScript::NativeFunction2<BSScript::StaticFunctionTag, void, BGSCameraShot*, TESObjectREFR*>::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    unsigned int auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);

    BGSCameraShot* a1 = (arStackFrame.uiSize > 0)
        ? TypeTraits<BGSCameraShot*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage), (IVirtualMachine&)arVM)
        : 0;

    TESObjectREFR* a2 = (arStackFrame.uiSize > 1)
        ? TypeTraits<TESObjectREFR*>::ExtractFromVariable(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage), (IVirtualMachine&)arVM)
        : 0;

    return StubHandler<void, BGSCameraShot*, TESObjectREFR*, 1, DummyStruct>::CallStub(arSelf, pStub, a1, a2, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413cd7f0

// @f4 0x1413cd8d0
namespace f4m_1413cd8d0 {
// src: PC_PDB_2019 0x1413cd8d0
// BSScript::NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch: reads the two bool arguments
// from the caller's stack frame (false when missing or not a bool) and runs the native through its call stub.

struct PapyrusVariable;

namespace BSScript
{
    struct StaticFunctionTag;
    class StackFrame;

    // src: PC_PDB_2019
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone = 0,
            kObject = 1,
            kString = 2,
            kInt = 3,
            kFloat = 4,
            kBool = 5
        };

        RawType GetRawType() const;

        unsigned __int64 uiRawType;
    };

    // src: PC_PDB_2019
    class Variable
    {
    public:
        TypeInfo VarType;           // 00
        unsigned __int64 uiValue;   // 08
    };

    // src: PC_PDB_2019
    class Stack
    {
    public:
        unsigned int GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
    };

    // src: PC_PDB_2019
    class StackFrame
    {
    public:
        Stack& rkParent;            // 00
        char pad08[0x30];
        unsigned int uiSize;        // 38
    };

    namespace Internal
    {
        class VirtualMachine;
    }

    // Unpacks a bool argument: false unless the variable really holds a bool.
    inline bool UnpackBool(const Variable& arVar)
    {
        if (arVar.VarType.GetRawType() == TypeInfo::kBool)
            return arVar.uiValue != 0;
        return false;
    }
}

namespace BSScript
{
    // Argument auiIndex of the frame as a bool (false when the frame has fewer arguments).
    inline bool GetBoolArg(const StackFrame& arStackFrame, unsigned int auiIndex, unsigned int auiPage)
    {
        if (arStackFrame.uiSize > auiIndex)
            return UnpackBool(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, auiIndex, auiPage));
        return false;
    }
}

typedef void (*NativeBoolBoolStub)(void* apSelf, unsigned int auiStackID, void* apVM, bool abArg1, bool abArg2);

// BSScript::NativeFunction2<StaticFunctionTag,void,bool,bool>::StubHandler<...>::CallStub
bool FUN_1413cbae0(void* apSelf, NativeBoolBoolStub apStub, bool abArg1, bool abArg2, void* apVM,
    unsigned int auiStackID, PapyrusVariable* apRetVal);

namespace BSScript
{
    // src: PC_PDB_2019 (only what this function uses)
    template <class Base, class R, class A1, class A2>
    class NativeFunction2
    {
    protected:
        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID,
            Variable& arRetVal, const StackFrame& arStackFrame) const;

    public:
        char pad08[0x48];
        NativeBoolBoolStub pStub;   // 50
    };

    template <class Base, class R, class A1, class A2>
    bool NativeFunction2<Base, R, A1, A2>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM,
        unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
    {
        unsigned int uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        bool bArg1 = GetBoolArg(arStackFrame, 0, uiPage);
        bool bArg2 = GetBoolArg(arStackFrame, 1, uiPage);
        return FUN_1413cbae0(&arSelf, pStub, bArg1, bArg2, &arVM, auiStackID, (PapyrusVariable*)&arRetVal);
    }

    template bool NativeFunction2<StaticFunctionTag, void, bool, bool>::MarshallAndDispatch(Variable& arSelf,
        Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
        const StackFrame& arStackFrame) const;
}
}   // namespace f4m_1413cd8d0

// @f4 0x1413cd9d0
namespace f4m_1413cd9d0 {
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
bool FUN_1413cb670(void* context, void* target, float first, float second, float third, void* extra, uint32_t mode, void* argument);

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
bool FUN_1413cd9d0(NativeBinding* binding, void* context, void* extra, uint32_t mode, void* argument, VMState* state)
{
    uint32_t offset = FUN_142704000(state->argList, state);
    float first = ReadFloatArgument(state, 0, offset);
    float second = ReadFloatArgument(state, 1, offset);
    float third = ReadFloatArgument(state, 2, offset);
    return FUN_1413cb670(context, binding->target, first, second, third, extra, mode, argument);
}
}   // namespace f4m_1413cd9d0

// @f4 0x1413cdb20
namespace f4m_1413cdb20 {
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

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdb20
template <>
bool NativeFunction3<StaticFunctionTag, void, TESObjectREFR*, float, float >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    TESObjectREFR* arg1 = TypeTraits<TESObjectREFR* >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    float arg2 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    float arg3 = TypeTraits<float >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, TESObjectREFR*, float, float, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413cdb20

// @f4 0x1413cdc70
namespace f4m_1413cdc70 {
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

template <class Base, class R, class A1, class A2, class A3>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef R (*CallbackType)(IVirtualMachine*, uint32_t, void*, A1, A2, A3);

    struct DummyStruct {};

    template <class RetT, class P1, class P2, class P3, int N, class DummyT>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, CallbackType apStub, P1 a1, P2 a2, P3 a3, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arResultValue);
    };

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    CallbackType pStub;
};

// src: PC_PDB_2019 0x1413cdc70
template <>
bool NativeFunction3<StaticFunctionTag, void, bool, bool, bool >::MarshallAndDispatch(
    Variable& arSelf,
    Internal::VirtualMachine& arVM,
    uint32_t auiStackID,
    Variable& arRetVal,
    const StackFrame& arStackFrame) const {
    uint32_t page = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
    bool arg1 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 0, page, arVM);
    bool arg2 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 1, page, arVM);
    bool arg3 = TypeTraits<bool >::GetFromStackFrame(arStackFrame, 2, page, arVM);
    return StubHandler<void, bool, bool, bool, 1, DummyStruct >::CallStub(arSelf, pStub, arg1, arg2, arg3, &arVM, auiStackID, arRetVal);
}

}  // namespace BSScript
}   // namespace f4m_1413cdc70

// @f4 0x1413cdda0
namespace f4m_1413cdda0 {
class Actor;

namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

class StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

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
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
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

template <> struct TypeTraits<float>
{
    static float ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kFloat)
            return arVar.value.f;
        return 0.0f;
    }
    static float GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0.0f;
    }
};

Variable FUN_1413c6270(Actor* apValue, IVirtualMachine& arVM);

// src: PC_PDB_2019 (NativeFunction4)
template <class Self, class R, class A1, class A2, class A3, class A4> class NativeFunction4
{
public:
    typedef R (*Function)(IVirtualMachine*, unsigned int, Self*, A1, A2, A3, A4);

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
    Function pFunction;
};

// src: PC_PDB_2019 0x1413cdda0
template <>
bool NativeFunction4<StaticFunctionTag, Actor*, float, float, float, float>::MarshallAndDispatch(Variable&, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal,
                                                                                               const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    float p1 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    float p2 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    float p3 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 2, uiPage, arVM);
    float p4 = TypeTraits<float>::GetFromStackFrame(arStackFrame, 3, uiPage, arVM);
    Function pFunc = pFunction;
    Variable kResult(FUN_1413c6270(pFunc(&arVM, auiStackID, 0, p1, p2, p3, p4), arVM));
    kResult.Swap(arRetVal);
    return true;
}
} // namespace BSScript
}   // namespace f4m_1413cdda0

// @f4 0x1413cdf60
namespace f4m_1413cdf60 {
// src: PC_PDB_2019 0x1413cdf60
// BSScript::NativeFunction5<StaticFunctionTag, TESObjectREFR*, BGSListForm*, float, float, float, float>::MarshallAndDispatch

struct Stack;
struct VirtualMachine;
struct BGSListForm;
struct TESObjectREFR;

struct Variable
{
    uint64_t varType;
    union
    {
        uint64_t uiValue;
        float fValue;
    };
};

struct StackFrame
{
    Stack* parent;
    StackFrame* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    uint32_t ip;
    Variable self;
    uint32_t size;
    bool instructionsValid;
};

typedef TESObjectREFR* (*NativeCallback)(void* vm, uint32_t stackId, void* tag, BGSListForm* list,
                                         float a, float b, float c, float d);

uint32_t FUN_142704000(Stack* stack, const StackFrame* frame);
Variable* FUN_142704060(Stack* stack, const StackFrame* frame, uint32_t index, uint32_t page);
uint32_t FUN_1404de1a0(const Variable* value);
BGSListForm* FUN_1413cc1d0(const Variable* value, VirtualMachine* vm);
bool FUN_1413cae90(Variable& self, NativeCallback callback, BGSListForm* list, float a, float b, float c,
                   float d, VirtualMachine* vm, uint32_t stackId, Variable& result);

inline float FloatFromVariable(const Variable& argument)
{
    if (FUN_1404de1a0(&argument) == 4)
        return argument.fValue;
    return 0.0f;
}

inline float ExtractFloat(const StackFrame& frame, uint32_t index, uint32_t page)
{
    if (frame.size > index)
        return FloatFromVariable(*FUN_142704060(frame.parent, &frame, index, page));
    return 0.0f;
}

inline BGSListForm* ExtractList(const StackFrame& frame, uint32_t index, uint32_t page, VirtualMachine& vm)
{
    if (frame.size > index)
        return FUN_1413cc1d0(FUN_142704060(frame.parent, &frame, index, page), &vm);
    return 0;
}

struct NativeFunction5
{
    const void* vtable;
    uint64_t metadata[9];
    NativeCallback callback;

    bool FUN_1413cdf60(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal,
                               const StackFrame& arStackFrame) const;
};

bool NativeFunction5::FUN_1413cdf60(Variable& arSelf, VirtualMachine& arVM, uint32_t auiStackID,
                                    Variable& arRetVal, const StackFrame& arStackFrame) const
{
    const uint32_t page = FUN_142704000(arStackFrame.parent, &arStackFrame);
    BGSListForm* const list = ExtractList(arStackFrame, 0, page, arVM);
    const float a = ExtractFloat(arStackFrame, 1, page);
    const float b = ExtractFloat(arStackFrame, 2, page);
    const float c = ExtractFloat(arStackFrame, 3, page);
    const float d = ExtractFloat(arStackFrame, 4, page);
    return FUN_1413cae90(arSelf, callback, list, a, b, c, d, &arVM, auiStackID, arRetVal);
}
}   // namespace f4m_1413cdf60
