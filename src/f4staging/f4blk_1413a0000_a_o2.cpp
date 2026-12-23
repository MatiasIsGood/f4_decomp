// src/f4staging/f4blk_1413a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x1413aa040
namespace f4m_1413aa040 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413aa040(void* apArg1, int apArg2)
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
}   // namespace f4m_1413aa040

// @f4 0x1413aa140
namespace f4m_1413aa140 {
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
extern "C" void* FUN_1413aa320(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413aa140)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413aa140(void* stack, NativeFunction1413aa140 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413aa320(stack, vm);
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
}   // namespace f4m_1413aa140

// @f4 0x1413aa220
namespace f4m_1413aa220 {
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
extern "C" void* FUN_1413aa320(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413aa220)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413aa220(void* stack, NativeFunction1413aa220 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413aa320(stack, vm);
    if (argument)
        function(vm, stackID, argument, object);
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
}   // namespace f4m_1413aa220

// @f4 0x1413aa300
namespace f4m_1413aa300 {
void FUN_1413a99f0(void* apThis);

void* FUN_1413aa300(void* apThis)
{
	FUN_1413a99f0(apThis);
	return apThis;
}
}   // namespace f4m_1413aa300

// @f4 0x1413aa320
namespace f4m_1413aa320 {
struct ScriptObjectRef_1413aa320 {
    void* obj;
};

struct HandlePolicy_1413aa320 {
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

extern HandlePolicy_1413aa320* DAT_14671e578;
extern uint32_t FUN_1404de1a0(const void* var);
extern ScriptObjectRef_1413aa320* FUN_1426ef0f0(const void* var);
extern uint64_t FUN_1426ec110(void* obj);

static inline bool IsObjectType_1413aa320(const void* var) {
    return FUN_1404de1a0(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0xa2)
void* UnpackScriptForm_1413aa320(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1413aa320(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xa2u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xa2u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413aa320

// @f4 0x1413aa3e0
namespace f4m_1413aa3e0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413aa3e0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413aa3e0

// @f4 0x1413aa3f0
namespace f4m_1413aa3f0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413aa3f0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413aa3f0

// @f4 0x1413aa400
namespace f4m_1413aa400 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413aa400(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413aa400

// @f4 0x1413aa410
namespace f4m_1413aa410 {
class NiObject {
public:
    bool FUN_1413aa410();

    void* vtable;
};

bool NiObject::FUN_1413aa410()
{
    return vtable != 0;
}
}   // namespace f4m_1413aa410

// @f4 0x1413aa420
namespace f4m_1413aa420 {
class BGSLocAlias;
class BGSLocation;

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
bool FUN_1413aa0a0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocAlias, BGSLocation*>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413aa0a0(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSLocAlias, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413aa420

// @f4 0x1413aa480
namespace f4m_1413aa480 {
class BGSLocAlias;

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
bool FUN_1413aa140(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413aa140(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSLocAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413aa480

// @f4 0x1413aa4e0
namespace f4m_1413aa4e0 {
class BGSLocAlias;
class BGSLocation;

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
BGSLocation* FUN_1413a90c0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413aa220(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocAlias, void, BGSLocation*>::Callback callback, BGSLocation* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_1413a90c0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413aa220(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSLocAlias, void, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413aa4e0

// @f4 0x1413aa580
namespace f4m_1413aa580 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413aa580_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413aa580_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413aa580(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xa2, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413aa580

// @f4 0x1413aa5f0
namespace f4m_1413aa5f0 {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};

struct BGSLocation;
struct BGSKeyword;

extern char DAT_142d8dce0;

void FUN_1403810b0(BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword);
void FUN_1413abc70(ScriptVirtualMachine* machine, const char* message, uint32_t stackId, uint32_t severity);
void FUN_14270a120(ErrorMessage* message);
void FUN_14270a140(ErrorMessage* message);
void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);

void FUN_1413aa5f0(ScriptVirtualMachine* machine, uint32_t stackId, BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword)
{
    if (!linkedLocation || !location) {
    FixedString name;
    ErrorMessage message;
    FUN_14270a120(&message);
    message.vtable = &DAT_142d8dce0;
    message.text = "Cannot link to None Location";
    FUN_141b41ca0(&name);
    void** machineTable = machine->vtable;
    reinterpret_cast<void (*)(ScriptVirtualMachine*, ErrorMessage*, uint32_t, uint32_t)>(machineTable[60])(machine, &message, stackId, 2);
    FUN_141b41e60(&name);
    FUN_14270a140(&message);    } else if (!keyword) {
        FUN_1413abc70(machine, "Cannot link locations with None Keyword", stackId, 2);
    } else {
        FUN_1403810b0(location, linkedLocation, keyword);
    }
}
}   // namespace f4m_1413aa5f0

// @f4 0x1413aa840
namespace f4m_1413aa840 {
class BGSLocationRefType;

namespace SpecialRefMetaData {
enum FLAG {
    kDead = 0  // src: alive-count binding tests for an unset flag.
};
}

class BGSLocation {
public:
    // src: PC_PDB_2019 0x14037ff60
    unsigned int GetRefTypeFlagValueCount(BGSLocationRefType* refType, SpecialRefMetaData::FLAG flag,
                                          bool value, unsigned int* total, bool includeUnloaded);
};

extern const char DAT_142d99690[];

namespace BSScript {
struct ErrorMessageVTable;

// src: RTTI
struct ICachedErrorMessage {
    const ErrorMessageVTable* vtable;
};
}

extern const BSScript::ErrorMessageVTable DAT_142d8dce0;

void FUN_14270a120(BSScript::ICachedErrorMessage* message);
void FUN_14270a140(BSScript::ICachedErrorMessage* message);
void FUN_141b41ca0(const char** cache);
void FUN_141b41e60(const char** cache);

namespace BSScript {
namespace Internal {
// src: RTTI
template <class T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    T text;
    const char* cachedMessage;

    void Initialize(const ErrorMessageVTable& dispatch, T message)
    {
        FUN_14270a120(this);
        vtable = &dispatch;
        text = message;
        FUN_141b41ca0(&cachedMessage);
    }

    void Destroy()
    {
        FUN_141b41e60(&cachedMessage);
        FUN_14270a140(this);
    }
};
}

class ErrorLogger {
public:
    enum Severity {
        kError = 2  // src: severity used for an invalid script argument.
    };
};

// src: PC_PDB_2019 0x1413aa840
class IVirtualMachine {
public:
    // src: PC_PDB_2019 0x14273fc70
    void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                 ErrorLogger::Severity severity) const
    {
        typedef void (*PostError)(const IVirtualMachine*, const ICachedErrorMessage&, unsigned int,
                                  ErrorLogger::Severity);
        const size_t postErrorForStack = 60;
        reinterpret_cast<PostError>(vtable[postErrorForStack])(this, message, stackID, severity);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
};

}

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413aa840
unsigned int mem_Location_GetRefTypeAliveCount(BSScript::IVirtualMachine* vm, unsigned int stackID,
                                               BGSLocation* location, BGSLocationRefType* refType)
{
    unsigned int count = 0;
    if (refType) {
        count = location->GetRefTypeFlagValueCount(refType, SpecialRefMetaData::kDead, false, nullptr, true);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message;
        message.Initialize(DAT_142d8dce0, DAT_142d99690);
        vm->PostCachedErrorToLogger(message, stackID, BSScript::ErrorLogger::kError);
        message.Destroy();
    }
    return count;
}
}
}
}   // namespace f4m_1413aa840

// @f4 0x1413aacc0
namespace f4m_1413aacc0 {
// GameScript::`anonymous namespace'::mem_Location_IsLinkedLocation  // src: PC_PDB_2019 0x1413aacc0
// Reports whether two locations are linked for a Papyrus script call.

// CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

struct BGSLocation;
struct BGSKeyword;

extern "C" {
extern const unsigned char DAT_142d8dce0[];
extern const char DAT_142d996f8[];  // "Cannot evaluate links for None Location"
extern const char DAT_142d99720[];  // "Cannot evaluate links for None Keyword"
void FUN_14270a120(CachedErrorMessage* self);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void FUN_14270a140(CachedErrorMessage* self);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void FUN_141b41ca0(BSFixedString* self);       // BSFixedString ctor  // src: PDB 1.10.155
void FUN_141b41e60(BSFixedString* self);       // BSFixedString dtor  // src: PDB 1.10.155
void FUN_141394710(IVirtualMachine* self, const char* text, unsigned int stackId, int severity);
bool FUN_140381530(BGSLocation* self, BGSLocation* other, BGSKeyword* keyword);
}

namespace {

bool mem_Location_IsLinkedLocation(IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
                                   BGSLocation* arg1, BGSKeyword* arg2)  // src: PC_PDB_2019 0x1413aacc0
{
    bool result = false;
    if (arg1 == nullptr || apSelf == nullptr)
    {
        CachedErrorMessage msg;
        FUN_14270a120(&msg);
        msg.vftable = DAT_142d8dce0;
        msg.Message = DAT_142d996f8;
        FUN_141b41ca0(&msg.sCachedValue);

        // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
        ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
            apVM, &msg, auiStackID, 2);

        FUN_141b41e60(&msg.sCachedValue);
        FUN_14270a140(&msg);
    }
    else if (arg2 == nullptr)
    {
        FUN_141394710(apVM, DAT_142d99720, auiStackID, 2);
    }
    else
    {
        result = FUN_140381530(apSelf, arg1, arg2);
    }
    return result;
}

}  // namespace
}   // namespace f4m_1413aacc0

// @f4 0x1413aae60
namespace f4m_1413aae60 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};


struct Location;
struct BGSKeyword;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;

void FUN_14037fe10(Location* object, BGSKeyword* keyword, float data);
void FUN_14270a120(CachedErrorMessageBase* object);
void FUN_14270a140(CachedErrorMessageBase* object);
void FUN_141b41ca0(BSFixedString* name);
void FUN_141b41e60(BSFixedString* name);

// Papyrus native: sets the data of a keyword on the location, or reports a None keyword to the script VM.
void FUN_1413aae60(VirtualMachine* virtualMachine, uint32_t stackId, Location* object, BGSKeyword* keyword, float data)
{
    if (keyword != 0) {
        FUN_14037fe10(object, keyword, data);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        FUN_14270a120(&errorMessage);
        errorMessage.vtable = &DAT_142d8dce0;
        errorMessage.message = "Cannot set keyword data with a None keyword";
        FUN_141b41ca0(&errorMessage.name);
        virtualMachine->LogError(&errorMessage, stackId, 2);
        FUN_141b41e60(&errorMessage.name);
        FUN_14270a140(&errorMessage);
    }
}
}   // namespace f4m_1413aae60

// @f4 0x1413aaf00
namespace f4m_1413aaf00 {
// Provider whose eighth virtual method reads a value by index and name.  src: vtable
struct IValueProvider {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual int getValue(int index, const char* name) = 0;   // vtable entry at +0x38
};

struct ValueHolder {
    IValueProvider* provider;
};

int FUN_1413aaf00(ValueHolder* self)
{
    return self->provider->getValue(0x6b, "Location");
}
}   // namespace f4m_1413aaf00

// @f4 0x1413aaf20
namespace f4m_1413aaf20 {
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

NativeFunction* FUN_1413ac930(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aa5f0();
NativeFunction* FUN_1413ac590(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aa6c0();
NativeFunction* FUN_1413ac490(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void DAT_1413ab790();
NativeFunction* FUN_1413ac390(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aa840();
void FUN_1413aa900();
NativeFunction* FUN_1413acbe0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aa9c0();
NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const DAT_142d99bf8[];
void DAT_1413ab7b0();
NativeFunction* FUN_1413ac830(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void DAT_1413ab7c0();
NativeFunction* FUN_1413ac730(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aac00();
void DAT_1413ab7e0();
void FUN_1413aacc0();
void DAT_1413ab7f0();
void FUN_1413aad90();
extern const void* const DAT_142d99ea8[];
void DAT_1413ab810();
extern const void* const DAT_142d99f68[];
void DAT_1413ab820();
NativeFunction* FUN_1413acac0(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, VirtualMachine*& machine);
void FUN_1413aae60();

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

void FUN_1413aaf20(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);

    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac930, "AddLinkedLocation", "Location", FUN_1413aa5f0, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac590, "GetAllLinkedLocations", "Location", FUN_1413aa6c0, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac490, "GetKeywordData", "Location", DAT_1413ab790, machine));
    machine->SetCallableFromTasklets("Location", "GetKeywordData", true);
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac390, "GetRefTypeAliveCount", "Location", FUN_1413aa840, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac390, "GetRefTypeDeadCount", "Location", FUN_1413aa900, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413acbe0, "HasCommonParent", "Location", FUN_1413aa9c0, machine));
    machine->BindNativeMethod(NewFunction0("HasEverBeenCleared", "Location", false, DAT_1413ab7b0, DAT_142d99bf8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac830, "HasRefType", "Location", DAT_1413ab7c0, machine));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac730, "IsChild", "Location", FUN_1413aac00, machine));
    machine->BindNativeMethod(NewFunction0("IsCleared", "Location", false, DAT_1413ab7e0, DAT_142d99bf8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413acbe0, "IsLinkedLocation", "Location", FUN_1413aacc0, machine));
    machine->BindNativeMethod(NewFunction0("IsLoaded", "Location", false, DAT_1413ab7f0, DAT_142d99bf8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413ac930, "RemoveLinkedLocation", "Location", FUN_1413aad90, machine));
    machine->BindNativeMethod(NewFunction0("Reset", "Location", false, DAT_1413ab810, DAT_142d99ea8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction1("SetCleared", "Location", false, DAT_1413ab820, DAT_142d99f68, ScriptType::kNone, ScriptType::kBoolean));
    machine->BindNativeMethod(NewObjectFunction(FUN_1413acac0, "SetKeywordData", "Location", FUN_1413aae60, machine));
    machine->SetCallableFromTasklets("Location", "SetKeywordData", true);

    context.Leave();
}
}   // namespace f4m_1413aaf20
