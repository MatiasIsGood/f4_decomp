// src/f4staging/f4blk_1412c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <intrin.h>

// @f4 0x1412c8030
namespace f4m_1412c8030 {
// FUN_1412c8030: when a_index is within range, looks up the element and hands a_arg to it;
// otherwise returns 0.

struct ElementStore;
struct IndexedElement;

IndexedElement* FUN_142704060(ElementStore* a_store, void* a_owner, uint32_t a_index, uint32_t a_flags);
int FUN_1412c7ef0(IndexedElement* a_element, void* a_arg);

struct IndexedOwner
{
    int FUN_1412c8030(uint32_t a_index, uint32_t a_flags, void* a_arg);

    ElementStore* store;
    unsigned char pad08[0x30];
    uint32_t count;
};

int IndexedOwner::FUN_1412c8030(uint32_t a_index, uint32_t a_flags, void* a_arg)
{
    if (a_index < count) {
        return FUN_1412c7ef0(FUN_142704060(store, this, a_index, a_flags), a_arg);
    }
    return 0;
}
}   // namespace f4m_1412c8030

// @f4 0x1412c8090
namespace f4m_1412c8090 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1412c8090(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1412c8090

// @f4 0x1412c80a0
namespace f4m_1412c80a0 {
struct Self1412c80a0 {
    void* value;
};

// src: reasoned — true when the pointer field is non-null
bool FUN_1412c80a0(Self1412c80a0* self)
{
    return self->value != 0;
}
}   // namespace f4m_1412c80a0

// @f4 0x1412c80b0
namespace f4m_1412c80b0 {
class BGSInstanceNamingRules;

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
const BGSInstanceNamingRules* FUN_1412c7ef0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1412c7ce0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::Callback callback, const BGSInstanceNamingRules* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1412c7ef0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1412c7ce0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSInstanceNamingRules, void, const BGSInstanceNamingRules*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1412c80b0

// @f4 0x1412c8200
namespace f4m_1412c8200 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1412c8200_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8200_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1412c8200(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x93, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412c8200

// @f4 0x1412c8260
namespace f4m_1412c8260 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1412c8260_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8260_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1412c8260(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x93, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412c8260

// @f4 0x1412c82d0
namespace f4m_1412c82d0 {
// Same code as 0x1413f1340 (matched). Original name unknown.

void FUN_140c8dbc0(void* a_target, float a_value);

void FUN_1412c82d0(void* a_context, void* a_source, void* a_target, float a_value)
{
	FUN_140c8dbc0(a_target, a_value);
}
}   // namespace f4m_1412c82d0

// @f4 0x1412c82f0
namespace f4m_1412c82f0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_140c8dcc0(void*, void*, void*);

void FUN_1412c82f0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140c8dcc0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1412c82f0

// @f4 0x1412c8300
namespace f4m_1412c8300 {
// src: STRING "SoundCategorySnapshot" (the script object type name it passes); reasoned name. It forwards the type id 0x98 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1412c8300(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x98, "SoundCategorySnapshot");
}
}   // namespace f4m_1412c8300

// @f4 0x1412c84d0
namespace f4m_1412c84d0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d8def8[];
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

NativeFunction* FUN_1412c84d0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d8def8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1412c84d0

// @f4 0x1412c8550
namespace f4m_1412c8550 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d8de28[];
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

NativeFunction* FUN_1412c8550(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d8de28;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1412c8550

// @f4 0x1412c8610
namespace f4m_1412c8610 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_1412c8610(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1412c8610

// @f4 0x1412c8670
namespace f4m_1412c8670 {
struct Obj { uint8_t unknown0[8]; };
struct Cache;
extern int DAT_1438cce00;
extern Cache DAT_1438cc980;
void FUN_141b0f450(Cache* cache, int* state);
void FUN_141b0f2e0(Cache* cache, void* entry, int flag);
void FUN_14270dc70(Obj* self);

// Runs the base destructor and optionally returns the object to the cache.
Obj* FUN_1412c8670(Obj* self, int flag)
{
    FUN_14270dc70(self);
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_1412c8670

// @f4 0x1412c86d0
namespace f4m_1412c86d0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1412c86d0: looks up the item for a context and hands it to a callback; then the script result is reset to a
// copy of the empty value (a static built on first use). Returns false when no item is found.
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item);

Item* FUN_1412c8890(ItemSource* source, void* context);

bool FUN_1412c86d0(ItemSource* source, ItemCallback callback, void* context, uint32_t argument, Variable* result)
{
    bool found = true;
    Item* item = FUN_1412c8890(source, context);
    if (item)
        callback(context, argument, item);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1412c86d0

// @f4 0x1412c87b0
namespace f4m_1412c87b0 {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, float extra);

Item* FUN_1412c8890(ItemSource* source, void* context);

bool FUN_1412c87b0(ItemSource* source, ItemCallback callback, float extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_1412c8890(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1412c87b0

// @f4 0x1412c8890
namespace f4m_1412c8890 {
struct ScriptObjectRef_1412c8890 {
    void* obj;
};

struct HandlePolicy_1412c8890 {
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

extern HandlePolicy_1412c8890* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1412c8890* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1412c8890(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x98)
void* UnpackScriptForm_1412c8890(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c8890(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x98u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x98u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1412c8890

// @f4 0x1412c8950
namespace f4m_1412c8950 {
char* FUN_142704060(char*, char*, uint32_t, uint32_t);
uint32_t FUN_1404de1a0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_1412c8950(char* arg0, uint32_t arg1, uint32_t arg2)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    if (arg1 < value1) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        char* result3 = FUN_142704060(value2, arg0, arg1, arg2);
        uint32_t result4 = FUN_1404de1a0(result3);
        if (result4 == 4) {
            float value5 = *reinterpret_cast<float*>((result3 + 0x8));
            return value5;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_1412c8950

// @f4 0x1412c89b0
namespace f4m_1412c89b0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1412c89b0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1412c89b0

// @f4 0x1412c89c0
namespace f4m_1412c89c0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1412c89c0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1412c89c0

// @f4 0x1412c89d0
namespace f4m_1412c89d0 {
class NiObject {
public:
    bool FUN_1412c89d0();

    void* vtable;
};

bool NiObject::FUN_1412c89d0()
{
    return vtable != 0;
}
}   // namespace f4m_1412c89d0

// @f4 0x1412c89e0
namespace f4m_1412c89e0 {
class BGSSoundCategorySnapshot;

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
bool FUN_1412c86d0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategorySnapshot, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1412c86d0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSSoundCategorySnapshot, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1412c89e0

// @f4 0x1412c8a40
namespace f4m_1412c8a40 {
class BGSSoundCategorySnapshot;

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

bool FUN_1412c87b0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategorySnapshot, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1412c87b0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundCategorySnapshot, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1412c8a40

// @f4 0x1412c8ae0
namespace f4m_1412c8ae0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1412c8ae0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1412c8ae0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1412c8ae0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x98, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1412c8ae0

// @f4 0x1412c8d80
namespace f4m_1412c8d80 {
class RefCountedBase
{
public:
	virtual void DeletingDestructor(uint32_t a_flags);  // 00

	void IncRef() { _InterlockedIncrement(&refCount); }
	void DecRef()
	{
		if (_InterlockedDecrement(&refCount) == 0)
			DeletingDestructor(1);
	}

	long refCount;  // 08
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(const BSTSmartPointer& a_rhs)
	{
		T* newPtr = a_rhs.ptr;
		T* old = ptr;
		if (newPtr != old) {
			if (newPtr)
				newPtr->IncRef();
			ptr = newPtr;
			if (old)
				old->DecRef();
		}
		return *this;
	}

	T* ptr;
};

class IStorage
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);  // 20
};

struct GlobalData
{
	uint8_t                         unk00;
	uint8_t                         unk01[0xAF];
	BSTSmartPointer<RefCountedBase> unkB0;  // B0
};

extern GlobalData* DAT_1458d3308;

class Loader
{
public:
	bool FUN_1412c8d80(IStorage* a_storage);

	uint32_t                        unk00;  // 00
	uint32_t                        unk04;  // 04
	uint32_t                        unk08;  // 08
	BSTSmartPointer<RefCountedBase> unk10;  // 10
};

bool Loader::FUN_1412c8d80(IStorage* a_storage)
{
	bool result;
	uint32_t first;
	if (a_storage->Read(4, &first) == 0) {
		unk04 = first;
		uint32_t second;
		if (a_storage->Read(4, &second) == 0) {
			unk08 = second;
			result = true;
		} else {
			result = false;
		}
	} else {
		result = false;
	}
	unk10 = DAT_1458d3308->unkB0;
	return result;
}
}   // namespace f4m_1412c8d80
