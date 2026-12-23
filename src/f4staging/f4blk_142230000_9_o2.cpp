// src/f4staging/f4blk_142230000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1422395e0
namespace f4m_1422395e0 {
extern "C" int32_t DAT_14657fac8;
extern "C" void (*DAT_14657fac0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1422395e0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657fac0(DAT_14657fac8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1422395e0

// @f4 0x142239670
namespace f4m_142239670 {
// FUN_142239670: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146580210 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_146580210)(ScriptValue& result, double first, double second);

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

void FUN_142239670(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146580210)(values.result, values.first, values.second);
}
}   // namespace f4m_142239670

// @f4 0x1422397f0
namespace f4m_1422397f0 {
namespace Scaleform
{
	namespace GFx
	{
		double FUN_1421ae900();  // NumberUtil::POSITIVE_INFINITY

		namespace AS3
		{
			struct ThunkInfo;
			namespace Instances { namespace fl_display { class DisplayObject; } }

			class CheckResult
			{
			public:
				CheckResult(bool r) : Result(r) {}
				bool Result;
			};

			class VM
			{
			public:
				bool IsException() const { return HandleException; }

				uint8_t unk00[0xA8];
				bool HandleException;  // A8
			};

			class Value
			{
			public:
				CheckResult Convert2Number(double& result) const;

				uint32_t Flags;  // 00
				void* Bonus;     // 08
				void* pObject;   // 10
				void* unk18;     // 18
			};

			template <class T1>
			struct DefArgs1
			{
				DefArgs1(T1 a1) : _1(a1) {}
				T1 _1;
			};

			template <class R, class A1>
			class UnboxArgV1
			{
			public:
				UnboxArgV1(VM& a_vm, Value& a_result, unsigned argc, const Value* argv, const DefArgs1<A1>& defaults) : vm(a_vm), result(a_result), _1(defaults._1)
				{
					if (argc > 0)
						argv[0].Convert2Number(_1);
				}

				VM& vm;         // 00
				Value& result;  // 08
				A1 _1;          // 10
			};

			template <class T, size_t N, class R, class A1>
			struct ThunkFunc1
			{
				static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
			};
		}
	}
}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern int32_t DAT_14657fd48;
extern void (*DAT_14657fd40)(void* self, Value& result, double a1);

// src: PC_PDB_2019 0x1422397f0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 30, const Value, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
	char* self = static_cast<char*>(obj.pObject);
	UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(FUN_1421ae900()));
	if (!vm.IsException())
		DAT_14657fd40(self + DAT_14657fd48, args.result, args._1);
}
}   // namespace f4m_1422397f0

// @f4 0x142239880
namespace f4m_142239880 {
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

extern void (Instances::fl_display::Stage::*DAT_146580a50)(Value& result, long a0);

// src: PC_PDB_2019 0x142239880
template <>
void ThunkFunc1<Instances::fl_display::Stage, 32, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580a50)(args.Result, args.a0);
}
}   // namespace f4m_142239880

// @f4 0x1422398f0
namespace f4m_1422398f0 {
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

struct ThunkInfo_1422398f0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422398f0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422398f0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422398f0 DAT_146580130;

struct UnboxArgV0_1422398f0 {
    VM_1422398f0* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_1422398f0 : public UnboxArgV0_1422398f0 {
    double v1;
    UnboxArgV1_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_1422398f0(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_1422398f0 : public UnboxArgV1_1422398f0 {
    double v2;
    UnboxArgV2_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_1422398f0(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_1422398f0 : public UnboxArgV2_1422398f0 {
    double v3;
    UnboxArgV3_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_1422398f0(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_1422398f0 : public UnboxArgV3_1422398f0 {
    double v4;
    UnboxArgV4_1422398f0(VM_1422398f0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_1422398f0(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};

// src: PC_PDB_2019 0x1422398f0
void FUN_1422398f0(
    const void*,
    VM_1422398f0& vm,
    const ThunkInfo_1422398f0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV4_1422398f0 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580130.adj;
        DAT_146580130.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4);
    }
}
}   // namespace f4m_1422398f0

// @f4 0x142239b60
namespace f4m_142239b60 {
extern "C" int32_t DAT_14657fad8;
extern "C" void (*DAT_14657fad0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142239b60(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657fad0(DAT_14657fad8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142239b60

// @f4 0x142239b80
namespace f4m_142239b80 {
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
extern int32_t DAT_146580598;
extern void (*DAT_146580590)(uint64_t target, void* context, uint32_t flag);

void FUN_142239b80(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580590(target + DAT_146580598, context, flag);
}
}   // namespace f4m_142239b80

// @f4 0x142239be0
namespace f4m_142239be0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580318;
extern void (*DAT_146580310)(uint64_t, void*, Object*, void*);

void FUN_142239be0(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580310(DAT_146580318 + object->unknown010, value, object, value);
}
}   // namespace f4m_142239be0

// @f4 0x142239c00
namespace f4m_142239c00 {
// FUN_142239c00: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146580220 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_146580220)(ScriptValue& result, double first, double second);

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

void FUN_142239c00(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146580220)(values.result, values.first, values.second);
}
}   // namespace f4m_142239c00

// @f4 0x142239f50
namespace f4m_142239f50 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;

class Value {
public:
    unsigned long Flags;
    void* Bonus;
    void* VObj;
};

namespace Instances {
namespace fl_display {

class BaseA {
public:
    virtual ~BaseA();
};

class BaseB {
public:
    virtual ~BaseB();
};

class MovieClip : public BaseA, public BaseB {
public:
};

}  // namespace fl_display
}  // namespace Instances

typedef void (Instances::fl_display::MovieClip::*MovieClipMethod)(Value&, unsigned int, const Value*);

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

extern Scaleform::GFx::AS3::MovieClipMethod DAT_1465805a0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <typename T, int N, typename R, typename A1, typename A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM&, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142239f50
template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 12, Value, unsigned int, const Value*>::Func(
    const ThunkInfo&,
    VM&,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    (static_cast<Instances::fl_display::MovieClip*>(obj.VObj)->*DAT_1465805a0)(result, argc, argv);
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142239f50
