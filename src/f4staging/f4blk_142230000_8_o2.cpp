// src/f4staging/f4blk_142230000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1422380f0
namespace f4m_1422380f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657fa98;
extern void (*DAT_14657fa90)(uint64_t, void*, Object*, void*);

void FUN_1422380f0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657fa90(DAT_14657fa98 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422380f0

// @f4 0x142238110
namespace f4m_142238110 {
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
extern int32_t DAT_146580a18;
extern void (*DAT_146580a10)(uint64_t target, void* context, uint32_t flag);

void FUN_142238110(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580a10(target + DAT_146580a18, context, flag);
}
}   // namespace f4m_142238110

// @f4 0x142238170
namespace f4m_142238170 {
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
extern int32_t DAT_146580768;
extern void (*DAT_146580760)(uint64_t target, void* context, uint32_t flag);

void FUN_142238170(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580760(target + DAT_146580768, context, flag);
}
}   // namespace f4m_142238170

// @f4 0x1422381d0
namespace f4m_1422381d0 {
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

struct ThunkInfo_1422381d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422381d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422381d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422381d0 DAT_1465801e0;

struct UnboxArgV0_1422381d0 {
    VM_1422381d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422381d0 : public UnboxArgV0_1422381d0 {
    double v1;
    UnboxArgV1_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422381d0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422381d0 : public UnboxArgV1_1422381d0 {
    double v2;
    UnboxArgV2_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422381d0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422381d0 : public UnboxArgV2_1422381d0 {
    double v3;
    UnboxArgV3_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422381d0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422381d0 : public UnboxArgV3_1422381d0 {
    double v4;
    UnboxArgV4_1422381d0(VM_1422381d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422381d0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422381d0
void FUN_1422381d0(
    const void*,
    VM_1422381d0& vm,
    const ThunkInfo_1422381d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422381d0 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465801e0.adj;
        DAT_1465801e0.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422381d0

// @f4 0x1422384d0
namespace f4m_1422384d0 {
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

struct ThunkInfo_1422384d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422384d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422384d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422384d0 DAT_146580100;

struct UnboxArgV0_1422384d0 {
    VM_1422384d0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422384d0 : public UnboxArgV0_1422384d0 {
    double v1;
    UnboxArgV1_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422384d0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422384d0 : public UnboxArgV1_1422384d0 {
    double v2;
    UnboxArgV2_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422384d0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422384d0 : public UnboxArgV2_1422384d0 {
    double v3;
    UnboxArgV3_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422384d0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422384d0 : public UnboxArgV3_1422384d0 {
    double v4;
    UnboxArgV4_1422384d0(VM_1422384d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422384d0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422384d0
void FUN_1422384d0(
    const void*,
    VM_1422384d0& vm,
    const ThunkInfo_1422384d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422384d0 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580100.adj;
        DAT_146580100.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422384d0

// @f4 0x142238720
namespace f4m_142238720 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM;
struct ThunkInfo;
class Value {
public:
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class BitmapData : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A1, class A2>
class ThunkFunc2 {
public:
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::BitmapData::*DAT_14657faa0)(Value& result, unsigned argc, const Value* argv);   // Method

// src: PC_PDB_2019 0x142238720
template <>
void ThunkFunc2<Instances::fl_display::BitmapData, 23, Value, unsigned, const Value*>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::BitmapData* self = static_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    (self->*DAT_14657faa0)(result, argc, argv);
}
}   // namespace f4m_142238720

// @f4 0x1422387b0
namespace f4m_1422387b0 {
// FUN_1422387b0: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_1465801f0 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult FUN_1420872e0(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*DAT_1465801f0)(ScriptValue& result, double first, double second);

double FUN_1421ae900();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].FUN_1420872e0(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].FUN_1420872e0(second);
    }

    double second;
};

void FUN_1422387b0(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_1465801f0)(values.result, values.first, values.second);
}
}   // namespace f4m_1422387b0

// @f4 0x142238ac0
namespace f4m_142238ac0 {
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

struct ThunkInfo_142238ac0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142238ac0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142238ac0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142238ac0 DAT_14657fd20;

struct UnboxArg_142238ac0 {
    VM_142238ac0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142238ac0(VM_142238ac0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142238ac0
void FUN_142238ac0(
    const void*,
    VM_142238ac0& vm,
    const ThunkInfo_142238ac0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142238ac0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fd20.adj;
        DAT_14657fd20.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142238ac0

// @f4 0x142238b50
namespace f4m_142238b50 {
struct MemoryHeap_142238b50 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142238b50*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142238b50 {
    uint8_t unk00[0x30];
    MemoryHeap_142238b50* heap;
};

struct ClassTraitsObj_142238b50 {
    void* vtbl;
};

struct InstanceTraitsObj_142238b50 {
    void* vtbl;
};

struct ClassObj_142238b50 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_142238b50 {
    ClassTraitsObj_142238b50* pV;
    PickableClassTraits_142238b50(ClassTraitsObj_142238b50* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed95b0;
extern uint8_t DAT_142edd470;
extern uint8_t DAT_142edd4d0;
void FUN_142166e80(ClassTraitsObj_142238b50* self, VM_142238b50& vm, const void* ci);
InstanceTraitsObj_142238b50* FUN_142166ee0(void* mem, VM_142238b50& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_142238b50* ct, InstanceTraitsObj_142238b50* it);
void FUN_14205f840(ClassObj_142238b50* self, ClassTraitsObj_142238b50& ct);
}

// src: PC_PDB_2019 0x142238b50
PickableClassTraits_142238b50 MakeClassTraits_142238b50(VM_142238b50& vm) {
    MemoryHeap_142238b50* heap = vm.heap;
    ClassTraitsObj_142238b50* ct = (ClassTraitsObj_142238b50*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed95b0);
        ct->vtbl = &DAT_142edd470;
    } else {
        ct = 0;
    }
    PickableClassTraits_142238b50 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142238b50* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed95b0);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_142238b50* cls = (ClassObj_142238b50*)heap->Alloc(0x68, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edd4d0;
        cls->s0 = "bevel";
        cls->s1 = "miter";
        cls->s2 = "round";
    }
    return result;
}
}   // namespace f4m_142238b50

// @f4 0x142238c60
namespace f4m_142238c60 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580a30)(Value& result, long a0);

// src: PC_PDB_2019 0x142238c60
template <>
void ThunkFunc1<Instances::fl_display::Stage, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580a30)(args.Result, args.a0);
}
}   // namespace f4m_142238c60

// @f4 0x142238e70
namespace f4m_142238e70 {
struct CheckResult_142238e70 { bool result; };
struct Value_142238e70;
extern CheckResult_142238e70* FUN_142087060(const Value_142238e70* val, CheckResult_142238e70* cr, int32_t& out);
extern CheckResult_142238e70* FUN_142088350(const Value_142238e70* val, CheckResult_142238e70* cr, uint32_t& out);
extern bool FUN_142086f10(const Value_142238e70* val);

struct VU_142238e70 {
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

struct Value_142238e70 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142238e70 value;

};

struct VM_142238e70 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_142238e70 { uint64_t a; };
struct BaseB_142238e70 { uint64_t b; };
struct Target_142238e70 : BaseA_142238e70, BaseB_142238e70 {};

typedef void (Target_142238e70::*MethodPtr_142238e70)(Value_142238e70&, int32_t, uint32_t, uint32_t, uint32_t, bool);
extern MethodPtr_142238e70 DAT_14657fab0;

struct UnboxBase_142238e70 {
    VM_142238e70* vm;
    Value_142238e70* result;

    __forceinline UnboxBase_142238e70(VM_142238e70& v, Value_142238e70& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_142238e70 : UnboxBase_142238e70 {
    int32_t a1;

    __forceinline UnboxArgV1_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1)
        : UnboxBase_142238e70(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_142238e70 cr; FUN_142087060(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_142238e70 : UnboxArgV1_142238e70 {
    uint32_t a2;

    __forceinline UnboxArgV2_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2)
        : UnboxArgV1_142238e70(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142238e70 cr; FUN_142088350(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_142238e70 : UnboxArgV2_142238e70 {
    uint32_t a3;

    __forceinline UnboxArgV3_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3)
        : UnboxArgV2_142238e70(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult_142238e70 cr; FUN_142088350(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4_142238e70 : UnboxArgV3_142238e70 {
    uint32_t a4;

    __forceinline UnboxArgV4_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4)
        : UnboxArgV3_142238e70(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_142238e70 cr; FUN_142088350(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_142238e70 : UnboxArgV4_142238e70 {
    bool a5;

    __forceinline UnboxArgV5_142238e70(VM_142238e70& v, Value_142238e70& res, uint32_t argc, const Value_142238e70* argv, int32_t d1, uint32_t d2, uint32_t d3, uint32_t d4, bool d5)
        : UnboxArgV4_142238e70(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            a5 = FUN_142086f10(&argv[4]);
        }
    }
};

struct ThunkInfo_142238e70 {};

struct ThunkFunc5_142238e70 {
    static void Func(const ThunkInfo_142238e70& ti, VM_142238e70& vm, const Value_142238e70& _this, Value_142238e70& result, uint32_t argc, const Value_142238e70* argv);
};

// src: PC_PDB_2019 0x142238e70
void ThunkFunc5_142238e70::Func(const ThunkInfo_142238e70& ti, VM_142238e70& vm, const Value_142238e70& _this, Value_142238e70& result, uint32_t argc, const Value_142238e70* argv) {
    Target_142238e70* obj = (Target_142238e70*)_this.value.vptr.p1;
    UnboxArgV5_142238e70 args(vm, result, argc, argv, 0, 0u, 0xFFu, 7u, false);
    if (!vm.handleException) {
        (obj->*DAT_14657fab0)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_142238e70

// @f4 0x142238fc0
namespace f4m_142238fc0 {
// FUN_142238fc0: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146580200 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult FUN_1420872e0(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*DAT_146580200)(ScriptValue& result, double first, double second);

double FUN_1421ae900();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].FUN_1420872e0(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].FUN_1420872e0(second);
    }

    double second;
};

void FUN_142238fc0(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146580200)(values.result, values.first, values.second);
}
}   // namespace f4m_142238fc0
