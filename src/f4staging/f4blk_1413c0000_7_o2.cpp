// src/f4staging/f4blk_1413c0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x1413c74c0
namespace f4m_1413c74c0 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1413c74c0(char* arg0, char* arg1)
{
    uint8_t out1;
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*, uint32_t, uint8_t*)>(arg0))[4](arg0, 1, &out1);
    if (result2 == 0) {
        uint8_t value3 = out1;
        *reinterpret_cast<uint8_t*>(arg1) = value3;
    }
    return result2;
}
}   // namespace f4m_1413c74c0

// @f4 0x1413c74f0
namespace f4m_1413c74f0 {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<TESBoundObject*>: a BSTArray<TESBoundObject*, BSScrapArrayAllocator>.
class TESBoundObjectPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapArray* TESBoundObjectPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(TESBoundObject*));
    return this;
}
}   // namespace f4m_1413c74f0

// @f4 0x1413c7560
namespace f4m_1413c7560 {
void FUN_141b10d00(void* apThis);

void** FUN_1413c7560(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	FUN_141b10d00(apThis + 3);
	return apThis;
}
}   // namespace f4m_1413c7560

// @f4 0x1413c7590
namespace f4m_1413c7590 {
class TESBoundObject;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<TESBoundObject*, BSScrapArrayAllocator>
class TESBoundObjectPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    TESBoundObjectPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
TESBoundObjectPtrScrapBSTArray* TESBoundObjectPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(TESBoundObject*));
    return this;
}
}   // namespace f4m_1413c7590

