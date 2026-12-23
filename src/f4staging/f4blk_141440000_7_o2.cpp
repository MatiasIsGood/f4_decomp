// src/f4staging/f4blk_141440000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x1414470d0
namespace f4m_1414470d0 {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void FUN_1426e3bc0(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void FUN_1414470d0(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x2c, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_1414470d0

// @f4 0x141447430
namespace f4m_141447430 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141447430(void* apArg1, int apArg2)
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
}   // namespace f4m_141447430

// @f4 0x141447490
namespace f4m_141447490 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, bool aligned);

struct ScriptObject
{
    void FUN_14270dc70();
    ScriptObject* FUN_141447490(uint32_t deleteFlags);
};

ScriptObject* ScriptObject::FUN_141447490(uint32_t deleteFlags)
{
    FUN_14270dc70();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141447490

// @f4 0x141447590
namespace f4m_141447590 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1412c87b0: looks up the item for a context and hands it to a callback with one extra float; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* FUN_141447770(ItemSource* source, void* context);

bool FUN_141447590(ItemSource* source, ItemCallback callback, void* extra, void* secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_141447770(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_141447590

// @f4 0x141447690
namespace f4m_141447690 {
void FUN_141446ea0(void* apThis);

void* FUN_141447690(void* apThis)
{
	FUN_141446ea0(apThis);
	return apThis;
}
}   // namespace f4m_141447690

// @f4 0x1414476b0
namespace f4m_1414476b0 {
struct ScriptObjectRef_1414476b0 {
    void* obj;
};

struct HandlePolicy_1414476b0 {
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

extern HandlePolicy_1414476b0* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1414476b0* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1414476b0(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2c)
void* UnpackScriptForm_1414476b0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1414476b0(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x2cu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x2cu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1414476b0

// @f4 0x141447770
namespace f4m_141447770 {
struct ScriptObjectRef_141447770 {
    void* obj;
};

struct HandlePolicy_141447770 {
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

extern HandlePolicy_141447770* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_141447770* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_141447770(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x2b)
void* UnpackScriptForm_141447770(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_141447770(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x2bu, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x2bu, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_141447770

// @f4 0x141447830
namespace f4m_141447830 {
// Papyrus (BSScript) stack frame of a native call: owning stack first, argument count at +0x38.  src: reasoned name
struct BSScriptStackFrame {
    void* parent;
    uint8_t unk08[0x30];
    uint32_t size;
};

// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* FUN_142704060(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* FUN_1414476b0(void* variable, void* out);

// src: reasoned name: fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* UnpackStackFrameArgument_141447830(BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint, void* out)
{
    if (index < frame->size) {
        return FUN_1414476b0(FUN_142704060(frame->parent, frame, index, pageHint), out);
    }
    return nullptr;
}
}   // namespace f4m_141447830

// @f4 0x141447870
namespace f4m_141447870 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141447870(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141447870

// @f4 0x141447880
namespace f4m_141447880 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_141447880(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_141447880

// @f4 0x141447890
namespace f4m_141447890 {
class NiObject {
public:
    bool FUN_141447890();

    void* vtable;
};

bool NiObject::FUN_141447890()
{
    return vtable != 0;
}
}   // namespace f4m_141447890

// @f4 0x1414478a0
namespace f4m_1414478a0 {
class TESAmmo;
class TESObjectWEAP;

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
bool FUN_1414474f0(BSScript::Variable& baseValue, BSScript::NativeFunction0<TESObjectWEAP, TESAmmo*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1414474f0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<TESObjectWEAP, TESAmmo*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1414478a0

// @f4 0x141447900
namespace f4m_141447900 {
class TESAmmo;
class TESObjectREFR;
class TESObjectWEAP;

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
TESObjectREFR* FUN_14139fdd0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
TESAmmo* FUN_1414476b0(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool FUN_141447590(BSScript::Variable& baseValue, void* callback, TESObjectREFR* arg1, TESAmmo* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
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
bool BSScript::NativeFunction2<TESObjectWEAP, void, TESObjectREFR*, TESAmmo*>::MarshallAndDispatch(
    BSScript::Variable& baseValue,
    BSScript::IVirtualMachine& vm,
    uint32_t stackID,
    BSScript::Variable& result,
    const BSScript::StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    TESObjectREFR* arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : nullptr;
    TESAmmo* arg2 = 1 < frame.size ? FUN_1414476b0(FUN_142704060(frame.parent, &frame, 1, page), vm) : nullptr;
    return FUN_141447590(baseValue, callback, arg1, arg2, vm, stackID, result);
}
}   // namespace f4m_141447900

// @f4 0x1414479e0
namespace f4m_1414479e0 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_1414479e0(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 44, &p)) {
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
}   // namespace f4m_1414479e0

// @f4 0x141447a60
namespace f4m_141447a60 {
extern "C" uint64_t* FUN_1426fcb40(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* FUN_141447a60(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 44, &p)) {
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
}   // namespace f4m_141447a60

// @f4 0x141447ae0
namespace f4m_141447ae0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141447ae0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141447ae0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141447ae0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x2c, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141447ae0

// @f4 0x141447b40
namespace f4m_141447b40 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _141447b40_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _141447b40_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_141447b40(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x2b, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141447b40

// @f4 0x141447bc0
namespace f4m_141447bc0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141447bc0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141447bc0

// @f4 0x141447c10
namespace f4m_141447c10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141447c10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141447c10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141447c10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry141447c10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141447c10(void* context, Entry141447c10** item)
{
    EntryManager141447c10* manager = DAT_1458cd0a0;
    Entry141447c10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141447c10

// @f4 0x141447c70
namespace f4m_141447c70 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141447c70(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141447c70

// @f4 0x141447ca0
namespace f4m_141447ca0 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141447ca0(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141447ca0

// @f4 0x141447cc0
namespace f4m_141447cc0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_141447cc0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_141447cc0

// @f4 0x141447cf0
namespace f4m_141447cf0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_141447cf0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_141447cf0

// @f4 0x141447d20
namespace f4m_141447d20 {
// src: reasoned layout: the looked-up record keeps a pointer at +0x30
struct Record_141447d20 {
    void* unk00[6];
    void* value;  // 30
};

Record_141447d20* FUN_14071a080(void* key);

// src: reasoned; looks up the third argument and returns the record's +0x30 pointer, or null. Name unknown.
void* FUN_141447d20(void* unused0, void* unused1, void* key)
{
    Record_141447d20* record = FUN_14071a080(key);
    return record ? record->value : 0;
}
}   // namespace f4m_141447d20

// @f4 0x141447d50
namespace f4m_141447d50 {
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

// Reports entry 82 as "Package".  src: STRING "Package"
void FUN_141447d50(Holder* holder)
{
    holder->sink->Report(82, "Package");
}
}   // namespace f4m_141447d50

// @f4 0x141447f40
namespace f4m_141447f40 {
struct Record_141447f40
{
    unsigned char unknown[0x70];
    unsigned __int64 value;
};

unsigned __int64 FUN_141447f40(void*, void*, const Record_141447f40* self)
{
    return self->value;
}
}   // namespace f4m_141447f40
