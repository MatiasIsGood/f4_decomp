// src/f4staging/f4blk_142230000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x142237040
namespace f4m_142237040 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237040 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237040 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237040 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142237040 DAT_14657fce0;

struct UnboxArg_142237040 {
    VM_142237040* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142237040(VM_142237040& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237040
void FUN_142237040(
    const void*,
    VM_142237040& vm,
    const ThunkInfo_142237040& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142237040 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fce0.adj;
        DAT_14657fce0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142237040

// @f4 0x1422370d0
namespace f4m_1422370d0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x1422370d0)

struct Heap_1422370d0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422370d0 {
    uint64_t f0[6];
    Heap_1422370d0* MHeap;
};

struct Traits_1422370d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422370d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422370d0 {
    uint8_t data[80];
};

struct Pickable_1422370d0 {
    Traits_1422370d0* p;
    Pickable_1422370d0(Traits_1422370d0* q) : p(q) {}
    Pickable_1422370d0(const Pickable_1422370d0& o) : p(o.p) {}
};

extern "C" void* DAT_142ed88f0;
extern "C" void* DAT_142edf3f0;
extern "C" void FUN_142166e80(Traits_1422370d0* t, VM_1422370d0* vm, void* ci);
extern "C" InstTraits_1422370d0* FUN_142166ee0(InstTraits_1422370d0* t, VM_1422370d0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422370d0* t, InstTraits_1422370d0* it);
extern "C" void FUN_14205f840(Ctor_1422370d0* c, Traits_1422370d0* t);

Pickable_1422370d0 FUN_1422370d0(VM_1422370d0& vm) {
    Heap_1422370d0* heap = vm.MHeap;
    Traits_1422370d0* mem = static_cast<Traits_1422370d0*>(heap->Alloc(0xd0, 0));
    Pickable_1422370d0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ed88f0), mem->vftable = &DAT_142edf3f0, mem) : nullptr);
    InstTraits_1422370d0* mem2 = static_cast<InstTraits_1422370d0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166ee0(mem2, &vm, &DAT_142ed88f0) : nullptr);
    Ctor_1422370d0* mem3 = static_cast<Ctor_1422370d0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_1422370d0

// @f4 0x142237480
namespace f4m_142237480 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_1465809f8;
extern void (*DAT_1465809f0)(uint64_t target, void* context, uint32_t flag);

void FUN_142237480(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465809f0(target + DAT_1465809f8, context, flag);
}
}   // namespace f4m_142237480

// @f4 0x142237590
namespace f4m_142237590 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237590 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237590 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237590 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142237590 DAT_1465800e0;

struct UnboxArgV0_142237590 {
    VM_142237590* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_142237590 : public UnboxArgV0_142237590 {
    double v1;
    UnboxArgV1_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_142237590(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_142237590 : public UnboxArgV1_142237590 {
    double v2;
    UnboxArgV2_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_142237590(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_142237590 : public UnboxArgV2_142237590 {
    double v3;
    UnboxArgV3_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_142237590(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_142237590 : public UnboxArgV3_142237590 {
    double v4;
    UnboxArgV4_142237590(VM_142237590& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_142237590(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x142237590
void FUN_142237590(
    const void*,
    VM_142237590& vm,
    const ThunkInfo_142237590& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_142237590 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465800e0.adj;
        DAT_1465800e0.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_142237590

// @f4 0x142237850
namespace f4m_142237850 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    uint8_t unk00[0x20];
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237850 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237850 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142237850 DAT_1465801d0;

struct UnboxArgV0_142237850 {
    VM_142237850* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_142237850 : public UnboxArgV0_142237850 {
    double v1;
    UnboxArgV1_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_142237850(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_142237850 : public UnboxArgV1_142237850 {
    double v2;
    UnboxArgV2_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_142237850(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_142237850 : public UnboxArgV2_142237850 {
    double v3;
    UnboxArgV3_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_142237850(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_142237850 : public UnboxArgV3_142237850 {
    double v4;
    UnboxArgV4_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_142237850(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5_142237850 : public UnboxArgV4_142237850 {
    double v5;
    UnboxArgV5_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4_142237850(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6_142237850 : public UnboxArgV5_142237850 {
    double v6;
    UnboxArgV6_142237850(VM_142237850& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5_142237850(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x142237850
void FUN_142237850(
    const void*,
    VM_142237850& vm,
    const ThunkInfo_142237850& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6_142237850 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465801d0.adj;
        DAT_1465801d0.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace f4m_142237850

// @f4 0x142237c50
namespace f4m_142237c50 {
struct AS3Value_142237c50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_142237c50 {
    bool ok;
};

extern "C" {
double FUN_1421ae900();
CheckResult_142237c50* FUN_1420872e0(const AS3Value_142237c50* self, CheckResult_142237c50* out, double& v);
}

struct ThunkInfo_142237c50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_142237c50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_142237c50 {
    void (*fn)(void*, AS3Value_142237c50&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_142237c50 DAT_1465800f0;

struct UnboxArgV0_142237c50 {
    VM_142237c50* vm;
    AS3Value_142237c50* result;

    UnboxArgV0_142237c50(VM_142237c50& v, AS3Value_142237c50& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_142237c50 : public UnboxArgV0_142237c50 {
    double v1;

    UnboxArgV1_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def)
        : UnboxArgV0_142237c50(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_142237c50 cr;
            FUN_1420872e0(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_142237c50 : public UnboxArgV1_142237c50 {
    double v2;

    UnboxArgV2_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def1, double def2)
        : UnboxArgV1_142237c50(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_142237c50 cr;
            FUN_1420872e0(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_142237c50 : public UnboxArgV2_142237c50 {
    double v3;

    UnboxArgV3_142237c50(VM_142237c50& vm, AS3Value_142237c50& r, uint32_t argc, const AS3Value_142237c50* argv, double def1, double def2, double def3)
        : UnboxArgV2_142237c50(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_142237c50 cr;
            FUN_1420872e0(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x142237c50
void FUN_142237c50(
    const void*,
    VM_142237c50& vm,
    const ThunkInfo_142237c50& ti,
    AS3Value_142237c50& result,
    uint32_t argc,
    const AS3Value_142237c50* argv
) {
    void* obj = ti.obj;
    double d3 = FUN_1421ae900();
    double d2 = FUN_1421ae900();
    double d1 = FUN_1421ae900();
    UnboxArgV3_142237c50 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465800f0.adj;
        DAT_1465800f0.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_142237c50

// @f4 0x142237e60
namespace f4m_142237e60 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_146580548;
extern void (*DAT_146580540)(uint64_t target, void* context, uint32_t flag);

void FUN_142237e60(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580540(target + DAT_146580548, context, flag);
}
}   // namespace f4m_142237e60

// @f4 0x142237f70
namespace f4m_142237f70 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142237f70 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142237f70 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142237f70 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142237f70 DAT_14657fd00;

struct UnboxArg_142237f70 {
    VM_142237f70* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142237f70(VM_142237f70& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142237f70
void FUN_142237f70(
    const void*,
    VM_142237f70& vm,
    const ThunkInfo_142237f70& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142237f70 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fd00.adj;
        DAT_14657fd00.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142237f70
