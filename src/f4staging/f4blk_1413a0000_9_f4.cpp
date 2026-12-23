// src/f4staging/f4blk_1413a0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413a9700
namespace f4m_1413a9700 {
class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

    const char* data;
};

class BGSLocation;

class TESQuest {
public:
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);
};

class BGSLocAlias {
public:
    virtual ~BGSLocAlias();

    void* aliasName;
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
};

extern const char DAT_142d99330[]; // error text for a missing location argument

namespace BSScript {

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class CachedErrorMessageImpl : public ICachedErrorMessage {
public:
    CachedErrorMessageImpl(T aMessage) : message(aMessage) {}
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    T message;
    BSFixedString cachedMessage;
};
}

class IVirtualMachine {
public:
    virtual void Reserved00();
    virtual void Reserved01();
    virtual void Reserved02();
    virtual void Reserved03();
    virtual void Reserved04();
    virtual void Reserved05();
    virtual void Reserved06();
    virtual void Reserved07();
    virtual void Reserved08();
    virtual void Reserved09();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Reserved15();
    virtual void Reserved16();
    virtual void Reserved17();
    virtual void Reserved18();
    virtual void Reserved19();
    virtual void Reserved20();
    virtual void Reserved21();
    virtual void Reserved22();
    virtual void Reserved23();
    virtual void Reserved24();
    virtual void Reserved25();
    virtual void Reserved26();
    virtual void Reserved27();
    virtual void Reserved28();
    virtual void Reserved29();
    virtual void Reserved30();
    virtual void Reserved31();
    virtual void Reserved32();
    virtual void Reserved33();
    virtual void Reserved34();
    virtual void Reserved35();
    virtual void Reserved36();
    virtual void Reserved37();
    virtual void Reserved38();
    virtual void Reserved39();
    virtual void Reserved40();
    virtual void Reserved41();
    virtual void Reserved42();
    virtual void Reserved43();
    virtual void Reserved44();
    virtual void Reserved45();
    virtual void Reserved46();
    virtual void Reserved47();
    virtual void Reserved48();
    virtual void Reserved49();
    virtual void Reserved50();
    virtual void Reserved51();
    virtual void Reserved52();
    virtual void Reserved53();
    virtual void Reserved54();
    virtual void Reserved55();
    virtual void Reserved56();
    virtual void Reserved57();
    virtual void Reserved58();
    virtual void Reserved59();
    virtual void PostError(const ICachedErrorMessage& arMessage, unsigned int auiStackID, int aeSeverity);
};

}

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1413a9700
void mem_LocationAlias_ForceLocationTo(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BGSLocAlias* apSelf, BGSLocation* arg1) {
    if (arg1) {
        TESQuest* pQuest = apSelf->pOwningQuest;
        if (pQuest) {
            pQuest->ForceLocIntoAlias(apSelf->uiAliasID, arg1);
        }
    } else {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142d99330), auiStackID, 2);
    }
}

}

void (*const FUN_1413a9700_ref)(BSScript::IVirtualMachine*, unsigned int, BGSLocAlias*, BGSLocation*) = &mem_LocationAlias_ForceLocationTo;

}
}   // namespace f4m_1413a9700

// @f4 0x1413a9e50
namespace f4m_1413a9e50 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413a9e50
{
	int m_savedState;

	ScriptStateScope_1413a9e50()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413a9e50
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413a9e50() {}
	explicit ScriptTypeInfo_1413a9e50(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413a9e50 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413a9e50
{
	virtual ~ScriptObjectTypeInfo_1413a9e50();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413a9e50
{
	ScriptObjectTypeInfo_1413a9e50* m_object;

	ScriptObjectTypePtr_1413a9e50() : m_object(0) {}
	~ScriptObjectTypePtr_1413a9e50()
	{
		ScriptObjectTypeInfo_1413a9e50* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413a9e50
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413a9e50& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413a9e50
{
	void* m_name;
	ScriptTypeInfo_1413a9e50 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413a9e50
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413a9e50 m_returnType;
	ScriptParameter_1413a9e50* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413a9e50* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d99528;

static ScriptTypeInfo_1413a9e50 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413a9e50(a_rawType + 10) : ScriptTypeInfo_1413a9e50(a_rawType);
}

static ScriptTypeInfo_1413a9e50 ObjectParameterType(ScriptVirtualMachine_1413a9e50* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413a9e50 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413a9e50(1);
}

// A native function of one parameter of BGSLocAlias returning nothing (BGSLocation*).
struct ScriptNativeFunction1_1413a9e50 : ScriptNativeFunctionBase_1413a9e50
{
	void* m_callback;

	ScriptNativeFunction1_1413a9e50* FUN_1413a9e50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413a9e50** a_vm);
};

ScriptNativeFunction1_1413a9e50* ScriptNativeFunction1_1413a9e50::FUN_1413a9e50(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413a9e50** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d99528;
	ScriptStateScope_1413a9e50 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x6b);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413a9e50
