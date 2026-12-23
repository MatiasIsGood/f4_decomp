// src/f4staging/f4blk_1413b0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>

// @f4 0x1413b7030
namespace f4m_1413b7030 {
class BGSScene;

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
bool FUN_1413b6b60(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b6b60(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSScene, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b7030

// @f4 0x1413b7090
namespace f4m_1413b7090 {
class BGSScene;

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
bool FUN_1413b6d20(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSScene, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b6d20(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSScene, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b7090

// @f4 0x1413b70f0
namespace f4m_1413b70f0 {
class BGSScene;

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

bool FUN_1413b6c40(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSScene, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackBool(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413b6c40(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSScene, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b70f0

// @f4 0x1413b71a0
namespace f4m_1413b71a0 {
class BGSScene;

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
bool FUN_1413b6de0(BSScript::Variable& baseValue, void* callback, unsigned int arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline uint32_t UnpackUInt(const BSScript::Variable* v) {
    return FUN_1404de1a0(v) == 3 ? (v->value.i < 0 ? 0 : v->value.i) : 0;
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BGSScene, bool, unsigned int>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    uint32_t arg1 = 0 < frame.size ? UnpackUInt(FUN_142704060(frame.parent, &frame, 0, page)) : 0u;
    return FUN_1413b6de0(baseValue, callback, arg1, vm, stackID, result);
}
}   // namespace f4m_1413b71a0

// @f4 0x1413b7250
namespace f4m_1413b7250 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b7250_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b7250_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b7250(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x7e, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b7250

// @f4 0x1413b72c0
namespace f4m_1413b72c0 {
// Same code as 0x1413f1340 (matched). Original name unknown.

void FUN_140737430(void* a_target, float a_value);

void FUN_1413b72c0(void* a_context, void* a_source, void* a_target, float a_value)
{
	FUN_140737430(a_target, a_value);
}
}   // namespace f4m_1413b72c0

// @f4 0x1413b72e0
namespace f4m_1413b72e0 {
// Same code as 0x1413f1340 (matched). Original name unknown.

void FUN_140737620(void* a_target, float a_value);

void FUN_1413b72e0(void* a_context, void* a_source, void* a_target, float a_value)
{
	FUN_140737620(a_target, a_value);
}
}   // namespace f4m_1413b72e0

// @f4 0x1413b7300
namespace f4m_1413b7300 {
// src: STRING "ShaderParticleGeometry" (the script object type name it passes); reasoned name. It forwards the type id 0x3B and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b7300(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x3B, "ShaderParticleGeometry");
}
}   // namespace f4m_1413b7300

// @f4 0x1413b74f0
namespace f4m_1413b74f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9b968[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413b74f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9b968;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413b74f0

// @f4 0x1413b75a0
namespace f4m_1413b75a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b75a0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b75a0

// @f4 0x1413b7600
namespace f4m_1413b7600 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413b7600: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : complexTypeInfo(0) {}

        uint32_t rawType;
        void* complexTypeInfo;
    } data;
};

class Variable;
void FUN_1426f0fb0(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void FUN_1426f0960(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : varType(0) { value.p = 0; }
    Variable(const Variable& source) : varType(0) { value.p = 0; FUN_1426f0fb0(this, &source); }
    ~Variable() { FUN_1426f0960(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = varType;
        varType = other.varType;
        other.varType = type;
        void* p = value.p;
        value.p = other.value.p;
        other.value.p = p;
    }

    TypeInfo varType;
    union
    {
        void* p;
    } value;
};

extern uint32_t DAT_145a69260;   // guard bit of the empty value
extern Variable DAT_145a69250;   // the empty value
void FUN_142bd23c0();            // its destructor, run at exit
int FUN_142936bcc(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((DAT_145a69260 & 1) == 0)
    {
        DAT_145a69260 |= 1;
        new (&DAT_145a69250) Variable;
        FUN_142936bcc(FUN_142bd23c0);
    }
    return DAT_145a69250;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* FUN_1413b76e0(ItemSource* source, void* context);

bool FUN_1413b7600(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1413b76e0(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413b7600

// @f4 0x1413b76e0
namespace f4m_1413b76e0 {
struct ScriptObjectRef_1412c7e30 {
    void* obj;
};

struct HandlePolicy_1412c7e30 {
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

extern HandlePolicy_1412c7e30* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c7e30* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c7e30(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x93)
void* FUN_1413b76e0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x3bu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x3bu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b76e0

// @f4 0x1413b77a0
namespace f4m_1413b77a0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b77a0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b77a0

// @f4 0x1413b77b0
namespace f4m_1413b77b0 {
class NiObject {
public:
    bool FUN_1413b77b0();

    void* vtable;
};

bool NiObject::FUN_1413b77b0()
{
    return vtable != 0;
}
}   // namespace f4m_1413b77b0

// @f4 0x1413b77c0
namespace f4m_1413b77c0 {
class BGSShaderParticleGeometryData;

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

bool FUN_1413b7600(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSShaderParticleGeometryData, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413b7600(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSShaderParticleGeometryData, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b77c0

// @f4 0x1413b7860
namespace f4m_1413b7860 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b7860_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b7860_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b7860(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x3b, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b7860

// @f4 0x1413b78d0
namespace f4m_1413b78d0 {
struct EventSource;
struct SourceScope {
    uint64_t unk00;
};
void FUN_141aee0e0(SourceScope* scope, EventSource* source);
void FUN_141aee0f0(SourceScope* scope, void* a, void* b);

struct SourceOwnerBase {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct EventSource {
    uint64_t unk00;
};

struct SourceOwner : SourceOwnerBase, EventSource {
};

// Opens a scope on owner's event source and fires it with no arguments.
void FUN_1413b78d0(void* unused1, void* unused2, SourceOwner* owner) {
    SourceScope scope;
    FUN_141aee0e0(&scope, owner);
    FUN_141aee0f0(&scope, 0, 0);
}
}   // namespace f4m_1413b78d0

// @f4 0x1413b7910
namespace f4m_1413b7910 {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* FUN_141aee0e0(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee
extern "C" void FUN_141aee160(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name
//
// The unused first two parameters are what put the live argument in r8; the
// 8-byte local is then allocated in r8's home slot (`lea rcx,[rsp+0x40]`).
void FUN_1413b7910(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    FUN_141aee0e0(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    FUN_141aee160(&kWrapper, NULL, NULL);
}
}   // namespace f4m_1413b7910

// @f4 0x1413b7950
namespace f4m_1413b7950 {
// Stores the pointer into the wrapper.  src: traced callee
extern "C" void* FUN_141aee0e0(void* pWrapper, void* pValue);

// Finishes the wrapper operation.  src: traced callee (sibling of
// FUN_141aee160)
extern "C" void FUN_141aee1d0(void* pWrapper, void* pUnused, void* pFlags);

// The single-pointer wrapper built on the stack.  src: reasoned name
struct Wrapper {
    void* m_pValue;   // +0x00
};

// Builds the wrapper from the third argument and finishes it.
// src: reasoned name (sibling of 0x1413b7910; differs only in the finisher)
void FUN_1413b7950(void* pUnused1, void* pUnused2, void* pArgument)
{
    Wrapper kWrapper;

    FUN_141aee0e0(&kWrapper, pArgument ? (void*)((char*)pArgument + 0x30) : NULL);
    FUN_141aee1d0(&kWrapper, NULL, NULL);
}
}   // namespace f4m_1413b7950

// @f4 0x1413b7990
namespace f4m_1413b7990 {
// Stores the object pointer in the holder.  src: reasoned name
extern "C" void* FUN_141aee0e0(void* aHolder, void* aObject);

// Applies the holder's state to its object.  src: reasoned name
extern "C" void FUN_141aee240(void* aHolder, unsigned char aFlag, unsigned short aMode);

// The temporary holder.  src: reasoned name
struct Holder
{
    void* m_pObject;  // 0x00
};

// Builds a temporary reference to the owner's sub-object.
// src: reasoned name
void FUN_1413b7990(void* a1, void* a2, void* a3)
{
    Holder holder;
    FUN_141aee0e0(&holder, a3 != NULL ? (char*)a3 + 0x30 : NULL);
    FUN_141aee240(&holder, 0, 0);
}
}   // namespace f4m_1413b7990

// @f4 0x1413b79d0
namespace f4m_1413b79d0 {
struct Object_1413b79d0;

struct Object_1413b79d0
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void FUN_141aee0e0(void*, void*, Object_1413b79d0*);
void FUN_141aee320(void*, float);

void FUN_1413b79d0(void* apArg1, void* apArg2, Object_1413b79d0* apArg3, float apArg4)
{
    __int64 tmp;
    void* value;
    if (apArg3 != 0)
    {
        value = &apArg3->m30;
    }
    else
    {
        value = 0;
    }
    FUN_141aee0e0(&tmp, value, apArg3);
    FUN_141aee320(&tmp, apArg4);
}
}   // namespace f4m_1413b79d0

// @f4 0x1413b7a10
namespace f4m_1413b7a10 {
// Interface part of the holder, at offset 0x30.
struct Target1413b7a10 {
    void* vtbl;
};

struct Holder1413b7a10 {
    char pad00[0x30];
    Target1413b7a10 target;
};

// Small handle built on the stack around a target.
struct TargetHandle1413b7a10 {
    void* ref;

    void FUN_141aee0e0(Target1413b7a10* target);
    void FUN_141aee370(float value);
};

// Wraps the holder's target in a handle (none for a null holder) and passes the value to it.
// src: reasoned (FUN_ placeholder until the owning class is known)
void FUN_1413b7a10(void* unused0, void* unused1, Holder1413b7a10* holder, float value)
{
    TargetHandle1413b7a10 handle;
    handle.FUN_141aee0e0(holder ? &holder->target : 0);
    handle.FUN_141aee370(value);
}
}   // namespace f4m_1413b7a10

// @f4 0x1413b7a50
namespace f4m_1413b7a50 {
// src: STRING "SoundCategory" (the script object type name it passes); reasoned name. It forwards the type id 0x86 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b7a50(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x86, "SoundCategory");
}
}   // namespace f4m_1413b7a50

// @f4 0x1413b7e70
namespace f4m_1413b7e70 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9ba38[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413b7e70(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9ba38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b7e70

// @f4 0x1413b7ef0
namespace f4m_1413b7ef0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9bb18[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = DAT_146a8c9c0; DAT_146a8c9c0 = auiContext; }
	~ContextScope() { DAT_146a8c9c0 = uiSaved; }
};
struct ParamArray
{
	Param* pData;
	Param& operator[](unsigned int i) { return pData[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kReturn;
	ParamArray kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* FUN_1413b7ef0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9bb18;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413b7ef0

// @f4 0x1413b7fb0
namespace f4m_1413b7fb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b7fb0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b7fb0
