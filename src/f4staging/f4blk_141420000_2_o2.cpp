// src/f4staging/f4blk_141420000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141422020
namespace f4m_141422020 {
// GameScript::ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8>
struct SetMotionTypeFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da9590[];  // ConcreteDelayFunctorFactory<SetMotionTypeFunctor, 8> vftable

void FUN_1412d4920(uint32_t functorType, SetMotionTypeFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetMotionTypeFunctor,8> (constructor: vtable store, then registers the factory)
SetMotionTypeFunctorFactory* SetMotionTypeFunctorFactory_Construct(SetMotionTypeFunctorFactory* factory)
{
    factory->vtable = DAT_142da9590;
    FUN_1412d4920(0x8, factory);
    return factory;
}
}   // namespace f4m_141422020

// @f4 0x141422050
namespace f4m_141422050 {
// GameScript::ConcreteDelayFunctorFactory<SetPositionFunctor, 6>
struct SetPositionFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da77c0[];  // ConcreteDelayFunctorFactory<SetPositionFunctor, 6> vftable

void FUN_1412d4920(uint32_t functorType, SetPositionFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetPositionFunctor,6> (constructor: vtable store, then registers the factory)
SetPositionFunctorFactory* SetPositionFunctorFactory_Construct(SetPositionFunctorFactory* factory)
{
    factory->vtable = DAT_142da77c0;
    FUN_1412d4920(0x6, factory);
    return factory;
}
}   // namespace f4m_141422050

// @f4 0x141422080
namespace f4m_141422080 {
// GameScript::ConcreteDelayFunctorFactory<SetScaleFunctor, 11>
struct SetScaleFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da93a8[];  // ConcreteDelayFunctorFactory<SetScaleFunctor, 11> vftable

void FUN_1412d4920(uint32_t functorType, SetScaleFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<SetScaleFunctor,11> (constructor: vtable store, then registers the factory)
SetScaleFunctorFactory* SetScaleFunctorFactory_Construct(SetScaleFunctorFactory* factory)
{
    factory->vtable = DAT_142da93a8;
    FUN_1412d4920(0xb, factory);
    return factory;
}
}   // namespace f4m_141422080

// @f4 0x1414220b0
namespace f4m_1414220b0 {
// GameScript::ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24>
struct WaitFor3DFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7be8[];  // ConcreteDelayFunctorFactory<WaitFor3DFunctor, 24> vftable

void FUN_1412d4920(uint32_t functorType, WaitFor3DFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<WaitFor3DFunctor,24> (constructor: vtable store, then registers the factory)
WaitFor3DFunctorFactory* WaitFor3DFunctorFactory_Construct(WaitFor3DFunctorFactory* factory)
{
    factory->vtable = DAT_142da7be8;
    FUN_1412d4920(0x18, factory);
    return factory;
}
}   // namespace f4m_1414220b0

// @f4 0x1414220e0
namespace f4m_1414220e0 {
// GameScript::ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28>
struct WaitForResourceRecalcFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142da7c48[];  // ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor, 28> vftable

void FUN_1412d4920(uint32_t functorType, WaitForResourceRecalcFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<WaitForResourceRecalcFunctor,28> (constructor: vtable store, then registers the factory)
WaitForResourceRecalcFunctorFactory* WaitForResourceRecalcFunctorFactory_Construct(WaitForResourceRecalcFunctorFactory* factory)
{
    factory->vtable = DAT_142da7c48;
    FUN_1412d4920(0x1c, factory);
    return factory;
}
}   // namespace f4m_1414220e0

// @f4 0x1414225f0
namespace f4m_1414225f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142daf378[];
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

NativeFunction* FUN_1414225f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142daf378;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
	}
	return apThis;
}
}   // namespace f4m_1414225f0

// @f4 0x141422670
namespace f4m_141422670 {
struct RefrOrInventoryObj;
struct NativeReferencePredicate;

typedef bool (*ReferencePredicate)(RefrOrInventoryObj*);

extern void* DAT_142dad038;
extern __declspec(thread) int32_t DAT_146a8c9c0;

NativeReferencePredicate* FUN_14270da50(NativeReferencePredicate* function, const char* name,
                                   const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum PrimitiveKind { kBoolean = 5 };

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

    explicit ScriptType(PrimitiveKind kind)
        : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter() { previous = DAT_146a8c9c0; }
    void Leave() { DAT_146a8c9c0 = previous; }
};

struct NativeReferencePredicate
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    void* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ReferencePredicate predicate;

