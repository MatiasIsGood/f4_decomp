// src/f4staging/f4blk_141460000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141461100
namespace f4m_141461100 {
struct _141461100_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461100_TypePtr {
    _141461100_TypeInfo* ptr;
    _141461100_TypePtr() : ptr(0) {}
    ~_141461100_TypePtr() {
        _141461100_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461100_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461100_Variable {
    _141461100_VarType type;
    uint64_t value;
};

struct _141461100_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461100_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461100_TypeInfo** out);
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
    virtual _141461100_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461100_VarType* FUN_1426fcb40(_141461100_VarType* out, _141461100_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141461100_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141461d00(void** objPtr, void* obj, _141461100_Policy* pol, _141461100_VM* vm);
_141461100_VarType* FUN_1426fcb80(_141461100_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141461100_Variable* v);
void FUN_1426ef120(_141461100_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461100() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461100_ObjPtr {
    void* ptr;
    _141461100_ObjPtr() : ptr(0) {}
    ~_141461100_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141461100(), p, false);
        }
    }
};

static inline void InitType_141461100(_141461100_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461100(_141461100_Variable* v, const _141461100_VarType& t) {
    _141461100_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x40 and stores it in the output variable.
// src: reasoned name
_141461100_Variable* BindScriptObject_141461100(_141461100_Variable* out, void* obj, _141461100_VM* vm) {
    InitType_141461100(&out->type);
    out->value = 0;
    if (obj) {
        _141461100_VarType vt;
        {
            _141461100_TypePtr tp;
            _141461100_VarType tmp;
            _141461100_VarType def;
            _141461100_VarType* p;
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
        _141461100_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x40, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141461d00(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461100_VarType tmp2;
            ResetVar_141461100(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461100

// @f4 0x141461330
namespace f4m_141461330 {
struct _141461330_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461330_TypePtr {
    _141461330_TypeInfo* ptr;
    _141461330_TypePtr() : ptr(0) {}
    ~_141461330_TypePtr() {
        _141461330_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461330_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461330_Variable {
    _141461330_VarType type;
    uint64_t value;
};

struct _141461330_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461330_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461330_TypeInfo** out);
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
    virtual _141461330_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461330_VarType* FUN_1426fcb40(_141461330_VarType* out, _141461330_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141461330_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141461dd0(void** objPtr, void* obj, _141461330_Policy* pol, _141461330_VM* vm);
_141461330_VarType* FUN_1426fcb80(_141461330_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141461330_Variable* v);
void FUN_1426ef120(_141461330_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461330() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461330_ObjPtr {
    void* ptr;
    _141461330_ObjPtr() : ptr(0) {}
    ~_141461330_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141461330(), p, false);
        }
    }
};

static inline void InitType_141461330(_141461330_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461330(_141461330_Variable* v, const _141461330_VarType& t) {
    _141461330_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x62 and stores it in the output variable.
// src: reasoned name
_141461330_Variable* BindScriptObject_141461330(_141461330_Variable* out, void* obj, _141461330_VM* vm) {
    InitType_141461330(&out->type);
    out->value = 0;
    if (obj) {
        _141461330_VarType vt;
        {
            _141461330_TypePtr tp;
            _141461330_VarType tmp;
            _141461330_VarType def;
            _141461330_VarType* p;
            if (vm->ResolveType(0x62, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141461330_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x62, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141461dd0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461330_VarType tmp2;
            ResetVar_141461330(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461330

// @f4 0x141461560
namespace f4m_141461560 {
struct _141461560_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141461560_TypePtr {
    _141461560_TypeInfo* ptr;
    _141461560_TypePtr() : ptr(0) {}
    ~_141461560_TypePtr() {
        _141461560_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141461560_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141461560_Variable {
    _141461560_VarType type;
    uint64_t value;
};

struct _141461560_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141461560_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141461560_TypeInfo** out);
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
    virtual _141461560_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141461560_VarType* FUN_1426fcb40(_141461560_VarType* out, _141461560_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141461560_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141461ea0(void** objPtr, void* obj, _141461560_Policy* pol, _141461560_VM* vm);
_141461560_VarType* FUN_1426fcb80(_141461560_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141461560_Variable* v);
void FUN_1426ef120(_141461560_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141461560() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141461560_ObjPtr {
    void* ptr;
    _141461560_ObjPtr() : ptr(0) {}
    ~_141461560_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141461560(), p, false);
        }
    }
};

static inline void InitType_141461560(_141461560_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141461560(_141461560_Variable* v, const _141461560_VarType& t) {
    _141461560_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
_141461560_Variable* BindScriptObject_141461560(_141461560_Variable* out, void* obj, _141461560_VM* vm) {
    InitType_141461560(&out->type);
    out->value = 0;
    if (obj) {
        _141461560_VarType vt;
        {
            _141461560_TypePtr tp;
            _141461560_VarType tmp;
            _141461560_VarType def;
            _141461560_VarType* p;
            if (vm->ResolveType(0x4, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141461560_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141461ea0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141461560_VarType tmp2;
            ResetVar_141461560(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141461560
