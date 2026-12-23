// src/f4staging/f4blk_1413e0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <stdint.h>

// @f4 0x1413ec010
namespace f4m_1413ec010 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da44a8[];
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

NativeFunction* FUN_1413ec010(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da44a8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413ec010

// @f4 0x1413ec220
namespace f4m_1413ec220 {
extern const void* const DAT_142da4568; // ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    TypeInfo& operator=(const TypeInfo& other)
    {
        raw = other.raw;
        return *this;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// NativeLatentFunction2<TESFaction, void, ...> (vtable ??_7?$NativeLatentFunction2@VTESFaction@@X_N_N@BSScript@@6B@): a latent native member function of TESFaction.
class TESFactionLatentNativeFunction2_1413ec220
{
public:
    typedef void* Callback;

    TESFactionLatentNativeFunction2_1413ec220(const char* name, const char* className, Callback callback, TypeInfo extra);

    const void* vtable;
    char header[0x20];
    TypeInfo latentReturnType;
    char unk30[0x12];
    bool isLatent;
};
}

void FUN_1413ec010(BSScript::TESFactionLatentNativeFunction2_1413ec220* function, const char* name, const char* className,
                   BSScript::TESFactionLatentNativeFunction2_1413ec220::Callback callback, BSScript::TypeInfo extra);

namespace BSScript {

// src: RTTI (BSScript::NativeLatentFunction2<TESFaction, void, ...> vtable); void is script type 0
TESFactionLatentNativeFunction2_1413ec220::TESFactionLatentNativeFunction2_1413ec220(const char* name, const char* className, Callback callback, TypeInfo extra)
{
    FUN_1413ec010(this, name, className, callback, extra);
    vtable = &DAT_142da4568;
    extra = TypeInfo(0); // the forwarded argument is dead here and holds the latent return type
    latentReturnType = extra;
    isLatent = true;
}
}
}   // namespace f4m_1413ec220

// @f4 0x1413ec2e0
namespace f4m_1413ec2e0 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18> (destructor: unregisters the type, then the base destructor)
void SendPlayerToJailFunctorFactory_Destruct(SendPlayerToJailFunctorFactory* factory)
{
    factory->vtable = DAT_142da3dd8;
    FUN_1412d4980(0x12);
    FUN_1412d48a0(factory);
}
}   // namespace f4m_1413ec2e0

// @f4 0x1413ec3d0
namespace f4m_1413ec3d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x18.  src: reasoned name
struct Holder {
    char unknown000[0x18];
    RefObject* object;

    void FUN_1413ec3d0();
};

void FUN_1412d45e0(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_1413ec3d0()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_1412d45e0(this);
}
}   // namespace f4m_1413ec3d0

// @f4 0x1413ec400
namespace f4m_1413ec400 {
// GameScript::ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18>
struct SendPlayerToJailFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da3dd8[];  // ConcreteDelayFunctorFactory<SendPlayerToJailFunctor, 18> vftable

extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void FUN_141b0f450(void* manager, int* initState);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);
void FUN_1412d4980(uint32_t functorType);       // DelayFunctorFactory registry: unregister type
void FUN_1412d48a0(SendPlayerToJailFunctorFactory* factory);  // DelayFunctorFactory base destructor

