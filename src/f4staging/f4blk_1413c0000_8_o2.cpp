// src/f4staging/f4blk_1413c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413c8020
namespace f4m_1413c8020 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9eba8[];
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

NativeFunction* FUN_1413c8020(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9eba8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c8020

// @f4 0x1413c81c0
namespace f4m_1413c81c0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e4c8[];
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

NativeFunction* FUN_1413c81c0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 1);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e4c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(5);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c81c0

// @f4 0x1413c8380
namespace f4m_1413c8380 {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, int32_t);

struct ScriptType {
    enum PrimitiveKind { kNone = 0, kString = 2, kInteger = 3 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    ScriptType type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const DAT_142d9e1c8[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14270da50(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

NativeFunction* FUN_1413c8380(NativeFunction* function, const char* name,
    const char* scriptClass, ScriptCallback callback)
{
    FUN_14270da50(function, name, scriptClass, true, 2);
    function->callback = callback;
    function->dispatch = DAT_142d9e1c8;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(ScriptType::kNone);
    function->arguments[0].type = ScriptType(ScriptType::kString);
    function->arguments[1].type = ScriptType(ScriptType::kInteger);
    context.Leave();
    return function;
}
}   // namespace f4m_1413c8380

// @f4 0x1413c8430
namespace f4m_1413c8430 {
class BSFixedString;
namespace BSScript {
    struct StaticFunctionTag;
}

typedef void (*ScriptCallback)(BSScript::StaticFunctionTag*, const BSFixedString&, float);

struct ScriptType {
    enum PrimitiveKind { kNone = 0, kString = 2, kFloat = 4 };

    struct Primitive {
        uint32_t kind;
        uint32_t detail;
    };

    union {
        uint64_t encoding;
        Primitive primitive;
    };

    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }

    explicit ScriptType(PrimitiveKind kind) : encoding(0)
    {
        primitive.kind = kind;
    }
};

struct NativeArgument {
    BSFixedString* name;
    ScriptType type;
};

struct NativeFunction {
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    NativeArgument* arguments;
    uint32_t argumentCount;
    uint32_t argumentCapacity;
    uint32_t flags;
    uint32_t callFlags;
    const char* documentation;
    ScriptCallback callback;
};

extern const void* const DAT_142d9d1b8[];
extern __declspec(thread) int32_t DAT_146a8c9c0;

void FUN_14270da50(NativeFunction*, const char*, const char*, bool, uint32_t);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t next)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = next;
    }
    void Leave()
    {
        DAT_146a8c9c0 = previous;
    }
};

NativeFunction* FUN_1413c8430(NativeFunction* function, const char* name,
    const char* scriptClass, ScriptCallback callback)
{
    FUN_14270da50(function, name, scriptClass, true, 2);
    function->callback = callback;
    function->dispatch = DAT_142d9d1b8;

    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(ScriptType::kNone);
    function->arguments[0].type = ScriptType(ScriptType::kString);
    function->arguments[1].type = ScriptType(ScriptType::kFloat);
    context.Leave();
    return function;
}
}   // namespace f4m_1413c8430

// @f4 0x1413c8600
namespace f4m_1413c8600 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9e8d8[];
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

NativeFunction* FUN_1413c8600(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9e8d8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(3);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8600

// @f4 0x1413c8960
namespace f4m_1413c8960 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9f0c8[];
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

NativeFunction* FUN_1413c8960(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9f0c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8960

// @f4 0x1413c8a10
namespace f4m_1413c8a10 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9ed88[];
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

NativeFunction* FUN_1413c8a10(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9ed88;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
		kArray[2].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_1413c8a10

// @f4 0x1413c8c30
namespace f4m_1413c8c30 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d9d698[];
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

NativeFunction* FUN_1413c8c30(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, true, 3);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d9d698;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(5);
		kArray[1].kType = TypeInfo(5);
		kArray[2].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_1413c8c30
