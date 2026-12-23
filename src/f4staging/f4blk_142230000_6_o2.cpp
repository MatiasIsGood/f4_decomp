// src/f4staging/f4blk_142230000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142236040
namespace f4m_142236040 {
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
extern const ClassInfo DAT_142ed80e0;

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
extern const void* const DAT_142edb960[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class BlendMode : public Traits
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
class BlendMode : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    BlendMode(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edb960;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_display
{
class BlendMode
{
    friend class ClassTraits::fl_display::BlendMode;

private:
    __declspec(nothrow) explicit BlendMode(ClassTraits::Traits& traits);

    char ClassState[0xc0];
};
}
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x142236040
Pickable<Traits> BlendMode::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(BlendMode), 0)) BlendMode(vm, DAT_142ed80e0));
    InstanceTraits::fl_display::BlendMode* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::BlendMode), 0)) InstanceTraits::fl_display::BlendMode;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ed80e0) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_display::BlendMode), 0)) Classes::fl_display::BlendMode(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142236040

// @f4 0x142236120
namespace f4m_142236120 {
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

void FUN_1422444f0(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580068;
extern void (*DAT_146580060)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_142236120(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_1422444f0(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_146580060(data + DAT_146580068, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_142236120

// @f4 0x142236560
namespace f4m_142236560 {
extern "C" int32_t DAT_1465800c8;
extern "C" void (*DAT_1465800c0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_142236560(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_1465800c0(DAT_1465800c8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_142236560

// @f4 0x142236680
namespace f4m_142236680 {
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
extern int32_t DAT_146580728;
extern void (*DAT_146580720)(uint64_t target, void* context, uint32_t flag);

void FUN_142236680(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580720(target + DAT_146580728, context, flag);
}
}   // namespace f4m_142236680

// @f4 0x142236890
namespace f4m_142236890 {
// src: PC_PDB_2019 0x142236890
// Scaleform AS3 thunk for DisplayObjectContainer method 19 (int and int arguments, returns a value): unboxes the arguments (defaults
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
class __multiple_inheritance DisplayObjectContainer;
}
}

class Value;

typedef void (Instances::fl_display::DisplayObjectContainer::*DisplayObjectContainerMethod142236890)(Value& result, long a0, long a1);
extern DisplayObjectContainerMethod142236890 DAT_146580070;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_display::DisplayObjectContainer, 19, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::DisplayObjectContainer* self = reinterpret_cast<Instances::fl_display::DisplayObjectContainer*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146580070)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142236890

// @f4 0x142236b10
namespace f4m_142236b10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465800d8;
extern void (*DAT_1465800d0)(uint64_t, void*, Object*, void*);

void FUN_142236b10(int32_t first, void* second, Object* object, void* value)
{
    DAT_1465800d0(DAT_1465800d8 + object->unknown010, value, object, value);
}
}   // namespace f4m_142236b10

// @f4 0x142236c50
namespace f4m_142236c50 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142ed8890;
extern const void* const DAT_142edd340[];
extern const void* const DAT_142edd3a0[];
extern const void* const DAT_142ebe630[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142edd340;
    }
    static Pickable<InterpolationMethod> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_display {
class InterpolationMethod;
}}

namespace Classes { namespace fl_display {
class InterpolationMethod
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINEAR_RGB;
    const char* RGB;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    InterpolationMethod(ClassTraits::fl_display::InterpolationMethod& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142edd3a0;
        LINEAR_RGB = "linearRGB";
        RGB = (const char*)DAT_142ebe630;
    }
};
}}

}}}

// src: PC_PDB_2019 0x142236c50
Pickable<ClassTraits::fl_display::InterpolationMethod> ClassTraits::fl_display::InterpolationMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<InterpolationMethod> ctr(new (mh) InterpolationMethod(vm, DAT_142ed8890));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_display::InterpolationMethod> itr(static_cast<InstanceTraits::fl_display::InterpolationMethod*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142ed8890) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_display::InterpolationMethod> cl(new (mh) Classes::fl_display::InterpolationMethod(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142236c50
