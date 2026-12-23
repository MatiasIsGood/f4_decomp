// src/f4staging/f4blk_142230000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>

// @f4 0x14223b060
namespace f4m_14223b060 {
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

struct ThunkInfo_14223b060 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b060 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14223b060 DAT_14657fd80;

struct UnboxArg_14223b060 {
    VM_14223b060* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b060(VM_14223b060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b060
void FUN_14223b060(
    const void*,
    VM_14223b060& vm,
    const ThunkInfo_14223b060& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b060 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fd80.adj;
        DAT_14657fd80.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b060

// @f4 0x14223b0f0
namespace f4m_14223b0f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580348;
extern void (*DAT_146580340)(uint64_t, void*, Object*, void*);

void FUN_14223b0f0(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580340(DAT_146580348 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b0f0

// @f4 0x14223b180
namespace f4m_14223b180 {
// src: PC_PDB_2019 0x14223b180
// Scaleform AS3 thunk for BitmapData method 29 (3 numeric arguments): unboxes the arguments (defaults when missing,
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

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223b180)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod14223b180 DAT_14657fb00;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc3<Instances::fl_display::BitmapData, 29, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*DAT_14657fb00)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_14223b180

// @f4 0x14223b2e0
namespace f4m_14223b2e0 {
extern "C" int32_t DAT_146580178;
extern "C" void (*DAT_146580170)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14223b2e0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580170(DAT_146580178 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223b2e0

// @f4 0x14223b300
namespace f4m_14223b300 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805d8;
extern void (*DAT_1465805d0)(uint64_t, void*, Object*, void*);

void FUN_14223b300(int32_t first, void* second, Object* object, void* value)
{
    DAT_1465805d0(DAT_1465805d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b300

// @f4 0x14223b390
namespace f4m_14223b390 {
extern int DAT_146580358;
extern void (*DAT_146580350)(intptr_t base, void* arg, uint8_t flag);

uint8_t FUN_142086f10(void* arg);

struct Context_14223b390 {
    uint8_t unk00[0xa8];
    uint8_t flag;                 
};

void FUN_14223b390(void* unused, Context_14223b390* context, void* source, void* arg, uint32_t count, void* extra)
{
    void* base = *(void**)((char*)source + 0x10);
    uint8_t result = 1;

    if (count > 0)
        result = FUN_142086f10(extra);

    if (context->flag == 0)
    {
        intptr_t offset = DAT_146580358;
        DAT_146580350(offset + (intptr_t)base, arg, result);
    }
}
}   // namespace f4m_14223b390

// @f4 0x14223b3f0
namespace f4m_14223b3f0 {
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

struct ThunkInfo_14223b3f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b3f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b3f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14223b3f0 DAT_146580aa0;

struct UnboxArg_14223b3f0 {
    VM_14223b3f0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b3f0(VM_14223b3f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b3f0
void FUN_14223b3f0(
    const void*,
    VM_14223b3f0& vm,
    const ThunkInfo_14223b3f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b3f0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580aa0.adj;
        DAT_146580aa0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b3f0

// @f4 0x14223b480
namespace f4m_14223b480 {
// src: PC_PDB_2019 0x14223b480
// Scaleform AS3 thunk for BitmapData method 30 (3 numeric arguments): unboxes the arguments (defaults when missing,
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

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223b480)(Value& result, long a0, long a1, unsigned long a2);
extern BitmapDataMethod14223b480 DAT_14657fb10;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc3<Instances::fl_display::BitmapData, 30, const Value, long, long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV3<const Value, long, long, unsigned long> args(vm, result, argc, argv, DefArgs3<long, long, unsigned long>(0, 0, 0));
    if (!vm.IsException())
        (self->*DAT_14657fb10)(args.r, args.a0, args.a1, args.a2);
}
}
}
}
}   // namespace f4m_14223b480

// @f4 0x14223b570
namespace f4m_14223b570 {
extern "C" int32_t DAT_146580188;
extern "C" void (*DAT_146580180)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14223b570(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580180(DAT_146580188 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223b570

// @f4 0x14223b590
namespace f4m_14223b590 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			struct ThunkInfo;
			class VM;
			namespace Instances { namespace fl_display { class MovieClip; } }

			class Value
			{
			public:
				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T, size_t N, class R>
			struct ThunkFunc0
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern int32_t DAT_1465805e8;
extern void (*DAT_1465805e0)(void* self, Value& result);

// src: PC_PDB_2019 0x14223b590
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 16, const Value>::Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned, const Value*)
{
	DAT_1465805e0(static_cast<char*>(obj.pObject) + DAT_1465805e8, result);
}
}   // namespace f4m_14223b590

// @f4 0x14223b5b0
namespace f4m_14223b5b0 {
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

struct ThunkInfo_14223b5b0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223b5b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223b5b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14223b5b0 DAT_14657fda0;

struct UnboxArg_14223b5b0 {
    VM_14223b5b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223b5b0(VM_14223b5b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223b5b0
void FUN_14223b5b0(
    const void*,
    VM_14223b5b0& vm,
    const ThunkInfo_14223b5b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223b5b0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fda0.adj;
        DAT_14657fda0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223b5b0

// @f4 0x14223b640
namespace f4m_14223b640 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14223b640)

struct Heap_14223b640 {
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

struct VM_14223b640 {
    uint64_t f0[6];
    Heap_14223b640* MHeap;
};

struct Traits_14223b640 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14223b640 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14223b640 {
    uint8_t data[80];
};

struct Pickable_14223b640 {
    Traits_14223b640* p;
    Pickable_14223b640(Traits_14223b640* q) : p(q) {}
    Pickable_14223b640(const Pickable_14223b640& o) : p(o.p) {}
};

extern "C" void* DAT_142ed9bd0;
extern "C" void* DAT_142edce80;
extern "C" void FUN_142166e80(Traits_14223b640* t, VM_14223b640* vm, void* ci);
extern "C" InstTraits_14223b640* FUN_142166960(InstTraits_14223b640* t, VM_14223b640* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14223b640* t, InstTraits_14223b640* it);
extern "C" void FUN_14205f840(Ctor_14223b640* c, Traits_14223b640* t);

Pickable_14223b640 FUN_14223b640(VM_14223b640& vm) {
    Heap_14223b640* heap = vm.MHeap;
    Traits_14223b640* mem = static_cast<Traits_14223b640*>(heap->Alloc(0xd0, 0));
    Pickable_14223b640 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ed9bd0), mem->vftable = &DAT_142edce80, mem) : nullptr);
    InstTraits_14223b640* mem2 = static_cast<InstTraits_14223b640*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ed9bd0) : nullptr);
    Ctor_14223b640* mem3 = static_cast<Ctor_14223b640*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14223b640

// @f4 0x14223b860
namespace f4m_14223b860 {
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

void FUN_142244920(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657fb28;
extern void (*DAT_14657fb20)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_14223b860(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_142244920(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_14657fb20(data + DAT_14657fb28, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223b860

// @f4 0x14223b8e0
namespace f4m_14223b8e0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465805f8;
extern void (*DAT_1465805f0)(uint64_t, void*, Object*, void*);

void FUN_14223b8e0(int32_t first, void* second, Object* object, void* value)
{
    DAT_1465805f0(DAT_1465805f8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223b8e0

// @f4 0x14223b900
namespace f4m_14223b900 {
// FUN_14223b900: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146580190 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_146580190)(ScriptValue& result, double first, double second);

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

void FUN_14223b900(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146580190)(values.result, values.first, values.second);
}
}   // namespace f4m_14223b900

// @f4 0x14223ba40
namespace f4m_14223ba40 {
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
extern const ClassInfo DAT_142ed9c60;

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
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142eded60[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class StageAlign : public Traits
{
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

namespace fl_display
{
class StageAlign : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    StageAlign(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142eded60;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class StageAlign
{
    friend class ClassTraits::fl_display::StageAlign;

private:
    __declspec(nothrow) explicit StageAlign(ClassTraits::Traits& traits);

    char ClassState[0x90];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223ba40
Pickable<Traits> StageAlign::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(StageAlign), 0)) StageAlign(vm, DAT_142ed9c60));
    InstanceTraits::fl_display::StageAlign* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::StageAlign), 0)) InstanceTraits::fl_display::StageAlign;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ed9c60) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::StageAlign), 0)) Classes::fl_display::StageAlign(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223ba40

// @f4 0x14223bc90
namespace f4m_14223bc90 {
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

void FUN_142244b60(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_14657fb38;
extern void (*DAT_14657fb30)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_14223bc90(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_142244b60(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_14657fb30(data + DAT_14657fb38, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223bc90

// @f4 0x14223bd10
namespace f4m_14223bd10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580608;
extern void (*DAT_146580600)(uint64_t, void*, Object*, void*);

void FUN_14223bd10(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580600(DAT_146580608 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223bd10

// @f4 0x14223bd30
namespace f4m_14223bd30 {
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

struct ThunkInfo_14223bd30 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223bd30 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223bd30 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14223bd30 DAT_14657fdc0;

struct UnboxArg_14223bd30 {
    VM_14223bd30* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14223bd30(VM_14223bd30& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14223bd30
void FUN_14223bd30(
    const void*,
    VM_14223bd30& vm,
    const ThunkInfo_14223bd30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14223bd30 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657fdc0.adj;
        DAT_14657fdc0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14223bd30

// @f4 0x14223bdc0
namespace f4m_14223bdc0 {
// FUN_14223bdc0: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_1465801a0 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_1465801a0)(ScriptValue& result, double first, double second);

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

void FUN_14223bdc0(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_1465801a0)(values.result, values.first, values.second);
}
}   // namespace f4m_14223bdc0

// @f4 0x14223be90
namespace f4m_14223be90 {
struct MemoryHeap_14223be90 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223be90*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223be90 {
    uint8_t unk00[0x30];
    MemoryHeap_14223be90* heap;
};

struct ClassTraitsObj_14223be90 {
    void* vtbl;
};

struct InstanceTraitsObj_14223be90 {
    void* vtbl;
};

struct ClassObj_14223be90 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14223be90 {
    ClassTraitsObj_14223be90* pV;
    PickableClassTraits_14223be90(ClassTraitsObj_14223be90* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed9db0;
extern uint8_t DAT_142ede5b0;
extern uint8_t DAT_142ede610;
extern uint8_t DAT_142dd2024;
void FUN_142166e80(ClassTraitsObj_14223be90* self, VM_14223be90& vm, const void* ci);
InstanceTraitsObj_14223be90* FUN_142166ee0(void* mem, VM_14223be90& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_14223be90* ct, InstanceTraitsObj_14223be90* it);
void FUN_14205f840(ClassObj_14223be90* self, ClassTraitsObj_14223be90& ct);
}

// src: PC_PDB_2019 0x14223be90
PickableClassTraits_14223be90 MakeClassTraits_14223be90(VM_14223be90& vm) {
    MemoryHeap_14223be90* heap = vm.heap;
    ClassTraitsObj_14223be90* ct = (ClassTraitsObj_14223be90*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed9db0);
        ct->vtbl = &DAT_142ede5b0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223be90 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223be90* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed9db0);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_14223be90* cls = (ClassObj_14223be90*)heap->Alloc(0x68, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142ede610;
        cls->s0 = (const char*)&DAT_142dd2024;
        cls->s1 = "reflect";
        cls->s2 = "repeat";
    }
    return result;
}
}   // namespace f4m_14223be90

// @f4 0x14223bfa0
namespace f4m_14223bfa0 {
struct MemoryHeap_14223bfa0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223bfa0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223bfa0 {
    uint8_t unk00[0x30];
    MemoryHeap_14223bfa0* heap;
};

struct ClassTraitsObj_14223bfa0 {
    void* vtbl;
};

struct InstanceTraitsObj_14223bfa0 {
    void* vtbl;
};

struct ClassObj_14223bfa0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* s0;
    const char* s1;
    const char* s2;
};

struct PickableClassTraits_14223bfa0 {
    ClassTraitsObj_14223bfa0* pV;
    PickableClassTraits_14223bfa0(ClassTraitsObj_14223bfa0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed9e10;
extern uint8_t DAT_142ede0a0;
extern uint8_t DAT_142ede100;
void FUN_142166e80(ClassTraitsObj_14223bfa0* self, VM_14223bfa0& vm, const void* ci);
InstanceTraitsObj_14223bfa0* FUN_142166ee0(void* mem, VM_14223bfa0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_14223bfa0* ct, InstanceTraitsObj_14223bfa0* it);
void FUN_14205f840(ClassObj_14223bfa0* self, ClassTraitsObj_14223bfa0& ct);
}

// src: PC_PDB_2019 0x14223bfa0
PickableClassTraits_14223bfa0 MakeClassTraits_14223bfa0(VM_14223bfa0& vm) {
    MemoryHeap_14223bfa0* heap = vm.heap;
    ClassTraitsObj_14223bfa0* ct = (ClassTraitsObj_14223bfa0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed9e10);
        ct->vtbl = &DAT_142ede0a0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223bfa0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223bfa0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed9e10);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_14223bfa0* cls = (ClassObj_14223bfa0*)heap->Alloc(0x68, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142ede100;
        cls->s0 = "always";
        cls->s1 = "auto";
        cls->s2 = "never";
    }
    return result;
}
}   // namespace f4m_14223bfa0
