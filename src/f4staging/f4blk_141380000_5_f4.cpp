// src/f4staging/f4blk_141380000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <utility>

// @f4 0x141385390
namespace f4m_141385390 {
struct _141385390_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141385390_TypePtr {
    _141385390_TypeInfo* ptr;
    _141385390_TypePtr() : ptr(0) {}
    ~_141385390_TypePtr() {
        _141385390_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141385390_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141385390_Variable {
    _141385390_VarType type;
    uint64_t value;
};

struct _141385390_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141385390_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141385390_TypeInfo** out);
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
    virtual _141385390_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141385390_VarType* FUN_1426fcb40(_141385390_VarType* out, _141385390_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141385390_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141385690(void** objPtr, void* obj, _141385390_Policy* pol, _141385390_VM* vm);
_141385390_VarType* FUN_1426fcb80(_141385390_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141385390_Variable* v);
void FUN_1426ef120(_141385390_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141385390() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141385390_ObjPtr {
    void* ptr;
    _141385390_ObjPtr() : ptr(0) {}
    ~_141385390_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141385390(), p, false);
        }
    }
};

static inline void InitType_141385390(_141385390_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141385390(_141385390_Variable* v, const _141385390_VarType& t) {
    _141385390_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: reasoned name
_141385390_Variable* BindScriptObject_141385390(_141385390_Variable* out, void* obj, _141385390_VM* vm) {
    InitType_141385390(&out->type);
    out->value = 0;
    if (obj) {
        _141385390_VarType vt;
        {
            _141385390_TypePtr tp;
            _141385390_VarType tmp;
            _141385390_VarType def;
            _141385390_VarType* p;
            if (vm->ResolveType(0x41, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141385390_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141385690(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141385390_VarType tmp2;
            ResetVar_141385390(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141385390

// @f4 0x141385760
namespace f4m_141385760 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void FUN_14270a120(MessageBase* message);
void FUN_14270a140(MessageBase* message);
void FUN_141b41ca0(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { FUN_14270a120(this); }
    ~MessageBase() { FUN_14270a140(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        FUN_141b41ca0(&name);
    }
};

struct MessageBase;

class Handler {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void FUN_141385760(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_141385760

// @f4 0x141385c20
namespace f4m_141385c20 {
// The object the native function is bound to.
struct Self_141385c20;
// The object the native function returns.
struct Return_141385c20;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_141385c20;
struct VirtualMachine_141385c20;

// src: RTTI
class ActiveEffect;
struct Variable_141385b80;
struct IVirtualMachine_141385b80;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void FUN_1426f0960(Variable* variable);

// A script variable's type word.
struct TypeInfo_141385c20
{
	uint64_t uData;  // 00
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct Variable_141385c20
{
	~Variable_141385c20() { FUN_1426f0960(reinterpret_cast<Variable*>(this)); }

	// Takes over the other variable's contents by exchanging them with its own.
	Variable_141385c20& operator=(Variable_141385c20&& arOther)
	{
		std::swap(arOther.kType, kType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_141385c20 kType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
ActiveEffect* FUN_141385de0(const Variable_141385b80& apVariable, IVirtualMachine_141385b80& apVM);

// Wraps a native object pointer in a script variable bound through the virtual machine.
void* FUN_141385160(void* apResult, void* apValue, void* apVM);

// Resolves the bound object, calls the native stub on it and stores the result in arRetValue.
// Returns false when the object cannot be resolved.
bool FUN_141385c20(Variable_141385c20& arSelf,
	Return_141385c20* (*apStub)(IVirtualMachine_141385c20*, unsigned int, Self_141385c20*), VirtualMachine_141385c20* apVM,
	unsigned int auiStackID, Variable_141385c20& arRetValue)
{
	Self_141385c20* pSelf = reinterpret_cast<Self_141385c20*>(FUN_141385de0(*reinterpret_cast<const Variable_141385b80*>(&arSelf), *reinterpret_cast<IVirtualMachine_141385b80*>(apVM)));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		Variable_141385c20 kResult;
		FUN_141385160(&kResult, apStub(reinterpret_cast<IVirtualMachine_141385c20*>(apVM), auiStackID, pSelf), apVM);
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace f4m_141385c20
