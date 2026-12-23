// src/f4staging/f4blk_141390000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413970f0
namespace f4m_1413970f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413970f0
{
	int m_savedState;

	ScriptStateScope_1413970f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413970f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413970f0() {}
	explicit ScriptTypeInfo_1413970f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413970f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413970f0
{
	virtual ~ScriptObjectTypeInfo_1413970f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413970f0
{
	ScriptObjectTypeInfo_1413970f0* m_object;

	ScriptObjectTypePtr_1413970f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413970f0()
	{
		ScriptObjectTypeInfo_1413970f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413970f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413970f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413970f0
{
	void* m_name;
	ScriptTypeInfo_1413970f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413970f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413970f0 m_returnType;
	ScriptParameter_1413970f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413970f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96c08;

static ScriptTypeInfo_1413970f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413970f0(a_rawType + 10) : ScriptTypeInfo_1413970f0(a_rawType);
}

static ScriptTypeInfo_1413970f0 ObjectParameterType(ScriptVirtualMachine_1413970f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413970f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413970f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVBGSPerk@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x5f.
struct ScriptNativeFunction1_1413970f0 : ScriptNativeFunctionBase_1413970f0
{
	void* m_callback;

	ScriptNativeFunction1_1413970f0* FUN_1413970f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413970f0** a_vm);
};

ScriptNativeFunction1_1413970f0* ScriptNativeFunction1_1413970f0::FUN_1413970f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413970f0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96c08;
	ScriptStateScope_1413970f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5f);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413970f0

// @f4 0x1413971f0
namespace f4m_1413971f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413971f0
{
	int m_savedState;

	ScriptStateScope_1413971f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413971f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413971f0() {}
	explicit ScriptTypeInfo_1413971f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413971f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413971f0
{
	virtual ~ScriptObjectTypeInfo_1413971f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413971f0
{
	ScriptObjectTypeInfo_1413971f0* m_object;

	ScriptObjectTypePtr_1413971f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413971f0()
	{
		ScriptObjectTypeInfo_1413971f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413971f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413971f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413971f0
{
	void* m_name;
	ScriptTypeInfo_1413971f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413971f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413971f0 m_returnType;
	ScriptParameter_1413971f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413971f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96b28;

static ScriptTypeInfo_1413971f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413971f0(a_rawType + 10) : ScriptTypeInfo_1413971f0(a_rawType);
}

static ScriptTypeInfo_1413971f0 ObjectParameterType(ScriptVirtualMachine_1413971f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413971f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413971f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVEffectSetting@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x15.
struct ScriptNativeFunction1_1413971f0 : ScriptNativeFunctionBase_1413971f0
{
	void* m_callback;

	ScriptNativeFunction1_1413971f0* FUN_1413971f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413971f0** a_vm);
};

ScriptNativeFunction1_1413971f0* ScriptNativeFunction1_1413971f0::FUN_1413971f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413971f0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96b28;
	ScriptStateScope_1413971f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x15);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413971f0

// @f4 0x1413972f0
namespace f4m_1413972f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413972f0
{
	int m_savedState;

	ScriptStateScope_1413972f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413972f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413972f0() {}
	explicit ScriptTypeInfo_1413972f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413972f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413972f0
{
	virtual ~ScriptObjectTypeInfo_1413972f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413972f0
{
	ScriptObjectTypeInfo_1413972f0* m_object;

	ScriptObjectTypePtr_1413972f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413972f0()
	{
		ScriptObjectTypeInfo_1413972f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413972f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413972f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413972f0
{
	void* m_name;
	ScriptTypeInfo_1413972f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413972f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413972f0 m_returnType;
	ScriptParameter_1413972f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413972f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d95688;

static ScriptTypeInfo_1413972f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413972f0(a_rawType + 10) : ScriptTypeInfo_1413972f0(a_rawType);
}

static ScriptTypeInfo_1413972f0 ObjectParameterType(ScriptVirtualMachine_1413972f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413972f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413972f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVSpellItem@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x19.
struct ScriptNativeFunction1_1413972f0 : ScriptNativeFunctionBase_1413972f0
{
	void* m_callback;

	ScriptNativeFunction1_1413972f0* FUN_1413972f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413972f0** a_vm);
};

ScriptNativeFunction1_1413972f0* ScriptNativeFunction1_1413972f0::FUN_1413972f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413972f0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d95688;
	ScriptStateScope_1413972f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x19);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413972f0

// @f4 0x1413973f0
namespace f4m_1413973f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413973f0
{
	int m_savedState;

	ScriptStateScope_1413973f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413973f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413973f0() {}
	explicit ScriptTypeInfo_1413973f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413973f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413973f0
{
	virtual ~ScriptObjectTypeInfo_1413973f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413973f0
{
	ScriptObjectTypeInfo_1413973f0* m_object;

	ScriptObjectTypePtr_1413973f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413973f0()
	{
		ScriptObjectTypeInfo_1413973f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413973f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413973f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413973f0
{
	void* m_name;
	ScriptTypeInfo_1413973f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413973f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413973f0 m_returnType;
	ScriptParameter_1413973f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413973f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96f28;

static ScriptTypeInfo_1413973f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413973f0(a_rawType + 10) : ScriptTypeInfo_1413973f0(a_rawType);
}

static ScriptTypeInfo_1413973f0 ObjectParameterType(ScriptVirtualMachine_1413973f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413973f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413973f0(1);
}

// A native function of one parameter on an actor returning bool (TESFaction*).
struct ScriptNativeFunction1_1413973f0 : ScriptNativeFunctionBase_1413973f0
{
	void* m_callback;

	ScriptNativeFunction1_1413973f0* FUN_1413973f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413973f0** a_vm);
};

ScriptNativeFunction1_1413973f0* ScriptNativeFunction1_1413973f0::FUN_1413973f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413973f0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d96f28;
	ScriptStateScope_1413973f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0xe);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413973f0

// @f4 0x1413974f0
namespace f4m_1413974f0 {
// src: PC_PDB_2019 0x1413974f0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Actor, bool, TESForm*>::NativeFunction1(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Actor*, TESForm*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413974f0

// @f4 0x1413975f0
namespace f4m_1413975f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413975f0
{
	int m_savedState;

	ScriptStateScope_1413975f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413975f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413975f0() {}
	explicit ScriptTypeInfo_1413975f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413975f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413975f0
{
	virtual ~ScriptObjectTypeInfo_1413975f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413975f0
{
	ScriptObjectTypeInfo_1413975f0* m_object;

	ScriptObjectTypePtr_1413975f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413975f0()
	{
		ScriptObjectTypeInfo_1413975f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413975f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413975f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413975f0
{
	void* m_name;
	ScriptTypeInfo_1413975f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413975f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413975f0 m_returnType;
	ScriptParameter_1413975f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413975f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d97598;

static ScriptTypeInfo_1413975f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413975f0(a_rawType + 10) : ScriptTypeInfo_1413975f0(a_rawType);
}

static ScriptTypeInfo_1413975f0 ObjectParameterType(ScriptVirtualMachine_1413975f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413975f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413975f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@_NPEAVTESIdleForm@@);
// returns raw type 5 (Bool), the parameter is an object of form type 0x51.
struct ScriptNativeFunction1_1413975f0 : ScriptNativeFunctionBase_1413975f0
{
	void* m_callback;

	ScriptNativeFunction1_1413975f0* FUN_1413975f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413975f0** a_vm);
};

ScriptNativeFunction1_1413975f0* ScriptNativeFunction1_1413975f0::FUN_1413975f0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413975f0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d97598;
	ScriptStateScope_1413975f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x51);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413975f0

// @f4 0x1413976f0
namespace f4m_1413976f0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413976f0
{
	int m_savedState;

	ScriptStateScope_1413976f0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413976f0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413976f0() {}
	explicit ScriptTypeInfo_1413976f0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413976f0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413976f0
{
	virtual ~ScriptObjectTypeInfo_1413976f0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413976f0
{
	ScriptObjectTypeInfo_1413976f0* m_object;

	ScriptObjectTypePtr_1413976f0() : m_object(0) {}
	~ScriptObjectTypePtr_1413976f0()
	{
		ScriptObjectTypeInfo_1413976f0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413976f0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413976f0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413976f0
{
	void* m_name;
	ScriptTypeInfo_1413976f0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413976f0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413976f0 m_returnType;
	ScriptParameter_1413976f0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413976f0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d96998;

static ScriptTypeInfo_1413976f0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413976f0(a_rawType + 10) : ScriptTypeInfo_1413976f0(a_rawType);
}

static ScriptTypeInfo_1413976f0 ObjectParameterType(ScriptVirtualMachine_1413976f0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413976f0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413976f0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@HPEAVTESObjectREFR@@);
// returns raw type 5, the parameter is an object of form type 0x40.
// src: PC_PDB_2019 0x1413976f0
struct ScriptNativeFunction1_1413976f0 : ScriptNativeFunctionBase_1413976f0
{
	void* m_callback;

	ScriptNativeFunction1_1413976f0* FUN_1413976f0(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413976f0** apVM);
};

ScriptNativeFunction1_1413976f0* ScriptNativeFunction1_1413976f0::FUN_1413976f0(const char* asName, const char* asObjName, void* apStub, ScriptVirtualMachine_1413976f0** apVM)
{
	FUN_14270da50(asName, asObjName, false, 1);
	m_callback = apStub;
	m_vtable = &DAT_142d96998;
	ScriptStateScope_1413976f0 stateScope;
	m_returnType = RawParameterType(5, false);
	m_parameters[0].m_type = ObjectParameterType(*apVM, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413976f0

// @f4 0x141397890
namespace f4m_141397890 {
extern __declspec(thread) int32_t DAT_146a8c9c0;

struct AllocContextScope
{
    int32_t previous;

    explicit AllocContextScope(int32_t context)
        : previous(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AllocContextScope()
    {
        DAT_146a8c9c0 = previous;
    }
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* ptr)
    {
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
        {
            delete ptr;
        }
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pPtr); }

    T* pPtr;
};

class Actor;
class SpellItem;
class TESObjectREFR;

namespace BSScript
{
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();
        volatile long refCount;
    };

    class TypeInfo
    {
    public:
        union
        {
            uint64_t data;
            uint32_t rawType;
        };

        explicit TypeInfo(uint32_t type) : data(0) { rawType = type; }
        TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& typeInfo, bool isArray);
    };

    class IVirtualMachine
    {
    public:
        virtual void Slot0() = 0;
        virtual void Slot1() = 0;
        virtual void Slot2() = 0;
        virtual void Slot3() = 0;
        virtual void Slot4() = 0;
        virtual void Slot5() = 0;
        virtual void Slot6() = 0;
        virtual void Slot7() = 0;
        virtual void Slot8() = 0;
        virtual bool GetObjectTypeForFormType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& outType) = 0;
    };

    namespace NF_util
    {
        struct ParamEntry
        {
            uint64_t name;
            TypeInfo type;
        };

        class NativeFunctionBase
        {
        protected:
            NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, unsigned int auiNumParams);

        public:
            virtual ~NativeFunctionBase();

            uint64_t refCountWord;
            uint64_t funcName;
            uint64_t objName;
            uint64_t stateName;
            TypeInfo retType;    // +0x28
            ParamEntry* params;  // +0x30
            uint64_t paramCount;
            uint64_t docString;
            uint64_t flagsWord;
        };
    }

    template <uint32_t FormTypeID>
    inline TypeInfo GetFormTypeInfo(IVirtualMachine& aVM)
    {
        BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> objType;
        return aVM.GetObjectTypeForFormType(FormTypeID, objType)
            ? TypeInfo(objType, false)
            : TypeInfo(1);
    }

    template <class Base, class Ret, class Arg1, class Arg2>
    class NativeFunction2 : public NF_util::NativeFunctionBase
    {
    public:
        typedef void (*StubFunc)(IVirtualMachine*, unsigned int, Base*, Arg1, Arg2);

        NativeFunction2(
            const char* asName,
            const char* asObjName,
            StubFunc apStub,
            const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM);

        StubFunc pStub; // +0x50
    };

    // src: PC_PDB_2019 0x141397890
    template <>
    NativeFunction2<Actor, void, SpellItem&, TESObjectREFR*>::NativeFunction2(
        const char* asName,
        const char* asObjName,
        void (*apStub)(IVirtualMachine*, unsigned int, Actor*, SpellItem&, TESObjectREFR*),
        const BSTSmartPointer<IVirtualMachine, BSTSmartPointerIntrusiveRefCount>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, false, 2)
        , pStub(apStub)
    {
        AllocContextScope contextScope(0x12);
        const TypeInfo& voidType = TypeInfo(0);
        retType = voidType;
        params[0].type = GetFormTypeInfo<0x19>(*apVM.pPtr);
        params[1].type = GetFormTypeInfo<0x40>(*apVM.pPtr);
    }
}
}   // namespace f4m_141397890

// @f4 0x141397c30
namespace f4m_141397c30 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141397c30
{
	int m_savedState;

	ScriptStateScope_141397c30()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397c30
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397c30() {}
	explicit ScriptTypeInfo_141397c30(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141397c30 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397c30
{
	virtual ~ScriptObjectTypeInfo_141397c30();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397c30
{
	ScriptObjectTypeInfo_141397c30* m_object;

	ScriptObjectTypePtr_141397c30() : m_object(0) {}
	~ScriptObjectTypePtr_141397c30()
	{
		ScriptObjectTypeInfo_141397c30* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397c30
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397c30& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397c30
{
	void* m_name;
	ScriptTypeInfo_141397c30 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397c30
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397c30 m_returnType;
	ScriptParameter_141397c30* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397c30* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d98448;

static ScriptTypeInfo_141397c30 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397c30(a_rawType + 10) : ScriptTypeInfo_141397c30(a_rawType);
}

static ScriptTypeInfo_141397c30 ObjectParameterType(ScriptVirtualMachine_141397c30* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397c30 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141397c30(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_141397c30 : ScriptNativeFunctionBase_141397c30
{
	void* m_callback;

	ScriptNativeFunction2_141397c30* FUN_141397c30(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397c30** a_vm);
};

ScriptNativeFunction2_141397c30* ScriptNativeFunction2_141397c30::FUN_141397c30(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397c30** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d98448;
	ScriptStateScope_141397c30 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	m_parameters[1].m_type = RawParameterType(3, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397c30

// @f4 0x141397d50
namespace f4m_141397d50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_141397d50
{
	int m_savedState;

	ScriptStateScope_141397d50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397d50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397d50() {}
	explicit ScriptTypeInfo_141397d50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_141397d50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397d50
{
	virtual ~ScriptObjectTypeInfo_141397d50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397d50
{
	ScriptObjectTypeInfo_141397d50* m_object;

	ScriptObjectTypePtr_141397d50() : m_object(0) {}
	~ScriptObjectTypePtr_141397d50()
	{
		ScriptObjectTypeInfo_141397d50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397d50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397d50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397d50
{
	void* m_name;
	ScriptTypeInfo_141397d50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397d50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397d50 m_returnType;
	ScriptParameter_141397d50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397d50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d986d8;

static ScriptTypeInfo_141397d50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397d50(a_rawType + 10) : ScriptTypeInfo_141397d50(a_rawType);
}

static ScriptTypeInfo_141397d50 ObjectParameterType(ScriptVirtualMachine_141397d50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397d50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141397d50(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_141397d50 : ScriptNativeFunctionBase_141397d50
{
	void* m_callback;

	ScriptNativeFunction2_141397d50* FUN_141397d50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397d50** a_vm);
};

ScriptNativeFunction2_141397d50* ScriptNativeFunction2_141397d50::FUN_141397d50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397d50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d986d8;
	ScriptStateScope_141397d50 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x41);
	m_parameters[1].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397d50

// @f4 0x141397e70
namespace f4m_141397e70 {
// src: PC_PDB_2019 0x1413f6280

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = DAT_146a8c9c0;
        DAT_146a8c9c0 = ctx;
    }
    ~BSAutoMemContext()
    {
        DAT_146a8c9c0 = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Actor, void, BGSOutfit*, bool>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Actor*, BGSOutfit*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_141397e70

// @f4 0x141397f90
namespace f4m_141397f90 {
extern "C" long _InterlockedDecrement(volatile long* a_value);

// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
struct ThreadState_141397f90
{
	int m_scriptState;
};

// The thread-local script state word; a named member of the thread's state block.
extern __declspec(thread) ThreadState_141397f90 DAT_146a8c9c0;

struct ScriptStateScope_141397f90
{
	int m_savedState;

	ScriptStateScope_141397f90()
	{
		m_savedState = DAT_146a8c9c0.m_scriptState;
		DAT_146a8c9c0.m_scriptState = 0x12;
	}
	void Restore() { DAT_146a8c9c0.m_scriptState = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_141397f90
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_141397f90() {}
	explicit ScriptTypeInfo_141397f90(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_141397f90 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_141397f90
{
	virtual ~ScriptObjectTypeInfo_141397f90();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_141397f90
{
	ScriptObjectTypeInfo_141397f90* m_object;

	ScriptObjectTypePtr_141397f90() : m_object(0) {}
	~ScriptObjectTypePtr_141397f90()
	{
		ScriptObjectTypeInfo_141397f90* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_141397f90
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_141397f90& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_141397f90
{
	void* m_name;
	ScriptTypeInfo_141397f90 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_141397f90
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_141397f90 m_returnType;
	ScriptParameter_141397f90* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_141397f90* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d94ef8;

static ScriptTypeInfo_141397f90 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_141397f90(a_rawType + 10) : ScriptTypeInfo_141397f90(a_rawType);
}

static ScriptTypeInfo_141397f90 ObjectParameterType(ScriptVirtualMachine_141397f90* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_141397f90 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_141397f90(1);
}

// A native function of two parameters on an actor returning nothing (BGSPerk*, bool).
struct ScriptNativeFunction2_141397f90 : ScriptNativeFunctionBase_141397f90
{
	void* m_callback;

	ScriptNativeFunction2_141397f90* FUN_141397f90(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397f90** a_vm);
};

ScriptNativeFunction2_141397f90* ScriptNativeFunction2_141397f90::FUN_141397f90(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_141397f90** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142d94ef8;
	ScriptStateScope_141397f90 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x5f);
	m_parameters[1].m_type = RawParameterType(5, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_141397f90
