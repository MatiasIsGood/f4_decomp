// src/f4staging/f4blk_1413f0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "Setting.h"
#include <intrin.h>
#include <utility>

// @f4 0x1413f90a0
namespace f4m_1413f90a0 {
// src: PC_PDB_2019 0x1413f90a0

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

template NativeFunction1<TESObjectCELL, void, TESFaction*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, TESObjectCELL*, TESFaction*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413f90a0

// @f4 0x1413f91a0
namespace f4m_1413f91a0 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int DAT_146a8c9c0;

struct ScriptStateScope_1413f91a0
{
	int m_savedState;

	ScriptStateScope_1413f91a0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413f91a0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413f91a0() {}
	explicit ScriptTypeInfo_1413f91a0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413f91a0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413f91a0
{
	virtual ~ScriptObjectTypeInfo_1413f91a0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413f91a0
{
	ScriptObjectTypeInfo_1413f91a0* m_object;

	ScriptObjectTypePtr_1413f91a0() : m_object(0) {}
	~ScriptObjectTypePtr_1413f91a0()
	{
		ScriptObjectTypeInfo_1413f91a0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413f91a0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413f91a0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413f91a0
{
	void* m_name;
	ScriptTypeInfo_1413f91a0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413f91a0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413f91a0 m_returnType;
	ScriptParameter_1413f91a0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413f91a0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da66c8;

static ScriptTypeInfo_1413f91a0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413f91a0(a_rawType + 10) : ScriptTypeInfo_1413f91a0(a_rawType);
}

static ScriptTypeInfo_1413f91a0 ObjectParameterType(ScriptVirtualMachine_1413f91a0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413f91a0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413f91a0(1);
}

// A native function of one parameter of TESObjectCELL returning nothing (TESNPC*).
struct ScriptNativeFunction1_1413f91a0 : ScriptNativeFunctionBase_1413f91a0
{
	void* m_callback;

	ScriptNativeFunction1_1413f91a0* FUN_1413f91a0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413f91a0** a_vm);
};

ScriptNativeFunction1_1413f91a0* ScriptNativeFunction1_1413f91a0::FUN_1413f91a0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413f91a0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142da66c8;
	ScriptStateScope_1413f91a0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x2d);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413f91a0

// @f4 0x1413f9970
namespace f4m_1413f9970 {
// The object the native function is bound to.
struct Self_1413f9970;
// The object the native function returns.
struct Return_1413f9970;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f9970;
struct VirtualMachine_1413f9970;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f9970
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f9970
{
	~Variable_1413f9970() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f9970& operator=(Variable_1413f9970&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f9970 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413fa200(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_1413f8970(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413f9970(Variable_1413f9970& arSelf,
	Return_1413f9970* (*apStub)(IVirtualMachine_1413f9970*, unsigned int, Self_1413f9970*), VirtualMachine_1413f9970* apVM,
	unsigned int auiStackID, Variable_1413f9970& arRetValue)
{
	Self_1413f9970* pSelf = reinterpret_cast<Self_1413f9970*>(FUN_1413fa200(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f9970 kResult;
		FUN_1413f8970(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f9970*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f9970

// @f4 0x1413f9a10
namespace f4m_1413f9a10 {
// The object the native function is bound to.
struct Self_1413f9a10;
// The object the native function returns.
struct Return_1413f9a10;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413f9a10;
struct VirtualMachine_1413f9a10;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413f9a10
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413f9a10
{
	~Variable_1413f9a10() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413f9a10& operator=(Variable_1413f9a10&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413f9a10 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413fa200(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_1413f8740(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413f9a10(Variable_1413f9a10& arSelf,
	Return_1413f9a10* (*apStub)(IVirtualMachine_1413f9a10*, unsigned int, Self_1413f9a10*), VirtualMachine_1413f9a10* apVM,
	unsigned int auiStackID, Variable_1413f9a10& arRetValue)
{
	Self_1413f9a10* pSelf = reinterpret_cast<Self_1413f9a10*>(FUN_1413fa200(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413f9a10 kResult;
		FUN_1413f8740(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413f9a10*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413f9a10