    NativeReferencePredicate* FUN_141422670(const char* name, const char* scriptClass, ReferencePredicate callback);
};

NativeReferencePredicate* NativeReferencePredicate::FUN_141422670(const char* name, const char* scriptClass,
                                                          ReferencePredicate callback)
{
    FUN_14270da50(this, name, scriptClass, false, 0);
    predicate = callback;
    dispatch = &DAT_142dad038;

    AllocationContextScope scope;
    scope.Enter();
    returnType = ScriptType(ScriptType::kBoolean);
    scope.Leave();
    return this;
}
}   // namespace f4m_141422670

// @f4 0x1414226f0
namespace f4m_1414226f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dabd08[];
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

NativeFunction* FUN_1414226f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dabd08;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1414226f0

// @f4 0x141422770
namespace f4m_141422770 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dac8b8[];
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

NativeFunction* FUN_141422770(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dac8b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_141422770

// @f4 0x1414227f0
namespace f4m_1414227f0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142dab7f8[];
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

NativeFunction* FUN_1414227f0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 0);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142dab7f8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1414227f0

// @f4 0x141422e90
namespace f4m_141422e90 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;

void FUN_14270da50(void* function, void* name, void* className, int a, int b) throw();
void FUN_141443f70(void*** out, void* source) throw();

class __declspec(novtable) NativeFunctionBase {
public:
    NativeFunctionBase(void* name, void* className) throw()
    {
        FUN_14270da50(this, name, className, 0, 0);
    }

    virtual void Slot0();

    char field08[0x20];
    void* returnType;
    char field30[0x20];
    void* callback;
};

class TESObjectREFR;
class BGSLocationRefType;

namespace BSScript {

template <class T>
class ArrayWrapper {
};

// src: RTTI (BSScript::NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType *>> vtable)
template <class Base, class Result>
class NativeFunction0 : public NativeFunctionBase {
public:
    NativeFunction0(void* name, void* className, void* callback, void** type) throw();

    virtual void Slot0();
};

template <class Base, class Result>
NativeFunction0<Base, Result>::NativeFunction0(void* name, void* className, void* function, void** type) throw()
    : NativeFunctionBase(name, className)
{
    callback = function;
    unsigned int saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x12;
    FUN_141443f70(&type, *type);
    returnType = type;
    DAT_146a8c9c0 = saved;
}

template NativeFunction0<TESObjectREFR, ArrayWrapper<BGSLocationRefType*> >::NativeFunction0(void*, void*, void*, void**) throw();

}
}   // namespace f4m_141422e90

// @f4 0x141422f20
namespace f4m_141422f20 {
extern __declspec(thread) uint32_t DAT_146a8c9c0; // the calling thread's current memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = previous; }

    uint32_t previous;
};

class TESObjectREFR;

namespace BSScript
{
    // A value's type: a small type code, or a pointer to a complex type.
    union TypeInfo_141422f20
    {
        TypeInfo_141422f20() {}
        TypeInfo_141422f20(uint32_t code)
        {
            raw = 0;
            this->code = code;
        }

        uint32_t code;
        uint64_t raw;
    };

    struct Parameter_141422f20
    {
        const char*        name; // 0x00
        TypeInfo_141422f20 type; // 0x08
    };

    // src: RTTI
    class NativeFunctionBase
    {
    public:
        NativeFunctionBase() {}
        virtual ~NativeFunctionBase() {}

        uint8_t              unk08[0x20];
        TypeInfo_141422f20   returnType; // 0x28
        Parameter_141422f20* parameters; // 0x30
        uint8_t              unk38[0x18];
    };

    void FUN_14270da50(NativeFunctionBase* function, const char* name, const char* className, bool isStatic, uint32_t parameterCount);

    // src: RTTI
    template <class Base, class Result>
    class NativeFunction0 : public NativeFunctionBase
    {
    public:
        typedef Result (*Callback)(Base* base);

        NativeFunction0() {}
        virtual ~NativeFunction0() {}

        NativeFunction0* FUN_141422f20(const char* name, const char* className, Callback callback);

        Callback callback; // 0x50
    };

    // Constructor: a native function with no result and no parameters.
    template <>
    NativeFunction0<TESObjectREFR, void>* NativeFunction0<TESObjectREFR, void>::FUN_141422f20(const char* name, const char* className, Callback callback)
    {
        FUN_14270da50(this, name, className, false, 0);
        this->callback = callback;
        this->NativeFunction0::NativeFunction0();
        MemoryContextScope scope(0x12);
        returnType = TypeInfo_141422f20(0);
        return this;
    }
}
}   // namespace f4m_141422f20

// @f4 0x141422fa0
namespace f4m_141422fa0 {
extern char DAT_142daa268;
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
Function* FUN_141422fa0(Function* object, void* first, void* second, void* callback) {
    FUN_14270da50(object, first, second, 0, 0);
    object->callback = callback;
    object->vtable = &DAT_142daa268;
    TypeCode code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->returnType = code;
    return object;
}
}   // namespace f4m_141422fa0
