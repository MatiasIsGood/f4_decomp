// src/f4staging/f4blk_141320000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14132a950
namespace f4m_14132a950 {
struct _14132a950_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14132a950_TypePtr {
    _14132a950_TypeInfo* ptr;
    _14132a950_TypePtr() : ptr(0) {}
    ~_14132a950_TypePtr() {
        _14132a950_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14132a950_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14132a950_Variable {
    _14132a950_VarType type;
    uint64_t value;
};

struct _14132a950_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14132a950_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14132a950_TypeInfo** out);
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
    virtual _14132a950_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_14132a950_VarType* FUN_1426fcb40(_14132a950_VarType* out, _14132a950_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_14132a950_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_14132ad90(void** objPtr, void* obj, _14132a950_Policy* pol, _14132a950_VM* vm);
_14132a950_VarType* FUN_1426fcb80(_14132a950_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_14132a950_Variable* v);
void FUN_1426ef120(_14132a950_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_14132a950() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _14132a950_ObjPtr {
    void* ptr;
    _14132a950_ObjPtr() : ptr(0) {}
    ~_14132a950_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_14132a950(), p, false);
        }
    }
};

static inline void InitType_14132a950(_14132a950_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_14132a950(_14132a950_Variable* v, const _14132a950_VarType& t) {
    _14132a950_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_14132a950_Variable* BindScriptObject_14132a950(_14132a950_Variable* out, void* obj, _14132a950_VM* vm) {
    InitType_14132a950(&out->type);
    out->value = 0;
    if (obj) {
        _14132a950_VarType vt;
        {
            _14132a950_TypePtr tp;
            _14132a950_VarType tmp;
            _14132a950_VarType def;
            _14132a950_VarType* p;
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
        _14132a950_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_14132ad90(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14132a950_VarType tmp2;
            ResetVar_14132a950(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_14132a950
