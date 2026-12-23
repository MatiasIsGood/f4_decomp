// src/f4staging/f4blk_1413b0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413b2080
namespace f4m_1413b2080 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b2080(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b2080

// @f4 0x1413b2100
namespace f4m_1413b2100 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_1413b2100(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_1413b2100

// @f4 0x1413b2190
namespace f4m_1413b2190 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b2190(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413b2190

// @f4 0x1413b21e0
namespace f4m_1413b21e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1413b21e0(ManagedObject* const& object)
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
}   // namespace f4m_1413b21e0

// @f4 0x1413b2260
namespace f4m_1413b2260 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_1413b2260(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1413b2260

// @f4 0x1413b2280
namespace f4m_1413b2280 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_1413b2280(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_1413b2280

// @f4 0x1413b22b0
namespace f4m_1413b22b0 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* FUN_141b41fe0(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* FUN_1426fcb40(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* FUN_1426fcb80(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* FUN_1426fcc40(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t FUN_1426ed210(Object* object);
// Destroys the object's contents.
void FUN_1426ebfa0(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(ObjectPool* pool, int32_t* initState);
void FUN_141b0f2e0(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && FUN_1426ed210(object) == 0)
        {
            FUN_1426ebfa0(object);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void FUN_1426f0960(Variable* variable);
// Stores an object in the variable.
void FUN_1426ef120(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void FUN_1413b24e0(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_1413b22b0(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = FUN_1426fcb40(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = FUN_1426fcc40(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_1413b24e0(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = FUN_1426fcb80(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            FUN_1426f0960(&previous);
            FUN_1426ef120(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_1413b22b0

// @f4 0x1413b24e0
namespace f4m_1413b24e0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void FUN_1426e3bc0(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void FUN_1413b24e0(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            FUN_1426e3bc0(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1413b24e0

// @f4 0x1413b2690
namespace f4m_1413b2690 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9ab68[];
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

NativeFunction* FUN_1413b2690(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9ab68;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413b2690

// @f4 0x1413b2840
namespace f4m_1413b2840 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b2840(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b2840

// @f4 0x1413b28a0
namespace f4m_1413b28a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b28a0(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b28a0

// @f4 0x1413b2900
namespace f4m_1413b2900 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_1413b2900(void* apArg1, int apArg2)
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
}   // namespace f4m_1413b2900

// @f4 0x1413b2a00
namespace f4m_1413b2a00 {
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
extern "C" void* FUN_1413b2bc0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b2a00)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413b2a00(void* stack, NativeFunction1413b2a00 function, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b2bc0(stack, vm);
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
}   // namespace f4m_1413b2a00

// @f4 0x1413b2ae0
namespace f4m_1413b2ae0 {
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
extern "C" void* FUN_1413b2bc0(void* stack, void* vm);
extern "C" void FUN_1426f0fb0(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void FUN_1426f0960(PapyrusVariable* variable);

typedef void (*NativeFunction1413b2ae0)(void* vm, uint32_t stackID, void* argument, void* object);

// src: reasoned name (unpacks one argument, calls the native function pointer, then resets the result to none)
bool CallNativeFunction_1413b2ae0(void* stack, NativeFunction1413b2ae0 function, void* object, void* vm, uint32_t stackID, PapyrusVariable* result)
{
    bool succeeded = true;
    void* argument = FUN_1413b2bc0(stack, vm);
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
}   // namespace f4m_1413b2ae0

// @f4 0x1413b2bc0
namespace f4m_1413b2bc0 {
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
void* FUN_1413b2bc0(const void* var) {
    void* result = 0;
    bool valid = IsObjectType_1412c7e30(var);
    if (valid) {
        void* obj = FUN_1426ef0f0(var)->obj;
        if (obj) {
            valid = DAT_14671e578->IsHandleObjectAvailable(0xa1u, FUN_1426ec110(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = FUN_1426ef0f0(var)->obj;
        if (obj2) {
            uint64_t handle = FUN_1426ec110(obj2);
            if (DAT_14671e578->HandleIsType(handle)) {
                result = DAT_14671e578->GetObjectForHandle(0xa1u, handle);
            }
        }
    }
    return result;
}
}   // namespace f4m_1413b2bc0

// @f4 0x1413b2c80
namespace f4m_1413b2c80 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b2c80(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b2c80

// @f4 0x1413b2c90
namespace f4m_1413b2c90 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b2c90(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b2c90

// @f4 0x1413b2ca0
namespace f4m_1413b2ca0 {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool FUN_1413b2ca0(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace f4m_1413b2ca0

// @f4 0x1413b2cb0
namespace f4m_1413b2cb0 {
class NiObject {
public:
    bool FUN_1413b2cb0();

    void* vtable;
};

bool NiObject::FUN_1413b2cb0()
{
    return vtable != 0;
}
}   // namespace f4m_1413b2cb0

// @f4 0x1413b2cc0
namespace f4m_1413b2cc0 {
struct BlockPool;
struct Result;

struct PoolRef
{
    BlockPool* pool;
};

typedef void* (*CreateCallback)(void* source, uint32_t kind, void* data);

bool FUN_142704000(BlockPool* pool, const void* address);
bool FUN_1413b2960(void* context, CreateCallback create, void* source, uint32_t kind, Result* result);

struct Factory
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    CreateCallback create;

    bool FUN_1413b2cc0(void* context, void* source, uint32_t kind, Result* result, PoolRef* ref);
};

// Checks the reference against its pool, then builds the result through this object's create callback.
bool Factory::FUN_1413b2cc0(void* context, void* source, uint32_t kind, Result* result, PoolRef* ref)
{
    FUN_142704000(ref->pool, ref);
    return FUN_1413b2960(context, create, source, kind, result);
}
}   // namespace f4m_1413b2cc0

// @f4 0x1413b2d20
namespace f4m_1413b2d20 {
class BGSRefAlias;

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
bool FUN_1413b2a00(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSRefAlias, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                   Variable& result, const StackFrame& frame) const
{
    FUN_142704000(frame.parent, &frame);
    return FUN_1413b2a00(baseValue, callback, vm, stackID, result);
}

template bool NativeFunction0<BGSRefAlias, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b2d20

// @f4 0x1413b2d80
namespace f4m_1413b2d80 {
class BGSRefAlias;
class TESObjectREFR;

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
TESObjectREFR* FUN_14139fdd0(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool FUN_1413b2ae0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSRefAlias, void, TESObjectREFR*>::Callback callback, TESObjectREFR* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID,
                                                       Variable& result, const StackFrame& frame) const
{
    uint32_t page = FUN_142704000(frame.parent, &frame);
    A1 arg1 = 0 < frame.size ? FUN_14139fdd0(FUN_142704060(frame.parent, &frame, 0, page), vm) : A1();
    return FUN_1413b2ae0(baseValue, callback, arg1, vm, stackID, result);
}

template bool NativeFunction1<BGSRefAlias, void, TESObjectREFR*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace f4m_1413b2d80

// @f4 0x1413b2e20
namespace f4m_1413b2e20 {
extern "C" int FUN_1404de1a0(void* aSelf);
extern "C" void** FUN_1426ef0f0(void* aSelf);
extern "C" void* FUN_1426ec110(void* aTarget);
extern "C" void* DAT_14671e578;

bool FUN_1413b2e20(void* self)
{
    bool ready = FUN_1404de1a0(self) == 1;
    void* target = ready ? *FUN_1426ef0f0(self) : NULL;
    if (ready && target)
    {
        void** vtable = *(void***)DAT_14671e578;
        void* argument = FUN_1426ec110(target);
        if (((bool (*)(void*, int, void*))vtable[1])(DAT_14671e578, 0xA1, argument))
            return true;
    }
    return false;
}
}   // namespace f4m_1413b2e20

// @f4 0x1413b2ef0
namespace f4m_1413b2ef0 {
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
int FUN_1413b2ef0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1413b2ef0

// @f4 0x1413b2f20
namespace f4m_1413b2f20 {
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
int FUN_1413b2f20(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1413b2f20

// @f4 0x1413b2f50
namespace f4m_1413b2f50 {
struct Quest1413b2f50;
// A reference alias: its quest at +0x10.
struct Alias1413b2f50 {
    char pad00[0x10];
    Quest1413b2f50* quest;  // 10
};

// Add `reference` to the alias in its quest.
void FUN_1405db3c0(Quest1413b2f50* quest, Alias1413b2f50* alias, void* reference);
// Report a script error (object, message, VM, stack, severity).
void FUN_141359350(Alias1413b2f50* alias, const char* message, void* vm, uint32_t stackId, uint32_t severity);

// src: string "Cannot add a None reference to the alias" - Papyrus native: add `reference` to the alias.
void FUN_1413b2f50(void* vm, uint32_t stackId, Alias1413b2f50* alias, void* reference)
{
    if (reference != NULL)
    {
        if (alias->quest != NULL)
        {
            FUN_1405db3c0(alias->quest, alias, reference);
        }
    }
    else
    {
        FUN_141359350(alias, "Cannot add a None reference to the alias", vm, stackId, 2);
    }
}
}   // namespace f4m_1413b2f50

// @f4 0x1413b2fa0
namespace f4m_1413b2fa0 {
struct Source_1413b2fa0
{
    char pad[0x10];
    void* target;
};

uint32_t FUN_1405db690(void* target, Source_1413b2fa0* source, void* key);
int FUN_1413b2fa0(void* self, void* unused, Source_1413b2fa0* source, void* key)
{
    int result = -1;
    if (key && source->target) {
        uint32_t index = FUN_1405db690(source->target, source, key);
        result = index == 0xFFFFFFFF ? -1 : index;
    }
    return result;
}
}   // namespace f4m_1413b2fa0

// @f4 0x1413b2fe0
namespace f4m_1413b2fe0 {
// Papyrus native: returns the element at the given index of the alias's reference collection, or null when the
// index is outside the collection and reports the error to the script VM.
struct VirtualMachine;
struct RefCollectionAlias;

struct RefCountedBase {
    virtual void Destroy();
    virtual void Release();
    long refCount;
};

struct ObjectRef {
    uint8_t unk_0000[0x20];
    RefCountedBase refBase;
};

struct RefCollectionAlias {
    uint8_t unk_0000[0x10];
    void* collection;
};

uint32_t FUN_1405db540(void* collection, RefCollectionAlias* alias);
void FUN_1405db5b0(void* collection, RefCollectionAlias* alias, int32_t index, ObjectRef** result);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
void FUN_141359350(RefCollectionAlias* alias, const char* message, VirtualMachine* vm, uint32_t stackId, int32_t severity);

ObjectRef* FUN_1413b2fe0(VirtualMachine* vm, uint32_t stackId, RefCollectionAlias* alias, int32_t index)
{
    ObjectRef* result = 0;
    void* collection = alias->collection;
    if (collection != 0) {
        uint32_t count = FUN_1405db540(collection, alias);
        if ((uint32_t)index < count) {
            ObjectRef* object = 0;
            FUN_1405db5b0(collection, alias, index, &object);
            ObjectRef* found = object;
            if (found != 0) {
                RefCountedBase* base = &found->refBase;
                long remaining = _InterlockedExchangeAdd(&base->refCount, -1) - 1;
                if ((remaining & 0x3ff) == 0) {
                    base->Release();
                }
                result = found;
            }
        }
        else {
            char buffer[0x104];
            FormatTextBuffer(buffer, sizeof(buffer), "Index %u for GetAt is outside max range (%u)", index, count);
            FUN_141359350(alias, buffer, vm, stackId, 2);
        }
    }
    return result;
}
}   // namespace f4m_1413b2fe0
