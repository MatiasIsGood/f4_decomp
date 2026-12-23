// src/f4staging/f4blk_141450000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141450040
namespace f4m_141450040 {
extern unsigned char DAT_143718bd0;

void FUN_141450040(void*, void*, void*, unsigned char value)
{
    DAT_143718bd0 = value;
}
}   // namespace f4m_141450040

// @f4 0x141450050
namespace f4m_141450050 {
void* FUN_140128cb0(void* object);
void* FUN_140653760(void* object, unsigned int value);

// src: reasoned; resolves the first argument with FUN_140128cb0 and passes the fourth to FUN_140653760. Name unknown.
void* FUN_141450050(void* object, void* unused1, void* unused2, unsigned int value)
{
    return FUN_140653760(FUN_140128cb0(object), value);
}
}   // namespace f4m_141450050

// @f4 0x141450080
namespace f4m_141450080 {
struct Ret {
    char m_pad_0x0[0x48];
    void* m_value;
};

extern "C" void* FUN_140128cb0();
void* FUN_141450080() { return *(void**)((char*)FUN_140128cb0() + 0x48); }
}   // namespace f4m_141450080

// @f4 0x1414500a0
namespace f4m_1414500a0 {
// src: reasoned layout: a float at +0x360 of the resolved object
struct Resolved_1414500a0 {
    char unk000[0x360];
    float value;  // 360
};

void* FUN_140128cb0(void* object);

// src: reasoned; returns the float at +0x360 of what FUN_140128cb0 resolves. Name unknown.
float FUN_1414500a0(void* object)
{
    return static_cast<Resolved_1414500a0*>(FUN_140128cb0(object))->value;
}
}   // namespace f4m_1414500a0

// @f4 0x1414500c0
namespace f4m_1414500c0 {
struct Record_1414500c0
{
    char pad00[0x50];
    void* value;                // 0x50
};

Record_1414500c0* FUN_140128cb0(void* object);

// Returns the value held by the record FUN_140128cb0 finds for the object.
void* FUN_1414500c0(void* object)
{
    return FUN_140128cb0(object)->value;
}
}   // namespace f4m_1414500c0

// @f4 0x1414500e0
namespace f4m_1414500e0 {
// src: reasoned layout: a 32-bit value at +0x36c of the resolved object
struct Resolved_1414500e0 {
    char unk000[0x36c];
    unsigned int value;  // 36c
};

void* FUN_140128cb0(void* object);

// src: reasoned; returns the value at +0x36c of what FUN_140128cb0 resolves. Name unknown.
unsigned int FUN_1414500e0(void* object)
{
    return static_cast<Resolved_1414500e0*>(FUN_140128cb0(object))->value;
}
}   // namespace f4m_1414500e0

// @f4 0x141450100
namespace f4m_141450100 {
struct Arg;
struct Result;
Result* FUN_140128cb0(Arg* arg);
void FUN_140651c80(Result* result);

// Passes what the first helper finds for the argument to the second.
void FUN_141450100(Arg* arg)
{
    FUN_140651c80(FUN_140128cb0(arg));
}
}   // namespace f4m_141450100

