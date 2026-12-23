// src/f4staging/f4blk_141390000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1413977f0
namespace f4m_1413977f0 {
// Base function object constructor in the script VM: name, doc string and the
// latent/native flags.
extern "C" void FUN_14270da50(void* self, const char* name, const char* docString, int isLatent, int isNative);

// Allocation tag of the calling thread.
extern "C" __declspec(thread) int DAT_146a8c9c0;

// vtable of BSScript::NativeFunction1<Actor, bool, bool>
extern "C" char DAT_142d98508;

namespace BSScript {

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

struct NativeFunction1 {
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

}  // namespace BSScript

BSScript::NativeFunction1* FUN_1413977f0(BSScript::NativeFunction1* self, const char* name, const char* docString, void* function)
{
    FUN_14270da50(self, name, docString, 0, 1);
    self->m_function = function;
    self->m_vtable = &DAT_142d98508;
    BSScript::AllocationTagScope tag(0x12);
    BSScript::TypeDesc& returnSlot = self->m_returnType;
    returnSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    BSScript::TypeDesc& paramSlot = self->m_paramTypes[1];
    paramSlot = BSScript::TypeDesc(BSScript::kType_Bool);
    return self;
}
}   // namespace f4m_1413977f0

// @f4 0x141397a20
namespace f4m_141397a20 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d985c8[];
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

NativeFunction* FUN_141397a20(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d985c8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(2);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141397a20

// @f4 0x141397ad0
namespace f4m_141397ad0 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d987b8[];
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

NativeFunction* FUN_141397ad0(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d987b8;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(4);
	}
	return apThis;
}
}   // namespace f4m_141397ad0

// @f4 0x141397b80
namespace f4m_141397b80 {
extern __declspec(thread) unsigned int DAT_146a8c9c0;
void FUN_14270da50(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* DAT_142d97b58[];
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

NativeFunction* FUN_141397b80(NativeFunction* apThis, const char* apName, const char* apObject, void* apCallback)
{
	FUN_14270da50(apThis, apName, apObject, false, 2);
	apThis->pCallback = apCallback;
	apThis->vptr = DAT_142d97b58;
	{
		ContextScope kScope(0x12);
		apThis->kReturn = TypeInfo(0);
		ParamArray& kArray = apThis->kParams;
		kArray[0].kType = TypeInfo(4);
		kArray[1].kType = TypeInfo(5);
	}
	return apThis;
}
}   // namespace f4m_141397b80
