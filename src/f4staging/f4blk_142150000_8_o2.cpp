// src/f4staging/f4blk_142150000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142158730
namespace f4m_142158730 {
extern "C" int32_t DAT_14657da58;
extern "C" void (*DAT_14657da50)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142158730(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657da50(DAT_14657da58 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142158730

// @f4 0x1421588c0
namespace f4m_1421588c0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;

namespace Instances
{
namespace fl
{
class __multiple_inheritance RegExp;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

private:
    char fieldsBeforeException[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return value.VS.first.VObj; }

    void AssignUnsafe(const long& number)
    {
        const unsigned long oldFlags = Flags;
        const long input = number;
        SetKind(oldFlags, kInt);
        value = VU(input);
    }

private:
    enum Kind { kInt = 2, kKindMask = 0x1f };

    void SetKind(unsigned long flags, Kind kind)
    {
        const unsigned long otherFlags = flags & ~static_cast<unsigned long>(kKindMask);
        Flags = otherFlags | kind;
    }

    union V1U
    {
        long VInt;
        Object* VObj;

    };
    struct VStruct
    {
        V1U first;
        uint64_t second;

    };
    union VU
    {
        VStruct VS;

        explicit VU(long number) { VS.first.VInt = number; }
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class R>
struct ThunkResult
{
    VM& vm;
    Value& result;
    R value;

    ThunkResult(VM& vm, Value& result) : vm(vm), result(result), value() {}

    void Commit()
    {
        if (!vm.IsException())
        {
            result.AssignUnsafe(value);
        }
    }
};

template<class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl::RegExp::*DAT_14657dc00)(long&);

// src: PC_PDB_2019 0x1421588c0
template<>
void ThunkFunc0<Instances::fl::RegExp, 4, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl::RegExp* instance = reinterpret_cast<Instances::fl::RegExp*>(obj.GetObject());
    (instance->*DAT_14657dc00)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421588c0

// @f4 0x142158930
namespace f4m_142158930 {
extern "C" int32_t DAT_14657d498;
extern "C" void (*DAT_14657d490)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142158930(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657d490(DAT_14657d498 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142158930

// @f4 0x142158be0
namespace f4m_142158be0 {
extern "C" int32_t DAT_14657da68;
extern "C" void (*DAT_14657da60)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142158be0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657da60(DAT_14657da68 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142158be0

// @f4 0x142158c00
namespace f4m_142158c00 {
// src: PC_PDB_2019 0x142158c00
// Scaleform AS3 thunk for RegExp method 5 (one int argument, result written straight into the result value):
// unboxes the receiver and the argument (0 when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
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

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Instances
{
namespace fl
{
class __multiple_inheritance RegExp;
}
}

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv) : UnboxArgV0<R>(avm, aresult), a0(0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl::RegExp::*RegExpMethod142158c00)(Value& result, long a0);
extern RegExpMethod142158c00 DAT_14657dc10;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl::RegExp, 5, const Value, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl::RegExp* self = reinterpret_cast<Instances::fl::RegExp*>(obj.GetObject());
    UnboxArgV1<const Value, long> args(vm, result, argc, argv);
    if (!vm.IsException())
        (self->*DAT_14657dc10)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142158c00

// @f4 0x142158c70
namespace f4m_142158c70 {
extern "C" int32_t DAT_14657d958;
extern "C" void (*DAT_14657d950)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142158c70(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657d950(DAT_14657d958 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142158c70

// @f4 0x142158c90
namespace f4m_142158c90 {
extern void (*DAT_14657da70)(void* self, double* out);
extern int DAT_14657da78;
extern "C" double FUN_1421ae900();

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace Classes { namespace fl { class Math; } }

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

struct UnboxArgV0_double
{
    UnboxArgV0_double(VM& v, Value& res) throw() : vm(&v), result(&res), r(FUN_1421ae900()) {}
    VM* vm;
    Value* result;
    double r;
};

// src: PC_PDB_2019 0x142158c90
template <>
void ThunkFunc0<Classes::fl::Math, 17, double>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned, const Value*)
{
    void* self = obj.value.VObj[0];
    UnboxArgV0_double a(vm, result);
    DAT_14657da70((char*)self + DAT_14657da78, &a.r);
    if (!a.vm->HandleException)
    {
        Value::VU v;
        v.NValue = a.r;
        Value& res = *a.result;
        uint32_t f = res.Flags;
        res.value.NValue = v.NValue;
        res.Flags = (f & 0xffffffe4) | 4;
        res.value = v;
    }
}
}   // namespace f4m_142158c90
