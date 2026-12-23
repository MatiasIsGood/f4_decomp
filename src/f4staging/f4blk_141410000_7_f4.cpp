// src/f4staging/f4blk_141410000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141417380
namespace f4m_141417380 {
struct _141417380_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141417380_TypePtr {
    _141417380_TypeInfo* ptr;
    _141417380_TypePtr() : ptr(0) {}
    ~_141417380_TypePtr() {
        _141417380_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141417380_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141417380_Variable {
    _141417380_VarType type;
    uint64_t value;
};

struct _141417380_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141417380_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141417380_TypeInfo** out);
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
    virtual _141417380_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141417380_VarType* FUN_1426fcb40(_141417380_VarType* out, _141417380_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141417380_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141418e70(void** objPtr, void* obj, _141417380_Policy* pol, _141417380_VM* vm);
_141417380_VarType* FUN_1426fcb80(_141417380_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141417380_Variable* v);
void FUN_1426ef120(_141417380_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141417380() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141417380_ObjPtr {
    void* ptr;
    _141417380_ObjPtr() : ptr(0) {}
    ~_141417380_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141417380(), p, false);
        }
    }
};

static inline void InitType_141417380(_141417380_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141417380(_141417380_Variable* v, const _141417380_VarType& t) {
    _141417380_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x2d and stores it in the output variable.
// src: reasoned name
_141417380_Variable* BindScriptObject_141417380(_141417380_Variable* out, void* obj, _141417380_VM* vm) {
    InitType_141417380(&out->type);
    out->value = 0;
    if (obj) {
        _141417380_VarType vt;
        {
            _141417380_TypePtr tp;
            _141417380_VarType tmp;
            _141417380_VarType def;
            _141417380_VarType* p;
            if (vm->ResolveType(0x2d, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141417380_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2d, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141418e70(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141417380_VarType tmp2;
            ResetVar_141417380(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141417380

// @f4 0x1414177e0
namespace f4m_1414177e0 {
struct _1414177e0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1414177e0_TypePtr {
    _1414177e0_TypeInfo* ptr;
    _1414177e0_TypePtr() : ptr(0) {}
    ~_1414177e0_TypePtr() {
        _1414177e0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1414177e0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1414177e0_Variable {
    _1414177e0_VarType type;
    uint64_t value;
};

struct _1414177e0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1414177e0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1414177e0_TypeInfo** out);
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
    virtual _1414177e0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1414177e0_VarType* FUN_1426fcb40(_1414177e0_VarType* out, _1414177e0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_1414177e0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141419010(void** objPtr, void* obj, _1414177e0_Policy* pol, _1414177e0_VM* vm);
_1414177e0_VarType* FUN_1426fcb80(_1414177e0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_1414177e0_Variable* v);
void FUN_1426ef120(_1414177e0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1414177e0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1414177e0_ObjPtr {
    void* ptr;
    _1414177e0_ObjPtr() : ptr(0) {}
    ~_1414177e0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1414177e0(), p, false);
        }
    }
};

static inline void InitType_1414177e0(_1414177e0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1414177e0(_1414177e0_Variable* v, const _1414177e0_VarType& t) {
    _1414177e0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x7e and stores it in the output variable.
// src: reasoned name
_1414177e0_Variable* BindScriptObject_1414177e0(_1414177e0_Variable* out, void* obj, _1414177e0_VM* vm) {
    InitType_1414177e0(&out->type);
    out->value = 0;
    if (obj) {
        _1414177e0_VarType vt;
        {
            _1414177e0_TypePtr tp;
            _1414177e0_VarType tmp;
            _1414177e0_VarType def;
            _1414177e0_VarType* p;
            if (vm->ResolveType(0x7e, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _1414177e0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x7e, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141419010(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1414177e0_VarType tmp2;
            ResetVar_1414177e0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1414177e0

// @f4 0x141417a10
namespace f4m_141417a10 {
struct _141417a10_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141417a10_TypePtr {
    _141417a10_TypeInfo* ptr;
    _141417a10_TypePtr() : ptr(0) {}
    ~_141417a10_TypePtr() {
        _141417a10_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141417a10_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141417a10_Variable {
    _141417a10_VarType type;
    uint64_t value;
};

struct _141417a10_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141417a10_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141417a10_TypeInfo** out);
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
    virtual _141417a10_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141417a10_VarType* FUN_1426fcb40(_141417a10_VarType* out, _141417a10_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141417a10_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1414190e0(void** objPtr, void* obj, _141417a10_Policy* pol, _141417a10_VM* vm);
_141417a10_VarType* FUN_1426fcb80(_141417a10_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141417a10_Variable* v);
void FUN_1426ef120(_141417a10_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141417a10() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141417a10_ObjPtr {
    void* ptr;
    _141417a10_ObjPtr() : ptr(0) {}
    ~_141417a10_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141417a10(), p, false);
        }
    }
};

static inline void InitType_141417a10(_141417a10_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141417a10(_141417a10_Variable* v, const _141417a10_VarType& t) {
    _141417a10_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x6a and stores it in the output variable.
// src: reasoned name
_141417a10_Variable* BindScriptObject_141417a10(_141417a10_Variable* out, void* obj, _141417a10_VM* vm) {
    InitType_141417a10(&out->type);
    out->value = 0;
    if (obj) {
        _141417a10_VarType vt;
        {
            _141417a10_TypePtr tp;
            _141417a10_VarType tmp;
            _141417a10_VarType def;
            _141417a10_VarType* p;
            if (vm->ResolveType(0x6a, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141417a10_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x6a, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1414190e0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141417a10_VarType tmp2;
            ResetVar_141417a10(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141417a10

// @f4 0x141417c40
namespace f4m_141417c40 {
struct _141417c40_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141417c40_TypePtr {
    _141417c40_TypeInfo* ptr;
    _141417c40_TypePtr() : ptr(0) {}
    ~_141417c40_TypePtr() {
        _141417c40_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141417c40_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141417c40_Variable {
    _141417c40_VarType type;
    uint64_t value;
};

struct _141417c40_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141417c40_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141417c40_TypeInfo** out);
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
    virtual _141417c40_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141417c40_VarType* FUN_1426fcb40(_141417c40_VarType* out, _141417c40_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141417c40_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1414191b0(void** objPtr, void* obj, _141417c40_Policy* pol, _141417c40_VM* vm);
_141417c40_VarType* FUN_1426fcb80(_141417c40_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141417c40_Variable* v);
void FUN_1426ef120(_141417c40_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141417c40() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141417c40_ObjPtr {
    void* ptr;
    _141417c40_ObjPtr() : ptr(0) {}
    ~_141417c40_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141417c40(), p, false);
        }
    }
};

static inline void InitType_141417c40(_141417c40_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141417c40(_141417c40_Variable* v, const _141417c40_VarType& t) {
    _141417c40_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0xe and stores it in the output variable.
// src: reasoned name
_141417c40_Variable* BindScriptObject_141417c40(_141417c40_Variable* out, void* obj, _141417c40_VM* vm) {
    InitType_141417c40(&out->type);
    out->value = 0;
    if (obj) {
        _141417c40_VarType vt;
        {
            _141417c40_TypePtr tp;
            _141417c40_VarType tmp;
            _141417c40_VarType def;
            _141417c40_VarType* p;
            if (vm->ResolveType(0xe, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141417c40_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0xe, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1414191b0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141417c40_VarType tmp2;
            ResetVar_141417c40(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141417c40

// @f4 0x141417e70
namespace f4m_141417e70 {
struct _141417e70_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141417e70_TypePtr {
    _141417e70_TypeInfo* ptr;
    _141417e70_TypePtr() : ptr(0) {}
    ~_141417e70_TypePtr() {
        _141417e70_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141417e70_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141417e70_Variable {
    _141417e70_VarType type;
    uint64_t value;
};

struct _141417e70_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141417e70_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141417e70_TypeInfo** out);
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
    virtual _141417e70_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141417e70_VarType* FUN_1426fcb40(_141417e70_VarType* out, _141417e70_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141417e70_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141419280(void** objPtr, void* obj, _141417e70_Policy* pol, _141417e70_VM* vm);
_141417e70_VarType* FUN_1426fcb80(_141417e70_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141417e70_Variable* v);
void FUN_1426ef120(_141417e70_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141417e70() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141417e70_ObjPtr {
    void* ptr;
    _141417e70_ObjPtr() : ptr(0) {}
    ~_141417e70_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141417e70(), p, false);
        }
    }
};

static inline void InitType_141417e70(_141417e70_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141417e70(_141417e70_Variable* v, const _141417e70_VarType& t) {
    _141417e70_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x2f and stores it in the output variable.
// src: reasoned name
_141417e70_Variable* BindScriptObject_141417e70(_141417e70_Variable* out, void* obj, _141417e70_VM* vm) {
    InitType_141417e70(&out->type);
    out->value = 0;
    if (obj) {
        _141417e70_VarType vt;
        {
            _141417e70_TypePtr tp;
            _141417e70_VarType tmp;
            _141417e70_VarType def;
            _141417e70_VarType* p;
            if (vm->ResolveType(0x2f, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141417e70_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2f, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141419280(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141417e70_VarType tmp2;
            ResetVar_141417e70(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141417e70
