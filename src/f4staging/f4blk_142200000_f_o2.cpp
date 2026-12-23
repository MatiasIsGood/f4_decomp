// src/f4staging/f4blk_142200000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x14220f040
namespace f4m_14220f040 {
// src: PC_PDB_2019 0x14220f040 (declaration types; members are read and written at byte offsets)

extern uint8_t DAT_142eaf1f8[];
extern uint8_t DAT_142eaf200[];
extern uint8_t DAT_142ecc370[];
extern uint8_t DAT_142ed2830[];
extern uint8_t DAT_142ed28b0[];
extern uint8_t DAT_142ed2910[];
void FUN_14205f840(uint8_t*, uint8_t*);
void FUN_1420cfe40(uint64_t, uint64_t);
void FUN_142166e80(uint64_t, uint8_t*, uint8_t*);
void FUN_142166ee0(uint64_t, uint8_t*, uint8_t*);

uint8_t* FUN_14220f040(uint8_t* a0, uint8_t* a1)
{
    uint64_t v0;
    uint8_t* v1;
    uint64_t v2;
    uint8_t* v3;
    uint64_t v4;
    uint8_t* v5;
    uint64_t t0;
    uint64_t t1;
    uint64_t r2;
    uint8_t* t3;
    uint64_t t4;
    uint64_t r5;
    uint8_t* t6;
    uint64_t t7;
    uint64_t r8;
    uint8_t* t9;
    t0 = *(uint64_t*)(a1 + 0x30);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r2 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50))(t0, 0xd0, 0);
    t3 = *(uint8_t**)((uint8_t*)(uint8_t*)t1 + 0x50);
    if ((r2 != (uint64_t)0)) {
        FUN_142166e80(r2, a1, DAT_142ecc370);
        *(uint64_t*)((uint8_t*)(uint8_t*)r2) = (uint64_t)DAT_142ed28b0;
        v0 = r2;
        v1 = DAT_142ed28b0;
    } else {
        v0 = 0;
        v1 = 0;
    }
    t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    *(uint64_t*)(a0) = v0;
    r5 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50))(t0, 0xf0, 0);
    t6 = *(uint8_t**)((uint8_t*)(uint8_t*)t4 + 0x50);
    if ((r5 != (uint64_t)0)) {
        FUN_142166ee0(r5, a1, DAT_142ecc370);
        *(uint64_t*)((uint8_t*)(uint8_t*)r5) = (uint64_t)DAT_142ed2830;
        v2 = r5;
        v3 = DAT_142ed2830;
    } else {
        v2 = 0;
        v3 = 0;
    }
    FUN_1420cfe40(*(uint64_t*)(a0), v2);
    t7 = *(uint64_t*)((uint8_t*)(uint8_t*)t0);
    r8 = ((uint64_t (*)(uint64_t, uint32_t, uint32_t))*(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50))(t0, (0 + 0x60), 0);
    t9 = *(uint8_t**)((uint8_t*)(uint8_t*)t7 + 0x50);
    if ((r8 != (uint64_t)0)) {
        FUN_14205f840((uint8_t*)r8, (uint8_t*)*(uint64_t*)(a0));
        *(uint64_t*)((uint8_t*)(uint8_t*)r8) = (uint64_t)DAT_142ed2910;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x50) = (uint64_t)DAT_142eaf1f8;
        *(uint64_t*)((uint8_t*)(uint8_t*)r8 + 0x58) = (uint64_t)DAT_142eaf200;
        v4 = r8;
        v5 = DAT_142eaf200;
    } else {
        v4 = (uint64_t)0;
        v5 = 0;
    }
    return a0;
}
}   // namespace f4m_14220f040

// @f4 0x14220f140
namespace f4m_14220f140 {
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

struct ThunkInfo_14220f140 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220f140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220f140 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220f140 DAT_14657f520;

struct UnboxArg_14220f140 {
    VM_14220f140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220f140(VM_14220f140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f140
void FUN_14220f140(
    const void*,
    VM_14220f140& vm,
    const ThunkInfo_14220f140& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220f140 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f520.adj;
        DAT_14657f520.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220f140

// @f4 0x14220f3b0
namespace f4m_14220f3b0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220f3b0)

struct Heap_14220f3b0 {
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

struct VM_14220f3b0 {
    uint64_t f0[6];
    Heap_14220f3b0* MHeap;
};

struct Traits_14220f3b0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220f3b0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220f3b0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220f3b0 {
    Traits_14220f3b0* p;
    Pickable_14220f3b0(Traits_14220f3b0* q) : p(q) {}
    Pickable_14220f3b0(const Pickable_14220f3b0& o) : p(o.p) {}
};

extern "C" void* DAT_142ecd5a0;
extern "C" void* DAT_142ed3ad0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed3b30;
extern "C" void* DAT_142ed0318;
extern "C" void FUN_142166e80(Traits_14220f3b0* t, VM_14220f3b0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220f3b0* t, VM_14220f3b0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220f3b0* t, InstTraits_14220f3b0* it);
extern "C" void FUN_14205f840(Ctor_14220f3b0* c, Traits_14220f3b0* t);

Pickable_14220f3b0 FUN_14220f3b0(VM_14220f3b0& vm) {
    Heap_14220f3b0* heap = vm.MHeap;
    Traits_14220f3b0* mem = static_cast<Traits_14220f3b0*>(heap->Alloc(0xd0, 0));
    Pickable_14220f3b0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecd5a0), mem->vftable = &DAT_142ed3ad0, mem) : nullptr);
    InstTraits_14220f3b0* mem2 = static_cast<InstTraits_14220f3b0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecd5a0), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_14220f3b0* mem3 = static_cast<Ctor_14220f3b0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed3b30;
        mem3->name = &DAT_142ed0318;
    }
    return result;
}
}   // namespace f4m_14220f3b0

