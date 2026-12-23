// src/f4staging/f4blk_142230000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142230030
namespace f4m_142230030 {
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

struct ThunkInfo_142230030 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142230030 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142230030 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142230030 DAT_1465808e0;

struct UnboxArg_142230030 {
    VM_142230030* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142230030(VM_142230030& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142230030
void FUN_142230030(
    const void*,
    VM_142230030& vm,
    const ThunkInfo_142230030& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142230030 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465808e0.adj;
        DAT_1465808e0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142230030

// @f4 0x142230130
namespace f4m_142230130 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_142244a40(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657f998;
extern void (*DAT_14657f990)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_142230130(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_142244a40(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_14657f990(data + DAT_14657f998, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_142230130

// @f4 0x1422302d0
namespace f4m_1422302d0 {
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

struct ThunkInfo_1422302d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422302d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422302d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422302d0 DAT_14657fe70;

struct UnboxArg_1422302d0 {
    VM_1422302d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422302d0(VM_1422302d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422302d0
void FUN_1422302d0(
    const void*,
    VM_1422302d0& vm,
    const ThunkInfo_1422302d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422302d0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fe70.adj;
        DAT_14657fe70.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422302d0

// @f4 0x1422306a0
namespace f4m_1422306a0 {
// src: PC_PDB_2019 0x1422306a0
// Scaleform AS3 thunk for Stage method 50 (int and int arguments, returns a value): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class __multiple_inheritance Stage;
}
}

class Value;

typedef void (Instances::fl_display::Stage::*StageMethod1422306a0)(Value& result, long a0, long a1);
extern StageMethod1422306a0 DAT_146580b70;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};


template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2Int32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::Stage, 50, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::Stage* self = reinterpret_cast<Instances::fl_display::Stage*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146580b70)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1422306a0

// @f4 0x142230870
namespace f4m_142230870 {
extern "C" char DAT_142ed9c30;
extern "C" int DAT_14657f9a8;

struct Value
{
    int Flags;
    char pad[4];
    unsigned __int64 Bonus;
    unsigned __int64 value;
};

struct VM
{
    char pad[0xa8];
    char flag;
};

struct ThunkInfo
{
    char pad[0x30];
};

extern "C" void (*DAT_14657f9a0)(void*, Value&, void*);
extern "C" void FUN_1420852c0(VM&, void*, Value*, const Value*);
extern "C" void FUN_1420c6b30(Value*);
extern "C" void FUN_1420c6890(Value*);

// src: PC_PDB_2019 0x142230870
void FUN_142230870(const ThunkInfo& info, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* objPtr = (void*)obj.value;
    unsigned int zero = 0;
    void* ptr = 0;
    if (argc > zero)
    {
        Value local;
        local.Flags = 0;
        local.Bonus = 0;
        FUN_1420852c0(vm, &DAT_142ed9c30, &local, argv);
        int flags = local.Flags;
        ptr = (void*)local.value;
        if ((flags & 0x1f) > 9)
        {
            unsigned char shifted = (unsigned char)((unsigned int)flags >> 9);
            if ((shifted & 1) != 0)
                FUN_1420c6b30(&local);
            else
                FUN_1420c6890(&local);
        }
    }
    if (vm.flag == 0)
        DAT_14657f9a0((char*)objPtr + DAT_14657f9a8, result, ptr);
}
}   // namespace f4m_142230870

// @f4 0x142230920
namespace f4m_142230920 {
struct MemoryHeap_142230920 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142230920*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142230920 {
    uint8_t unk00[0x30];
    MemoryHeap_142230920* heap;
};

struct ClassTraitsObj_142230920 {
    void* vtbl;
};

struct InstanceTraitsObj_142230920 {
    void* vtbl;
};

struct ClassObj_142230920 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_142230920 {
    ClassTraitsObj_142230920* pV;
    PickableClassTraits_142230920(ClassTraitsObj_142230920* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed5e20;
extern uint8_t DAT_142edbd30;
extern uint8_t DAT_142edbd90;
void FUN_142166e80(ClassTraitsObj_142230920* self, VM_142230920& vm, const void* ci);
InstanceTraitsObj_142230920* FUN_142166ee0(void* mem, VM_142230920& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_142230920* ct, InstanceTraitsObj_142230920* it);
void FUN_14205f840(ClassObj_142230920* self, ClassTraitsObj_142230920& ct);
}

// src: PC_PDB_2019 0x142230920
PickableClassTraits_142230920 MakeClassTraits_142230920(VM_142230920& vm) {
    MemoryHeap_142230920* heap = vm.heap;
    ClassTraitsObj_142230920* ct = (ClassTraitsObj_142230920*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed5e20);
        ct->vtbl = &DAT_142edbd30;
    } else {
        ct = 0;
    }
    PickableClassTraits_142230920 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142230920* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed5e20);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_142230920* cls = (ClassObj_142230920*)heap->Alloc(0x68, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edbd90;
        cls->s0 = "none";
        cls->s1 = "round";
        cls->s2 = "square";
    }
    return result;
}
}   // namespace f4m_142230920

// @f4 0x142230a30
namespace f4m_142230a30 {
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
extern int32_t DAT_1465802c8;
extern void (*DAT_1465802c0)(uint64_t target, void* context, uint32_t flag);

void FUN_142230a30(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465802c0(target + DAT_1465802c8, context, flag);
}
}   // namespace f4m_142230a30
