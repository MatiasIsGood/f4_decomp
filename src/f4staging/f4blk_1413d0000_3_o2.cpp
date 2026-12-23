// src/f4staging/f4blk_1413d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>

// @f4 0x1413d3340
namespace f4m_1413d3340 {
// Object that owns the native function; only the field this function reads is named.
struct NativeFunctionOwner {
    char pad0[0x50];
    void* target;
};

// Argument block: the first pointer is the object the calls below operate on, and the count is checked before use.
struct ScriptArgumentBlock {
    void* first;
    char pad8[0x30];
    uint32_t count;
};

// Value returned by the lookup; its second word is tested for presence.
struct ScriptValueRef {
    void* key;
    void* value;
};

uint32_t FUN_142704000(void* head, ScriptArgumentBlock* args, void* object, int32_t mode);
ScriptValueRef* FUN_142704060(void* head, ScriptArgumentBlock* args, void* none, int32_t status);
int32_t FUN_1404de1a0(ScriptValueRef* ref);
bool FUN_1413d29f0(void* frame, void* target, bool matches, void* object, int32_t mode, void* context);

bool FUN_1413d3340(NativeFunctionOwner* self, void* frame, void* object, int32_t mode, void* context,
                   ScriptArgumentBlock* args)
{
    int32_t status = FUN_142704000(args->first, args, object, mode);
    bool matches;
    if (args->count > 0) {
        ScriptValueRef* ref = FUN_142704060(args->first, args, nullptr, status);
        if (FUN_1404de1a0(ref) == 5) {
            matches = ref->value != nullptr;
        } else {
            matches = false;
        }
    } else {
        matches = false;
    }
    return FUN_1413d29f0(frame, self->target, matches, object, mode, context);
}
}   // namespace f4m_1413d3340

// @f4 0x1413d3490
namespace f4m_1413d3490 {
void FUN_1413d3410(void* apThis);

void* FUN_1413d3490(void* apThis)
{
	FUN_1413d3410(apThis);
	return apThis;
}
}   // namespace f4m_1413d3490

