// src/f4staging/f4blk_142200000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14220d590
namespace f4m_14220d590 {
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
extern int32_t DAT_14657f078;
extern void (*DAT_14657f070)(uint64_t target, void* context, uint32_t flag);

void FUN_14220d590(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f070(target + DAT_14657f078, context, flag);
}
}   // namespace f4m_14220d590

// @f4 0x14220d660
namespace f4m_14220d660 {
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

struct ThunkInfo_14220d660 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220d660 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220d660 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220d660 DAT_14657f7e0;

struct UnboxArg_14220d660 {
    VM_14220d660* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220d660(VM_14220d660& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220d660
void FUN_14220d660(
    const void*,
    VM_14220d660& vm,
    const ThunkInfo_14220d660& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220d660 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f7e0.adj;
        DAT_14657f7e0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220d660

// @f4 0x14220dd10
namespace f4m_14220dd10 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220dd10)

struct Heap_14220dd10 {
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

struct VM_14220dd10 {
    uint64_t f0[6];
    Heap_14220dd10* MHeap;
};

struct Traits_14220dd10 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220dd10 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220dd10 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220dd10 {
    Traits_14220dd10* p;
    Pickable_14220dd10(Traits_14220dd10* q) : p(q) {}
    Pickable_14220dd10(const Pickable_14220dd10& o) : p(o.p) {}
};

extern "C" void* DAT_142ecf980;
extern "C" void* DAT_142ed3000;
extern "C" void* DAT_142ed2f80;
extern "C" void* DAT_142ed3060;
extern "C" void* DAT_142ed38a8;
extern "C" void FUN_142166e80(Traits_14220dd10* t, VM_14220dd10* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220dd10* t, VM_14220dd10* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220dd10* t, InstTraits_14220dd10* it);
extern "C" void FUN_14205f840(Ctor_14220dd10* c, Traits_14220dd10* t);

Pickable_14220dd10 FUN_14220dd10(VM_14220dd10& vm) {
    Heap_14220dd10* heap = vm.MHeap;
    Traits_14220dd10* mem = static_cast<Traits_14220dd10*>(heap->Alloc(0xd0, 0));
    Pickable_14220dd10 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecf980), mem->vftable = &DAT_142ed3000, mem) : nullptr);
    InstTraits_14220dd10* mem2 = static_cast<InstTraits_14220dd10*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecf980), mem2->vftable = &DAT_142ed2f80, mem2) : nullptr);
    Ctor_14220dd10* mem3 = static_cast<Ctor_14220dd10*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed3060;
        mem3->name = &DAT_142ed38a8;
    }
    return result;
}
}   // namespace f4m_14220dd10

// @f4 0x14220de00
namespace f4m_14220de00 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f248;
extern void (*DAT_14657f240)(uint64_t, void*, Object*, void*);

void FUN_14220de00(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f240(DAT_14657f248 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220de00
