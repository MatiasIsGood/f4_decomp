// src/f4staging/f4blk_1413b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <utility>

// @f4 0x1413b8010
namespace f4m_1413b8010 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b8010(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b8010

// @f4 0x1413b8070
namespace f4m_1413b8070 {
struct PapyrusVariable
{
    union
    {
        uint64_t rawType;
        uint32_t type;
    };
    uint64_t value;

    PapyrusVariable()
    {
        rawType = 0;
        type = 0;
        value = 0;
    }
};

extern unsigned int DAT_145a69260;
extern PapyrusVariable DAT_145a69250;
extern "C" void FUN_142bd23c0();
extern "C" int FUN_142936bcc(void (*func)());
extern "C" void* FUN_1413b8230(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b8070)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b8070(void* stack, NativeFunction1413b8070 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b8230(stack, vm);
    if (argument)
        function(vm, stackID, argument);
    else
        succeeded = false;
    if (!(DAT_145a69260 & 1)) {
        DAT_145a69260 |= 1;
        DAT_145a69250.rawType = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(FUN_142bd23c0);
    }
    PapyrusVariable none;
    FUN_1426f0fb0(&none, &DAT_145a69250);
    uint64_t swapped = result->rawType;
    result->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = result->value;
    result->value = swapped;
    FUN_1426f0960(&none);
    return succeeded;
}
}   // namespace f4m_1413b8070

// @f4 0x1413b8150
namespace f4m_1413b8150 {
struct BSScriptValue;

extern "C" void FUN_1426f0fb0(BSScriptValue* self, const BSScriptValue* other);
extern "C" void FUN_1426f0960(BSScriptValue* self);

// A 16-byte script value: the first word is the tagged representation (a small
// immediate value or a tagged pointer) and the second the payload that the tag
// describes.  The destructor and the assignment are the engine's own routines.
// src: reasoned name (tagged script value, tagged-immediate shape in the code)
struct BSScriptValue {
    union {
        uint64_t representation;
        uint32_t type;
    };
    void* payload;

    BSScriptValue() {
        representation = 0;
        type = 0;
        payload = 0;
    }

    BSScriptValue& operator=(const BSScriptValue& other) {
        FUN_1426f0fb0(this, &other);
        return *this;
    }

    void swap(BSScriptValue& other) {
        uint64_t tag = representation;
        uint64_t otherTag = other.representation;
        other.representation = tag;
        void* otherData = other.payload;
        representation = otherTag;
        void* data = payload;
        payload = otherData;
        other.payload = data;
    }

    ~BSScriptValue() { FUN_1426f0960(this); }
};

extern "C" void* FUN_1413b8230(void* a1, void* a4, float value);
extern "C" void FUN_142936bcc(void* registration);

extern "C" BSScriptValue DAT_145a69250;
extern "C" uint32_t DAT_145a69260;
extern "C" uint8_t DAT_142bd23c0;

typedef void (*VisitFunc)(void* context, int mode, void* hit, float value);

// Looks the hit up, reports it through the visitor and hands the caller a copy
// of the cached script value.
extern "C" bool FUN_1413b8150(void* a1, VisitFunc visit, float value, void* a4, int mode,
                              BSScriptValue* out) {
    bool ok = true;
    void* hit = FUN_1413b8230(a1, a4, value);
    if (hit)
        visit(a4, mode, hit, value);
    else
        ok = false;

    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        new (static_cast<void*>(&DAT_145a69250)) BSScriptValue();
        FUN_142936bcc(&DAT_142bd23c0);
    }

    BSScriptValue temp;
    temp = DAT_145a69250;
    temp.swap(*out);
    return ok;
}
}   // namespace f4m_1413b8150

