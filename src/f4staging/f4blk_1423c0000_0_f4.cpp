// src/f4staging/f4blk_1423c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c0070
namespace f4m_1423c0070 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f0a010;
extern void (*DAT_146592e00)(int64_t key, void* argument, void* value);
extern int DAT_146592e08;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0070(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f0a010, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592e00(DAT_146592e08 + base, argument, value);
    }
}
}   // namespace f4m_1423c0070

// @f4 0x1423c0260
namespace f4m_1423c0260 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f0a010;
extern void (*DAT_146592a10)(int64_t key, void* argument, void* value);
extern int DAT_146592a18;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0260(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f0a010, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592a10(DAT_146592a18 + base, argument, value);
    }
}
}   // namespace f4m_1423c0260

// @f4 0x1423c0430
namespace f4m_1423c0430 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f09120;
extern void (*DAT_146592d70)(int64_t key, void* argument, void* value);
extern int DAT_146592d78;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0430(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f09120, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592d70(DAT_146592d78 + base, argument, value);
    }
}
}   // namespace f4m_1423c0430

// @f4 0x1423c0700
namespace f4m_1423c0700 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f0a700;
extern void (*DAT_146592e20)(int64_t key, void* argument, void* value);
extern int DAT_146592e28;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0700(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f0a700, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592e20(DAT_146592e28 + base, argument, value);
    }
}
}   // namespace f4m_1423c0700

// @f4 0x1423c0a10
namespace f4m_1423c0a10 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f08db8;
extern void (*DAT_146592890)(int64_t key, void* argument, void* value);
extern int DAT_146592898;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0a10(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f08db8, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592890(DAT_146592898 + base, argument, value);
    }
}
}   // namespace f4m_1423c0a10

// @f4 0x1423c0e20
namespace f4m_1423c0e20 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f08d58;
extern void (*DAT_146592e40)(int64_t key, void* argument, void* value);
extern int DAT_146592e48;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423c0e20(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f08d58, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592e40(DAT_146592e48 + base, argument, value);
    }
}
}   // namespace f4m_1423c0e20

// @f4 0x1423c0ed0
namespace f4m_1423c0ed0 {
struct Var_1423c0ed0;
struct Arr_1423c0ed0;

extern "C" {
void FUN_1420c6b30(Var_1423c0ed0* v);
void FUN_1420c6890(Var_1423c0ed0* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c0ed0* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c0ed0* arr);
void FUN_1420c6790(Arr_1423c0ed0* arr);
extern uint8_t DAT_142f09060;
extern int32_t DAT_146592da8;
extern void (*DAT_146592da0)(void* self, Arr_1423c0ed0** out, void* arg);
}

struct VarType_1423c0ed0 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c0ed0() : raw(0), complex(0) {}
};

struct Var_1423c0ed0 {
    VarType_1423c0ed0 type;
    void* val10;
    uint64_t val18;
    Var_1423c0ed0() {}
    ~Var_1423c0ed0() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct Arr_1423c0ed0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c0ed0 {
    Arr_1423c0ed0* ptr;
    ArrPtr_1423c0ed0() : ptr(0) {}
    ~ArrPtr_1423c0ed0() {
        Arr_1423c0ed0* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c0ed0(const ArrPtr_1423c0ed0& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c0ed0 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c0ed0 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c0ed0 {
    void Set_1423c0ed0(const ArrPtr_1423c0ed0& a) {
        ArrPtr_1423c0ed0 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c0ed0 {
    VM_1423c0ed0* vm;
    Stack_1423c0ed0* stack;
    ArrPtr_1423c0ed0 res;
    void* val;
    ~Ctx_1423c0ed0() {
        if (!vm->flag) {
            stack->Set_1423c0ed0(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c0ed0(void* self, VM_1423c0ed0* vm, Handler_1423c0ed0* handler, Stack_1423c0ed0* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c0ed0 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c0ed0 v;
        FUN_1420852c0(vm, &DAT_142f09060, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592da0(obj + DAT_146592da8, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c0ed0
