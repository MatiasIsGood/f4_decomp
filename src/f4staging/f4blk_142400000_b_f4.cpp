// src/f4staging/f4blk_142400000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14240b410
namespace f4m_14240b410 {
extern double FUN_1421ae900();
struct RefObj_14240b410;
extern void FUN_1420c6790(RefObj_14240b410* obj);
struct CheckResult_14240b410 { bool result; };
struct Value_14240b410;
extern CheckResult_14240b410* FUN_1420872e0(const Value_14240b410* val, CheckResult_14240b410* cr, double& out);
extern bool FUN_142086f10(const Value_14240b410* val);
extern void FUN_142081560(Value_14240b410* val, RefObj_14240b410* obj);

struct RefObj_14240b410 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14240b410 {
    RefObj_14240b410* pObject;

    __forceinline SPtr_14240b410(RefObj_14240b410* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14240b410(const SPtr_14240b410& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14240b410() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14240b410* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_14240b410 {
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
    
};

struct Value_14240b410 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14240b410 value;
    __forceinline void AssignUnsafe(const SPtr_14240b410& v) {
        SPtr_14240b410 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_14240b410 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_14240b410 { uint64_t a; };
struct BaseB_14240b410 { uint64_t b; };
struct Target_14240b410 : BaseA_14240b410, BaseB_14240b410 {};

typedef void (Target_14240b410::*MethodPtr_14240b410)(SPtr_14240b410&, double, double, bool);
extern MethodPtr_14240b410 DAT_146593810;

struct UnboxBase_14240b410 {
    VM_14240b410* vm;
    Value_14240b410* result;
    SPtr_14240b410 r;

    __forceinline UnboxBase_14240b410(VM_14240b410& v, Value_14240b410& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_14240b410() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_14240b410 : UnboxBase_14240b410 {
    double a1;

    __forceinline UnboxArgV1_14240b410(VM_14240b410& v, Value_14240b410& res, uint32_t argc, const Value_14240b410* argv, double d1)
        : UnboxBase_14240b410(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_14240b410 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_14240b410 : UnboxArgV1_14240b410 {
    double a2;

    __forceinline UnboxArgV2_14240b410(VM_14240b410& v, Value_14240b410& res, uint32_t argc, const Value_14240b410* argv, double d1, double d2)
        : UnboxArgV1_14240b410(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_14240b410 cr; FUN_1420872e0(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_14240b410 : UnboxArgV2_14240b410 {
    bool a3;

    __forceinline UnboxArgV3_14240b410(VM_14240b410& v, Value_14240b410& res, uint32_t argc, const Value_14240b410* argv, double d1, double d2, bool d3)
        : UnboxArgV2_14240b410(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};

struct ThunkInfo_14240b410 {};

struct ThunkFunc3_14240b410 {
    static void Func(const ThunkInfo_14240b410& ti, VM_14240b410& vm, const Value_14240b410& _this, Value_14240b410& result, uint32_t argc, const Value_14240b410* argv);
};

// src: PC_PDB_2019 0x14240b410
void ThunkFunc3_14240b410::Func(const ThunkInfo_14240b410& ti, VM_14240b410& vm, const Value_14240b410& _this, Value_14240b410& result, uint32_t argc, const Value_14240b410* argv) {
    Target_14240b410* obj = (Target_14240b410*)_this.value.vptr.p1;
    UnboxArgV3_14240b410 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), false);
    if (!vm.handleException) {
        (obj->*DAT_146593810)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_14240b410
