// src/f4staging/f4blk_142230000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x142235170
namespace f4m_142235170 {
struct CheckResult_142235170 { bool ok; };
struct Value_142235170 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_142235170 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_142235170 { void* a; };
struct BaseB_142235170 { void* b; };
struct Obj_142235170 : BaseA_142235170, BaseB_142235170 {};

typedef void (Obj_142235170::*Method_142235170)(const Value_142235170&, int32_t, int32_t);
extern "C" Method_142235170 DAT_146580040;
extern "C" CheckResult_142235170* FUN_142087060(const Value_142235170* self, CheckResult_142235170* outRet, int32_t* outVal);

struct CallState_142235170 {
    VM_142235170& vm;
    Value_142235170& result;
    int32_t a1;
    uint32_t pad14;
    int32_t a2;
    CallState_142235170(VM_142235170& v, Value_142235170& r) : vm(v), result(r), a1(0) {}
};

// Dispatches a 2-argument Scaleform AS3 method with a const Value result reference.
// src: PC_PDB_2019 0x142235170
void Func_142235170(
    const void* ti,
    VM_142235170& vm,
    const Value_142235170& selfVal,
    Value_142235170& result,
    uint32_t argc,
    const Value_142235170* argv)
{
    (void)ti;
    Obj_142235170* obj = reinterpret_cast<Obj_142235170*>(selfVal.val0);
    CallState_142235170 st(vm, result);
    if (argc > 0) {
        CheckResult_142235170 cr;
        FUN_142087060(&argv[0], &cr, &st.a1);
    }
    st.a2 = 0x7fffffff;
    if (!vm.exception) {
        if (argc > 1) {
            CheckResult_142235170 cr;
            FUN_142087060(&argv[1], &cr, &st.a2);
        }
        if (!vm.exception) {
            (obj->*DAT_146580040)(st.result, st.a1, st.a2);
        }
    }
}
}   // namespace f4m_142235170

// @f4 0x1422354e0
namespace f4m_1422354e0 {
extern void (*DAT_1465800a0)(void* self, void* result, void* bitmap, void* matrix, bool a, bool b);
extern int DAT_1465800a8;

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances {
namespace fl_display { class Graphics; class BitmapData; }
namespace fl_geom { class Matrix; }
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    bool Convert2Boolean() const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class A, class B> struct DefArgs2
{
    A _0;
    B _1;
};

template <class A, class B, class C> struct DefArgs3 : public DefArgs2<A, B>
{
    C _2;
};

template <class A, class B, class C, class D> struct DefArgs4 : public DefArgs3<A, B, C>
{
    D _3;
};

template <class T0, class T1, class T2>
class UnboxArgV2
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<T1, T2>& da);
    VM* vm;
    Value* result;
    T1 a0;
    T2 a1;
    void* tail[2];
};

template <class Obj, int N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422354e0
template <>
void ThunkFunc4<Instances::fl_display::Graphics, 0, const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    DefArgs4<Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*, bool, bool> def_ags;
    def_ags._0 = 0;
    def_ags._1 = 0;
    const bool d2 = true;
    const bool d3 = false;
    def_ags._2 = d2;
    def_ags._3 = d3;
    UnboxArgV2<const Value, Instances::fl_display::BitmapData*, Instances::fl_geom::Matrix*> args(vm, result, argc, argv, def_ags);
    bool a2 = d2;
    if (!vm.HandleException && argc > 2)
        a2 = argv[2].Convert2Boolean();
    bool a3 = d3;
    if (!vm.HandleException && argc > 3)
        a3 = argv[3].Convert2Boolean();
    if (!vm.HandleException)
        DAT_1465800a0((char*)self + DAT_1465800a8, args.result, args.a0, args.a1, a2, a3);
}
}   // namespace f4m_1422354e0

// @f4 0x142235dd0
namespace f4m_142235dd0 {
extern void (*DAT_1465800b0)(void* self, void* result, unsigned long a0, double a1);
extern int DAT_1465800b8;
extern double DAT_142c5ac18;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() throw() {}
    bool ok;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    CheckResult Convert2Number(double& v) const;
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    void* object2;
};

namespace Instances { namespace fl_display { class Graphics; } }

template <class Obj, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV2_142235dd0
{
    VM* vm;
    Value* result;
    unsigned long a0;
    double a1;
};

// src: PC_PDB_2019 0x142235dd0
template <>
void ThunkFunc2<Instances::fl_display::Graphics, 1, const Value, unsigned long, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.object;
    UnboxArgV2_142235dd0 a;
    a.vm = &vm;
    a.result = &result;
    a.a0 = 0;
    if (argc > 0)
        argv[0].Convert2UInt32(a.a0);
    a.a1 = DAT_142c5ac18;
    if (!vm.HandleException && argc > 1)
        argv[1].Convert2Number(a.a1);
    if (!vm.HandleException)
        DAT_1465800b0((char*)self + DAT_1465800b8, a.result, a.a0, a.a1);
}
}   // namespace f4m_142235dd0

// @f4 0x142235ef0
namespace f4m_142235ef0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x142235ef0)

struct Heap_142235ef0 {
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

struct VM_142235ef0 {
    uint64_t f0[6];
    Heap_142235ef0* MHeap;
};

struct Traits_142235ef0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142235ef0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142235ef0 {
    uint8_t data[80];
};

struct Pickable_142235ef0 {
    Traits_142235ef0* p;
    Pickable_142235ef0(Traits_142235ef0* q) : p(q) {}
    Pickable_142235ef0(const Pickable_142235ef0& o) : p(o.p) {}
};

extern "C" void* DAT_142ed8080;
extern "C" void* DAT_142edf390;
extern "C" void FUN_142166e80(Traits_142235ef0* t, VM_142235ef0* vm, void* ci);
extern "C" InstTraits_142235ef0* FUN_142166ee0(InstTraits_142235ef0* t, VM_142235ef0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_142235ef0* t, InstTraits_142235ef0* it);
extern "C" void FUN_14205f840(Ctor_142235ef0* c, Traits_142235ef0* t);

Pickable_142235ef0 FUN_142235ef0(VM_142235ef0& vm) {
    Heap_142235ef0* heap = vm.MHeap;
    Traits_142235ef0* mem = static_cast<Traits_142235ef0*>(heap->Alloc(0xd0, 0));
    Pickable_142235ef0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ed8080), mem->vftable = &DAT_142edf390, mem) : nullptr);
    InstTraits_142235ef0* mem2 = static_cast<InstTraits_142235ef0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166ee0(mem2, &vm, &DAT_142ed8080) : nullptr);
    Ctor_142235ef0* mem3 = static_cast<Ctor_142235ef0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_142235ef0