// @f4 0x14220f4a0
namespace f4m_14220f4a0 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ecc748;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed4d30[];
extern const void* const DAT_142ed4cb0[];
extern const void* const DAT_142ed4d90[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class StageOrientationEvent : public Traits
{
public:
    StageOrientationEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed4cb0;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_events
{
class StageOrientationEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageOrientationEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed4d30;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class StageOrientationEventClass : public Class
{
public:
    __declspec(nothrow) explicit StageOrientationEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed4d90;
        changeEvent = "orientationChange";
        changingEvent = "orientationChanging";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220f4a0
Pickable<Traits> StageOrientationEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageOrientationEvent), 0)) StageOrientationEvent(vm, DAT_142ecc748));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::StageOrientationEvent), 0)) InstanceTraits::fl_events::StageOrientationEvent(vm, DAT_142ecc748));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(StageOrientationEventClass), 0)) StageOrientationEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220f4a0

// @f4 0x14220f750
namespace f4m_14220f750 {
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

struct ThunkInfo_14220f750 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220f750 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220f750 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220f750 DAT_14657f540;

struct UnboxArg_14220f750 {
    VM_14220f750* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220f750(VM_14220f750& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f750
void FUN_14220f750(
    const void*,
    VM_14220f750& vm,
    const ThunkInfo_14220f750& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220f750 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f540.adj;
        DAT_14657f540.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220f750

// @f4 0x14220f9e0
namespace f4m_14220f9e0 {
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

struct ThunkInfo_14220f9e0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220f9e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220f9e0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220f9e0 DAT_14657f560;

struct UnboxArg_14220f9e0 {
    VM_14220f9e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220f9e0(VM_14220f9e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220f9e0
void FUN_14220f9e0(
    const void*,
    VM_14220f9e0& vm,
    const ThunkInfo_14220f9e0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220f9e0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f560.adj;
        DAT_14657f560.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220f9e0

// @f4 0x14220fb50
namespace f4m_14220fb50 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142ecd7e0;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed1750[];
extern const void* const DAT_142ed0840[];
extern const void* const DAT_142ed17b0[];

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class ContextMenuEvent : public Traits
{
public:
    ContextMenuEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed0840;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_events
{
class ContextMenuEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ContextMenuEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1750;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class ContextMenuEventClass : public Class
{
public:
    __declspec(nothrow) explicit ContextMenuEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed17b0;
        changeEvent = "menuItemSelect";
        changingEvent = "menuSelect";
    }

private:
    const char* changeEvent;
    const char* changingEvent;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x14220fb50
Pickable<Traits> ContextMenuEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ContextMenuEvent), 0)) ContextMenuEvent(vm, DAT_142ecd7e0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::ContextMenuEvent), 0)) InstanceTraits::fl_events::ContextMenuEvent(vm, DAT_142ecd7e0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ContextMenuEventClass), 0)) ContextMenuEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220fb50

// @f4 0x14220fc50
namespace f4m_14220fc50 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220fc50)

struct Heap_14220fc50 {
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

struct VM_14220fc50 {
    uint64_t f0[6];
    Heap_14220fc50* MHeap;
};

struct Traits_14220fc50 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220fc50 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220fc50 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220fc50 {
    Traits_14220fc50* p;
    Pickable_14220fc50(Traits_14220fc50* q) : p(q) {}
    Pickable_14220fc50(const Pickable_14220fc50& o) : p(o.p) {}
};

extern "C" void* DAT_142ecc4f0;
extern "C" void* DAT_142ed2160;
extern "C" void* DAT_142ed20e0;
extern "C" void* DAT_142ed21c0;
extern "C" void* DAT_142ed4700;
extern "C" void FUN_142166e80(Traits_14220fc50* t, VM_14220fc50* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220fc50* t, VM_14220fc50* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220fc50* t, InstTraits_14220fc50* it);
extern "C" void FUN_14205f840(Ctor_14220fc50* c, Traits_14220fc50* t);

Pickable_14220fc50 FUN_14220fc50(VM_14220fc50& vm) {
    Heap_14220fc50* heap = vm.MHeap;
    Traits_14220fc50* mem = static_cast<Traits_14220fc50*>(heap->Alloc(0xd0, 0));
    Pickable_14220fc50 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecc4f0), mem->vftable = &DAT_142ed2160, mem) : nullptr);
    InstTraits_14220fc50* mem2 = static_cast<InstTraits_14220fc50*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecc4f0), mem2->vftable = &DAT_142ed20e0, mem2) : nullptr);
    Ctor_14220fc50* mem3 = static_cast<Ctor_14220fc50*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed21c0;
        mem3->name = &DAT_142ed4700;
    }
    return result;
}
}   // namespace f4m_14220fc50

// @f4 0x14220fdb0
namespace f4m_14220fdb0 {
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
extern int32_t DAT_14657f668;
extern void (*DAT_14657f660)(uint64_t target, void* context, uint32_t flag);

void FUN_14220fdb0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f660(target + DAT_14657f668, context, flag);
}
}   // namespace f4m_14220fdb0

// @f4 0x14220fef0
namespace f4m_14220fef0 {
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

struct ThunkInfo_14220fef0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220fef0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220fef0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220fef0 DAT_14657f580;

struct UnboxArg_14220fef0 {
    VM_14220fef0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220fef0(VM_14220fef0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220fef0
void FUN_14220fef0(
    const void*,
    VM_14220fef0& vm,
    const ThunkInfo_14220fef0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220fef0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f580.adj;
        DAT_14657f580.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220fef0
