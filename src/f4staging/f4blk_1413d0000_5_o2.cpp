// src/f4staging/f4blk_1413d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413d5050
namespace f4m_1413d5050 {
extern const float DAT_14381aa38;

float FUN_1413d5050(void*, void*, void*, float value)
{
    return DAT_14381aa38 * value;
}
}   // namespace f4m_1413d5050

// @f4 0x1413d5120
namespace f4m_1413d5120 {
extern const float DAT_14381aa34;

float FUN_1413d5120(void*, void*, void*, float value)
{
    return DAT_14381aa34 * value;
}
}   // namespace f4m_1413d5120

// @f4 0x1413d52a0
namespace f4m_1413d52a0 {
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

extern const void* const DAT_142da03d8[]; // float(float)
extern const void* const DAT_142da04c8[]; // int(float)
extern const void* const DAT_142da05b8[]; // float(float, float)

void DAT_1413d5dc0();
void FUN_1413d4de0();
void FUN_1413d4e90();
void FUN_1413d4f40();
void DAT_1413d4f60();
void FUN_1413d4fa0();
void DAT_1413d5050();
void DAT_1413d5070();
void FUN_1413d50b0();
void DAT_1413d5120();
void FUN_1413d5140();
void DAT_1413d5de0();
void FUN_1413d51f0();

NativeFunction* FUN_14270da50(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    FUN_14270da50(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    FUN_14270da50(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

// Registers the native Math functions and enables each for tasklets.
void FUN_1413d52a0(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x12);

    machine->BindNativeMethod(NewFunction1("abs", "Math", DAT_1413d5dc0, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "abs", true);
    machine->BindNativeMethod(NewFunction1("acos", "Math", FUN_1413d4de0, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "acos", true);
    machine->BindNativeMethod(NewFunction1("asin", "Math", FUN_1413d4e90, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "asin", true);
    machine->BindNativeMethod(NewFunction1("atan", "Math", FUN_1413d4f40, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "atan", true);
    machine->BindNativeMethod(NewFunction1("Ceiling", "Math", DAT_1413d4f60, DAT_142da04c8,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Ceiling", true);
    machine->BindNativeMethod(NewFunction1("cos", "Math", FUN_1413d4fa0, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "cos", true);
    machine->BindNativeMethod(NewFunction1("DegreesToRadians", "Math", DAT_1413d5050, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "DegreesToRadians", true);
    machine->BindNativeMethod(NewFunction1("Floor", "Math", DAT_1413d5070, DAT_142da04c8,
                                           ScriptType::kInteger, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "Floor", true);
    machine->BindNativeMethod(NewFunction2("pow", "Math", FUN_1413d50b0, DAT_142da05b8,
                                           ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "pow", true);
    machine->BindNativeMethod(NewFunction1("RadiansToDegrees", "Math", DAT_1413d5120, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "RadiansToDegrees", true);
    machine->BindNativeMethod(NewFunction1("sin", "Math", FUN_1413d5140, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sin", true);
    machine->BindNativeMethod(NewFunction1("sqrt", "Math", DAT_1413d5de0, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "sqrt", true);
    machine->BindNativeMethod(NewFunction1("tan", "Math", FUN_1413d51f0, DAT_142da03d8,
                                           ScriptType::kFloat, ScriptType::kFloat));
    machine->SetCallableFromTasklets("Math", "tan", true);
    context.Leave();
}
}   // namespace f4m_1413d52a0

// @f4 0x1413d5df0
namespace f4m_1413d5df0 {
class TESFaction;
typedef void (*StaticFloatCallback)(TESFaction*, uint32_t);

extern void* DAT_142da04c8;
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct NativeFloatFunction;
void FUN_14270da50(NativeFloatFunction* function, const char* name,
                    const char* scriptClass, bool isStatic, uint32_t parameterCount);

struct ScriptType
{
    enum Kind { kInteger = 3, kFloat = 4 };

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

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(Kind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct NativeFloatFunction
{
    void** dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint32_t parameterCount;
    uint32_t parameterCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    StaticFloatCallback callback;

    NativeFloatFunction* FUN_1413d5df0(const char* name, const char* scriptClass, StaticFloatCallback function);
};

NativeFloatFunction* NativeFloatFunction::FUN_1413d5df0(const char* name, const char* scriptClass,
                                                            StaticFloatCallback function)
{
    FUN_14270da50(this, name, scriptClass, true, 1);
    callback = function;
    dispatch = &DAT_142da04c8;

    AllocationContextScope scope;
    scope.Enter(0x12);
    returnType = ScriptType(ScriptType::kInteger);
    parameters[0].type = ScriptType(ScriptType::kFloat);
    scope.Leave();
    return this;
}
}   // namespace f4m_1413d5df0

// @f4 0x1413d5e90
namespace f4m_1413d5e90 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da03d8[];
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

NativeFunction* FUN_1413d5e90(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da03d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413d5e90

// @f4 0x1413d5f30
namespace f4m_1413d5f30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142da05b8[];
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

NativeFunction* FUN_1413d5f30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142da05b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413d5f30
