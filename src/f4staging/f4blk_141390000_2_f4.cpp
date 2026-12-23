// src/f4staging/f4blk_141390000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413921f0
namespace f4m_1413921f0 {
struct _1413921f0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413921f0_TypePtr {
    _1413921f0_TypeInfo* ptr;
    _1413921f0_TypePtr() : ptr(0) {}
    ~_1413921f0_TypePtr() {
        _1413921f0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413921f0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _1413921f0_Variable {
    _1413921f0_VarType type;
    uint64_t value;
};

struct _1413921f0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _1413921f0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413921f0_TypeInfo** out);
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
    virtual _1413921f0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_1413921f0_VarType* FUN_1426fcb40(_1413921f0_VarType* out, _1413921f0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_1413921f0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141393310(void** objPtr, void* obj, _1413921f0_Policy* pol, _1413921f0_VM* vm);
_1413921f0_VarType* FUN_1426fcb80(_1413921f0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_1413921f0_Variable* v);
void FUN_1426ef120(_1413921f0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_1413921f0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _1413921f0_ObjPtr {
    void* ptr;
    _1413921f0_ObjPtr() : ptr(0) {}
    ~_1413921f0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_1413921f0(), p, false);
        }
    }
};

static inline void InitType_1413921f0(_1413921f0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_1413921f0(_1413921f0_Variable* v, const _1413921f0_VarType& t) {
    _1413921f0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x41 and stores it in the output variable.
// src: reasoned name
_1413921f0_Variable* BindScriptObject_1413921f0(_1413921f0_Variable* out, void* obj, _1413921f0_VM* vm) {
    InitType_1413921f0(&out->type);
    out->value = 0;
    if (obj) {
        _1413921f0_VarType vt;
        {
            _1413921f0_TypePtr tp;
            _1413921f0_VarType tmp;
            _1413921f0_VarType def;
            _1413921f0_VarType* p;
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
        _1413921f0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x41, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141393310(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _1413921f0_VarType tmp2;
            ResetVar_1413921f0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_1413921f0

// @f4 0x141392420
namespace f4m_141392420 {
struct _141392420_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392420_TypePtr {
    _141392420_TypeInfo* ptr;
    _141392420_TypePtr() : ptr(0) {}
    ~_141392420_TypePtr() {
        _141392420_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392420_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392420_Variable {
    _141392420_VarType type;
    uint64_t value;
};

struct _141392420_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392420_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392420_TypeInfo** out);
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
    virtual _141392420_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392420_VarType* FUN_1426fcb40(_141392420_VarType* out, _141392420_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141392420_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1413933e0(void** objPtr, void* obj, _141392420_Policy* pol, _141392420_VM* vm);
_141392420_VarType* FUN_1426fcb80(_141392420_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141392420_Variable* v);
void FUN_1426ef120(_141392420_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392420() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392420_ObjPtr {
    void* ptr;
    _141392420_ObjPtr() : ptr(0) {}
    ~_141392420_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141392420(), p, false);
        }
    }
};

static inline void InitType_141392420(_141392420_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392420(_141392420_Variable* v, const _141392420_VarType& t) {
    _141392420_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x52 and stores it in the output variable.
// src: reasoned name
_141392420_Variable* BindScriptObject_141392420(_141392420_Variable* out, void* obj, _141392420_VM* vm) {
    InitType_141392420(&out->type);
    out->value = 0;
    if (obj) {
        _141392420_VarType vt;
        {
            _141392420_TypePtr tp;
            _141392420_VarType tmp;
            _141392420_VarType def;
            _141392420_VarType* p;
            if (vm->ResolveType(0x52, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141392420_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x52, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1413933e0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392420_VarType tmp2;
            ResetVar_141392420(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392420

// @f4 0x141392650
namespace f4m_141392650 {
struct _141392650_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392650_TypePtr {
    _141392650_TypeInfo* ptr;
    _141392650_TypePtr() : ptr(0) {}
    ~_141392650_TypePtr() {
        _141392650_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392650_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392650_Variable {
    _141392650_VarType type;
    uint64_t value;
};

struct _141392650_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392650_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392650_TypeInfo** out);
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
    virtual _141392650_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392650_VarType* FUN_1426fcb40(_141392650_VarType* out, _141392650_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141392650_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_1413934b0(void** objPtr, void* obj, _141392650_Policy* pol, _141392650_VM* vm);
_141392650_VarType* FUN_1426fcb80(_141392650_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141392650_Variable* v);
void FUN_1426ef120(_141392650_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392650() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392650_ObjPtr {
    void* ptr;
    _141392650_ObjPtr() : ptr(0) {}
    ~_141392650_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141392650(), p, false);
        }
    }
};

static inline void InitType_141392650(_141392650_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392650(_141392650_Variable* v, const _141392650_VarType& t) {
    _141392650_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x2b and stores it in the output variable.
// src: reasoned name
_141392650_Variable* BindScriptObject_141392650(_141392650_Variable* out, void* obj, _141392650_VM* vm) {
    InitType_141392650(&out->type);
    out->value = 0;
    if (obj) {
        _141392650_VarType vt;
        {
            _141392650_TypePtr tp;
            _141392650_VarType tmp;
            _141392650_VarType def;
            _141392650_VarType* p;
            if (vm->ResolveType(0x2b, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141392650_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2b, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_1413934b0(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392650_VarType tmp2;
            ResetVar_141392650(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392650

// @f4 0x141392880
namespace f4m_141392880 {
struct _141392880_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392880_TypePtr {
    _141392880_TypeInfo* ptr;
    _141392880_TypePtr() : ptr(0) {}
    ~_141392880_TypePtr() {
        _141392880_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392880_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392880_Variable {
    _141392880_VarType type;
    uint64_t value;
};

struct _141392880_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392880_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392880_TypeInfo** out);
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
    virtual _141392880_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392880_VarType* FUN_1426fcb40(_141392880_VarType* out, _141392880_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141392880_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141393580(void** objPtr, void* obj, _141392880_Policy* pol, _141392880_VM* vm);
_141392880_VarType* FUN_1426fcb80(_141392880_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141392880_Variable* v);
void FUN_1426ef120(_141392880_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392880() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392880_ObjPtr {
    void* ptr;
    _141392880_ObjPtr() : ptr(0) {}
    ~_141392880_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141392880(), p, false);
        }
    }
};

static inline void InitType_141392880(_141392880_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392880(_141392880_Variable* v, const _141392880_VarType& t) {
    _141392880_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x1d and stores it in the output variable.
// src: reasoned name
_141392880_Variable* BindScriptObject_141392880(_141392880_Variable* out, void* obj, _141392880_VM* vm) {
    InitType_141392880(&out->type);
    out->value = 0;
    if (obj) {
        _141392880_VarType vt;
        {
            _141392880_TypePtr tp;
            _141392880_VarType tmp;
            _141392880_VarType def;
            _141392880_VarType* p;
            if (vm->ResolveType(0x1d, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141392880_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x1d, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141393580(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392880_VarType tmp2;
            ResetVar_141392880(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392880

// @f4 0x141392ab0
namespace f4m_141392ab0 {
struct _141392ab0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392ab0_TypePtr {
    _141392ab0_TypeInfo* ptr;
    _141392ab0_TypePtr() : ptr(0) {}
    ~_141392ab0_TypePtr() {
        _141392ab0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392ab0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392ab0_Variable {
    _141392ab0_VarType type;
    uint64_t value;
};

struct _141392ab0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392ab0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392ab0_TypeInfo** out);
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
    virtual _141392ab0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392ab0_VarType* FUN_1426fcb40(_141392ab0_VarType* out, _141392ab0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141392ab0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141393650(void** objPtr, void* obj, _141392ab0_Policy* pol, _141392ab0_VM* vm);
_141392ab0_VarType* FUN_1426fcb80(_141392ab0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141392ab0_Variable* v);
void FUN_1426ef120(_141392ab0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392ab0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392ab0_ObjPtr {
    void* ptr;
    _141392ab0_ObjPtr() : ptr(0) {}
    ~_141392ab0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141392ab0(), p, false);
        }
    }
};

static inline void InitType_141392ab0(_141392ab0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392ab0(_141392ab0_Variable* v, const _141392ab0_VarType& t) {
    _141392ab0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x2d and stores it in the output variable.
// src: reasoned name
_141392ab0_Variable* BindScriptObject_141392ab0(_141392ab0_Variable* out, void* obj, _141392ab0_VM* vm) {
    InitType_141392ab0(&out->type);
    out->value = 0;
    if (obj) {
        _141392ab0_VarType vt;
        {
            _141392ab0_TypePtr tp;
            _141392ab0_VarType tmp;
            _141392ab0_VarType def;
            _141392ab0_VarType* p;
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
        _141392ab0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x2d, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141393650(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392ab0_VarType tmp2;
            ResetVar_141392ab0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392ab0

// @f4 0x141392ce0
namespace f4m_141392ce0 {
struct _141392ce0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _141392ce0_TypePtr {
    _141392ce0_TypeInfo* ptr;
    _141392ce0_TypePtr() : ptr(0) {}
    ~_141392ce0_TypePtr() {
        _141392ce0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _141392ce0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _141392ce0_Variable {
    _141392ce0_VarType type;
    uint64_t value;
};

struct _141392ce0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _141392ce0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _141392ce0_TypeInfo** out);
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
    virtual _141392ce0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
_141392ce0_VarType* FUN_1426fcb40(_141392ce0_VarType* out, _141392ce0_TypePtr* ptr, bool arr);
uint8_t* FUN_1426fcc40(_141392ce0_VarType* vt);
const char* FUN_141b41fe0(void* p);
void FUN_141393720(void** objPtr, void* obj, _141392ce0_Policy* pol, _141392ce0_VM* vm);
_141392ce0_VarType* FUN_1426fcb80(_141392ce0_VarType* out, uint8_t* info, bool arr);
void FUN_1426f0960(_141392ce0_Variable* v);
void FUN_1426ef120(_141392ce0_Variable* dst, void** objPtr);
int FUN_1426ed210(void* p);
void FUN_1426ebfa0(void* p);
void FUN_141b0f450(void* mgr, uint32_t* state);
void FUN_141b0f2e0(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr_141392ce0() {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct _141392ce0_ObjPtr {
    void* ptr;
    _141392ce0_ObjPtr() : ptr(0) {}
    ~_141392ce0_ObjPtr() {
        void* p = ptr;
        if (p && FUN_1426ed210(p) == 0) {
            FUN_1426ebfa0(p);
            FUN_141b0f2e0(GetMemMgr_141392ce0(), p, false);
        }
    }
};

static inline void InitType_141392ce0(_141392ce0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar_141392ce0(_141392ce0_Variable* v, const _141392ce0_VarType& t) {
    _141392ce0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    FUN_1426f0960(&old);
}

// Binds a script object of VM type 0x11 and stores it in the output variable.
// src: reasoned name
_141392ce0_Variable* BindScriptObject_141392ce0(_141392ce0_Variable* out, void* obj, _141392ce0_VM* vm) {
    InitType_141392ce0(&out->type);
    out->value = 0;
    if (obj) {
        _141392ce0_VarType vt;
        {
            _141392ce0_TypePtr tp;
            _141392ce0_VarType tmp;
            _141392ce0_VarType def;
            _141392ce0_VarType* p;
            if (vm->ResolveType(0x11, &tp.ptr)) {
                p = FUN_1426fcb40(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = FUN_1426fcc40(&vt);
        _141392ce0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x11, obj);
        const char* clsName = FUN_141b41fe0(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                FUN_141393720(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _141392ce0_VarType tmp2;
            ResetVar_141392ce0(out, *FUN_1426fcb80(&tmp2, info, false));
            FUN_1426ef120(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace f4m_141392ce0
