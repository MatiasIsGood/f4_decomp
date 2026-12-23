// src/f4staging/f4blk_1423b0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423b96b0
namespace f4m_1423b96b0 {
struct CheckResult_1423b96b0 { bool result; };
struct Value_1423b96b0;
struct VM_1423b96b0;
extern CheckResult_1423b96b0* FUN_1420872e0(const Value_1423b96b0* val, CheckResult_1423b96b0* cr, double& out);
extern CheckResult_1423b96b0* FUN_142087060(const Value_1423b96b0* val, CheckResult_1423b96b0* cr, int32_t& out);
extern void FUN_1420852c0(VM_1423b96b0* vm, const void* ti, Value_1423b96b0* dst, const Value_1423b96b0* src);
extern uint8_t DAT_142f068c0[];
extern void FUN_1420c6b30(Value_1423b96b0* val);
extern void FUN_1420c6890(Value_1423b96b0* val);

struct VU_1423b96b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    __forceinline VU_1423b96b0() {}
};

struct Value_1423b96b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423b96b0 value;
    __forceinline Value_1423b96b0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423b96b0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct VM_1423b96b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423b96b0 { uint64_t a; };
struct BaseB_1423b96b0 { uint64_t b; };
struct Target_1423b96b0 : BaseA_1423b96b0, BaseB_1423b96b0 {};

typedef void (Target_1423b96b0::*MethodPtr_1423b96b0)(Value_1423b96b0&, double, int32_t, void*);
extern MethodPtr_1423b96b0 DAT_146592560;

struct UnboxBase_1423b96b0 {
    VM_1423b96b0* vm;
    Value_1423b96b0* result;
    __forceinline UnboxBase_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423b96b0 : UnboxBase_1423b96b0 {
    double a1;

    __forceinline UnboxArgV1_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1)
        : UnboxBase_1423b96b0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423b96b0 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423b96b0 : UnboxArgV1_1423b96b0 {
    int32_t a2;

    __forceinline UnboxArgV2_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1, int32_t d2)
        : UnboxArgV1_1423b96b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423b96b0 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423b96b0 : UnboxArgV2_1423b96b0 {
    void* a3;

    __forceinline UnboxArgV3_1423b96b0(VM_1423b96b0& v, Value_1423b96b0& res, uint32_t argc, const Value_1423b96b0* argv, double d1, int32_t d2, void* d3)
        : UnboxArgV2_1423b96b0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value_1423b96b0 tmp;
            FUN_1420852c0(&v, DAT_142f068c0, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo_1423b96b0 {};

struct ThunkFunc3_1423b96b0 {
    static void Func(const ThunkInfo_1423b96b0& ti, VM_1423b96b0& vm, const Value_1423b96b0& _this, Value_1423b96b0& result, uint32_t argc, const Value_1423b96b0* argv);
};

// src: PC_PDB_2019 0x1423b96b0
void ThunkFunc3_1423b96b0::Func(const ThunkInfo_1423b96b0& ti, VM_1423b96b0& vm, const Value_1423b96b0& _this, Value_1423b96b0& result, uint32_t argc, const Value_1423b96b0* argv) {
    Target_1423b96b0* obj = (Target_1423b96b0*)_this.value.vptr.p1;
    UnboxArgV3_1423b96b0 args(vm, result, argc, argv, 0.0, 0, 0);
    if (!vm.handleException) {
        (obj->*DAT_146592560)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423b96b0

// @f4 0x1423b9d80
namespace f4m_1423b9d80 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f068c0;
extern void (*DAT_1465925b0)(int64_t key, void* argument, void* value);
extern int DAT_1465925b8;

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
void FUN_1423b9d80(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f068c0, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465925b0(DAT_1465925b8 + base, argument, value);
    }
}
}   // namespace f4m_1423b9d80
