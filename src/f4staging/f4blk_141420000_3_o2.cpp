// src/f4staging/f4blk_141420000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141423020
namespace f4m_141423020 {
class TESObjectREFR;
class BGSKeyword;
class BGSMessage;
class BGSLocation;
class BGSListForm;
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Keyword = 4, Message = 108, Location = 107, ListForm = 94 };
enum ScriptType { Object = 1, Integer = 3, Boolean = 5 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        FUN_1426fcb40(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef unsigned (*Callback)(VirtualMachine*, unsigned, TESObjectREFR*, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool);
    Callback callback;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() const { DAT_146a8c9c0 = previous; }
};
extern const NativeDispatch DAT_142dae1f8;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* FUN_141423020(NativeFunction* function, const char* name, const char* object,
                        NativeFunction::Callback callback, VirtualMachine** vm) {
    FUN_14270da50(function, name, object, false, 10);
    function->dispatch = &DAT_142dae1f8;
    function->callback = callback;
    MemoryContext context(18);
    function->result = TypeInfo(Integer);
    function->parameters.entries[0].type = formType<Keyword>(*vm);
    function->parameters.entries[1].type = formType<Message>(*vm);
    function->parameters.entries[2].type = formType<Location>(*vm);
    function->parameters.entries[3].type = formType<ListForm>(*vm);
    function->parameters.entries[4].type = formType<ListForm>(*vm);
    function->parameters.entries[5].type = TypeInfo(Boolean);
    function->parameters.entries[6].type = TypeInfo(Boolean);
    function->parameters.entries[7].type = TypeInfo(Boolean);
    function->parameters.entries[8].type = TypeInfo(Boolean);
    function->parameters.entries[9].type = TypeInfo(Boolean);
    context.restore();
    return function;
}
}   // namespace f4m_141423020

// @f4 0x141423320
namespace f4m_141423320 {
class TESObjectREFR;
class BGSKeyword;
class BGSMessage;
class BGSLocation;
class BGSListForm;
struct VirtualMachine;
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    volatile long references;
};
struct TypeInfo {
    union Data { uintptr_t value; unsigned raw; ObjectTypeInfo* object; } data;
    TypeInfo() {}
    TypeInfo(unsigned type) { data.value = 0; data.raw = type; }
    TypeInfo& operator=(const TypeInfo& type) { data = type.data; return *this; }
};
struct ObjectTypePtr {
    ObjectTypeInfo* ptr;
    ObjectTypePtr() : ptr(0) {}
    void release() {
        ObjectTypeInfo* object = ptr;
        if (object && !_InterlockedDecrement(&object->references)) delete object;
    }
};
extern TypeInfo FUN_1426fcb40(const ObjectTypePtr&, bool) throw();
struct VMMethods {
    void (*precedingMethods[9])();
    bool (*getType)(VirtualMachine*, unsigned, ObjectTypePtr&);
};
struct VirtualMachine {
    VMMethods* methods;
};
enum FormType { Keyword = 4, Message = 108, Location = 107, ListForm = 94 };
enum ScriptType { Object = 1, Integer = 3, Boolean = 5 };

template<FormType Form> inline TypeInfo formType(VirtualMachine* vm) {
    TypeInfo resolved;
    ObjectTypePtr handle;
    resolved.data = (vm->methods->getType(vm, Form, handle) ?
        FUN_1426fcb40(handle, false) : TypeInfo(Object)).data;
    handle.release();
    return resolved;
}
struct Parameter { const char* name; TypeInfo type; };
struct NativeFunction {
    const struct NativeDispatch* dispatch;
    unsigned references;
    const char* name;
    const char* objectName;
    const char* stateName;
    TypeInfo result;
    struct ParameterTable {
        Parameter* entries;
        unsigned short count, total;
    } parameters;
    bool isStatic;
    unsigned char flags[2];
    unsigned userFlags;
    const char* documentation;
    typedef bool (*Callback)(VirtualMachine*, unsigned, TESObjectREFR*, BGSKeyword*, BGSMessage*, BGSLocation*, BGSListForm*, BGSListForm*, bool, bool, bool, bool, bool);
    Callback callback;
};
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = category; }
    void restore() const { DAT_146a8c9c0 = previous; }
};
extern const NativeDispatch DAT_142dae058;
extern void FUN_14270da50(NativeFunction*, const char*, const char*, bool, unsigned) throw();