// @f4 0x141450130
namespace f4m_141450130 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141450130(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141450130

// @f4 0x1414501b0
namespace f4m_1414501b0 {
struct TargetObject;
// Registry of objects by id (contents opaque here).
struct ObjectRegistry
{
    uint8_t data[8];
};

void FUN_140006840(ObjectRegistry* registry, TargetObject* object, uint32_t id);

// Global manager that owns the registry.
struct RegistryManager
{
    uint8_t pad000[0x200];
    ObjectRegistry registry;  // 0x200
};

extern RegistryManager* DAT_1438ccfd8;

// Visitor that registers each visited object under a fixed id.
struct RegisterVisitor
{
    uint32_t id;

    bool FUN_1414501b0(TargetObject** object);
};

// Registers the object (if any) and keeps visiting.
bool RegisterVisitor::FUN_1414501b0(TargetObject** object)
{
    if (*object)
        FUN_140006840(&DAT_1438ccfd8->registry, *object, id);
    return false;
}
}   // namespace f4m_1414501b0

// @f4 0x141450240
namespace f4m_141450240 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141450240 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141450240 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141450240* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141450240* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141450240(void* context, Entry141450240** item)
{
    EntryManager141450240* manager = DAT_1438ccfd0;
    Entry141450240* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141450240

// @f4 0x141450290
namespace f4m_141450290 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141450290(ManagedObject* const& object)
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
}   // namespace f4m_141450290

// @f4 0x141450310
namespace f4m_141450310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141450310(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141450310

// @f4 0x141450330
namespace f4m_141450330 {
// The engine-wide object the registration is sent to.
extern void* DAT_1438ccfd8;

void FUN_140004050(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool FUN_141450330(void* item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_141450330

// @f4 0x141450360
namespace f4m_141450360 {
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
void FUN_141450590(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x39: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable FUN_141450360(const void* form, IVirtualMachine* vm)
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
            if (vm->GetScriptObjectType(0x39, typeInfo))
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
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x39, form);
        const char* className = FUN_141b41fe0(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            FUN_141450590(&object, form, vm->GetObjectHandlePolicy(), vm);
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
}   // namespace f4m_141450360

// @f4 0x141450590
namespace f4m_141450590 {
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
void FUN_141450590(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x39, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            FUN_1426e3bc0(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace f4m_141450590

// @f4 0x141450660
namespace f4m_141450660 {
struct StaticFunctionTag;
typedef uint32_t (*StaticUIntCallback)(StaticFunctionTag*);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetUnsigned()
    {
        rawType = 3;
    }
};

struct NativeArgument;

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    ScriptType resultType;
    NativeArgument* arguments;
    uint32_t argumentCapacity;
    uint32_t argumentCount;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t flags;
    const char* documentation;
    StaticUIntCallback callback;
};

extern const void* DAT_142db2c68[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14270da50(NativeFunction* function, const char* name, const char* className,
                   bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = DAT_146a8c9c0;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

NativeFunction* FUN_141450660(NativeFunction* function, const char* name,
                              const char* className, StaticUIntCallback callback)
{
    FUN_14270da50(function, name, className, true, 0);
    function->callback = callback;
    function->vtable = DAT_142db2c68;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetUnsigned();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace f4m_141450660

// @f4 0x1414507c0
namespace f4m_1414507c0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db2a78[];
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

NativeFunction* FUN_1414507c0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db2a78;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1414507c0

// @f4 0x141450950
namespace f4m_141450950 {
extern char DAT_142db29a8;
extern __declspec(thread) int DAT_146a8c9c0;

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(uint32_t code) {
        raw = 0;
        value.type = code;
    }

    ~TypeDesc() { raw = 0; }
    TypeDesc& operator=(const TypeDesc& other) { raw = other.raw; return *this; }
};

struct SlotOwner {
    uint64_t field_00;
    TypeDesc type;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeDesc field_28;
    SlotOwner* field_30;
    uint8_t field_38[0x18];
    void* field_50;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

void FUN_14270da50(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* FUN_141450950(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142db29a8;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_141450950

// @f4 0x1414509f0
namespace f4m_1414509f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142db2d48[];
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

NativeFunction* FUN_1414509f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142db2d48;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1414509f0

// @f4 0x141450b00
namespace f4m_141450b00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450b00(void* apArg1, int apArg2)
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
}   // namespace f4m_141450b00

// @f4 0x141450b60
namespace f4m_141450b60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450b60(void* apArg1, int apArg2)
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
}   // namespace f4m_141450b60

// @f4 0x141450bc0
namespace f4m_141450bc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450bc0(void* apArg1, int apArg2)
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
}   // namespace f4m_141450bc0

// @f4 0x141450c20
namespace f4m_141450c20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450c20(void* apArg1, int apArg2)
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
}   // namespace f4m_141450c20

// @f4 0x141450c80
namespace f4m_141450c80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450c80(void* apArg1, int apArg2)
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
}   // namespace f4m_141450c80

// @f4 0x141450ce0
namespace f4m_141450ce0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_14270dc70(void*, int);

void* FUN_141450ce0(void* apArg1, int apArg2)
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
}   // namespace f4m_141450ce0

// @f4 0x141450e00
namespace f4m_141450e00 {
struct TypeInfo_141450e00
{
    explicit TypeInfo_141450e00(uint32_t t) : raw(0) { type = t; }
    TypeInfo_141450e00(const TypeInfo_141450e00& o) : raw(o.raw) {}
    union { uint64_t raw; uint32_t type; };
};

struct Variant_141450e00
{
    Variant_141450e00(TypeInfo_141450e00 t) : info(t), value(0) {}
    TypeInfo_141450e00 info;
    union { int64_t value; int32_t i; };
};

int FUN_1404de1a0(Variant_141450e00* v);
void FUN_1426f0960(Variant_141450e00* v);

typedef int (*Callback_141450e00)(void* obj, uint32_t arg, uint32_t zero);

struct Out_141450e00 { uint64_t type; int64_t value; };

bool FUN_141450e00(void* unused, Callback_141450e00 fn, void* obj, uint32_t arg, Out_141450e00* out)
{
    int result = fn(obj, arg, 0);
    Variant_141450e00 v(TypeInfo_141450e00(3));
    if (FUN_1404de1a0(&v) == 3) v.value = (uint32_t)result;
    Out_141450e00* o = out;
    uint64_t t = o->type; uint64_t nt = v.info.raw; int64_t nv = v.value;
    o->type = nt; v.info.raw = t; v.value = o->value; o->value = nv;
    FUN_1426f0960(&v);
    return true;
}
}   // namespace f4m_141450e00

// @f4 0x141450e80
namespace f4m_141450e80 {
typedef uint64_t (*HelperCallback141450e80_15)(uint64_t, uint32_t, uint32_t);
uint64_t FUN_141450360(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_141450e80(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback141450e80_15>(arg2)(arg3, static_cast<uint32_t>(arg4), 0);
    FUN_141450360(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg3);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg5);
    *reinterpret_cast<uint64_t*>(arg5) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg5 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg5 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg5);
    return 1;
}
}   // namespace f4m_141450e80

// @f4 0x141450ee0
namespace f4m_141450ee0 {
typedef uint64_t (*HelperCallback141450ee0_19)(uint64_t, uint32_t, uint32_t, uint32_t);
uint64_t FUN_141450360(uint64_t, uint64_t, uint64_t);
uint64_t FUN_1426f0960(uint64_t, uint64_t);

uint8_t FUN_141450ee0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint64_t callResult1 = reinterpret_cast<HelperCallback141450ee0_19>(arg2)(arg4, static_cast<uint32_t>(arg5), 0, static_cast<uint32_t>(arg3));
    FUN_141450360(reinterpret_cast<uintptr_t>(&localState1), callResult1, arg4);
    const uint64_t value3 = localState1.value1;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg6);
    *reinterpret_cast<uint64_t*>(arg6) = value3;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg6 + 0x8);
    localState1.value1 = value4;
    const uint64_t value8 = localState1.value2;
    localState1.value2 = value6;
    *reinterpret_cast<uint64_t*>(arg6 + 0x8) = value8;
    FUN_1426f0960(reinterpret_cast<uintptr_t>(&localState1), arg6);
    return 1;
}
}   // namespace f4m_141450ee0

// @f4 0x141450f50
namespace f4m_141450f50 {
// The process-wide empty script value, the flag that records its one-time setup, and the exit
// callback it registers.  src: reasoned name (script value)
extern "C" uint32_t DAT_145a69260;
extern "C" char DAT_142bd23c0;
extern "C" struct BSScriptVariable DAT_145a69250;

// The engine's exit registration, called with a callback pointer.
extern "C" int FUN_142936bcc(void (__cdecl* function)(void));

// Copies one script value over another, with the reference counting its type needs.
extern "C" void FUN_1426f0fb0(struct BSScriptVariable* target, const struct BSScriptVariable* source);

// Releases a script value's payload.
extern "C" void FUN_1426f0960(struct BSScriptVariable* self);

// Looks up the value an entry asked for; null when there is none.
extern "C" void* FUN_141451150(void* owner, void* entry);

// A 16-byte script value: a tag word and an 8-byte payload holding an object, an array,
// a number or a string.  src: reasoned name (script value)
struct BSScriptVariable {
    union {
        uint64_t typeAndFlags;   // +0x00  the whole tag, padding included
        struct {
            uint32_t type;   // +0x00  value type plus flag bits
            uint32_t pad;    // +0x04
        };
    };
    void* value;   // +0x08  the payload

    // An unset value.
    BSScriptVariable() {
        typeAndFlags = 0;
        type = 0;
        value = 0;
    }

    // Exchanges two values without touching the payload's reference count.
    void Swap(BSScriptVariable& other) {
        uint64_t tag = typeAndFlags;
        typeAndFlags = other.typeAndFlags;
        other.typeAndFlags = tag;
        void* payload = other.value;
        other.value = value;
        value = payload;
    }

    // Replaces this value with a copy of another one, releasing the old payload.
    BSScriptVariable& Assign(const BSScriptVariable& source) {
        BSScriptVariable temp;
        FUN_1426f0fb0(&temp, &source);
        Swap(temp);
        FUN_1426f0960(&temp);
        return *this;
    }
};

// The visitor the caller supplies: it receives the entry, the slot index, the looked-up value
// and the caller's flag.
typedef void (*BSScriptVisitor)(void* entry, int32_t index, void* found, bool flag);

// Visits one entry's value and stores the empty script value in the caller's result.
bool FUN_141450f50(void* owner, BSScriptVisitor visit, bool flag, void* entry, int32_t index,
                   BSScriptVariable* result)
{
    bool visited = true;
    void* found = FUN_141451150(owner, entry);
    if (found != 0)
        visit(entry, index, found, flag);
    else
        visited = false;

    // The shared empty value has a destructor, so it is built and registered with the exit
    // handler the first time a lookup needs it.
    if ((DAT_145a69260 & 1) == 0) {
        DAT_145a69260 |= 1;
        DAT_145a69250.typeAndFlags = 0;
        DAT_145a69250.type = 0;
        DAT_145a69250.value = 0;
        FUN_142936bcc(reinterpret_cast<void (__cdecl*)(void)>(&DAT_142bd23c0));
    }

    result->Assign(DAT_145a69250);
    return visited;
}
}   // namespace f4m_141450f50
