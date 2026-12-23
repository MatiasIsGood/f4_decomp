// src/f4staging/f4blk_142230000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142233120
namespace f4m_142233120 {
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
extern int32_t DAT_1465806a8;
extern void (*DAT_1465806a0)(uint64_t target, void* context, uint32_t flag);

void FUN_142233120(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465806a0(target + DAT_1465806a8, context, flag);
}
}   // namespace f4m_142233120

// @f4 0x1422337a0
namespace f4m_1422337a0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580828;
extern void (*DAT_146580820)(uint64_t, void*, Object*, void*);

void FUN_1422337a0(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580820(DAT_146580828 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422337a0

// @f4 0x142233870
namespace f4m_142233870 {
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
extern int32_t DAT_146580968;
extern void (*DAT_146580960)(uint64_t target, void* context, uint32_t flag);

void FUN_142233870(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580960(target + DAT_146580968, context, flag);
}
}   // namespace f4m_142233870

// @f4 0x1422338d0
namespace f4m_1422338d0 {
struct MemoryHeap_1422338d0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_1422338d0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_1422338d0 {
    uint8_t unk00[0x30];
    MemoryHeap_1422338d0* heap;
};

struct ClassTraitsObj_1422338d0 {
    void* vtbl;
};

struct InstanceTraitsObj_1422338d0 {
    void* vtbl;
};

struct ClassObj_1422338d0 {
    void* vtbl;
    uint8_t unk8[0x48];
    uint32_t f0;
    uint32_t f1;
    uint32_t f2;
    uint32_t f3;
    uint32_t f4;
    uint32_t f5;
    uint32_t f6;
    uint32_t f7;
    uint32_t f8;
};

struct PickableClassTraits_1422338d0 {
    ClassTraitsObj_1422338d0* pV;
    PickableClassTraits_1422338d0(ClassTraitsObj_1422338d0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed7570;
extern uint8_t DAT_142edf260;
extern uint8_t DAT_142edf2c0;
void FUN_142166e80(ClassTraitsObj_1422338d0* self, VM_1422338d0& vm, const void* ci);
InstanceTraitsObj_1422338d0* FUN_142166ee0(void* mem, VM_1422338d0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_1422338d0* ct, InstanceTraitsObj_1422338d0* it);
void FUN_14205f840(ClassObj_1422338d0* self, ClassTraitsObj_1422338d0& ct);
}

// src: PC_PDB_2019 0x1422338d0
PickableClassTraits_1422338d0 MakeClassTraits_1422338d0(VM_1422338d0& vm) {
    MemoryHeap_1422338d0* heap = vm.heap;
    ClassTraitsObj_1422338d0* ct = (ClassTraitsObj_1422338d0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed7570);
        ct->vtbl = &DAT_142edf260;
    } else {
        ct = 0;
    }
    PickableClassTraits_1422338d0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_1422338d0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed7570);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_1422338d0* cls = (ClassObj_1422338d0*)heap->Alloc(0x78, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edf2c0;
        cls->f0 = 1;
        cls->f1 = 2;
        cls->f2 = 3;
        cls->f3 = 4;
        cls->f4 = 5;
        cls->f5 = 6;
        cls->f6 = 7;
        cls->f7 = 8;
        cls->f8 = 9;
    }
    return result;
}
}   // namespace f4m_1422338d0

// @f4 0x142233c20
namespace f4m_142233c20 {
// src: PC_PDB_2019 0x142233c20
// Scaleform AS3 thunk for BitmapData method 13 (3 numeric arguments): unboxes the arguments (defaults when missing,
// stopping at an exception), calls the method through the thunk's member-function pointer unless the VM is
// handling an exception.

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
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod142233c20)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod142233c20 DAT_14657fa00;   // the thunk's method pointer (code, this adjustment)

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
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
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
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1>
{
    DefArgs3(const A0& ad0, const A1& ad1, const A2& ad2) : DefArgs2<A0, A1>(ad0, ad1), d2(ad2) {}

    A2 d2;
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

template <class R, class A0, class A1, class A2>
struct UnboxArgV3 : public UnboxArgV2<R, A0, A1>
{
    UnboxArgV3(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs3<A0, A1, A2>& da)
        : UnboxArgV2<R, A0, A1>(avm, aresult, argc, argv, da), a2(da.d2)
    {
        if (!avm.IsException() && argc > 2)
            argv[2].Convert2UInt32(a2);
    }

    A2 a2;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc3<Instances::fl_display::BitmapData, 13, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*DAT_14657fa00)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_142233c20