// src: RTTI ConcreteDelayFunctorFactory<SendPlayerToJailFunctor,18>, virtual slot 0 (scalar deleting destructor)
SendPlayerToJailFunctorFactory* SendPlayerToJailFunctorFactory_ScalarDeletingDestructor(SendPlayerToJailFunctorFactory* factory, uint32_t flags)
{
    factory->vtable = DAT_142da3dd8;
    FUN_1412d4980(0x12);
    FUN_1412d48a0(factory);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_1413ec400

// @f4 0x1413ec470
namespace f4m_1413ec470 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec470(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec470

// @f4 0x1413ec4d0
namespace f4m_1413ec4d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec4d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec4d0

// @f4 0x1413ec530
namespace f4m_1413ec530 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec530(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec530

// @f4 0x1413ec590
namespace f4m_1413ec590 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec590(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec590

// @f4 0x1413ec5f0
namespace f4m_1413ec5f0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct NativeFunction;
void FUN_14270dc70(NativeFunction* function);

struct NativeFunction
{
    NativeFunction* FUN_1413ec5f0(uint32_t deletionFlags);
};

NativeFunction* NativeFunction::FUN_1413ec5f0(uint32_t deletionFlags)
{
    FUN_14270dc70(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1413ec5f0

// @f4 0x1413ec650
namespace f4m_1413ec650 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec650(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec650

// @f4 0x1413ec6b0
namespace f4m_1413ec6b0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec6b0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec6b0

// @f4 0x1413ec710
namespace f4m_1413ec710 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec710(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec710

// @f4 0x1413ec770
namespace f4m_1413ec770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec770(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec770

// @f4 0x1413ec7d0
namespace f4m_1413ec7d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec7d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec7d0

// @f4 0x1413ec830
namespace f4m_1413ec830 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec830(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec830

// @f4 0x1413ec890
namespace f4m_1413ec890 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413ec890(void* apArg1, int apArg2)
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
}   // namespace f4m_1413ec890

// @f4 0x1413ec8f0
namespace f4m_1413ec8f0 {
struct RefCounted
{
    void** vtable;
    long   count;
};

struct ManagedObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref;
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void FUN_141b0f450(void*, int*);
void FUN_141b0f2e0(void*, void*, bool);
void FUN_1412d45e0(ManagedObject*);

ManagedObject* FUN_1413ec8f0(ManagedObject* object, uint32_t flags)
{
    RefCounted* ref = object->ref;
    if (ref != nullptr)
    {
        if (_InterlockedDecrement(&ref->count) == 0)
            ((void (*)(RefCounted*, int))ref->vtable[0])(ref, 1);
    }

    FUN_1412d45e0(object);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
    }

    return object;
}
}   // namespace f4m_1413ec8f0

// @f4 0x1413ecb00
namespace f4m_1413ecb00 {
union ScriptType
{
    uint64_t encoding;
    uint32_t tag;

    ScriptType() : encoding(0) { tag = 0; }
};

struct ScriptValue
{
    ScriptType type;
    uint64_t payload;

    ScriptValue() : type(), payload(0) {}
};

struct ScriptObject;
struct ScriptVm;

typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target);

extern ScriptValue DAT_145a69250;
extern uint32_t DAT_145a69260;

ScriptObject* FUN_14139fb90(const ScriptValue* receiver, ScriptVm* vm);
void DAT_142bd23c0();
int FUN_142936bcc(void (*cleanup)());
void FUN_1426f0fb0(ScriptValue* destination, const ScriptValue* source);
void FUN_1426f0960(ScriptValue* value);

bool FUN_1413ecb00(const ScriptValue* receiver, NativeCallback callback,
    ScriptVm* vm, uint32_t stackId, ScriptValue* result)
{
    bool invoked = true;
    ScriptObject* target = FUN_14139fb90(receiver, vm);
    if (target)
        callback(vm, stackId, target);
    else
        invoked = false;

    const uint32_t flags = DAT_145a69260;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        DAT_145a69250.type.encoding = 0;
        DAT_145a69250.type.tag = 0;
        DAT_145a69250.payload = 0;
        DAT_145a69260 = flags | 1;
        FUN_142936bcc(DAT_142bd23c0);
    }

    ScriptValue temporary;
    FUN_1426f0fb0(&temporary, &DAT_145a69250);
    std::swap(result->type.encoding, temporary.type.encoding);
    std::swap(temporary.payload, result->payload);
    FUN_1426f0960(&temporary);
    return invoked;
}
}   // namespace f4m_1413ecb00

// @f4 0x1413ecbe0
namespace f4m_1413ecbe0 {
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
extern "C" void* FUN_14139fb90(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413ecbe0)(void* vm, uint32_t stackID, void* object, uint32_t first, bool second);

// src: reasoned name (unpacks the object, calls the native function pointer with 2 more arguments, then resets the result to none)
bool CallNativeFunction_1413ecbe0(void* stack, NativeFunction1413ecbe0 function, uint32_t first, bool second, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* object = FUN_14139fb90(stack, vm);
    if (object)
        function(vm, stackID, object, first, second);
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
}   // namespace f4m_1413ecbe0

// @f4 0x1413ecce0
namespace f4m_1413ecce0 {
// Native function call for a method with no return value: resolves the bound object, calls the native callback
// with the machine, stack and object, and leaves the none value in the result.

struct ScriptVariable1413ecce0
{
	ScriptVariable1413ecce0() :
		rawType(0)
	{
		type = 0;
		value = 0;
	}

	void FUN_1426f0fb0(const ScriptVariable1413ecce0& a_rhs);
	void FUN_1426f0960();

	void Swap(ScriptVariable1413ecce0& a_rhs)
	{
		uint64_t oldType = rawType;
		rawType = a_rhs.rawType;
		a_rhs.rawType = oldType;
		uint64_t otherValue = a_rhs.value;
		a_rhs.value = value;
		value = otherValue;
	}

	union
	{
		uint64_t rawType;  // 00
		uint32_t type;
	};
	uint64_t value;  // 08
};

extern ScriptVariable1413ecce0 DAT_145a69250;
extern uint32_t DAT_145a69260;

void FUN_142bd23c0();
int FUN_142936bcc(void (*a_func)());

struct VirtualMachine1413ecce0;
struct BoundObject1413ecce0;

typedef void (*NativeCallback1413ecce0)(VirtualMachine1413ecce0* a_vm, uint32_t a_stackID, BoundObject1413ecce0* a_object,
	uint32_t a_extra);

struct NativeBinding1413ecce0
{
	BoundObject1413ecce0* FUN_14139fb90(VirtualMachine1413ecce0* a_vm);
	bool FUN_1413ecce0(NativeCallback1413ecce0 a_callback, uint32_t a_extra, VirtualMachine1413ecce0* a_vm,
		uint32_t a_stackID, ScriptVariable1413ecce0& a_result);

	uint64_t unk00;  // 00
};

bool NativeBinding1413ecce0::FUN_1413ecce0(NativeCallback1413ecce0 a_callback, uint32_t a_extra,
	VirtualMachine1413ecce0* a_vm, uint32_t a_stackID, ScriptVariable1413ecce0& a_result)
{
	bool succeeded = true;
	BoundObject1413ecce0* object = FUN_14139fb90(a_vm);
	if (object)
		a_callback(a_vm, a_stackID, object, a_extra);
	else
		succeeded = false;

	if (!(DAT_145a69260 & 1)) {
		DAT_145a69260 |= 1;
		new (&DAT_145a69250) ScriptVariable1413ecce0();
		FUN_142936bcc(FUN_142bd23c0);
	}
	ScriptVariable1413ecce0 none;
	none.FUN_1426f0fb0(DAT_145a69250);
	a_result.Swap(none);
	none.FUN_1426f0960();
	return succeeded;
}
}   // namespace f4m_1413ecce0

// @f4 0x1413ecdc0
namespace f4m_1413ecdc0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413ecdc0: looks up the item for a context and hands it to a callback with a value and two flags; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, bool secondExtra, bool thirdExtra);

Item* FUN_14139fb90(ItemSource* source, void* context);

bool FUN_1413ecdc0(ItemSource* source, ItemCallback callback, void* extra, bool secondExtra, bool thirdExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fb90(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra, thirdExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413ecdc0

// @f4 0x1413eced0
namespace f4m_1413eced0 {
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* FUN_14139fb90(ItemSource* source, void* context);

bool FUN_1413eced0(ItemSource* source, ItemCallback callback, bool extra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fb90(source, context);
    if (item)
        callback(context, argument, item, extra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413eced0

// @f4 0x1413ecfb0
namespace f4m_1413ecfb0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// FUN_1413ecfb0: looks up the item for a context and hands it to a callback with two extra flags; then the script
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

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra, bool secondExtra);

Item* FUN_14139fb90(ItemSource* source, void* context);

bool FUN_1413ecfb0(ItemSource* source, ItemCallback callback, bool extra, bool secondExtra, void* context, uint32_t argument,
                   Variable* result)
{
    bool found = true;
    Item* item = FUN_14139fb90(source, context);
    if (item)
        callback(context, argument, item, extra, secondExtra);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*result);
    return found;
}
}   // namespace f4m_1413ecfb0
