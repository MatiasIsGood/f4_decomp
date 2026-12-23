// src/f4staging/f4blk_141390000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413950e0
namespace f4m_1413950e0 {
struct Object;
struct Object2;

struct Object
{
    void* m0;
    void* m8;
};

struct Object2
{
    void* m0;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

Object2* FUN_1413a39d0(void*);
void FUN_1426f0960(void*);

void* FUN_1413950e0(Object* arVM)
{
    __int64 tmp;
    StackObj20 tmp2;
    arVM->m0 = 0;
    (*(int*)&arVM->m0) = 0;
    arVM->m8 = 0;
    Object2* __restrict typeInfo = FUN_1413a39d0(&tmp);
    void* old0 = arVM->m0;
    tmp2.m0 = old0;
    arVM->m0 = typeInfo->m0;
    void* old8 = arVM->m8;
    (&arVM->m8)[0] = 0;
    tmp2.m8 = old8;
    FUN_1426f0960(&tmp2);
    return arVM;
}
}   // namespace f4m_1413950e0

// @f4 0x141395140
namespace f4m_141395140 {
void FUN_1426f0fb0(void*);

void* FUN_141395140(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    FUN_1426f0fb0(apArg1);
    return apArg1;
}
}   // namespace f4m_141395140

// @f4 0x141395170
namespace f4m_141395170 {
struct ScriptEntry;
struct ScriptStorage;

uint32_t* FUN_141b10d00(uint32_t* count);

struct ScriptEntryArray
{
    struct Storage
    {
        ScriptStorage* allocator;
        ScriptEntry* entries;
        uint32_t capacity;
    } storage;

    uint32_t count;

    ScriptEntryArray* FUN_141395170();
};

ScriptEntryArray* ScriptEntryArray::FUN_141395170()
{
    storage.allocator = 0;
    storage.entries = 0;
    storage.capacity = 0;
    FUN_141b10d00(&count);
    return this;
}
}   // namespace f4m_141395170

// @f4 0x1413951a0
namespace f4m_1413951a0 {
void FUN_141b10d00(void* apThis);

void** FUN_1413951a0(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1413951a0

// @f4 0x1413951f0
namespace f4m_1413951f0 {
// GameScript::ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13>
struct AttachAshPileFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93bc8[];  // ConcreteDelayFunctorFactory<AttachAshPileFunctor, 13> vftable

void FUN_1412d4920(uint32_t functorType, AttachAshPileFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<AttachAshPileFunctor,13> (constructor: vtable store, then registers the factory)
AttachAshPileFunctorFactory* AttachAshPileFunctorFactory_Construct(AttachAshPileFunctorFactory* factory)
{
    factory->vtable = DAT_142d93bc8;
    FUN_1412d4920(0xd, factory);
    return factory;
}
}   // namespace f4m_1413951f0

// @f4 0x141395220
namespace f4m_141395220 {
// GameScript::ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10>
struct MoveToPackLocFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d94508[];  // ConcreteDelayFunctorFactory<MoveToPackLocFunctor, 10> vftable

void FUN_1412d4920(uint32_t functorType, MoveToPackLocFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<MoveToPackLocFunctor,10> (constructor: vtable store, then registers the factory)
MoveToPackLocFunctorFactory* MoveToPackLocFunctorFactory_Construct(MoveToPackLocFunctorFactory* factory)
{
    factory->vtable = DAT_142d94508;
    FUN_1412d4920(0xa, factory);
    return factory;
}
}   // namespace f4m_141395220

// @f4 0x141395250
namespace f4m_141395250 {
// GameScript::ConcreteDelayFunctorFactory<ResurrectFunctor, 20>
struct ResurrectFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d93c88[];  // ConcreteDelayFunctorFactory<ResurrectFunctor, 20> vftable

void FUN_1412d4920(uint32_t functorType, ResurrectFunctorFactory* factory);

// src: RTTI ConcreteDelayFunctorFactory<ResurrectFunctor,20> (constructor: vtable store, then registers the factory)
ResurrectFunctorFactory* ResurrectFunctorFactory_Construct(ResurrectFunctorFactory* factory)
{
    factory->vtable = DAT_142d93c88;
    FUN_1412d4920(0x14, factory);
    return factory;
}
}   // namespace f4m_141395250

// @f4 0x141395280
namespace f4m_141395280 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96398[];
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

NativeFunction* FUN_141395280(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96398;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395280

// @f4 0x141395300
namespace f4m_141395300 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d95b78[];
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

NativeFunction* FUN_141395300(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d95b78;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395300

// @f4 0x141395380
namespace f4m_141395380 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96638[];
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

NativeFunction* FUN_141395380(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96638;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141395380

// @f4 0x141395ab0
namespace f4m_141395ab0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d95228[];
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

NativeFunction* FUN_141395ab0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d95228;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_141395ab0

// @f4 0x141395b30
namespace f4m_141395b30 {
extern char DAT_142d95308;
extern __declspec(thread) int DAT_146a8c9c0;
void FUN_14270da50(void* object, void* first, void* second, int third, int fourth);

struct TypeCode {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeCode() { raw = 0; }
    union {
        uint64_t raw;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = tag;
    }
    ~ScopedTag() { DAT_146a8c9c0 = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeCode returnType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* FUN_141395b30(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142d95308;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_141395b30

// @f4 0x141395bb0
namespace f4m_141395bb0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d96158[];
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

NativeFunction* FUN_141395bb0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d96158;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141395bb0
