// src/f4staging/f4blk_141390000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141395a20
namespace f4m_141395a20 {
typedef uint64_t vfunc_t(...);

extern uint8_t DAT_142d95a98;
extern __declspec(thread) uint32_t DAT_146a8c9c0;
uint8_t * FUN_1413a39d0(uint8_t *, uint8_t *);
uint8_t FUN_14270da50(uint8_t *, char *, char *, bool, uint32_t);


class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};
uint8_t * FUN_141395a20(uint8_t *self,char *a1, char *a2, vfunc_t *a3, uint8_t *a4)
{

    FUN_14270da50((uint8_t *)self,a1,a2,false,0);
    *(vfunc_t **)(self + 0x50) = a3;
    *(uint8_t ***)self = (uint8_t **)(&DAT_142d95a98);
    MemoryContextScope ctx0(0x12);
    FUN_1413a39d0((uint8_t *)&a4,*(uint8_t **)a4);
    *(uint8_t **)(self + 0x28) = a4;
    return self;
}
}   // namespace f4m_141395a20

// @f4 0x141395c50
namespace f4m_141395c50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141395c50
{
	int m_savedState;

	ScriptStateScope_141395c50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395c50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395c50() {}
	explicit ScriptTypeInfo_141395c50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395c50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395c50
{
	virtual ~ScriptObjectTypeInfo_141395c50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395c50
{
	ScriptObjectTypeInfo_141395c50* m_object;

	ScriptObjectTypePtr_141395c50() : m_object(0) {}
	~ScriptObjectTypePtr_141395c50()
	{
		ScriptObjectTypeInfo_141395c50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395c50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395c50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395c50
{
	void* m_name;
	ScriptTypeInfo_141395c50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395c50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395c50 m_returnType;
	ScriptParameter_141395c50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395c50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d967e8;

static ScriptTypeInfo_141395c50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395c50(a_rawType + 10) : ScriptTypeInfo_141395c50(a_rawType);
}

static ScriptTypeInfo_141395c50 ObjectParameterType(ScriptVirtualMachine_141395c50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395c50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141395c50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAV1@);
// returns raw type 3 (Int), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_141395c50 : ScriptNativeFunctionBase_141395c50
{
	void* m_callback;

	ScriptNativeFunction1_141395c50* FUN_141395c50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395c50** a_vm);
};

ScriptNativeFunction1_141395c50* ScriptNativeFunction1_141395c50::FUN_141395c50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395c50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d967e8;
	ScriptStateScope_141395c50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395c50

// @f4 0x141395d50
namespace f4m_141395d50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141395d50
{
	int m_savedState;

	ScriptStateScope_141395d50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395d50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395d50() {}
	explicit ScriptTypeInfo_141395d50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395d50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395d50
{
	virtual ~ScriptObjectTypeInfo_141395d50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395d50
{
	ScriptObjectTypeInfo_141395d50* m_object;

	ScriptObjectTypePtr_141395d50() : m_object(0) {}
	~ScriptObjectTypePtr_141395d50()
	{
		ScriptObjectTypeInfo_141395d50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395d50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395d50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395d50
{
	void* m_name;
	ScriptTypeInfo_141395d50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395d50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395d50 m_returnType;
	ScriptParameter_141395d50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395d50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96218;

static ScriptTypeInfo_141395d50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395d50(a_rawType + 10) : ScriptTypeInfo_141395d50(a_rawType);
}

static ScriptTypeInfo_141395d50 ObjectParameterType(ScriptVirtualMachine_141395d50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395d50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141395d50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAVTESFaction@@);
// returns raw type 3 (Int), the parameter is an object of form type 0xe.
struct ScriptNativeFunction1_141395d50 : ScriptNativeFunctionBase_141395d50
{
	void* m_callback;

	ScriptNativeFunction1_141395d50* FUN_141395d50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395d50** a_vm);
};

ScriptNativeFunction1_141395d50* ScriptNativeFunction1_141395d50::FUN_141395d50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395d50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96218;
	ScriptStateScope_141395d50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395d50

// @f4 0x141395e50
namespace f4m_141395e50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141395e50
{
	int m_savedState;

	ScriptStateScope_141395e50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395e50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395e50() {}
	explicit ScriptTypeInfo_141395e50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395e50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395e50
{
	virtual ~ScriptObjectTypeInfo_141395e50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395e50
{
	ScriptObjectTypeInfo_141395e50* m_object;

	ScriptObjectTypePtr_141395e50() : m_object(0) {}
	~ScriptObjectTypePtr_141395e50()
	{
		ScriptObjectTypeInfo_141395e50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395e50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395e50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395e50
{
	void* m_name;
	ScriptTypeInfo_141395e50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395e50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395e50 m_returnType;
	ScriptParameter_141395e50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395e50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d962d8;

static ScriptTypeInfo_141395e50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395e50(a_rawType + 10) : ScriptTypeInfo_141395e50(a_rawType);
}

static ScriptTypeInfo_141395e50 ObjectParameterType(ScriptVirtualMachine_141395e50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395e50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141395e50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAV1@);
// returns raw type 3 (Int), the parameter is an object of form type 0x41.
struct ScriptNativeFunction1_141395e50 : ScriptNativeFunctionBase_141395e50
{
	void* m_callback;

	ScriptNativeFunction1_141395e50* FUN_141395e50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395e50** a_vm);
};

ScriptNativeFunction1_141395e50* ScriptNativeFunction1_141395e50::FUN_141395e50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395e50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d962d8;
	ScriptStateScope_141395e50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395e50

// @f4 0x141395f50
namespace f4m_141395f50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141395f50
{
	int m_savedState;

	ScriptStateScope_141395f50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141395f50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141395f50() {}
	explicit ScriptTypeInfo_141395f50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141395f50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141395f50
{
	virtual ~ScriptObjectTypeInfo_141395f50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141395f50
{
	ScriptObjectTypeInfo_141395f50* m_object;

	ScriptObjectTypePtr_141395f50() : m_object(0) {}
	~ScriptObjectTypePtr_141395f50()
	{
		ScriptObjectTypeInfo_141395f50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141395f50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141395f50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141395f50
{
	void* m_name;
	ScriptTypeInfo_141395f50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141395f50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141395f50 m_returnType;
	ScriptParameter_141395f50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141395f50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98928;

static ScriptTypeInfo_141395f50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141395f50(a_rawType + 10) : ScriptTypeInfo_141395f50(a_rawType);
}

static ScriptTypeInfo_141395f50 ObjectParameterType(ScriptVirtualMachine_141395f50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141395f50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141395f50(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAVTESObjectREFR@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x40.
struct ScriptNativeFunction1_141395f50 : ScriptNativeFunctionBase_141395f50
{
	void* m_callback;

	ScriptNativeFunction1_141395f50* FUN_141395f50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395f50** a_vm);
};

ScriptNativeFunction1_141395f50* ScriptNativeFunction1_141395f50::FUN_141395f50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141395f50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d98928;
	ScriptStateScope_141395f50 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141395f50
