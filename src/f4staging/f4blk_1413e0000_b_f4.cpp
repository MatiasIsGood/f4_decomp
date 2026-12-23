// src/f4staging/f4blk_1413e0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413ebb70
namespace f4m_1413ebb70 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413ebb70
{
	int m_savedState;

	ScriptStateScope_1413ebb70()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413ebb70
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413ebb70() {}
	explicit ScriptTypeInfo_1413ebb70(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413ebb70 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413ebb70
{
	virtual ~ScriptObjectTypeInfo_1413ebb70();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413ebb70
{
	ScriptObjectTypeInfo_1413ebb70* m_object;

	ScriptObjectTypePtr_1413ebb70() : m_object(0) {}
	~ScriptObjectTypePtr_1413ebb70()
	{
		ScriptObjectTypeInfo_1413ebb70* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413ebb70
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413ebb70& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413ebb70
{
	void* m_name;
	ScriptTypeInfo_1413ebb70 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413ebb70
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413ebb70 m_returnType;
	ScriptParameter_1413ebb70* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413ebb70* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da4068;

static ScriptTypeInfo_1413ebb70 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413ebb70(a_rawType + 10) : ScriptTypeInfo_1413ebb70(a_rawType);
}

static ScriptTypeInfo_1413ebb70 ObjectParameterType(ScriptVirtualMachine_1413ebb70* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413ebb70 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413ebb70(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VTESFaction@@IPEAVActor@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_1413ebb70 : ScriptNativeFunctionBase_1413ebb70
{
	void* m_callback;

	ScriptNativeFunction1_1413ebb70* FUN_1413ebb70(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413ebb70** a_vm);
};

ScriptNativeFunction1_1413ebb70* ScriptNativeFunction1_1413ebb70::FUN_1413ebb70(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413ebb70** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142da4068;
	ScriptStateScope_1413ebb70 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413ebb70

// @f4 0x1413ebdb0
namespace f4m_1413ebdb0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413ebdb0
{
	int m_savedState;

	ScriptStateScope_1413ebdb0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413ebdb0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413ebdb0() {}
	explicit ScriptTypeInfo_1413ebdb0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413ebdb0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413ebdb0
{
	virtual ~ScriptObjectTypeInfo_1413ebdb0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413ebdb0
{
	ScriptObjectTypeInfo_1413ebdb0* m_object;

	ScriptObjectTypePtr_1413ebdb0() : m_object(0) {}
	~ScriptObjectTypePtr_1413ebdb0()
	{
		ScriptObjectTypeInfo_1413ebdb0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413ebdb0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413ebdb0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413ebdb0
{
	void* m_name;
	ScriptTypeInfo_1413ebdb0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413ebdb0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413ebdb0 m_returnType;
	ScriptParameter_1413ebdb0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413ebdb0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da4148;

static ScriptTypeInfo_1413ebdb0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413ebdb0(a_rawType + 10) : ScriptTypeInfo_1413ebdb0(a_rawType);
}

static ScriptTypeInfo_1413ebdb0 ObjectParameterType(ScriptVirtualMachine_1413ebdb0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413ebdb0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413ebdb0(1);
}

// A native function of one parameter on a faction returning bool (TESFaction*).
struct ScriptNativeFunction1_1413ebdb0 : ScriptNativeFunctionBase_1413ebdb0
{
	void* m_callback;

	ScriptNativeFunction1_1413ebdb0* FUN_1413ebdb0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413ebdb0** a_vm);
};

ScriptNativeFunction1_1413ebdb0* ScriptNativeFunction1_1413ebdb0::FUN_1413ebdb0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413ebdb0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142da4148;
	ScriptStateScope_1413ebdb0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413ebdb0
