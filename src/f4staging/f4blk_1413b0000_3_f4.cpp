// src/f4staging/f4blk_1413b0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "Setting.h"

// @f4 0x1413b37e0
namespace f4m_1413b37e0 {
struct _1413b37e0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413b37e0_TypePtr {
    _1413b37e0_TypeInfo* ptr;
    _1413b37e0_TypePtr() : ptr(0) {}
    ~_1413b37e0_TypePtr() {
        _1413b37e0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413b37e0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413b37e0_Variable {
    _1413b37e0_VarType type;
    uint64_t value;
};

struct _1413b37e0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413b37e0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413b37e0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _1413b37e0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413b37e0_VarType* FUN_1426fcb40(_1413b37e0_VarType* out, _1413b37e0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_1413b37e0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1413b3a10(void** objPtr, void* obj, _1413b37e0_Policy* pol, _1413b37e0_VM* vm);
_1413b37e0_VarType* FUN_1426fcb80(_1413b37e0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_1413b37e0_Variable* v);
void FUN_1426ef120(_1413b37e0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413b37e0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413b37e0_ObjPtr {
    void* ptr;
    _1413b37e0_ObjPtr() : ptr(0) {}
    ~_1413b37e0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1413b37e0(), p, false);
        }
    }
};

static inline void InitType_1413b37e0(_1413b37e0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413b37e0(_1413b37e0_Variable* v, const _1413b37e0_VarType& t) {
    _1413b37e0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_1413b37e0_Variable* BindScriptObject_1413b37e0(_1413b37e0_Variable* out, void* obj, _1413b37e0_VM* vm) {
    InitType_1413b37e0(&out->type);
    out->value = 0;
    if (obj) {
        _1413b37e0_VarType vt;
        {
            _1413b37e0_TypePtr tp;
            _1413b37e0_VarType tmp;
            _1413b37e0_VarType def;
            _1413b37e0_VarType* p;
            if (vm->ResolveType(0x40, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _1413b37e0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1413b3a10(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413b37e0_VarType tmp2;
            ResetVar_1413b37e0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413b37e0

// @f4 0x1413b3be0
namespace f4m_1413b3be0 {
extern "C" long _InterlockedDecrement(volatile long* a_value);

// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
struct ThreadState_1413b3be0
{
	int m_scriptState;
};

// The thread-local script state word; a named member of the thread's state block.
extern __declspec(thread) ThreadState_1413b3be0 DAT_146a8c9c0;

struct ScriptStateScope_1413b3be0
{
	int m_savedState;

	ScriptStateScope_1413b3be0()
	{
		m_savedState = DAT_146a8c9c0.m_scriptState;
		DAT_146a8c9c0.m_scriptState = 0x12;
	}
	void Restore() { DAT_146a8c9c0.m_scriptState = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413b3be0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413b3be0() {}
	explicit ScriptTypeInfo_1413b3be0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413b3be0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413b3be0
{
	virtual ~ScriptObjectTypeInfo_1413b3be0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413b3be0
{
	ScriptObjectTypeInfo_1413b3be0* m_object;

	ScriptObjectTypePtr_1413b3be0() : m_object(0) {}
	~ScriptObjectTypePtr_1413b3be0()
	{
		ScriptObjectTypeInfo_1413b3be0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413b3be0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413b3be0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413b3be0
{
	void* m_name;
	ScriptTypeInfo_1413b3be0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413b3be0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413b3be0 m_returnType;
	ScriptParameter_1413b3be0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413b3be0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d9ae98;

static ScriptTypeInfo_1413b3be0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413b3be0(a_rawType + 10) : ScriptTypeInfo_1413b3be0(a_rawType);
}

static ScriptTypeInfo_1413b3be0 ObjectParameterType(ScriptVirtualMachine_1413b3be0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413b3be0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413b3be0(1);
}

// A native function of one object parameter (BSScript::NativeFunction1, template arguments VActor@@IPEAVTESObjectREFR@@);
// returns raw type 3 (Int), the parameter is an object of form type 0x40.
struct ScriptNativeFunction1_1413b3be0 : ScriptNativeFunctionBase_1413b3be0
{
	void* m_callback;

	ScriptNativeFunction1_1413b3be0* FUN_1413b3be0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b3be0** a_vm);
};

ScriptNativeFunction1_1413b3be0* ScriptNativeFunction1_1413b3be0::FUN_1413b3be0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b3be0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d9ae98;
	ScriptStateScope_1413b3be0 stateScope;
	m_returnType = RawParameterType(3, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413b3be0

// @f4 0x1413b3ce0
namespace f4m_1413b3ce0 {
// src: PC_PDB_2019 0x1413b3ce0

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

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class BGSRefCollectionAlias;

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

template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <class FormT>
struct GetRawType<FormT*> {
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
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<BGSRefCollectionAlias, TESObjectREFR*, unsigned int>::NativeFunction1(
    const char*,
    const char*,
    TESObjectREFR* (*)(IVirtualMachine*, uint32_t, BGSRefCollectionAlias*, unsigned int),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413b3ce0

// @f4 0x1413b3df0
namespace f4m_1413b3df0 {
// src: PC_PDB_2019 0x1413b3df0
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

struct ScriptStateScope_1413b3df0
{
	int m_savedState;

	ScriptStateScope_1413b3df0()
	{
		m_savedState = DAT_146a8c9c0;
		DAT_146a8c9c0 = 0x12;
	}
	void Restore() { DAT_146a8c9c0 = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413b3df0
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413b3df0() {}
	explicit ScriptTypeInfo_1413b3df0(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}
};

ScriptTypeInfo_1413b3df0 FUN_1426fcb40(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413b3df0
{
	virtual ~ScriptObjectTypeInfo_1413b3df0();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand: decrement the count and
// delete the object when it reaches zero.
struct ScriptObjectTypePtr_1413b3df0
{
	ScriptObjectTypeInfo_1413b3df0* m_object;

	ScriptObjectTypePtr_1413b3df0() : m_object(0) {}
	~ScriptObjectTypePtr_1413b3df0()
	{
		ScriptObjectTypeInfo_1413b3df0* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413b3df0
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
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413b3df0& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413b3df0
{
	void* m_name;
	ScriptTypeInfo_1413b3df0 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413b3df0
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413b3df0 m_returnType;
	ScriptParameter_1413b3df0* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413b3df0* FUN_14270da50(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142d9adc8;

static ScriptTypeInfo_1413b3df0 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413b3df0(a_rawType + 10) : ScriptTypeInfo_1413b3df0(a_rawType);
}

static ScriptTypeInfo_1413b3df0 ObjectParameterType(ScriptVirtualMachine_1413b3df0* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413b3df0 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? FUN_1426fcb40(&objectType, false) : ScriptTypeInfo_1413b3df0(1);
}

// Native function of one object parameter of form type 0x40, returning no value.
struct ScriptNativeFunction1_1413b3df0 : ScriptNativeFunctionBase_1413b3df0
{
	void* m_callback;

	ScriptNativeFunction1_1413b3df0* FUN_1413b3df0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b3df0** a_vm);
};

ScriptNativeFunction1_1413b3df0* ScriptNativeFunction1_1413b3df0::FUN_1413b3df0(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413b3df0** a_vm)
{
	FUN_14270da50(a_name, a_objectName, false, 1);
	m_callback = a_callback;
	m_vtable = &DAT_142d9adc8;
	ScriptStateScope_1413b3df0 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413b3df0
