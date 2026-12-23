// src/f4staging/f4blk_142150000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142156460
namespace f4m_142156460 {
// src: PC_PDB_2019 0x142156460
namespace Scaleform { namespace GFx {

class ASString { public: void* pNode; };

namespace AS3 {

struct ThunkInfo;
class Object;

class Class
{
public:
    Object& GetPrototype();
};

namespace Classes { namespace fl { class int_; class uint; } }

struct StringManagerHolder_142156460
{
    char pad[0x78];
    ASString Builtin; // +0x78
};

class VM
{
public:
    void* vtbl;
    void* pad08;
    StringManagerHolder_142156460* pStrings; // +0x10
    Classes::fl::int_& FUN_1420a33a0() const; // GetClassSInt
};

class Value
{
public:
    unsigned int Flags;
    void* Bonus;
    Object* pObj;
    void* pad18;
    unsigned int GetKind() const { return Flags & 0x1f; }
    bool IsObject() const { switch (GetKind()) { case 12: case 13: case 14: case 15: return true; default: break; } return false; }
    Object* GetObject() const { return pObj; }
    void Assign(const ASString& v);
};

namespace InstanceTraits { namespace fl {
class int_
{
public:
    static void AS3toString(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
    static void toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv);
};

void int_::toStringProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc, const Value* argv)
{
    if (_this.IsObject() && _this.GetObject() == &((Class&)vm.FUN_1420a33a0()).GetPrototype())
        result.Assign(vm.pStrings->Builtin);
    else
        AS3toString(ti, vm, _this, result, argc, argv);
}
} }

} } }
}   // namespace f4m_142156460

// @f4 0x1421565e0
namespace f4m_1421565e0 {
void FUN_142156460();

void FUN_1421565e0(void)
{
    FUN_142156460();
    return;
}
}   // namespace f4m_1421565e0

// @f4 0x1421565f0
namespace f4m_1421565f0 {
// src: PC_PDB_2019 0x1421565f0

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;
class VM;
class Object;
class Class;

class Value;

extern "C" Class* FUN_1420a33a0(VM* vm);
extern "C" void FUN_1420c6890(Value* self);

class Value {
public:
    union VU {
        unsigned long long q[2];
        int i;
    };

    unsigned int Flags;
    unsigned char pad04[4];
    unsigned long long Bonus;
    VU value;

    int GetKind() const { return Flags & 0x1f; }
    bool IsWeakRef() const {
        unsigned int hi = Flags >> 9;
        return (hi & 1) != 0;
    }

    Value& operator=(int v) {
        if (GetKind() > 9) {
            if (IsWeakRef()) ReleaseWeakRef();
            else FUN_1420c6890(this);
        }
        Flags &= ~((unsigned int)0x1f);
        Flags |= 2;
        VU tmp;
        tmp.i = v;
        value = tmp;
        return *this;
    }

private:
    void ReleaseWeakRef();
};

class Class {
public:
    Object& GetPrototype();
};

namespace InstanceTraits {
namespace fl {

class int_ {
public:
    static void valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self, Value& result, unsigned int argc, const Value* argv);
    static void AS3valueOf(const ThunkInfo& ti, VM& vm, const Value& self, Value& result, unsigned int argc, const Value* argv);
};

void int_::valueOfProto(const ThunkInfo& ti, VM& vm, const Value& self, Value& result, unsigned int argc, const Value* argv)
{
    switch (self.GetKind()) {
    case 12: case 13: case 14: case 15:
        break;
    default:
        goto fallback;
    }
    void* boxed = (void*)self.value.q[0];
    if (boxed != (void*)&FUN_1420a33a0(&vm)->GetPrototype())
        goto fallback;
    result = 0;
    return;
fallback:
    AS3valueOf(ti, vm, self, result, argc, argv);
}

} // namespace fl
} // namespace InstanceTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421565f0

// @f4 0x1421566c0
namespace f4m_1421566c0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e1e8;
extern void (*DAT_14657e1e0)(uint64_t, void*, Object*, void*);

void FUN_1421566c0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e1e0(DAT_14657e1e8 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421566c0

// @f4 0x142156f20
namespace f4m_142156f20 {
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
class __multiple_inheritance Error;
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

extern "C" void (Instances::fl::Error::*DAT_14657d450)(long&);

// src: PC_PDB_2019 0x142156f20
template<>
void ThunkFunc0<Instances::fl::Error, 0, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl::Error* instance = reinterpret_cast<Instances::fl::Error*>(obj.GetObject());
    (instance->*DAT_14657d450)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_142156f20
