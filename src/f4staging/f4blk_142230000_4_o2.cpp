// src/f4staging/f4blk_142230000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142234200
namespace f4m_142234200 {
extern bool (*DAT_14657ff00)(void* self, bool* out, void* a0);
extern int DAT_14657ff08;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };
struct TypeInfo { char pad[1]; };
extern TypeInfo DAT_142ed8680;

class Value
{
public:
    Value() throw() : Flags(0), Bonus(0) {}
    ~Value() throw()
    {
        if (IsRefCounted())
            Release();
    }
    enum KindType { kNamespace = 9 };
    KindType GetKind() const { return KindType(Flags & 0x1F); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags >> 9) & 1; }
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890() throw();
    void AssignUnsafe(bool b) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe1) | 1;
        v.BValue = b;
        value = v;
    }

    union VU
    {
        bool BValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
private:
    void ReleaseWeakRef() throw();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value) throw();
}

namespace Instances { namespace fl_display { class DisplayObject; } }

template <class Obj, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

struct UnboxArgV1_bool_DO
{
    UnboxArgV1_bool_DO(VM& v, Value& res, unsigned argc, const Value* argv) throw()
        : vm(&v), result(&res), r(false), a0(0)
    {
        if (argc > 0)
        {
            Value t;
            Impl::CoerceInternal(v, DAT_142ed8680, t, argv[0]);
            a0 = t.value.VObj[0];
        }
    }
    VM* vm;
    Value* result;
    bool r;
    void* a0;
};

// src: PC_PDB_2019 0x142234200
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 58, bool, Instances::fl_display::DisplayObject*>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* self = obj.value.VObj[0];
    UnboxArgV1_bool_DO a(vm, result, argc, argv);
    if (!vm.HandleException)
        DAT_14657ff00((char*)self + DAT_14657ff08, &a.r, a.a0);
    if (!a.vm->HandleException)
    {
        a.result->AssignUnsafe(a.r);
    }
}

}}}
}   // namespace f4m_142234200

// @f4 0x142234510
namespace f4m_142234510 {
extern "C" int32_t DAT_146580028;
extern "C" void (*DAT_146580020)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142234510(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580020(DAT_146580028 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142234510

// @f4 0x142234620
namespace f4m_142234620 {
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
class Sprite : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Sprite::*DAT_146580840)(Value& result, long a0);

// src: PC_PDB_2019 0x142234620
template <>
void ThunkFunc1<Instances::fl_display::Sprite, 13, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::Sprite* obj = static_cast<Instances::fl_display::Sprite*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580840)(args.Result, args.a0);
}
}   // namespace f4m_142234620
