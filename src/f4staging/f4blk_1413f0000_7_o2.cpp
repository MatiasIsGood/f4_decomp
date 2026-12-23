// src/f4staging/f4blk_1413f0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>
#include <stdint.h>
#include <utility>

// @f4 0x1413f7030
namespace f4m_1413f7030 {
class TESNPC;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f6850(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, unsigned int>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6850(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, unsigned int>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7030

// @f4 0x1413f7090
namespace f4m_1413f7090 {
class Actor;
class TESNPC;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f6910(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, Actor*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6910(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, Actor*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7090

// @f4 0x1413f70f0
namespace f4m_1413f70f0 {
class BGSListForm;
class TESNPC;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f69b0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, BGSListForm*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f69b0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, BGSListForm*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f70f0

// @f4 0x1413f7150
namespace f4m_1413f7150 {
class TESClass;
class TESNPC;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f6a50(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, TESClass*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6a50(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, TESClass*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7150

// @f4 0x1413f71b0
namespace f4m_1413f71b0 {
class TESNPC;
class TESRace;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f6af0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, TESRace*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6af0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, TESRace*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f71b0

// @f4 0x1413f7210
namespace f4m_1413f7210 {
class TESNPC;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f6d70(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESNPC, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f6d70(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESNPC, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7210

// @f4 0x1413f7270
namespace f4m_1413f7270 {
class TESNPC;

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

inline bool UnpackBool(BSScript::Variable* variable)
{
    return FUN_1404de1a0(variable) == 5 ? variable->value.raw != 0 : false;
}

bool FUN_1413f6c90(BSScript::Variable& baseValue, BSScript::NativeFunction1<TESNPC, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413f6c90(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<TESNPC, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7270

// @f4 0x1413f7320
namespace f4m_1413f7320 {
class BGSOutfit;
class TESNPC;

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
BGSOutfit* FUN_14139f650(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_1413f6b90(BSScript::Variable& baseValue, void* callback, BGSOutfit* arg1, bool arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESNPC, void, BGSOutfit*, bool>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    BGSOutfit* arg1 = 0 < frame.size ? FUN_14139f650(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    bool arg2 = 1 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 1, page)) : false;
    return FUN_1413f6b90(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_1413f7320

// @f4 0x1413f7420
namespace f4m_1413f7420 {
// Pair struct (8B qword-zero forms).
struct E1413f7420 {
    int a;
    int b;
};

// 10-virtual class so Slot9 sits at vtable+0x48.
class V9_1413f7420 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual bool Slot9(int, void*);
};

// Release target: vptr + refc@8, slot0(int).
class Rel1413f7420 {
public:
    virtual void Slot0(int);
    long refc;
};

extern E1413f7420* FUN_1426fcb40(E1413f7420*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1413f7420 {
public:
    E1413f7420 f00;         // +0x00 result store

    Cls1413f7420* FUN_1413f7420(V9_1413f7420* p2);
};

Cls1413f7420* Cls1413f7420::FUN_1413f7420(V9_1413f7420* p2)
{
    uint64_t slot = 0;
    bool ok = p2->Slot9(13, &slot);
    E1413f7420* src;
    if (ok) {
        E1413f7420 dst;
        src = FUN_1426fcb40(&dst, &slot, 0);
    } else {
        uint64_t e = 0;
        src = (E1413f7420*)&e;
        src->a = 1;
    }
    uint64_t rel = slot;
    f00 = *src;
    if (rel) {
        if (_InterlockedDecrement(&((Rel1413f7420*)rel)->refc) == 0) {
            ((Rel1413f7420*)rel)->Slot0(1);
        }
    }
    return this;
}
}   // namespace f4m_1413f7420

// @f4 0x1413f74a0
namespace f4m_1413f74a0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1413f74a0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 94, &p)) {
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
}   // namespace f4m_1413f74a0

// @f4 0x1413f7520
namespace f4m_1413f7520 {
// Pair struct (8B qword-zero forms).
struct E1413f7520 {
    int a;
    int b;
};

// 10-virtual class so Slot9 sits at vtable+0x48.
class V9_1413f7520 {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual bool Slot9(int, void*);
};

// Release target: vptr + refc@8, slot0(int).
class Rel1413f7520 {
public:
    virtual void Slot0(int);
    long refc;
};

extern E1413f7520* FUN_1426fcb40(E1413f7520*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls1413f7520 {
public:
    E1413f7520 f00;         // +0x00 result store

    Cls1413f7520* FUN_1413f7520(V9_1413f7520* p2);
};

Cls1413f7520* Cls1413f7520::FUN_1413f7520(V9_1413f7520* p2)
{
    uint64_t slot = 0;
    bool ok = p2->Slot9(13, &slot);
    E1413f7520* src;
    if (ok) {
        E1413f7520 dst;
        src = FUN_1426fcb40(&dst, &slot, 0);
    } else {
        uint64_t e = 0;
        src = (E1413f7520*)&e;
        src->a = 1;
    }
    uint64_t rel = slot;
    f00 = *src;
    if (rel) {
        if (_InterlockedDecrement(&((Rel1413f7520*)rel)->refc) == 0) {
            ((Rel1413f7520*)rel)->Slot0(1);
        }
    }
    return this;
}
}   // namespace f4m_1413f7520

// @f4 0x1413f75c0
namespace f4m_1413f75c0 {
void FUN_140149720(void *object, unsigned int flag, bool enabled, bool update);

void FUN_1413f75c0(void *object, bool enabled)
{
    if (enabled)
        FUN_140149720(object, 2, false, true);
    FUN_140149720(object, 0x800, enabled, true);
}
}   // namespace f4m_1413f75c0

// @f4 0x1413f7610
namespace f4m_1413f7610 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413f7610_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413f7610_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413f7610(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x2d, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413f7610

// @f4 0x1413f7680
namespace f4m_1413f7680 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 27 as "Activator".  src: STRING "Activator"
void FUN_1413f7680(Holder* holder)
{
    holder->sink->Report(27, "Activator");
}
}   // namespace f4m_1413f7680

// @f4 0x1413f76a0
namespace f4m_1413f76a0 {
extern unsigned DAT_1467347b4;                     // _tls_index
extern "C" __declspec(thread) int DAT_146a8c9c0;   // current allocation tag
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern const char DAT_142c7ad68[];                 // "Activator"
extern const char DAT_142da6250[];                 // "IsRadio"
extern const unsigned char DAT_142da6198[];

extern "C" void* FUN_141b0efd0(void* aPool, unsigned aSize, unsigned aAlign, bool aClear);
extern "C" void FUN_141b0f450(void* aBuffer, void* aFence);
extern "C" void FUN_14270da50(void* self, const char* aName, const char* aObjectName, bool aStatic, int aUserFlags);
extern "C" void FUN_1413f77c0();

namespace BSScript
{
struct IVirtualMachine;

struct IVirtualMachineVtbl
{
    char pad0[0xd8];
    void (__fastcall* BindNativeMethod)(IVirtualMachine* self, void* method);
    char padE0[8];
    void (__fastcall* SetCallableFromTasklets)(IVirtualMachine* self, const char* objectName, const char* methodName, bool callable);
};

struct IVirtualMachine
{
    IVirtualMachineVtbl* vftable;
};
} // namespace BSScript

template <class T, class Policy>
struct BSTSmartPointer
{
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

union TypeInfo // src: PDB 1.10.155
{
    unsigned __int64 bits;
    unsigned int rawType;
};

struct NativeFunction // src: PDB 1.10.155
{
    const void* vftable;       // 0x00
    char pad08[0x20];
    TypeInfo retType;          // 0x28
    char pad30[0x20];
    void (*stub)();            // 0x50
};

// Saves the thread-local allocation tag for the scope.  // src: PDB 1.10.155
struct AllocationTagScope
{
    int saved;
    AllocationTagScope(int tag) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = tag; }
};

struct TagRestore
{
    int saved;
    TagRestore() : saved(DAT_146a8c9c0) {}
    ~TagRestore() { DAT_146a8c9c0 = saved; }
};

namespace GameScript
{
void BindTESObjectACTIToScript(BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> const& apVM) // src: PC_PDB_2019 0x1413f76a0
{
    AllocationTagScope scope(23);

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);

    NativeFunction* method = (NativeFunction*)FUN_141b0efd0(DAT_1438cc980, 0x58, 0, false);
    if (method != nullptr)
    {
        FUN_14270da50(method, DAT_142da6250, DAT_142c7ad68, false, 0);
        TypeInfo returnType;
        returnType.bits = 0;
        returnType.rawType = 5;
        method->vftable = DAT_142da6198;
        method->stub = &FUN_1413f77c0;
        {
            TagRestore restore;
            method->retType = returnType;
        }
    }
    else
    {
        method = nullptr;
    }

    apVM.pPtr->vftable->BindNativeMethod(apVM.pPtr, method);
    apVM.pPtr->vftable->SetCallableFromTasklets(apVM.pPtr, DAT_142c7ad68, DAT_142da6250, true);
    DAT_146a8c9c0 = scope.saved;
}
} // namespace GameScript
}   // namespace f4m_1413f76a0

// @f4 0x1413f77c0
namespace f4m_1413f77c0 {
struct Record_1413f77c0
{
    unsigned char unknown[0x140];
    unsigned short value;
};

unsigned FUN_1413f77c0(void*, void*, const Record_1413f77c0* self)
{
    return (self->value >> 4) & 1;
}
}   // namespace f4m_1413f77c0

// @f4 0x1413f77d0
namespace f4m_1413f77d0 {
extern char DAT_142da6198;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_14270da50(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedTag() { DAT_146a8c9c0 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* FUN_1413f77d0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142da6198;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_1413f77d0

// @f4 0x1413f7860
namespace f4m_1413f7860 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413f7860(void* apArg1, int apArg2)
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
}   // namespace f4m_1413f7860

// @f4 0x1413f78c0
namespace f4m_1413f78c0 {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413f78c0
{
	TypeInfo_1413f78c0() {}
	explicit TypeInfo_1413f78c0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t FUN_1404de1a0() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f78c0
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit Variable_1413f78c0(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413f78c0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~Variable_1413f78c0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.FUN_1404de1a0() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f78c0& operator=(Variable_1413f78c0&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413f78c0 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413f7980(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413f78c0(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable_1413f78c0& arRetValue)
{
	Actor* pSelf = FUN_1413f7980(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f78c0 kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f78c0

// @f4 0x1413f7980
namespace f4m_1413f7980 {
struct ScriptObjectRef_1413f7980 {
    void* obj;
};

struct HandlePolicy_1413f7980 {
    virtual void Slot0();
    virtual bool IsHandleObjectAvailable(uint32_t typeId, uint64_t handle);
    virtual void Slot2();
    virtual bool HandleIsType(uint64_t handle);
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern HandlePolicy_1413f7980* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413f7980* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413f7980(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x1b)
void* UnpackScriptForm_1413f7980(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413f7980(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x1bu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x1bu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413f7980

// @f4 0x1413f7a40
namespace f4m_1413f7a40 {
class TESFile {
public:
    bool FUN_1413f7a40();

    void* vtable;

    uint8_t pad8[0x48];
    void* handle;
};

bool TESFile::FUN_1413f7a40()
{
    return handle != 0;
}
}   // namespace f4m_1413f7a40

// @f4 0x1413f7a50
namespace f4m_1413f7a50 {
class NiObject {
public:
    bool FUN_1413f7a50();

    void* vtable;
};

bool NiObject::FUN_1413f7a50()
{
    return vtable != 0;
}
}   // namespace f4m_1413f7a50

// @f4 0x1413f7a60
namespace f4m_1413f7a60 {
class TESObjectACTI;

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

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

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
bool FUN_1413f78c0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectACTI, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413f78c0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectACTI, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413f7a60

// @f4 0x1413f7ac0
namespace f4m_1413f7ac0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413f7ac0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413f7ac0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413f7ac0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x1b, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413f7ac0

// @f4 0x1413f7b30
namespace f4m_1413f7b30 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 29 as "Armor".  src: STRING "Armor"
void FUN_1413f7b30(Holder* holder)
{
    holder->sink->Report(29, "Armor");
}
}   // namespace f4m_1413f7b30

// @f4 0x1413f7b50
namespace f4m_1413f7b50 {
// Receives named entries by id.  src: reasoned name
struct Sink {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Report(uint32_t id, const char* name) = 0;  // vtable +0x38
};

struct Holder {
    Sink* sink;
};

// Reports entry 30 as "Book".  src: STRING "Book"
void FUN_1413f7b50(Holder* holder)
{
    holder->sink->Report(30, "Book");
}
}   // namespace f4m_1413f7b50

// @f4 0x1413f7b70
namespace f4m_1413f7b70 {
void FUN_1403b5740(char*, bool);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413f7b70(char* arg0, char* arg1, char* arg2, uint8_t arg3)
{
    bool value1 = arg3 == 0;
    FUN_1403b5740(arg2, value1);
}
}   // namespace f4m_1413f7b70

// @f4 0x1413f7b90
namespace f4m_1413f7b90 {
struct Form {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t formType;
};

Form* FUN_1403b3220(void* key);

// FUN_1413f7b90: looks up a form by its third argument and returns it only when its type is 0x2d.  src: reasoned name (placeholder kept)
Form* FUN_1413f7b90(void* unused1, void* unused2, void* key)
{
    Form* result = 0;
    Form* form = FUN_1403b3220(key);
    if (form && form->formType == 0x2d)
        result = form;
    return result;
}
}   // namespace f4m_1413f7b90

// @f4 0x1413f7bc0
namespace f4m_1413f7bc0 {
struct Form_1413f7bc0
{
    char pad00[0x1a];
    uint8_t type;
};

Form_1413f7bc0* FUN_1403b3220(void* id);

Form_1413f7bc0* FUN_1413f7bc0(void* a, void* b, void* id)
{
    Form_1413f7bc0* result = 0;
    Form_1413f7bc0* form = FUN_1403b3220(id);
    if (form && form->type == 0xe)
        result = form;
    return result;
}
}   // namespace f4m_1413f7bc0

// @f4 0x1413f7bf0
namespace f4m_1413f7bf0 {
namespace BSScript { class IVirtualMachine; }
class TESObjectCELL;
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIncludeBuffered);
};
extern TES* tes;

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Cell)
bool mem_Cell_IsLoaded(BSScript::IVirtualMachine*, unsigned int, TESObjectCELL* apCell)
{
    return tes->IsCellLoaded(apCell, false);
}

}
}   // namespace f4m_1413f7bf0

// @f4 0x1413f7c10
namespace f4m_1413f7c10 {
uint8_t FUN_1400f73a0(char*, char*, uint32_t);
void FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);
void FUN_1403b32d0(char*, uint32_t, uint32_t);
extern char* DAT_145aa4288;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_1413f7c10(char* arg0, uint32_t arg1, char* arg2)
{
    char* value1 = DAT_145aa4288;
    uint8_t result2 = FUN_1400f73a0(value1, arg2, 0);
    if (result2 != 0) {
        FUN_141359110(arg2, "is loaded or buffered to be loaded - resetting will be postponed and odd things may happen", arg0, arg1, 0x1);
    }
    uint32_t value5 = arg1 | 0xffffffff;
    FUN_1403b32d0(arg2, value5, 0);
}
}   // namespace f4m_1413f7c10

// @f4 0x1413f7c80
namespace f4m_1413f7c80 {
extern "C" void FUN_1403b0640(void* self, uint32_t color);
extern "C" void FUN_1403b0660(void* self, uint32_t color);

static inline uint8_t ClampComponent_1413f7c80(uint32_t value)
{
    return (uint8_t)(value > 255u ? 255u : value);
}

// src: PC_PDB_2019 0x1413f7c80
void FUN_1413f7c80(void* apVM, uint32_t auiStackID, void* apSelf,
                   uint32_t arg1, uint32_t arg2, uint32_t arg3,
                   uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
    uint32_t firstColor = (uint32_t)ClampComponent_1413f7c80(arg2) * 0x100;
    firstColor |= (uint32_t)ClampComponent_1413f7c80(arg3) * 0x10000;
    firstColor |= ClampComponent_1413f7c80(arg1);
    FUN_1403b0640(apSelf, firstColor);

    uint32_t secondColor = (uint32_t)ClampComponent_1413f7c80(arg5) * 0x100;
    secondColor |= (uint32_t)ClampComponent_1413f7c80(arg6) * 0x10000;
    secondColor |= ClampComponent_1413f7c80(arg4);
    return FUN_1403b0660(apSelf, secondColor);
}
}   // namespace f4m_1413f7c80

// @f4 0x1413f7d70
namespace f4m_1413f7d70 {
struct VirtualObject {
  virtual void Unknown00();
  virtual void Unknown08();
  virtual void Unknown10();
  virtual void Unknown18();
  virtual void Unknown20();
  virtual void Unknown28();
  virtual void Unknown30();
  virtual void GetName(int value, const char *text);
};

void FUN_1413f7d70(void *object) {
  VirtualObject *nested = *reinterpret_cast<VirtualObject **>(object);
  nested->GetName(0x3f, "Cell");
}
}   // namespace f4m_1413f7d70

// @f4 0x1413f7d90
namespace f4m_1413f7d90 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t DAT_146a8c9c0; // allocation context of the current thread

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142da62c8[];
void FUN_1413f7b70();
NativeFunction* FUN_1413f8e20(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413f7b90();
NativeFunction* FUN_1413f8d40(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413f7bc0();
extern const void* const DAT_142da6528[];
void DAT_1413f8570();
void DAT_1413f8580();
void DAT_1413f7bf0();
extern const void* const DAT_142da6608[];
void FUN_1413f7c10();
NativeFunction* FUN_1413f91a0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void DAT_1413f8590();
NativeFunction* FUN_1413f90a0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void DAT_1413f85b0();
NativeFunction* FUN_1413f93f0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413f7c80();
extern const void* const DAT_142da6938[];
void FUN_1413f7d20();
extern const void* const DAT_142da6a08[];
void DAT_1413f85d0();
void DAT_1413f85f0();

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, isStatic, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, isStatic, callback, dispatch, result, first, second) : 0;
}

void FUN_1413f7d90(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewFunction1("EnableFastTravel", "Cell", false, FUN_1413f7b70, DAT_142da62c8, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413f8e20, "GetActorOwner", "Cell", FUN_1413f7b90, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413f8d40, "GetFactionOwner", "Cell", FUN_1413f7bc0, machine));
    machine->BindNativeMethod(NewFunction0("IsAttached", "Cell", false, DAT_1413f8570, DAT_142da6528, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsInterior", "Cell", false, DAT_1413f8580, DAT_142da6528, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("IsLoaded", "Cell", false, DAT_1413f7bf0, DAT_142da6528, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction0("Reset", "Cell", false, FUN_1413f7c10, DAT_142da6608, ScriptType::kNone));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413f91a0, "SetActorOwner", "Cell", DAT_1413f8590, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413f90a0, "SetFactionOwner", "Cell", DAT_1413f85b0, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413f93f0, "SetFogColor", "Cell", FUN_1413f7c80, machine));
    machine->BindNativeMethod(NewFunction2("SetFogPlanes", "Cell", false, FUN_1413f7d20, DAT_142da6938, ScriptType::kNone, ScriptType::kFloat, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction1("SetFogPower", "Cell", false, DAT_1413f85d0, DAT_142da6a08, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction1("SetPublic", "Cell", false, DAT_1413f85f0, DAT_142da62c8, ScriptType::kNone, ScriptType::kBoolean));

    context.Leave();
}
}   // namespace f4m_1413f7d90
