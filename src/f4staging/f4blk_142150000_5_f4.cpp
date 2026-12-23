// src/f4staging/f4blk_142150000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142155c10
namespace f4m_142155c10 {
// src: PC_PDB_2019 0x142155c10
// Scaleform AS3 thunk for Math method 0 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142155c10)(double& result, double a0);
extern MathMethod142155c10 DAT_14657d960;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 0, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d960)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142155c10

// @f4 0x142155cf0
namespace f4m_142155cf0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebe000;
extern void* DAT_142ebfc60[];
extern void* DAT_142ebfbe0[];
extern void* DAT_142ebfcc0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Catch.
class Catch : public InstanceTraits::CTraits {
public:
    Catch(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ebfbe0;
        traitsType = 16;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Catch.
class Catch : public Class {
public:
    Catch(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ebfcc0;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Catch.
class Catch : public ClassTraits::Traits {
public:
    Catch(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ebfc60;
        traitsType = 16;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Catch.  src: PC_PDB_2019 0x142155cf0
Pickable<Traits> Catch::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Catch(vm, DAT_142ebe000));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Catch(vm, DAT_142ebe000));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Catch(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142155cf0

// @f4 0x142155df0
namespace f4m_142155df0 {
// src: PC_PDB_2019 0x142155df0
// Scaleform AS3 thunk for Math method 1 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142155df0)(double& result, double a0);
extern MathMethod142155df0 DAT_14657d970;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 1, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d970)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142155df0

// @f4 0x142155ed0
namespace f4m_142155ed0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebc988;
extern void* DAT_142ec1300[];
extern void* DAT_142ec1280[];
extern void* DAT_142ec1360[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Date.
class Date : public InstanceTraits::CTraits {
public:
    Date(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec1280;
        traitsType = 8;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Date.
class Date : public Class {
public:
    Date(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142ec1360;
    }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Date.
class Date : public ClassTraits::Traits {
public:
    Date(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec1300;
        traitsType = 8;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Date.  src: PC_PDB_2019 0x142155ed0
Pickable<Traits> Date::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Date(vm, DAT_142ebc988));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Date(vm, DAT_142ebc988));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Date(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142155ed0
