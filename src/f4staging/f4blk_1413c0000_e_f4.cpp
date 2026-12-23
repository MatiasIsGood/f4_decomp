// src/f4staging/f4blk_1413c0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1413ce910
namespace f4m_1413ce910 {
struct _1413ce910_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413ce910_TypePtr {
    _1413ce910_TypeInfo* ptr;
    _1413ce910_TypePtr() : ptr(0) {}
    ~_1413ce910_TypePtr() {
        _1413ce910_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413ce910_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413ce910_TypeInfo** out);
};

struct _1413ce910_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413ce910_VarType* FUN_1426fcb40(_1413ce910_VarType* out, _1413ce910_TypePtr* ptr, bool arr);

// Resolves script object type 0x63 with fallback to raw type 1.
// src: reasoned name
_1413ce910_VarType* ResolveScriptVarType_1413ce910(_1413ce910_VarType* out, _1413ce910_VM* vm) {
    _1413ce910_TypePtr tp;
    _1413ce910_VarType tmp;
    _1413ce910_VarType def;
    _1413ce910_VarType* p;
    if (vm->ResolveType(0x63, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413ce910

// @f4 0x1413ce990
namespace f4m_1413ce990 {
struct _1413ce990_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413ce990_TypePtr {
    _1413ce990_TypeInfo* ptr;
    _1413ce990_TypePtr() : ptr(0) {}
    ~_1413ce990_TypePtr() {
        _1413ce990_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413ce990_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413ce990_TypeInfo** out);
};

struct _1413ce990_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413ce990_VarType* FUN_1426fcb40(_1413ce990_VarType* out, _1413ce990_TypePtr* ptr, bool arr);

// Resolves script object type 0x5e with fallback to raw type 1.
// src: reasoned name
_1413ce990_VarType* ResolveScriptVarType_1413ce990(_1413ce990_VarType* out, _1413ce990_VM* vm) {
    _1413ce990_TypePtr tp;
    _1413ce990_VarType tmp;
    _1413ce990_VarType def;
    _1413ce990_VarType* p;
    if (vm->ResolveType(0x5e, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413ce990

// @f4 0x1413cea10
namespace f4m_1413cea10 {
struct _1413cea10_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413cea10_TypePtr {
    _1413cea10_TypeInfo* ptr;
    _1413cea10_TypePtr() : ptr(0) {}
    ~_1413cea10_TypePtr() {
        _1413cea10_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413cea10_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413cea10_TypeInfo** out);
};

struct _1413cea10_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413cea10_VarType* FUN_1426fcb40(_1413cea10_VarType* out, _1413cea10_TypePtr* ptr, bool arr);

// Resolves script object type 0x84 with fallback to raw type 1.
// src: reasoned name
_1413cea10_VarType* ResolveScriptVarType_1413cea10(_1413cea10_VarType* out, _1413cea10_VM* vm) {
    _1413cea10_TypePtr tp;
    _1413cea10_VarType tmp;
    _1413cea10_VarType def;
    _1413cea10_VarType* p;
    if (vm->ResolveType(0x84, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413cea10

// @f4 0x1413cea90
namespace f4m_1413cea90 {
struct _1413cea90_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _1413cea90_TypePtr {
    _1413cea90_TypeInfo* ptr;
    _1413cea90_TypePtr() : ptr(0) {}
    ~_1413cea90_TypePtr() {
        _1413cea90_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _1413cea90_VM {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _1413cea90_TypeInfo** out);
};

struct _1413cea90_VarType {
    uint32_t raw;
    uint32_t pad;
};

extern "C" _1413cea90_VarType* FUN_1426fcb40(_1413cea90_VarType* out, _1413cea90_TypePtr* ptr, bool arr);

// Resolves script object type 0x62 with fallback to raw type 1.
// src: reasoned name
_1413cea90_VarType* ResolveScriptVarType_1413cea90(_1413cea90_VarType* out, _1413cea90_VM* vm) {
    _1413cea90_TypePtr tp;
    _1413cea90_VarType tmp;
    _1413cea90_VarType def;
    _1413cea90_VarType* p;
    if (vm->ResolveType(0x62, &tp.ptr)) {
        p = FUN_1426fcb40(&tmp, &tp, false);
    } else {
        *(uint64_t*)&def = 0;
        def.raw = 1;
        p = &def;
    }
    *out = *p;
    return out;
}
}   // namespace f4m_1413cea90
