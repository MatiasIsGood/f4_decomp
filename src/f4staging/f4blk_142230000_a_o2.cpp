// src/f4staging/f4blk_142230000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14223a060
namespace f4m_14223a060 {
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

struct ThunkInfo_14223a060 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14223a060 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14223a060 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double, double, double, double, double, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14223a060 DAT_146580140;

struct UnboxArgV0_14223a060 {
    VM_14223a060* vm;
    Scaleform::GFx::AS3::Value* result;
    UnboxArgV0_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res) : vm(&a_vm), result(&a_res) {}
};
struct UnboxArgV1_14223a060 : public UnboxArgV0_14223a060 {
    double v1;
    UnboxArgV1_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1) : UnboxArgV0_14223a060(a_vm, a_res), v1(d1) {
        if (argc > 0) { argv[0].Convert2Number(v1); }
    }
};
struct UnboxArgV2_14223a060 : public UnboxArgV1_14223a060 {
    double v2;
    UnboxArgV2_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2) : UnboxArgV1_14223a060(a_vm, a_res, argc, argv, d1), v2(d2) {
        if (!a_vm.ExceptionThrown && argc > 1) { argv[1].Convert2Number(v2); }
    }
};
struct UnboxArgV3_14223a060 : public UnboxArgV2_14223a060 {
    double v3;
    UnboxArgV3_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3) : UnboxArgV2_14223a060(a_vm, a_res, argc, argv, d1, d2), v3(d3) {
        if (!a_vm.ExceptionThrown && argc > 2) { argv[2].Convert2Number(v3); }
    }
};
struct UnboxArgV4_14223a060 : public UnboxArgV3_14223a060 {
    double v4;
    UnboxArgV4_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4) : UnboxArgV3_14223a060(a_vm, a_res, argc, argv, d1, d2, d3), v4(d4) {
        if (!a_vm.ExceptionThrown && argc > 3) { argv[3].Convert2Number(v4); }
    }
};
struct UnboxArgV5_14223a060 : public UnboxArgV4_14223a060 {
    double v5;
    UnboxArgV5_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5) : UnboxArgV4_14223a060(a_vm, a_res, argc, argv, d1, d2, d3, d4), v5(d5) {
        if (!a_vm.ExceptionThrown && argc > 4) { argv[4].Convert2Number(v5); }
    }
};
struct UnboxArgV6_14223a060 : public UnboxArgV5_14223a060 {
    double v6;
    UnboxArgV6_14223a060(VM_14223a060& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double d1, double d2, double d3, double d4, double d5, double d6) : UnboxArgV5_14223a060(a_vm, a_res, argc, argv, d1, d2, d3, d4, d5), v6(d6) {
        if (!a_vm.ExceptionThrown && argc > 5) { argv[5].Convert2Number(v6); }
    }
};

// src: PC_PDB_2019 0x14223a060
void FUN_14223a060(
    const void*,
    VM_14223a060& vm,
    const ThunkInfo_14223a060& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArgV6_14223a060 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900(), FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580140.adj;
        DAT_146580140.fn(self, *args.result, args.v1, args.v2, args.v3, args.v4, args.v5, args.v6);
    }
}
}   // namespace f4m_14223a060

