// src/f4staging/f4blk_142220000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14222f0e0
namespace f4m_14222f0e0 {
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
extern int32_t DAT_146580788;
extern void (*DAT_146580780)(uint64_t target, void* context, uint32_t flag);

void FUN_14222f0e0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580780(target + DAT_146580788, context, flag);
}
}   // namespace f4m_14222f0e0

// @f4 0x14222f370
namespace f4m_14222f370 {
// src: PC_PDB_2019 0x14222f370

class Traits;

class MemoryHeap {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Method4();
    virtual void Method5();
    virtual void Method6();
    virtual void Method7();
    virtual void Method8();
    virtual void Method9();
    virtual void* Alloc(unsigned long long size, unsigned int alignment);
};

class VM {
public:
    char m_pad[0x30];
    MemoryHeap* MHeap;
};

class ClassObject {
public:
    void* m_vtable;
    char m_pad[0xc8];
};

class InstanceObject {
public:
    void* m_vtable;
    char m_pad[0xe8];
};

class ClassClass {
public:
    void* m_vtable;
    char m_pad[0x48];
    const char* m_name;
    const char* m_alternateName;
};

class Pickable {
public:
    Traits* pV;

    explicit Pickable(Traits* value) : pV(value) {}
    Pickable(Pickable const& other);
};

extern char DAT_142ed5c70[];
extern char DAT_142edd070[];
extern char DAT_142edd0d0[];

extern void FUN_142166e80(void* self, VM* vm, void* classInfo);
extern void* FUN_142166ee0(void* self, VM* vm, void* classInfo);
extern void FUN_1420cfe40(void* traits, void* instanceTraits);
extern void FUN_14205f840(void* self, void* traits);

Pickable FUN_14222f370(VM* vm) {
    MemoryHeap* heap = vm->MHeap;
    ClassObject* classObject = static_cast<ClassObject*>(heap->Alloc(sizeof(ClassObject), 0));
    if (classObject) {
        FUN_142166e80(classObject, vm, DAT_142ed5c70);
        classObject->m_vtable = DAT_142edd070;
    } else {
        classObject = 0;
    }
    Pickable result(reinterpret_cast<Traits*>(classObject));
    InstanceObject* instance = 0;
    InstanceObject* instanceAlloc = static_cast<InstanceObject*>(heap->Alloc(sizeof(InstanceObject), 0));
    if (instanceAlloc)
        instance = static_cast<InstanceObject*>(FUN_142166ee0(instanceAlloc, vm, DAT_142ed5c70));
    FUN_1420cfe40(result.pV, instance);
    ClassClass* classClass = static_cast<ClassClass*>(heap->Alloc(sizeof(ClassClass), 0));
    if (classClass) {
        FUN_14205f840(classClass, result.pV);
        classClass->m_vtable = DAT_142edd0d0;
        classClass->m_name = "evenOdd";
        classClass->m_alternateName = "nonZero";
    }
    return result;
}
}   // namespace f4m_14222f370

