// src/f4staging/f4blk_1413b0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>

// @f4 0x1413b6270
namespace f4m_1413b6270 {
struct _1413b6270_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413b6270_TypePtr {
    _1413b6270_TypeInfo* ptr;
    _1413b6270_TypePtr() : ptr(0) {}
    ~_1413b6270_TypePtr() {
        _1413b6270_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413b6270_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413b6270_Variable {
    _1413b6270_VarType type;
    uint64_t value;
};

struct _1413b6270_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413b6270_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413b6270_TypeInfo** out);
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
    virtual _1413b6270_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413b6270_VarType* FUN_1426fcb40(_1413b6270_VarType* out, _1413b6270_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_1413b6270_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1413b64a0(void** objPtr, void* obj, _1413b6270_Policy* pol, _1413b6270_VM* vm);
_1413b6270_VarType* FUN_1426fcb80(_1413b6270_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_1413b6270_Variable* v);
void FUN_1426ef120(_1413b6270_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413b6270() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413b6270_ObjPtr {
    void* ptr;
    _1413b6270_ObjPtr() : ptr(0) {}
    ~_1413b6270_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1413b6270(), p, false);
        }
    }
};

static inline void InitType_1413b6270(_1413b6270_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413b6270(_1413b6270_Variable* v, const _1413b6270_VarType& t) {
    _1413b6270_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x50 and stores it in the output variable.
// src: reasoned name
_1413b6270_Variable* BindScriptObject_1413b6270(_1413b6270_Variable* out, void* obj, _1413b6270_VM* vm) {
    InitType_1413b6270(&out->type);
    out->value = 0;
    if (obj) {
        _1413b6270_VarType vt;
        {
            _1413b6270_TypePtr tp;
            _1413b6270_VarType tmp;
            _1413b6270_VarType def;
            _1413b6270_VarType* p;
            if (vm->ResolveType(0x50, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _1413b6270_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x50, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1413b64a0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413b6270_VarType tmp2;
            ResetVar_1413b6270(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413b6270

// @f4 0x1413b6ac0
namespace f4m_1413b6ac0 {
// The object the native function is bound to.
struct Self_1413b6ac0;
// The object the native function returns.
struct Return_1413b6ac0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413b6ac0;
struct VirtualMachine_1413b6ac0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_1413b6ac0
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_1413b6ac0
{
	~Variable_1413b6ac0() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_1413b6ac0& operator=(Variable_1413b6ac0&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413b6ac0 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* FUN_1413b6eb0(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_1413b6270(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_1413b6ac0(Variable_1413b6ac0& arSelf,
	Return_1413b6ac0* (*apStub)(IVirtualMachine_1413b6ac0*, unsigned int, Self_1413b6ac0*), VirtualMachine_1413b6ac0* apVM,
	unsigned int auiStackID, Variable_1413b6ac0& arRetValue)
{
	Self_1413b6ac0* pSelf = reinterpret_cast<Self_1413b6ac0*>(FUN_1413b6eb0(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_1413b6ac0 kResult;
		FUN_1413b6270(&kResult, apStub(reinterpret_cast<IVirtualMachine_1413b6ac0*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_1413b6ac0

// @f4 0x1413b6de0
namespace f4m_1413b6de0 {
class BGSScene;

namespace BSScript {

class ObjectTypeInfo;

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
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

private:
    void Cleanup();
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
};

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BGSScene*> {
    static BGSScene* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler {
        static bool CallStub(Variable& arSelf, R (*apStub)(IVirtualMachine*, unsigned int, BaseT*, A1), A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            BaseT* self = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, *apVM);
            if (self) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, self, p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };
};

// src: PC_PDB_2019 0x1413b6de0
template bool NativeFunction1<BGSScene, bool, unsigned int>::StubHandler<bool, unsigned int, false, NativeFunction1<BGSScene, bool, unsigned int>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BGSScene*, unsigned int), unsigned int, Internal::VirtualMachine*, unsigned int, Variable&);

} // namespace BSScript
}   // namespace f4m_1413b6de0