// @f4 0x14223a240
namespace f4m_14223a240 {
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

void FUN_142244c80(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580328;
extern void (*DAT_146580320)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_14223a240(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_142244c80(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_146580320(data + DAT_146580328, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223a240

// @f4 0x14223a5e0
namespace f4m_14223a5e0 {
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
extern int32_t DAT_146580a78;
extern void (*DAT_146580a70)(uint64_t target, void* context, uint32_t flag);

void FUN_14223a5e0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580a70(target + DAT_146580a78, context, flag);
}
}   // namespace f4m_14223a5e0

// @f4 0x14223a640
namespace f4m_14223a640 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class Value {
public:
    bool Convert2Boolean() const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_display {
class ObjectBase { public: virtual ~ObjectBase(); };
class ArrayBase { public: virtual ~ArrayBase(); };
class Bitmap : public ObjectBase, public ArrayBase {
};
}}
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern void (Instances::fl_display::Bitmap::*DAT_14657f920)(const Value& result, bool a0);   // Method

// src: PC_PDB_2019 0x14223a640
template <>
void ThunkFunc1<Instances::fl_display::Bitmap, 5, const Value, bool>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    Instances::fl_display::Bitmap* self = static_cast<Instances::fl_display::Bitmap*>(obj.GetObject());
    bool a0 = false;
    if (argc > 0)
        a0 = argv[0].Convert2Boolean();
    if (!vm.IsException())
        (self->*DAT_14657f920)(result, a0);
}
}   // namespace f4m_14223a640

// @f4 0x14223a6a0
namespace f4m_14223a6a0 {
struct MemoryHeap_14223a6a0 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_14223a6a0*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_14223a6a0 {
    uint8_t unk00[0x30];
    MemoryHeap_14223a6a0* heap;
};

struct ClassTraitsObj_14223a6a0 {
    void* vtbl;
};

struct InstanceTraitsObj_14223a6a0 {
    void* vtbl;
};

struct ClassObj_14223a6a0 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_14223a6a0 {
    ClassTraitsObj_14223a6a0* pV;
    PickableClassTraits_14223a6a0(ClassTraitsObj_14223a6a0* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ed9930;
extern uint8_t DAT_142edd5a0;
extern uint8_t DAT_142edd600;
void FUN_142166e80(ClassTraitsObj_14223a6a0* self, VM_14223a6a0& vm, const void* ci);
InstanceTraitsObj_14223a6a0* FUN_142166ee0(void* mem, VM_14223a6a0& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_14223a6a0* ct, InstanceTraitsObj_14223a6a0* it);
void FUN_14205f840(ClassObj_14223a6a0* self, ClassTraitsObj_14223a6a0& ct);
}

// src: PC_PDB_2019 0x14223a6a0
PickableClassTraits_14223a6a0 MakeClassTraits_14223a6a0(VM_14223a6a0& vm) {
    MemoryHeap_14223a6a0* heap = vm.heap;
    ClassTraitsObj_14223a6a0* ct = (ClassTraitsObj_14223a6a0*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ed9930);
        ct->vtbl = &DAT_142edd5a0;
    } else {
        ct = 0;
    }
    PickableClassTraits_14223a6a0 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_14223a6a0* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ed9930);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_14223a6a0* cls = (ClassObj_14223a6a0*)heap->Alloc(0x70, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142edd600;
        cls->f0 = "horizontal";
        cls->f1 = "none";
        cls->f2 = "normal";
        cls->f3 = "vertical";
    }
    return result;
}
}   // namespace f4m_14223a6a0

// @f4 0x14223a7b0
namespace f4m_14223a7b0 {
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
extern const ClassInfo DAT_142ed9990;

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
extern const void* const DAT_142edcb30[];
extern const void* const DAT_142edcb90[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class GradientType : public Traits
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
class GradientType : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    GradientType(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edcb30;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class GradientTypeClass : public Class
{
public:
    __declspec(nothrow) explicit GradientTypeClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142edcb90;
        linear = "linear";
        radial = "radial";
    }

private:
    const char* linear;
    const char* radial;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a7b0
Pickable<Traits> GradientType::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(GradientType), 0)) GradientType(vm, DAT_142ed9990));
    InstanceTraits::fl_display::GradientType* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::GradientType), 0)) InstanceTraits::fl_display::GradientType;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ed9990) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(GradientTypeClass), 0)) GradientTypeClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223a7b0

// @f4 0x14223a8b0
namespace f4m_14223a8b0 {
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
extern const ClassInfo DAT_142ed9a80;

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
extern const void* const DAT_142edafe0[];
extern const void* const DAT_142edb040[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_display
{
class ActionScriptVersion : public Traits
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
class ActionScriptVersion : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ActionScriptVersion(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142edafe0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class ActionScriptVersionClass : public Class
{
public:
    __declspec(nothrow) explicit ActionScriptVersionClass(ClassTraits::Traits& traits) : Class(traits)
    {
        major = 2;
        VirtualTable = DAT_142edb040;
        minor = 3;
    }

private:
    int major;
    int minor;
};
}

namespace ClassTraits
{
namespace fl_display
{
// src: PC_PDB_2019 0x14223a8b0
Pickable<Traits> ActionScriptVersion::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ActionScriptVersion), 0)) ActionScriptVersion(vm, DAT_142ed9a80));
    InstanceTraits::fl_display::ActionScriptVersion* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_display::ActionScriptVersion), 0)) InstanceTraits::fl_display::ActionScriptVersion;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ed9a80) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ActionScriptVersionClass), 0)) ActionScriptVersionClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14223a8b0

// @f4 0x14223a9b0
namespace f4m_14223a9b0 {
extern "C" int32_t DAT_146580158;
extern "C" void (*DAT_146580150)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14223a9b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580150(DAT_146580158 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14223a9b0

// @f4 0x14223ac50
namespace f4m_14223ac50 {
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

void FUN_142244300(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_146580338;
extern void (*DAT_146580330)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_14223ac50(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_142244300(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_146580330(data + DAT_146580338, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_14223ac50

// @f4 0x14223acd0
namespace f4m_14223acd0 {
// src: PC_PDB_2019 0x14223acd0
// Scaleform AS3 thunk for BitmapData method 28 (int and int arguments, returns a value): unboxes the arguments (defaults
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
class __multiple_inheritance BitmapData;
}
}

class Value;

typedef void (Instances::fl_display::BitmapData::*BitmapDataMethod14223acd0)(Value& result, long a0, long a1);
extern BitmapDataMethod14223acd0 DAT_14657faf0;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Instances::fl_display::BitmapData, 28, const Value, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_display::BitmapData* self = reinterpret_cast<Instances::fl_display::BitmapData*>(obj.GetObject());
    UnboxArgV2<const Value, long, long> args(
        vm, result, argc, argv,
        DefArgs2<long, long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_14657faf0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_14223acd0

// @f4 0x14223ae30
namespace f4m_14223ae30 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580168;
extern void (*DAT_146580160)(uint64_t, void*, Object*, void*);

void FUN_14223ae30(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580160(DAT_146580168 + object->unknown010, value, object, value);
}
}   // namespace f4m_14223ae30
