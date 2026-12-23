// src/f4staging/f4blk_142220000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14222e2b0
namespace f4m_14222e2b0 {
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
extern int32_t DAT_146580268;
extern void (*DAT_146580260)(uint64_t target, void* context, uint32_t flag);

void FUN_14222e2b0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580260(target + DAT_146580268, context, flag);
}
}   // namespace f4m_14222e2b0

// @f4 0x14222e3f0
namespace f4m_14222e3f0 {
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

struct ThunkInfo_14222e3f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222e3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14222e3f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14222e3f0 DAT_14657fb90;

struct UnboxArg_14222e3f0 {
    VM_14222e3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14222e3f0(VM_14222e3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222e3f0
void FUN_14222e3f0(
    const void*,
    VM_14222e3f0& vm,
    const ThunkInfo_14222e3f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14222e3f0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fb90.adj;
        DAT_14657fb90.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14222e3f0

// @f4 0x14222e750
namespace f4m_14222e750 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580278;
extern void (*DAT_146580270)(uint64_t, void*, Object*, void*);

void FUN_14222e750(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580270(DAT_146580278 + object->unknown010, value, object, value);
}
}   // namespace f4m_14222e750

// @f4 0x14222e770
namespace f4m_14222e770 {
struct CheckResult_14222e770 { bool ok; };
struct RefCount_14222e770 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_14222e770 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_14222e770 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_14222e770 { void* a; };
struct BaseB_14222e770 { void* b; };
struct Obj_14222e770 : BaseA_14222e770, BaseB_14222e770 {};

extern "C" CheckResult_14222e770* FUN_142087060(const Value_14222e770* self, CheckResult_14222e770* outRet, int32_t* outVal);
extern "C" void FUN_142081560(Value_14222e770* dst, RefCount_14222e770* obj);
extern "C" void FUN_1420c6790(RefCount_14222e770* obj);

struct SPtr_14222e770 {
    RefCount_14222e770* pObject;
    SPtr_14222e770() : pObject(nullptr) {}
    void Release() {
        RefCount_14222e770* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

typedef void (Obj_14222e770::*Method_14222e770)(SPtr_14222e770&, int32_t);
extern "C" Method_14222e770 DAT_146580b30;

struct CallState_14222e770 {
    VM_14222e770& vm;
    Value_14222e770& result;
    SPtr_14222e770 resVal;
    int32_t a1;
    CallState_14222e770(VM_14222e770& v, Value_14222e770& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x14222e770
void Func_14222e770(
    const void* ti,
    VM_14222e770& vm,
    const Value_14222e770& selfVal,
    Value_14222e770& result,
    uint32_t argc,
    const Value_14222e770* argv)
{
    (void)ti;
    Obj_14222e770* obj = reinterpret_cast<Obj_14222e770*>(selfVal.val0);
    CallState_14222e770 st(vm, result);
    if (argc > 0) {
        CheckResult_14222e770 cr; FUN_142087060(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*DAT_146580b30)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_14222e770* r = &st.result;
        RefCount_14222e770* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        FUN_142081560(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_14222e770

// @f4 0x14222e870
namespace f4m_14222e870 {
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
extern int32_t DAT_14657fe38;
extern void (*DAT_14657fe30)(uint64_t target, void* context, uint32_t flag);

void FUN_14222e870(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657fe30(target + DAT_14657fe38, context, flag);
}
}   // namespace f4m_14222e870

// @f4 0x14222e8d0
namespace f4m_14222e8d0 {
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
extern int32_t DAT_14657ff58;
extern void (*DAT_14657ff50)(uint64_t target, void* context, uint32_t flag);

void FUN_14222e8d0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657ff50(target + DAT_14657ff58, context, flag);
}
}   // namespace f4m_14222e8d0
