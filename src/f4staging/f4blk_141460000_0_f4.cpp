// src/f4staging/f4blk_141460000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>
#include <intrin.h>

// @f4 0x141460460
namespace f4m_141460460 {
struct _141461560_VM;
struct Variable;

struct TypeInfo_141460460
{
    union
    {
        uint32_t rawType;
        uint64_t data;
    };
};

struct _141461560_Variable
{
    void Swap(_141461560_Variable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }

    TypeInfo_141460460 type;    // 0x00
    uint64_t value;   // 0x08
};

struct ResultSlots_141460460
{
    _141461560_Variable first;    // 0x00
    _141461560_Variable second;   // 0x10
};

struct ResultBuffer_141460460
{
    uint64_t unk00;
    ResultSlots_141460460* slots;   // 0x08
};

struct VMOwner_141460460
{
    uint8_t pad00[0x218];
    _141461560_VM* vm;              // 0x218
};

struct Sources_141460460
{
    uint64_t unk00;
    void* firstObject;              // 0x08
    void* secondObject;             // 0x10
};

struct Functor_141460460
{
    Sources_141460460* sources;     // 0x00
    VMOwner_141460460* owner;       // 0x08
};

extern __declspec(thread) int32_t DAT_146a8c9c0;  // this thread's allocation context

void FUN_140551440(ResultBuffer_141460460* results, int32_t count);
void FUN_1426f0960(Variable* variable);
_141461560_Variable* FUN_141460ed0(_141461560_Variable* out, void* object, _141461560_VM* vm);
_141461560_Variable* BindScriptObject_141461560(_141461560_Variable* out, void* object, _141461560_VM* vm);

struct ContextScope_141460460
{
    ContextScope_141460460(int32_t context)
    {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }

    ~ContextScope_141460460() { DAT_146a8c9c0 = previous; }

    int32_t previous;
};

bool FUN_141460460(Functor_141460460* functor, ResultBuffer_141460460* results)
{
    ContextScope_141460460 scope(0x12);
    FUN_140551440(results, 2);

    _141461560_Variable bound;
    FUN_141460ed0(&bound, functor->sources->firstObject, functor->owner->vm);
    bound.Swap(results->slots->first);
    FUN_1426f0960(reinterpret_cast<Variable*>(&bound));

    BindScriptObject_141461560(&bound, functor->sources->secondObject, functor->owner->vm);
    bound.Swap(results->slots->second);
    FUN_1426f0960(reinterpret_cast<Variable*>(&bound));

    return true;
}
}   // namespace f4m_141460460

// @f4 0x141460a70
namespace f4m_141460a70 {
struct _141460a70_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141460a70_TypePtr {
    _141460a70_TypeInfo* ptr;
    _141460a70_TypePtr() : ptr(0) {}
    ~_141460a70_TypePtr() {
        _141460a70_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141460a70_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141460a70_Variable {
    _141460a70_VarType type;
    uint64_t value;
};

struct _141460a70_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141460a70_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141460a70_TypeInfo** out);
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
    virtual _141460a70_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141460a70_VarType* FUN_1426fcb40(_141460a70_VarType* out, _141460a70_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141460a70_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141461a90(void** objPtr, void* obj, _141460a70_Policy* pol, _141460a70_VM* vm);
_141460a70_VarType* FUN_1426fcb80(_141460a70_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141460a70_Variable* v);
void FUN_1426ef120(_141460a70_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141460a70() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141460a70_ObjPtr {
    void* ptr;
    _141460a70_ObjPtr() : ptr(0) {}
    ~_141460a70_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141460a70(), p, false);
        }
    }
};

static inline void InitType_141460a70(_141460a70_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141460a70(_141460a70_Variable* v, const _141460a70_VarType& t) {
    _141460a70_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_141460a70_Variable* BindScriptObject_141460a70(_141460a70_Variable* out, void* obj, _141460a70_VM* vm) {
    InitType_141460a70(&out->type);
    out->value = 0;
    if (obj) {
        _141460a70_VarType vt;
        {
            _141460a70_TypePtr tp;
            _141460a70_VarType tmp;
            _141460a70_VarType def;
            _141460a70_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141460a70_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141461a90(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141460a70_VarType tmp2;
            ResetVar_141460a70(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141460a70