// @f4 0x1413d3530
namespace f4m_1413d3530 {
extern "C" {
    int __fastcall FUN_1404de1a0(void* obj);
    void** __fastcall FUN_1426ef0f0(void* obj);
    void* __fastcall FUN_1426ec110(void* sub);
}

struct _1413d3530_Mgr {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" _1413d3530_Mgr* DAT_14671e578;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot_1413d3530(void* obj) {
    bool ok = (FUN_1404de1a0(obj) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *FUN_1426ef0f0(obj);
        if (sub && DAT_14671e578->Check(0xa4, FUN_1426ec110(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1413d3530

// @f4 0x1413d35c0
namespace f4m_1413d35c0 {
// src: STRING "FormList" (the script object type name it passes); reasoned name. It forwards the type id 0x5E and
// that name to virtual slot 7 of the object held at offset 0 (a script type registration shape).
void FUN_1413d35c0(void** owner)
{
    void* vm = *owner;
    typedef void (*Fn)(void*, uint32_t, const char*);
    (*reinterpret_cast<Fn**>(vm))[7](vm, 0x5E, "FormList");
}
}   // namespace f4m_1413d35c0

// @f4 0x1413d35e0
namespace f4m_1413d35e0 {
uint32_t FUN_141359110(char*, const char*, char*, uint32_t, uint32_t);
uint32_t FUN_1404b07c0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413d35e0(char* arg0, uint32_t arg1, char* arg2, char* arg3)
{
    if (arg3 != 0) {
        return FUN_1404b07c0(arg2, arg3);
    }
    uint32_t result1 = FUN_141359110(arg2, "Cannot find a None form", arg0, arg1, 0x2);
    uint32_t value2 = result1 | 0xffffffff;
    return value2;
}
}   // namespace f4m_1413d35e0

// @f4 0x1413d3630
namespace f4m_1413d3630 {
int FUN_1404b09c0(void* node);

struct Child_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    int value;
};

struct Node_1413d3630 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    Child_1413d3630* child;
};

int FUN_1413d3630(Node_1413d3630* node, Node_1413d3630* other, Node_1413d3630* target)
{
    int extra;
    if (target->child != 0)
        extra = target->child->value;
    else
        extra = 0;
    return FUN_1404b09c0(target) + extra;
}
}   // namespace f4m_1413d3630

// @f4 0x1413d3670
namespace f4m_1413d3670 {
class BGSListForm;
struct NativeFunctionBase;
struct NativeDispatch;
extern const NativeDispatch DAT_142da0088, DAT_142da0238;
extern void FUN_14270da50(NativeFunctionBase*, const char*, const char*, bool, unsigned) throw();
struct PapyrusVM;
struct VMDispatch {
    void (*precedingMethods[27])();
    void (*bindNativeMethod)(PapyrusVM*, NativeFunctionBase*);
};
struct PapyrusVM {
    const VMDispatch* methods;
};

struct ParameterType {
    union TypeData {
        uintptr_t value;
        unsigned rawType;
    } data;

    ParameterType& operator=(const ParameterType& other) {
        data = other.data;
        return *this;
    }
    ParameterType() {}
    ParameterType(unsigned type) {
        data.value = 0;
        data.rawType = type;
    }
};
struct NativeParameter {
    const char* name;
    ParameterType type;
};

struct ParameterList {
    NativeParameter* entries;
    unsigned short parameterCount;
    unsigned short totalCount;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern __declspec(thread) int DAT_146a8c9c0;
extern void FUN_141b0f450(MemoryManager*, int*) throw();
extern void* FUN_141b0efd0(MemoryManager*, size_t, size_t, bool) throw();

template <class T> struct ScriptType;
template <> struct ScriptType<void> { enum { id = 0 }; };
template <> struct ScriptType<unsigned> { enum { id = 3 }; };
template <> struct ScriptType<bool> { enum { id = 5 }; };

enum MemoryCategory { ScriptTypes = 18, NativeRegistration = 23 };

class MemoryContext {
    int previous;
public:
    MemoryContext(int category) : previous(DAT_146a8c9c0) {
        DAT_146a8c9c0 = category;
    }
    void restore() const { DAT_146a8c9c0 = previous; }
};

struct NativeFunctionBase {
    const NativeDispatch* dispatch;
    unsigned references;
    const char* functionName;
    const char* objectName;
    const char* stateName;
    ParameterType result;
    ParameterList parameters;
    bool isStatic;
    unsigned char executionFlags[2];
    unsigned userFlags;
    const char* documentation;
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*);
    NativeFunctionBase(const char* name, const char* object, bool isStatic, unsigned arity) throw() {
        FUN_14270da50(this, name, object, isStatic, arity);
    }
};
namespace BSScript {
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
    typedef Result (*Callback)(PapyrusVM*, unsigned, Base*);
    Callback callback;
public:
    NativeFunction0(const char* name, const char* object, Callback cb, const NativeDispatch& table) throw()
        : NativeFunctionBase(name, object, false, 0) {
        dispatch = &table;
        callback = cb;
        MemoryContext context(ScriptTypes);
        result = ParameterType(ScriptType<Result>::id);
        context.restore();
    }
};
}

class TESForm;
extern void FUN_1413d3a20(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* FUN_1413d40c0(void*, const char*, const char*, void (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern int FUN_1413d35e0(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* FUN_1413d3eb0(void*, const char*, const char*, int (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern TESForm* FUN_1413d3a40(PapyrusVM*, unsigned, BGSListForm*, unsigned);
extern NativeFunctionBase* FUN_1413d3fb0(void*, const char*, const char*, TESForm* (*)(PapyrusVM*, unsigned, BGSListForm*, unsigned), PapyrusVM**) throw();
extern unsigned FUN_1413d3630(PapyrusVM*, unsigned, BGSListForm*);
extern bool FUN_1413d3a60(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern NativeFunctionBase* FUN_1413d41c0(void*, const char*, const char*, bool (*)(PapyrusVM*, unsigned, BGSListForm*, TESForm*), PapyrusVM**) throw();
extern void FUN_1413d3a80(PapyrusVM*, unsigned, BGSListForm*, TESForm*);
extern void FUN_1413d3aa0(PapyrusVM*, unsigned, BGSListForm*);

void FUN_1413d3670(PapyrusVM** machine) {
    typedef BSScript::NativeFunction0<BGSListForm, void> Command;
    typedef BSScript::NativeFunction0<BGSListForm, unsigned> SizeGetter;
    const char* object = "FormList";
    MemoryContext registration(NativeRegistration);
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413d40c0(storage, "AddForm", object, FUN_1413d3a20, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413d3eb0(storage, "Find", object, FUN_1413d35e0, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413d3fb0(storage, "GetAt", object, FUN_1413d3a40, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new SizeGetter("GetSize", object, FUN_1413d3630, DAT_142da0088));
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413d41c0(storage, "HasForm", object, FUN_1413d3a60, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    {
        void* storage = NativeFunctionBase::operator new(sizeof(Command));
        NativeFunctionBase* method = storage ? FUN_1413d40c0(storage, "RemoveAddedForm", object, FUN_1413d3a80, machine) : 0;
        (*machine)->methods->bindNativeMethod(*machine, method);
    }
    (*machine)->methods->bindNativeMethod(*machine, new Command("Revert", object, FUN_1413d3aa0, DAT_142da0238));
    registration.restore();
}
}   // namespace f4m_1413d3670

// @f4 0x1413d3a20
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a20 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

void FUN_1413d3a20(void*, void*, BGSListForm* list, TESForm* form)
{
    list->AddScriptAddedForm(form);
}
}   // namespace f4m_1413d3a20
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a40
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a40 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

TESForm* FUN_1413d3a40(void*, void*, BGSListForm* list, unsigned index)
{
    return list->GetItemAtIndex(index);
}
}   // namespace f4m_1413d3a40
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3a60
namespace f4m_1413d3a60 {
int FUN_1404b07c0(void* c, void* d);

bool FUN_1413d3a60(void* a, void* b, void* c, void* d)
{
    return FUN_1404b07c0(c, d) >= 0;
}
}   // namespace f4m_1413d3a60

// @f4 0x1413d3a80
#pragma push_macro("F4_BGS_LIST_FORM_DECL")
namespace f4m_1413d3a80 {
#ifndef F4_BGS_LIST_FORM_DECL
#define F4_BGS_LIST_FORM_DECL
class TESForm;
class BGSListForm
{
public:
    void AddScriptAddedForm(TESForm*);
    TESForm* GetItemAtIndex(unsigned);
    void RemoveScriptAddedForm(TESForm*);
};
#endif

void FUN_1413d3a80(void*, void*, BGSListForm* list, TESForm* form)
{
    list->RemoveScriptAddedForm(form);
}
}   // namespace f4m_1413d3a80
#pragma pop_macro("F4_BGS_LIST_FORM_DECL")

// @f4 0x1413d3aa0
namespace f4m_1413d3aa0 {
// Same code as 0x14088d7f0 (matched). Original name unknown.

void FUN_1404b09d0(void*, void*, void*);

void FUN_1413d3aa0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_1404b09d0(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1413d3aa0

// @f4 0x1413d3ce0
namespace f4m_1413d3ce0 {
class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();

    long refCount;
    const char* name;
};

class ScriptObject
{
public:
    uint64_t unk00;
    ObjectTypeInfo* type;
};

struct ScriptObjectPtr
{
    ScriptObject* object;
};

class HandlePolicy
{
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(uint32_t typeID, uint64_t handle);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* object);
};

class BindPolicy
{
public:
    void FUN_1426e3bc0(ScriptObjectPtr& object, uint64_t handle);
};

class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const char* const& name, uint32_t& typeID);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual BindPolicy* GetObjectBindPolicy();
};

struct TypeInfoPtr
{
    ObjectTypeInfo* object;

    void Release()
    {
        ObjectTypeInfo* current = object;
        if (current && _InterlockedDecrement(&current->refCount) == 0)
            delete current;
    }
};

// Binds the script object to the handle of the given game object when the handle has the script's type.
void FUN_1413d3ce0(ScriptObjectPtr& object, const void* gameObject, HandlePolicy* policy, VirtualMachine* vm)
{
    uint32_t typeID = 0;
    TypeInfoPtr type;
    type.object = 0;
    if (object.object->type) {
        type.object = object.object->type;
        _InterlockedIncrement(&type.object->refCount);
    }
    if (vm->GetTypeIDForScriptObject(type.object->name, typeID)) {
        uint64_t handle = policy->GetHandleForObject(0, gameObject);
        if (policy->HandleIsType(typeID, handle) || handle == policy->EmptyHandle())
            vm->GetObjectBindPolicy()->FUN_1426e3bc0(object, handle);
    }
    type.Release();
}
}   // namespace f4m_1413d3ce0

// @f4 0x1413d3db0
namespace f4m_1413d3db0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da0088[];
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

NativeFunction* FUN_1413d3db0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da0088;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413d3db0

// @f4 0x1413d3e30
namespace f4m_1413d3e30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da0238[];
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

NativeFunction* FUN_1413d3e30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da0238;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1413d3e30
