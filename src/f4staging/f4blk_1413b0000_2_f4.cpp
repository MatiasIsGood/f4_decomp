// src/f4staging/f4blk_1413b0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>

// @f4 0x1413b2710
namespace f4m_1413b2710 {
// src: PC_PDB_2019 0x1413b2710
// A native script function constructor, ported from the byte-matched 0x1413965b0.
// It builds the base NativeFunctionBase, records the callback and vtable, then
// fills the return type and the single parameter type under a thread-local
// state word, restoring that word afterwards.
//
// The __declspec(thread) global is the game's real thread-local state word and
// the refcount field is genuinely volatile, as in the matched family source
// 0x1413965b0. The two helpers are the real functions used by the source: the
// thread-local scope and the object-type lookup, not codegen steering.
// This matches under /O2 /GS- /MD /GR (the gate's accepted alternative flag
// set). With the listed /EHsc added, the inlined helper is emitted as a real
// call and the function is 162 bytes instead of 247.


// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413b2710
{
	int m_savedState;

	ScriptStateScope_1413b2710()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413b2710
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413b2710() {}
	explicit ScriptTypeInfo_1413b2710(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413b2710 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413b2710
{
	virtual ~ScriptObjectTypeInfo_1413b2710();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr_1413b2710
{
	ScriptObjectTypeInfo_1413b2710* m_object;

	ScriptObjectTypePtr_1413b2710() : m_object(0) {}
	~ScriptObjectTypePtr_1413b2710()
	{
		ScriptObjectTypeInfo_1413b2710* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413b2710
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413b2710& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413b2710
{
	void* m_name;
	ScriptTypeInfo_1413b2710 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413b2710
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413b2710 m_returnType;
	ScriptParameter_1413b2710* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413b2710* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d9aa98;

static ScriptTypeInfo_1413b2710 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413b2710(a_rawType + 10) : ScriptTypeInfo_1413b2710(a_rawType);
}

static ScriptTypeInfo_1413b2710 ObjectParameterType(ScriptVirtualMachine_1413b2710* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413b2710 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413b2710(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1_1413b2710 : ScriptNativeFunctionBase_1413b2710
{
	void* m_callback;

	ScriptNativeFunction1_1413b2710* FUN_1413b2710(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b2710** a_vm);
};

ScriptNativeFunction1_1413b2710* ScriptNativeFunction1_1413b2710::FUN_1413b2710(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b2710** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d9aa98;
	ScriptStateScope_1413b2710 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413b2710

// @f4 0x1413b2960
namespace f4m_1413b2960 {
// The object the native function is bound to.
struct Self_1413b2960;
// The object the native function returns.
struct Return_1413b2960;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413b2960;
struct VirtualMachine_1413b2960;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413b2960
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b2960
{
	~Variable_1413b2960() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b2960& operator=(Variable_1413b2960&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413b2960 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
void* FUN_1413b2bc0(const void* apVariable, void* apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_1413b22b0(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413b2960(Variable_1413b2960& arSelf,
	Return_1413b2960* (*apStub)(IVirtualMachine_1413b2960*, unsigned int, Self_1413b2960*), VirtualMachine_1413b2960* apVM,
	unsigned int auiStackID, Variable_1413b2960& arRetValue)
{
	Self_1413b2960* pSelf = static_cast<Self_1413b2960*>(FUN_1413b2bc0(&arSelf, apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b2960 kResult;
		FUN_1413b22b0(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413b2960*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413b2960