// @f4 0x1413b8230
namespace f4m_1413b8230 {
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
void* FUN_1413b8230(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x86u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x86u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b8230

// @f4 0x1413b82f0
namespace f4m_1413b82f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b82f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b82f0

// @f4 0x1413b8300
namespace f4m_1413b8300 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b8300(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b8300

// @f4 0x1413b8310
namespace f4m_1413b8310 {
class NiObject {
public:
    bool FUN_1413b8310();

    void* vtable;
};

bool NiObject::FUN_1413b8310()
{
    return vtable != 0;
}
}   // namespace f4m_1413b8310

// @f4 0x1413b8320
namespace f4m_1413b8320 {
class BGSSoundCategory;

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
bool FUN_1413b8070(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSSoundCategory, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b8070(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSSoundCategory, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8320

// @f4 0x1413b8380
namespace f4m_1413b8380 {
class BGSSoundCategory;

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

bool FUN_1413b8150(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSSoundCategory, void, float>::Callback callback, float arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? UnpackFloat(FUN_142704060(frame.parent, &frame, 0, page)) : A1();
    return FUN_1413b8150(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSSoundCategory, void, float>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8380

// @f4 0x1413b8420
namespace f4m_1413b8420 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b8420_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b8420_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b8420(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x86, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b8420

// @f4 0x1413b8490
namespace f4m_1413b8490 {
// src: STRING "OutputModel" (the script object type name it passes); reasoned name. It forwards the type id 0x87 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b8490(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x87, "OutputModel");
}
}   // namespace f4m_1413b8490

// @f4 0x1413b84b0
namespace f4m_1413b84b0 {
// src: STRING "TalkingActivator" (the script object type name it passes); reasoned name. It forwards the type id 0x1C and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b84b0(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x1C, "TalkingActivator");
}
}   // namespace f4m_1413b84b0

// @f4 0x1413b84d0
namespace f4m_1413b84d0 {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* FUN_1413b84d0(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace f4m_1413b84d0

// @f4 0x1413b84f0
namespace f4m_1413b84f0 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413b84f0(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413b84f0

// @f4 0x1413b8530
namespace f4m_1413b8530 {
extern void* DAT_1459d9dd0;
void FUN_140c1f0c0(void*, void*, void*);

void FUN_1413b8530(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140c1f0c0(DAT_1459d9dd0, apArg3, apArg3);
}
}   // namespace f4m_1413b8530

// @f4 0x1413b8550
namespace f4m_1413b8550 {
// src: STRING "Terminal" (the script object type name it passes); reasoned name. It forwards the type id 0x37 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b8550(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x37, "Terminal");
}
}   // namespace f4m_1413b8550

// @f4 0x1413b8680
namespace f4m_1413b8680 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8680(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8680

// @f4 0x1413b8700
namespace f4m_1413b8700 {
extern unsigned char* DAT_1458d0800;
void FUN_14010d0b0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8700(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010d0b0(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8700

// @f4 0x1413b8780
namespace f4m_1413b8780 {
extern unsigned char* DAT_1458cf070;
void FUN_14010ced0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8780(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14010ced0(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8780

// @f4 0x1413b8800
namespace f4m_1413b8800 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8800(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8800

// @f4 0x1413b8880
namespace f4m_1413b8880 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8880(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8880

// @f4 0x1413b88f0
namespace f4m_1413b88f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b88f0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413b88f0

// @f4 0x1413b8940
namespace f4m_1413b8940 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b8940(ManagedObject* const& object)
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
}   // namespace f4m_1413b8940

// @f4 0x1413b89a0
namespace f4m_1413b89a0 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void FUN_1400ee6d0(void* database, void** handle);

bool FUN_1413b89a0(void*, void** handle)
{
    FUN_1400ee6d0(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_1413b89a0

// @f4 0x1413b89c0
namespace f4m_1413b89c0 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458d0800;

void FUN_1400ee6d0(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1413b89c0(void* item)
{
    FUN_1400ee6d0(DAT_1458d0800, item);
    return true;
}
}   // namespace f4m_1413b89c0

// @f4 0x1413b89f0
namespace f4m_1413b89f0 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void FUN_140109b50(void* database, void** handle);

bool FUN_1413b89f0(void*, void** handle)
{
    FUN_140109b50(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_1413b89f0

// @f4 0x1413b8a10
namespace f4m_1413b8a10 {
// The engine-wide object the registration is sent to.
extern void* DAT_1458cf070;

void FUN_140109b50(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_1413b8a10(void* item)
{
    FUN_140109b50(DAT_1458cf070, item);
    return true;
}
}   // namespace f4m_1413b8a10

// @f4 0x1413b8a60
namespace f4m_1413b8a60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b8a60(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413b8a60

// @f4 0x1413b8ab0
namespace f4m_1413b8ab0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b8ab0(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1413b8ab0

// @f4 0x1413b8b30
namespace f4m_1413b8b30 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413b8b30(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b8b30

// @f4 0x1413b8b50
namespace f4m_1413b8b50 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413b8b50(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b8b50

// @f4 0x1413b8ba0
namespace f4m_1413b8ba0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9bc58[];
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

NativeFunction* FUN_1413b8ba0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9bc58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b8ba0

// @f4 0x1413b8c30
namespace f4m_1413b8c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b8c30(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b8c30

// @f4 0x1413b8c90
namespace f4m_1413b8c90 {
// BSScript::Variable: 16-byte Papyrus VM value, raw type word at +0 and the
// payload at +8. The destructor is FUN_1426f0960 (src: modding community,
// F4SE/CommonLibF4 BSScript::Variable).
class Variable
{
public:
    union
    {
        uint64_t m_raw;      // +0: type word plus its padding, exchanged as one unit
        uint32_t m_type;     // +0
    };
    union
    {
        uint64_t m_raw;
        void* m_ptr;
        int32_t m_int;
        float m_float;
        bool m_bool;
    } m_value;               // +8
};

extern Variable DAT_145a69250;       // default value used by this dispatch path
extern unsigned int DAT_145a69260;   // one-shot construction flag for it

extern void* FUN_1413b8d70(void* base, void* key);
extern void FUN_1426f0fb0(Variable* dest, const Variable* src);
extern void FUN_1426f0960(Variable* self);
extern void DAT_142bd23c0();         // exit-time destructor of DAT_145a69250
extern int FUN_142936bcc(void (*callback)());

// src: reasoned name (static-function dispatch helper; callback lookup and
// default-result copy, no RTTI provenance)
bool FUN_1413b8c90(void* base, void (*callback)(void*, unsigned int, void*), void* key, unsigned int flags, Variable* result)
{
    bool done = true;
    void* found = FUN_1413b8d70(base, key);
    if (found)
        callback(key, flags, found);
    else
        done = false;

    if ((DAT_145a69260 & 1) == 0)
    {
        unsigned int guard = DAT_145a69260;
        DAT_145a69250.m_raw = 0;
        DAT_145a69250.m_type = 0;
        DAT_145a69250.m_value.m_raw = 0;
        DAT_145a69260 = guard | 1;
        FUN_142936bcc(&DAT_142bd23c0);
    }

    Variable packed;
    packed.m_raw = 0;
    packed.m_type = 0;
    packed.m_value.m_raw = 0;
    FUN_1426f0fb0(&packed, &DAT_145a69250);

    std::swap(result->m_raw, packed.m_raw);
    std::swap(packed.m_value.m_raw, result->m_value.m_raw);
    FUN_1426f0960(&packed);
    return done;
}
}   // namespace f4m_1413b8c90

// @f4 0x1413b8d70
namespace f4m_1413b8d70 {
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
void* FUN_1413b8d70(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0x37u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0x37u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b8d70

// @f4 0x1413b8e30
namespace f4m_1413b8e30 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b8e30(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b8e30

// @f4 0x1413b8e40
namespace f4m_1413b8e40 {
class NiObject {
public:
    bool FUN_1413b8e40();

    void* vtable;
};

bool NiObject::FUN_1413b8e40()
{
    return vtable != 0;
}
}   // namespace f4m_1413b8e40

// @f4 0x1413b8e50
namespace f4m_1413b8e50 {
class BGSTerminal;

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
bool FUN_1413b8c90(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSTerminal, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b8c90(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSTerminal, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b8e50

// @f4 0x1413b8eb0
namespace f4m_1413b8eb0 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413b8eb0_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413b8eb0_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413b8eb0(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0x37, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413b8eb0

// @f4 0x1413b8f20
namespace f4m_1413b8f20 {
// src: STRING "TextureSet" (the script object type name it passes); reasoned name. It forwards the type id 0x9 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b8f20(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x9, "TextureSet");
}
}   // namespace f4m_1413b8f20

// @f4 0x1413b8f40
namespace f4m_1413b8f40 {
// src: STRING "VoiceType" (the script object type name it passes); reasoned name. It forwards the type id 0x65 and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413b8f40(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x65, "VoiceType");
}
}   // namespace f4m_1413b8f40

// @f4 0x1413b8f60
namespace f4m_1413b8f60 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1413b8f60(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1413b8f60

// @f4 0x1413b8f80
namespace f4m_1413b8f80 {
void FUN_141b45660();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &FUN_141b45660;
}

bool FUN_1413b8f80(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace f4m_1413b8f80

// @f4 0x1413b8fc0
namespace f4m_1413b8fc0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_1413b8fc0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1413b8fc0

// @f4 0x1413b8fd0
namespace f4m_1413b8fd0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b8fd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b8fd0
