// src/f4staging/f4blk_1413a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1413a3020
namespace f4m_1413a3020 {
class Actor;
class BGSAction;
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
BGSAction* FUN_14139f350(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139e280(BSScript::Variable& baseValue, void* callback, BGSAction* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, BGSAction*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSAction* arg1 = 0 < frame.size ? FUN_14139f350(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_14139e280(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a3020

// @f4 0x1413a3100
namespace f4m_1413a3100 {
class Actor;
class BGSAssociationType;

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
Actor* FUN_14139f290(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSAssociationType* FUN_14139f410(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139e350(BSScript::Variable& baseValue, void* callback, BGSAssociationType* arg1, Actor* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, BGSAssociationType*, Actor*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSAssociationType* arg1 = 0 < frame.size ? FUN_14139f410(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    Actor* arg2 = 1 < frame.size ? FUN_14139f290(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_14139e350(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a3100

// @f4 0x1413a31e0
namespace f4m_1413a31e0 {
class Actor;
class SpellItem;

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
SpellItem* FUN_14139fa10(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139e760(BSScript::Variable& baseValue, void* callback, SpellItem* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction2<Actor, bool, SpellItem*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    SpellItem* arg1 = 0 < frame.size ? FUN_14139fa10(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_14139e760(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a31e0

// @f4 0x1413a32d0
namespace f4m_1413a32d0 {
class Actor;
class TESIdleForm;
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
TESIdleForm* FUN_14139fd10(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139eab0(BSScript::Variable& baseValue, void* callback, TESIdleForm* arg1, TESObjectREFR* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<Actor, bool, TESIdleForm*, TESObjectREFR*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESIdleForm* arg1 = 0 < frame.size ? FUN_14139fd10(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESObjectREFR* arg2 = 1 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_14139eab0(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a32d0

// @f4 0x1413a33b0
namespace f4m_1413a33b0 {
class Actor;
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
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139ec50(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 4 ? v->value.f : 0.0f;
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
bool BSScript::NativeFunction2<Actor, bool, TESObjectREFR*, float>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    float arg2 = 1 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 1, page)) : 0.0f;
    return FUN_14139ec50(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413a33b0

// @f4 0x1413a34a0
namespace f4m_1413a34a0 {
class Actor;
class BGSHeadPart;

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
BGSHeadPart* FUN_14139f4d0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_14139cd30(BSScript::Variable& baseValue, void* callback, BGSHeadPart* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, BGSHeadPart*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSHeadPart* arg1 = 0 < frame.size ? FUN_14139f4d0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    return FUN_14139cd30(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413a34a0

// @f4 0x1413a35d0
namespace f4m_1413a35d0 {
class Actor;
class TESForm;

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
bool FUN_14139d960(BSScript::Variable& baseValue, void* callback, TESForm* arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, TESForm*, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESForm* arg1 = 0 < frame.size ? FUN_14139fc50(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    return FUN_14139d960(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413a35d0

// @f4 0x1413a3700
namespace f4m_1413a3700 {
class Actor;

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
bool FUN_14139df10(BSScript::Variable& baseValue, void* callback, bool arg1, bool arg2, bool arg3, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline bool UnpackBool(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 5 ? (v->value.raw != 0) : false;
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
bool BSScript::NativeFunction3<Actor, void, bool, bool, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    bool arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : false;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    bool arg3 = 2 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 2, page)) : false;
    return FUN_14139df10(baseValue, callback, arg1, arg2, arg3, vm, stackID, result);
}
}   // namespace f4m_1413a3700

// @f4 0x1413a3830
namespace f4m_1413a3830 {
struct BSFixedString_1413a3830 { const char* data; };

struct Variable_1413a3830 {
    uint64_t type;
    union {
        int32_t intVal;
        float floatVal;
        uint8_t boolVal;
        uint64_t raw;
    };
};

struct StackFrame_1413a3830 {
    void* parent;
    uint8_t pad8[0x30];
    uint32_t size;
};

struct NativeFunction_1413a3830 {
    uint8_t pad0[0x50];
    void* callback;

    bool MarshallAndDispatch(
        Variable_1413a3830& self,
        void* vm,
        uint32_t stackId,
        Variable_1413a3830& outResult,
        const StackFrame_1413a3830& frame) const;
};

extern "C" {
uint32_t FUN_142704000(void* parent, const StackFrame_1413a3830* frame);
const Variable_1413a3830* FUN_142704060(void* parent, const StackFrame_1413a3830* frame, uint32_t idx, uint32_t baseIdx);
extern BSFixedString_1413a3830 DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void (*DAT_142b57d10)();
const BSFixedString_1413a3830* FUN_1426ef030(const Variable_1413a3830* var);
void FUN_141b41d40(BSFixedString_1413a3830* dst, const char* src);
int FUN_142936bcc(void (*fn)());
uint32_t FUN_1404de1a0(const Variable_1413a3830* var);
bool FUN_14139c650(Variable_1413a3830* self, void* callback, const BSFixedString_1413a3830* a0, bool a1, bool a2, bool a3, void* vm, uint32_t stackId, Variable_1413a3830* outResult);
}

static inline const BSFixedString_1413a3830* UnpackString_1413a3830(const StackFrame_1413a3830& frame, uint32_t idx, uint32_t baseIdx) {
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

static inline bool UnpackBool_1413a3830(const StackFrame_1413a3830& frame, uint32_t idx, uint32_t baseIdx) {
    if (idx < frame.size) {
        const Variable_1413a3830* v = FUN_142704060(frame.parent, &frame, idx, baseIdx);
        if (FUN_1404de1a0(v) == 5) {
            return v->raw != 0;
        }
    }
    return false;
}

// Marshals script arguments from the stack frame and dispatches to the native function stub.
// src: PC_PDB_2019 0x1413a3830
bool NativeFunction_1413a3830::MarshallAndDispatch(
    Variable_1413a3830& self,
    void* vm,
    uint32_t stackId,
    Variable_1413a3830& outResult,
    const StackFrame_1413a3830& frame) const
{
    uint32_t baseIdx = FUN_142704000(frame.parent, &frame);
    const BSFixedString_1413a3830* a0 = UnpackString_1413a3830(frame, 0, baseIdx);
    bool a1 = UnpackBool_1413a3830(frame, 1, baseIdx);
    bool a2 = UnpackBool_1413a3830(frame, 2, baseIdx);
    bool a3 = UnpackBool_1413a3830(frame, 3, baseIdx);
    return FUN_14139c650(&self, this->callback, a0, a1, a2, a3, vm, stackId, &outResult);
}
}   // namespace f4m_1413a3830

// @f4 0x1413a39d0
namespace f4m_1413a39d0 {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;  // 08
};

struct ObjectTypePointer
{
    ObjectTypeInfo* object;

    void Release()
    {
        ObjectTypeInfo* current = object;
        if (current && !_InterlockedDecrement(&current->refCount))
            delete current;
    }
};

struct TypeInfo
{
    union
    {
        uint64_t raw;
        uint32_t rawType;
    };

    TypeInfo(uint32_t type) : raw(0) { rawType = type; }

    bool IsComplex() const { return rawType >= 0x12; }
    bool IsSimpleArray() const { return rawType >= 0xb && rawType <= 0x11; }
    bool IsArray() const
    {
        return IsSimpleArray() || (IsComplex() && (raw & 1) != 0);
    }
    void SetArray()
    {
        if (!IsArray())
        {
            if (IsComplex())
                raw |= 1;
            else
                rawType = IsSimpleArray() ? rawType : rawType + 10;
        }
    }
};

TypeInfo FUN_1426fcb40(const ObjectTypePointer& type, bool isArray);

class TypeLookup
{
public:
    virtual ~TypeLookup();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual bool GetObjectTypeInfo(uint32_t formType, ObjectTypePointer& type);
};

// Returns the array type of the script object type registered for form type 0x41.
TypeInfo FUN_1413a39d0(TypeLookup* lookup)
{
    ObjectTypePointer type;
    type.object = 0;
    TypeInfo info = lookup->GetObjectTypeInfo(0x41, type) ? FUN_1426fcb40(type, false) : TypeInfo(1);
    type.Release();
    TypeInfo result = info;
    result.SetArray();
    return result;
}
}   // namespace f4m_1413a39d0

// @f4 0x1413a3a90
namespace f4m_1413a3a90 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3a90(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 25, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3a90

// @f4 0x1413a3b10
namespace f4m_1413a3b10 {
struct ScriptObject;
struct ScriptContext;

struct ScriptObjectDispatch
{
    void (*destroy)(ScriptObject*, uint32_t);
};

struct ScriptObject
{
    const ScriptObjectDispatch* dispatch;
    long references;
};

struct ScriptContextDispatch
{
    const void* inheritedMethods[9];
    bool (*getObject)(ScriptContext*, uint32_t, ScriptObject**);
};

struct ScriptContext
{
    const ScriptContextDispatch* dispatch;
};

union ScriptValue
{
    uint64_t encoded;
    uint32_t type;
};

ScriptValue* FUN_1426fcb40(ScriptValue* value, ScriptObject* const* object, bool borrowed);

ScriptValue* FUN_1413a3b10(ScriptValue* result, ScriptContext* context)
{
    ScriptObject* object = 0;
    ScriptValue objectValue;
    ScriptValue emptyValue;
    const ScriptValue* selected;
    if (context->dispatch->getObject(context, 6, &object))
    {
        selected = FUN_1426fcb40(&objectValue, &object, false);
    }
    else
    {
        emptyValue.encoded = 0;
        emptyValue.type = 1;
        selected = &emptyValue;
    }
    *result = *selected;

    ScriptObject* acquired = object;
    if (acquired && !_InterlockedDecrement(&acquired->references))
        acquired->dispatch->destroy(acquired, 1);

    return result;
}
}   // namespace f4m_1413a3b10

// @f4 0x1413a3b90
namespace f4m_1413a3b90 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3b90(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 127, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3b90

// @f4 0x1413a3c10
namespace f4m_1413a3c10 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3c10(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 15, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3c10

// @f4 0x1413a3c90
namespace f4m_1413a3c90 {
struct RefCountedValue
{
    struct Dispatch
    {
        void (*Destroy)(RefCountedValue*, unsigned int);
    };

    Dispatch* dispatch;
    long references;

    void Release()
    {
        if (_InterlockedDecrement(&references) == 0)
            dispatch->Destroy(this, 1);
    }
};

struct ValueReader
{
    struct Dispatch
    {
        void* otherOperations[9];
        bool (*Read)(ValueReader*, unsigned int, RefCountedValue**);
    };

    Dispatch* dispatch;
};

struct TaggedValue
{
    union
    {
        uint64_t representation;
        uint32_t kind;
    };
};

TaggedValue* FUN_1426fcb40(TaggedValue* result, RefCountedValue* const* value, bool borrowed);

TaggedValue* FUN_1413a3c90(TaggedValue* result, ValueReader* reader)
{
    RefCountedValue* value = 0;
    TaggedValue converted;
    TaggedValue fallback;
    const TaggedValue* selected;
    if (reader->dispatch->Read(reader, 4, &value))
    {
        selected = FUN_1426fcb40(&converted, &value, false);
    }
    else
    {
        fallback.representation = 0;
        fallback.kind = 1;
        selected = &fallback;
    }

    *result = *selected;
    if (value)
        value->Release();
    return result;
}
}   // namespace f4m_1413a3c90

// @f4 0x1413a3d10
namespace f4m_1413a3d10 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3d10(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 128, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3d10

// @f4 0x1413a3d90
namespace f4m_1413a3d90 {
struct ObjectType
{
    virtual void Destroy(uint32_t flags);
    long referenceCount;

    void Release()
    {
        if (_InterlockedDecrement(&referenceCount) == 0)
            Destroy(1);
    }
};

struct ObjectTypePtr
{
    ObjectType* pointer;

    void Release()
    {
        ObjectType* type = pointer;
        if (type)
            type->Release();
    }
};

struct ScriptType
{
    union
    {
        uint64_t value;
        uint32_t primitive;
    };

    explicit ScriptType(uint32_t kind) : value(0)
    {
        primitive = kind;
    }
};

struct TypeRegistry
{
    typedef bool (*FindType)(TypeRegistry*, uint32_t, ObjectTypePtr*);
    static const size_t FindTypeSlot = 0x48 / sizeof(FindType);
    const FindType* vtable;

    bool Find(uint32_t formType, ObjectTypePtr* result)
    {
        return vtable[FindTypeSlot](this, formType, result);
    }
};

ScriptType FUN_1426fcb40(const ObjectTypePtr& type, bool isArray);

ScriptType FUN_1413a3d90(TypeRegistry* registry)
{
    ObjectTypePtr registeredType = { 0 };
    ScriptType result = registry->Find(0x5f, &registeredType)
        ? FUN_1426fcb40(registeredType, false)
        : ScriptType(1);
    registeredType.Release();
    return result;
}
}   // namespace f4m_1413a3d90

// @f4 0x1413a3e10
namespace f4m_1413a3e10 {
class Ref_1413a3e10
{
public:
    virtual void* DeletingDtor(uint32_t flags);
    volatile long refCount;     // 0x08
};

struct Result_1413a3e10
{
    union
    {
        uint64_t raw;
        uint32_t type;
    };

    Result_1413a3e10() {}
    Result_1413a3e10(uint32_t t) { raw = 0; type = t; }
    Result_1413a3e10(const Result_1413a3e10& o) { raw = o.raw; }
    Result_1413a3e10& operator=(const Result_1413a3e10& o) { raw = o.raw; return *this; }
};

Result_1413a3e10* FUN_1426fcb40(Result_1413a3e10* out, Ref_1413a3e10** in, int flag);

class Source_1413a3e10
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool Get(uint32_t id, Ref_1413a3e10** out);
};

Result_1413a3e10 FUN_1413a3e10(Source_1413a3e10* src)
{
    Ref_1413a3e10* ref = 0;
    Result_1413a3e10 tmp;
    Result_1413a3e10 one;
    Result_1413a3e10* p;
    if (src->Get(9, &ref))
        p = FUN_1426fcb40(&tmp, &ref, 0);
    else
    {
        one.raw = 0;
        p = &one;
        one.type = 1;
    }
    Result_1413a3e10 result(*p);
    Ref_1413a3e10* r = ref;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
        r->DeletingDtor(1);
    return result;
}
}   // namespace f4m_1413a3e10

// @f4 0x1413a3e90
namespace f4m_1413a3e90 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3e90(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 101, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3e90

// @f4 0x1413a3f10
namespace f4m_1413a3f10 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3f10(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 25, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3f10

// @f4 0x1413a3f90
namespace f4m_1413a3f90 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413a3f90(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 83, &p)) {
        src = FUN_1426fcb40(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace f4m_1413a3f90