// @f4 0x1413c7600
namespace f4m_1413c7600 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_1413c7600(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1413c7600

// @f4 0x1413c7630
namespace f4m_1413c7630 {
extern char DAT_142d9f340;

void FUN_14270a120(void* object);
void FUN_141b41ca0(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* FUN_1413c7630(CachedErrorMessageImpl* object, void* lambda)
{
    FUN_14270a120(object);
    object->lambda = lambda;
    object->vtable = &DAT_142d9f340;
    FUN_141b41ca0(&object->cachedMessage);
    return object;
}
}   // namespace f4m_1413c7630

// @f4 0x1413c7670
namespace f4m_1413c7670 {
// GameScript::ConcreteDelayFunctorFactory<PlayBinkFunctor, 25>
struct PlayBinkFunctorFactory
{
    const void* vtable;
};

extern const void* const DAT_142d9ce98[];  // ConcreteDelayFunctorFactory<PlayBinkFunctor, 25> vftable

void FUN_1412d4920(uint32_t functorType, PlayBinkFunctorFactory* factory);  // DelayFunctorFactory registry: register type

// src: RTTI ConcreteDelayFunctorFactory<PlayBinkFunctor,25> (constructor: vtable store, then registers the factory)
PlayBinkFunctorFactory* PlayBinkFunctorFactory_Construct(PlayBinkFunctorFactory* factory)
{
    factory->vtable = DAT_142d9ce98;
    FUN_1412d4920(0x19, factory);
    return factory;
}
}   // namespace f4m_1413c7670

// @f4 0x1413c76a0
namespace f4m_1413c76a0 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // thread memory context


struct ScopedMemoryContext_1413c76a0
{
    explicit ScopedMemoryContext_1413c76a0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedMemoryContext_1413c76a0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSScript
{
    struct StaticFunctionTag;

    // Script type descriptor: raw type id in the low dword (5 = bool, 4 = float).
    struct TypeInfo
    {
        explicit TypeInfo(uint32_t rawType) : raw(0) { type = rawType; }

        union
        {
            uint64_t raw;
            uint32_t type;
        };
    };

    struct ParameterInfo
    {
        void* name;      // 0x00
        TypeInfo type;   // 0x08
    };

    // Stand-in for BSScript::NF_util::NativeFunctionBase (src: RTTI); its constructor is FUN_14270da50.
    class NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunctionBase_FUN_14270da50(const char* name, const char* className, bool isStatic, uint32_t parameterCount);
        virtual ~NativeFunctionBase_FUN_14270da50();

        char pad08[0x20];
        TypeInfo returnType;         // 0x28
        ParameterInfo* parameters;   // 0x30
        char pad38[0x18];
    };

    // src: RTTI (vtable ??_7?$NativeFunction0@UStaticFunctionTag@BSScript@@H@BSScript@@6B@)
    template <class Base, class R>
    class NativeFunction0 : public NativeFunctionBase_FUN_14270da50
    {
    public:
        NativeFunction0(const char* name, const char* className, void* function);
        virtual ~NativeFunction0();

        void* callback;              // 0x50
    };
}

// Registers the return type (int ()) of a static function under memory context 0x12.
template <>
BSScript::NativeFunction0<BSScript::StaticFunctionTag, int>::NativeFunction0(const char* name, const char* className, void* function)
    : NativeFunctionBase_FUN_14270da50(name, className, true, 0), callback(function)
{
    ScopedMemoryContext_1413c76a0 context(0x12);
    returnType = TypeInfo(3);
}
}   // namespace f4m_1413c76a0

// @f4 0x1413c7720
namespace f4m_1413c7720 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;
extern const void* const DAT_142d9df48; // BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable

// Sets the thread's current context id for the lifetime of the scope.
struct ScopedThreadContext {
    ScopedThreadContext(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~ScopedThreadContext() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

namespace BSScript {

struct StaticFunctionTag {
};

class NativeFunctionBase;
}

void FUN_14270da50(BSScript::NativeFunctionBase* function, const char* name, const char* className, bool isStatic,
                   uint32_t paramCount);

namespace BSScript {

// A script variable type; the raw value holds either a basic type id or a class pointer.
struct TypeInfo {
    TypeInfo() {}
    explicit TypeInfo(uint32_t type)
    {
        raw = 0;
        basicType = type;
    }
    union {
        uint64_t raw;
        uint32_t basicType;
    };
};

// The base of native script functions; its constructor is out of line.
class NativeFunctionBase
{
public:
    NativeFunctionBase(const char* name, const char* className, bool isStatic, uint32_t paramCount)
    {
        FUN_14270da50(this, name, className, isStatic, paramCount);
    }

    const void* vtable;
    char header[0x20];
    TypeInfo returnType;
    char parameters[0x20];
};

// NativeFunction0<StaticFunctionTag, float>: a static native function with no parameters returning a float.
class StaticFloatNativeFunction0 : public NativeFunctionBase
{
public:
    typedef float (*Callback)(StaticFunctionTag* base);

    StaticFloatNativeFunction0(const char* name, const char* className, Callback callback);

    Callback callback;
};

// src: RTTI (BSScript::NativeFunction0<BSScript::StaticFunctionTag, float> vtable); float is script type 4
StaticFloatNativeFunction0::StaticFloatNativeFunction0(const char* name, const char* className, Callback callback)
    : NativeFunctionBase(name, className, true, 0), callback(callback)
{
    vtable = &DAT_142d9df48;
    ScopedThreadContext scope(DAT_146a8c9c0);
    returnType = TypeInfo(4);
}
}
}   // namespace f4m_1413c7720

// @f4 0x1413c7ad0
namespace f4m_1413c7ad0 {
struct StaticFunctionTag;
typedef bool (*StaticBoolCallback)(StaticFunctionTag*);

union ScriptType
{
    void* complexType;
    uint32_t rawType;

    ScriptType() : complexType(0) {}

    void SetBool()
    {
        rawType = 5;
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
    StaticBoolCallback callback;
};

extern const void* DAT_142d9e2b8[];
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

NativeFunction* FUN_1413c7ad0(NativeFunction* function, const char* name,
                              const char* className, StaticBoolCallback callback)
{
    FUN_14270da50(function, name, className, true, 0);
    function->callback = callback;
    function->vtable = DAT_142d9e2b8;

    AllocationScope scope;
    scope.Enter();
    ScriptType result;
    result.SetBool();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace f4m_1413c7ad0

// @f4 0x1413c7b50
namespace f4m_1413c7b50 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9db18[];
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

NativeFunction* FUN_1413c7b50(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9db18;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7b50

// @f4 0x1413c7bf0
namespace f4m_1413c7bf0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e028[];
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

NativeFunction* FUN_1413c7bf0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e028;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(3);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7bf0

// @f4 0x1413c7c90
namespace f4m_1413c7c90 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9da38[];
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

NativeFunction* FUN_1413c7c90(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9da38;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(4);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7c90

// @f4 0x1413c7e40
namespace f4m_1413c7e40 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9dbf8[];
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

NativeFunction* FUN_1413c7e40(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9dbf8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(2);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
	}
	return apThis;
}
}   // namespace f4m_1413c7e40

// @f4 0x1413c7ee0
namespace f4m_1413c7ee0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9d0d8[];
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

NativeFunction* FUN_1413c7ee0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9d0d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7ee0

// @f4 0x1413c7f80
namespace f4m_1413c7f80 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e608[];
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

NativeFunction* FUN_1413c7f80(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e608;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
	}
	return apThis;
}
}   // namespace f4m_1413c7f80