NativeFunction* FUN_141423320(NativeFunction* function, const char* name, const char* object,
                        NativeFunction::Callback callback, VirtualMachine** vm) {
    FUN_14270da50(function, name, object, false, 10);
    function->dispatch = &DAT_142dae058;
    function->callback = callback;
    MemoryContext context(18);
    function->result = TypeInfo(Boolean);
    function->parameters.entries[0].type = formType<Keyword>(*vm);
    function->parameters.entries[1].type = formType<Message>(*vm);
    function->parameters.entries[2].type = formType<Location>(*vm);
    function->parameters.entries[3].type = formType<ListForm>(*vm);
    function->parameters.entries[4].type = formType<ListForm>(*vm);
    function->parameters.entries[5].type = TypeInfo(Boolean);
    function->parameters.entries[6].type = TypeInfo(Boolean);
    function->parameters.entries[7].type = TypeInfo(Boolean);
    function->parameters.entries[8].type = TypeInfo(Boolean);
    function->parameters.entries[9].type = TypeInfo(Boolean);
    context.restore();
    return function;
}
}   // namespace f4m_141423320

// @f4 0x141423a10
namespace f4m_141423a10 {
extern char DAT_142db0678;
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
ScopeObject* FUN_141423a10(ScopeObject* object, void* first, void* second, void* extra)
{
    FUN_14270da50(object, first, second, 0, 1);
    object->vtable = &DAT_142db0678;
    object->field_50 = extra;
    AllocationTagScope scope(0x12);
    object->field_28 = TypeDesc(0);
    SlotOwner* owner = object->field_30;
    owner->type = TypeDesc(5);
    return object;
}
}   // namespace f4m_141423a10

// @f4 0x141423cb0
namespace f4m_141423cb0 {
// Base object constructor taking a name, a doc string and two flags.
void FUN_14270da50(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern __declspec(thread) int DAT_146a8c9c0;

// Vtable of the derived object.
extern char DAT_142dab068;

namespace Generic {

enum Type {
    kType_None,
    kType_Object,
    kType_String,
    kType_Int,
    kType_Float,
    kType_Bool
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeDesc {
    uint64_t raw;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeDesc(Type code) {
        raw = 0;
        value.type = code;
    }
};

// Tags the allocations made while the signatures of the new function are built.
struct AllocationTagScope {
    int previous;

    AllocationTagScope(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~AllocationTagScope() { DAT_146a8c9c0 = previous; }
};

struct TypedObject {
    void* m_vtable;          // +0x00
    void* m_name;            // +0x08
    void* m_docString;       // +0x10
    void* m_parent;          // +0x18
    void* m_extra;           // +0x20
    TypeDesc m_returnType;   // +0x28
    TypeDesc* m_paramTypes;  // +0x30
    void* m_paramCount;      // +0x38
    void* m_flags;           // +0x40
    void* m_frameSize;       // +0x48
    void* m_function;        // +0x50
};

}  // namespace Generic

Generic::TypedObject* FUN_141423cb0(Generic::TypedObject* self, const char* name, const char* docString, void* function)
{
    FUN_14270da50(self, name, docString, 0, 1);
    self->m_function = function;
    self->m_vtable = &DAT_142dab068;
    Generic::AllocationTagScope tag(0x12);
    Generic::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = Generic::TypeDesc(Generic::kType_Bool);
    Generic::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = Generic::TypeDesc(Generic::kType_Bool);
    return self;
}
}   // namespace f4m_141423cb0

// @f4 0x141423d50
namespace f4m_141423d50 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dab9c8[];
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

NativeFunction* FUN_141423d50(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dab9c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141423d50

// @f4 0x141423df0
namespace f4m_141423df0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142daa688[];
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

NativeFunction* FUN_141423df0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142daa688;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141423df0

// @f4 0x141423f90
namespace f4m_141423f90 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dabaa8[];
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

NativeFunction* FUN_141423f90(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dabaa8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_141423f90