// @f4 0x14222f640
namespace f4m_14222f640 {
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

struct ThunkInfo_14222f640 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14222f640 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14222f640 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14222f640 DAT_14657fe50;

struct UnboxArg_14222f640 {
    VM_14222f640* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14222f640(VM_14222f640& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14222f640
void FUN_14222f640(
    const void*,
    VM_14222f640& vm,
    const ThunkInfo_14222f640& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14222f640 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fe50.adj;
        DAT_14657fe50.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14222f640

// @f4 0x14222f6d0
namespace f4m_14222f6d0 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_display::DisplayObject,6,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x14222f6d0

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x14222f6d0
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x14222f6d0
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x14222f6d0
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x14222f6d0
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x14222f6d0
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x14222f6d0
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Instances
{
namespace fl_display
{
class DisplayObject;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*DAT_14657fbc0)(char* instance, bool* result);
extern int DAT_14657fbc8;

template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 6, bool>::Func(const ThunkInfo& __formal, VM& vm,
                                                                    const Value& obj, Value& result,
                                                                    unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = (char*)obj.value.VS._1.VStr + DAT_14657fbc8;
    callArgs.Result = &result;
    callArgs.r = false;
    DAT_14657fbc0(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE1 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace f4m_14222f6d0

// @f4 0x14222f740
namespace f4m_14222f740 {
// ActionScript 3 values, virtual machine and thunk argument block.
// Layouts follow the class definitions. // src: PDB 1.10.155

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union Payload
    {
        void* Object;   // +0x10
        double Number;
        struct
        {
            void* First;
            void* Second;
        } Pair;
    };

    unsigned int Flags;   // +0x00
    void* Bonus;          // +0x08
    Payload data;         // +0x10
};

struct VM
{
    char pad[0xa8];
    bool HandleException;   // +0xa8
};

// Unboxed arguments handed to the script method.
struct UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    long Arg1;     // +0x18
};

// Value::ReleaseInternal / Value::ReleaseWeakRef
void FUN_1420c6890(Value* value);
void FUN_1420c6b30(Value* value);
// AS3::Impl::CoerceInternal
void FUN_1420852c0(VM* vm, const void* type, Value* out, const Value* in);
// Value::Convert2Int32
void FUN_142087060(const Value* value, bool* ok, long* out);

extern const unsigned char DAT_142ed8680[];   // DisplayObject type info
extern void (*DAT_146580b50)(void* self, Value* result, void* arg0, long arg1);
extern int DAT_146580b58;                     // this-adjust delta for the method

// Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_display::Stage,48,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_display::DisplayObject*,
//     long>::Func
// src: PC_PDB_2019 0x14222f740
void FUN_14222f740(const void* formal, VM& vm, const Value& obj, Value& result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj.data.Object;

    UnboxArgV2 args;
    args.Vm = &vm;
    args.Result = &result;
    args.Arg0 = 0;

    if (argc > 0)
    {
        Value converted;
        converted.Flags = 0;
        converted.Bonus = 0;
        FUN_1420852c0(&vm, DAT_142ed8680, &converted, argv);
        args.Arg0 = converted.data.Object;
        if (static_cast<Value::Kind>(converted.Flags & Value::KindMask) > Value::LastPrimitive)
        {
            if ((unsigned char)(converted.Flags >> 9) & 1)
                FUN_1420c6b30(&converted);
            else
                FUN_1420c6890(&converted);
        }
    }

    args.Arg1 = 0;
    long arg1 = 0;
    if (!vm.HandleException && argc > 1)
    {
        bool ok;
        FUN_142087060(argv + 1, &ok, &args.Arg1);
        arg1 = args.Arg1;
    }

    if (!vm.HandleException)
        DAT_146580b50((char*)instance + DAT_146580b58, args.Result, args.Arg0, arg1);
}
}   // namespace f4m_14222f740

// @f4 0x14222f8f0
namespace f4m_14222f8f0 {
struct MemoryHeap_14222f8f0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14222f8f0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14222f8f0 {
    uint8_t unk00[0x30];
    MemoryHeap_14222f8f0* heap;
};

struct ClassTraitsObj_14222f8f0 {
    void* vtbl;
};

struct InstanceTraitsObj_14222f8f0 {
    void* vtbl;
};

struct ClassObj_14222f8f0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_14222f8f0 {
    ClassTraitsObj_14222f8f0* pV;
    PickableClassTraits_14222f8f0(ClassTraitsObj_14222f8f0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed5d00;
extern uint8_t DAT_142edefe0;
extern uint8_t DAT_142edf040;
extern uint8_t DAT_142edf118;
void FUN_142166e80(ClassTraitsObj_14222f8f0* self, VM_14222f8f0& vm, const void* ci);
InstanceTraitsObj_14222f8f0* FUN_142166ee0(void* mem, VM_14222f8f0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_14222f8f0* ct, InstanceTraitsObj_14222f8f0* it);
void FUN_14205f840(ClassObj_14222f8f0* self, ClassTraitsObj_14222f8f0& ct);
}

// src: PC_PDB_2019 0x14222f8f0
PickableClassTraits_14222f8f0 MakeClassTraits_14222f8f0(VM_14222f8f0& vm) {
    MemoryHeap_14222f8f0* heap = vm.heap;
    ClassTraitsObj_14222f8f0* ct = (ClassTraitsObj_14222f8f0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed5d00);
        ct->vtbl = &DAT_142edefe0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14222f8f0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14222f8f0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed5d00);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_14222f8f0* cls = (ClassObj_14222f8f0*)heap->Alloc(0x70, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edf040;
        cls->f0 = "best";
        cls->f1 = "high";
        cls->f2 = (const char*)&DAT_142edf118;
        cls->f3 = "medium";
    }
    return result;
}
}   // namespace f4m_14222f8f0

// @f4 0x14222fb20
namespace f4m_14222fb20 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14222fb20)

struct Heap_14222fb20 {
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

struct VM_14222fb20 {
    uint64_t f0[6];
    Heap_14222fb20* MHeap;
};

struct Traits_14222fb20 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14222fb20 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14222fb20 {
    uint8_t data[80];
};

struct Pickable_14222fb20 {
    Traits_14222fb20* p;
    Pickable_14222fb20(Traits_14222fb20* q) : p(q) {}
    Pickable_14222fb20(const Pickable_14222fb20& o) : p(o.p) {}
};

extern "C" void* DAT_142ed8830;
extern "C" void* DAT_142edb900;
extern "C" void FUN_142166e80(Traits_14222fb20* t, VM_14222fb20* vm, void* ci);
extern "C" InstTraits_14222fb20* FUN_142166960(InstTraits_14222fb20* t, VM_14222fb20* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14222fb20* t, InstTraits_14222fb20* it);
extern "C" void FUN_14205f840(Ctor_14222fb20* c, Traits_14222fb20* t);

Pickable_14222fb20 FUN_14222fb20(VM_14222fb20& vm) {
    Heap_14222fb20* heap = vm.MHeap;
    Traits_14222fb20* mem = static_cast<Traits_14222fb20*>(heap->Alloc(0xd0, 0));
    Pickable_14222fb20 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ed8830), mem->vftable = &DAT_142edb900, mem) : nullptr);
    InstTraits_14222fb20* mem2 = static_cast<InstTraits_14222fb20*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ed8830) : nullptr);
    Ctor_14222fb20* mem3 = static_cast<Ctor_14222fb20*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14222fb20

// @f4 0x14222fc00
namespace f4m_14222fc00 {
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
extern int32_t DAT_1465802a8;
extern void (*DAT_1465802a0)(uint64_t target, void* context, uint32_t flag);

void FUN_14222fc00(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465802a0(target + DAT_1465802a8, context, flag);
}
}   // namespace f4m_14222fc00

// @f4 0x14222fc60
namespace f4m_14222fc60 {
extern void (*DAT_14657fe60)(void* self, double* out);
extern int DAT_14657fe68;
extern "C" double FUN_1421ae900();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Instances { namespace fl_display { class DisplayObject; } }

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
    union VU
    {
        double NValue;
        void* VObj[2];
    };

    uint32_t Flags;
    char pad[4];
    void* Bonus;
    VU value;
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;


struct UnboxArgV0_Number
{
    UnboxArgV0_Number(VM& v, Value& res) throw() : vm(&v), result(&res), r(FUN_1421ae900()) {}
    VM* vm;
    Value* result;
    double r;
};

// src: PC_PDB_2019 0x14222fc60
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 48, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    char* self = (char*)obj.value.VObj[0];
    UnboxArgV0_Number a(vm, result);
    DAT_14657fe60(self + DAT_14657fe68, &a.r);
    if (!a.vm->HandleException)
    {
        Value::VU v;
        v.NValue = a.r;
        Value* res = a.result;
        res->Flags = (res->Flags & 0xffffffe4) | 4;
        res->value = v;
    }
}
}   // namespace f4m_14222fc60

// @f4 0x14222fcd0
namespace f4m_14222fcd0 {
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
extern int32_t DAT_14657ff88;
extern void (*DAT_14657ff80)(uint64_t target, void* context, uint32_t flag);

void FUN_14222fcd0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657ff80(target + DAT_14657ff88, context, flag);
}
}   // namespace f4m_14222fcd0

// @f4 0x14222fe20
namespace f4m_14222fe20 {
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
extern int32_t DAT_14657fbd8;
extern void (*DAT_14657fbd0)(uint64_t target, void* context, uint32_t flag);

void FUN_14222fe20(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657fbd0(target + DAT_14657fbd8, context, flag);
}
}   // namespace f4m_14222fe20
