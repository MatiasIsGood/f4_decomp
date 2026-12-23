// src/f4staging/f4blk_142290000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x14229c160
namespace f4m_14229c160 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c160)

struct Heap_14229c160 {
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

struct VM_14229c160 {
    uint64_t f0[6];
    Heap_14229c160* MHeap;
};

struct Traits_14229c160 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c160 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c160 {
    uint8_t data[80];
};

struct Pickable_14229c160 {
    Traits_14229c160* p;
    Pickable_14229c160(Traits_14229c160* q) : p(q) {}
    Pickable_14229c160(const Pickable_14229c160& o) : p(o.p) {}
};

extern "C" void* DAT_142ee1ca0;
extern "C" void* DAT_142ee24d0;
extern "C" void FUN_142166e80(Traits_14229c160* t, VM_14229c160* vm, void* ci);
extern "C" InstTraits_14229c160* FUN_142166960(InstTraits_14229c160* t, VM_14229c160* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14229c160* t, InstTraits_14229c160* it);
extern "C" void FUN_14205f840(Ctor_14229c160* c, Traits_14229c160* t);

Pickable_14229c160 FUN_14229c160(VM_14229c160& vm) {
    Heap_14229c160* heap = vm.MHeap;
    Traits_14229c160* mem = static_cast<Traits_14229c160*>(heap->Alloc(0xd0, 0));
    Pickable_14229c160 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ee1ca0), mem->vftable = &DAT_142ee24d0, mem) : nullptr);
    InstTraits_14229c160* mem2 = static_cast<InstTraits_14229c160*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ee1ca0) : nullptr);
    Ctor_14229c160* mem3 = static_cast<Ctor_14229c160*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c160

// @f4 0x14229c4b0
namespace f4m_14229c4b0 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c4b0)

struct Heap_14229c4b0 {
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

struct VM_14229c4b0 {
    uint64_t f0[6];
    Heap_14229c4b0* MHeap;
};

struct Traits_14229c4b0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c4b0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c4b0 {
    uint8_t data[80];
};

struct Pickable_14229c4b0 {
    Traits_14229c4b0* p;
    Pickable_14229c4b0(Traits_14229c4b0* q) : p(q) {}
    Pickable_14229c4b0(const Pickable_14229c4b0& o) : p(o.p) {}
};

extern "C" void* DAT_142ee1d00;
extern "C" void* DAT_142ee2530;
extern "C" void FUN_142166e80(Traits_14229c4b0* t, VM_14229c4b0* vm, void* ci);
extern "C" InstTraits_14229c4b0* FUN_142166960(InstTraits_14229c4b0* t, VM_14229c4b0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14229c4b0* t, InstTraits_14229c4b0* it);
extern "C" void FUN_14205f840(Ctor_14229c4b0* c, Traits_14229c4b0* t);

Pickable_14229c4b0 FUN_14229c4b0(VM_14229c4b0& vm) {
    Heap_14229c4b0* heap = vm.MHeap;
    Traits_14229c4b0* mem = static_cast<Traits_14229c4b0*>(heap->Alloc(0xd0, 0));
    Pickable_14229c4b0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ee1d00), mem->vftable = &DAT_142ee2530, mem) : nullptr);
    InstTraits_14229c4b0* mem2 = static_cast<InstTraits_14229c4b0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ee1d00) : nullptr);
    Ctor_14229c4b0* mem3 = static_cast<Ctor_14229c4b0*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c4b0

// @f4 0x14229c590
namespace f4m_14229c590 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580cf8;
extern void (*DAT_146580cf0)(uint64_t, void*, Object*, void*);

void FUN_14229c590(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580cf0(DAT_146580cf8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229c590

// @f4 0x14229c690
namespace f4m_14229c690 {
// src: PC_PDB_2019 0x1422143c0 (twin 0x14229c690)

struct Heap_14229c690 {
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

struct VM_14229c690 {
    uint64_t f0[6];
    Heap_14229c690* MHeap;
};

struct Traits_14229c690 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14229c690 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14229c690 {
    uint8_t data[80];
};

struct Pickable_14229c690 {
    Traits_14229c690* p;
    Pickable_14229c690(Traits_14229c690* q) : p(q) {}
    Pickable_14229c690(const Pickable_14229c690& o) : p(o.p) {}
};

extern "C" void* DAT_142ee12b0;
extern "C" void* DAT_142ee2590;
extern "C" void FUN_142166e80(Traits_14229c690* t, VM_14229c690* vm, void* ci);
extern "C" InstTraits_14229c690* FUN_142166960(InstTraits_14229c690* t, VM_14229c690* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14229c690* t, InstTraits_14229c690* it);
extern "C" void FUN_14205f840(Ctor_14229c690* c, Traits_14229c690* t);

Pickable_14229c690 FUN_14229c690(VM_14229c690& vm) {
    Heap_14229c690* heap = vm.MHeap;
    Traits_14229c690* mem = static_cast<Traits_14229c690*>(heap->Alloc(0xd0, 0));
    Pickable_14229c690 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ee12b0), mem->vftable = &DAT_142ee2590, mem) : nullptr);
    InstTraits_14229c690* mem2 = static_cast<InstTraits_14229c690*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? FUN_142166960(mem2, &vm, &DAT_142ee12b0) : nullptr);
    Ctor_14229c690* mem3 = static_cast<Ctor_14229c690*>(heap->Alloc(0x50, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
    }
    return result;
}
}   // namespace f4m_14229c690

// @f4 0x14229ca10
namespace f4m_14229ca10 {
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

struct ThunkInfo_14229ca10 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229ca10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229ca10 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14229ca10 DAT_146580f40;

struct UnboxArg_14229ca10 {
    VM_14229ca10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229ca10(VM_14229ca10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229ca10
void FUN_14229ca10(
    const void*,
    VM_14229ca10& vm,
    const ThunkInfo_14229ca10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229ca10 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580f40.adj;
        DAT_146580f40.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229ca10

// @f4 0x14229cc30
namespace f4m_14229cc30 {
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
extern const ClassInfo DAT_142ee1d60;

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
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ee2340[];
extern const void* const DAT_142ee22c0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Dictionary : public Traits
{
public:
    Dictionary(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        mFlags |= 1;
        VirtualTable = DAT_142ee22c0;
        mField = 10;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    int mField;
    char Tail[0x74];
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

namespace fl_utils
{
class Dictionary;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Dictionary : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Dictionary(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        mField = 10;
        VirtualTable = DAT_142ee2340;
    }

    char TraitState[0x70];
    int mField;
    char Tail[0x54];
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

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cc30
Pickable<Traits> Dictionary::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Dictionary), 0)) Dictionary(vm, DAT_142ee1d60));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Dictionary), 0)) InstanceTraits::fl_utils::Dictionary(vm, DAT_142ee1d60));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229cc30

// @f4 0x14229cd20
namespace f4m_14229cd20 {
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

namespace Instances { namespace fl_utils { 
class Timer : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::Timer::*DAT_146580f60)(Value& result, long a0);

// src: PC_PDB_2019 0x14229cd20
template <>
void ThunkFunc1<Instances::fl_utils::Timer, 4, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Timer* obj = static_cast<Instances::fl_utils::Timer*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580f60)(args.Result, args.a0);
}
}   // namespace f4m_14229cd20

// @f4 0x14229ce70
namespace f4m_14229ce70 {
extern "C" int32_t DAT_146580d78;
extern "C" void (*DAT_146580d70)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14229ce70(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_146580d70(DAT_146580d78 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14229ce70

// @f4 0x14229ce90
namespace f4m_14229ce90 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580f88;
extern void (*DAT_146580f80)(uint64_t, void*, Object*, void*);

void FUN_14229ce90(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580f80(DAT_146580f88 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229ce90

// @f4 0x14229ceb0
namespace f4m_14229ceb0 {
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
extern int32_t DAT_146580d88;
extern void (*DAT_146580d80)(uint64_t target, void* context, uint32_t flag);

void FUN_14229ceb0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146580d80(target + DAT_146580d88, context, flag);
}
}   // namespace f4m_14229ceb0

// @f4 0x14229cf10
namespace f4m_14229cf10 {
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
extern const ClassInfo DAT_142ee1c40;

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
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ee2010[];
extern const void* const DAT_142ee1f90[];
extern const void* const DAT_142ee2070[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class ByteArray : public Traits
{
public:
    ByteArray(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        mFlags |= 1;
        VirtualTable = DAT_142ee1f90;
    }

private:
    char TraitState[0x68];
    uint64_t mFlags;
    char Tail[0x78];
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

namespace fl_utils
{
class ByteArray;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class ByteArray : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ByteArray(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee2010;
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
class ByteArrayClass : public Class
{
public:
    __declspec(nothrow) explicit ByteArrayClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee2070;
        mValue = 3;
    }

private:
    int mValue;
};
}

namespace ClassTraits
{
namespace fl_utils
{
// src: PC_PDB_2019 0x14229cf10
Pickable<Traits> ByteArray::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ByteArray), 0)) ByteArray(vm, DAT_142ee1c40));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::ByteArray), 0)) InstanceTraits::fl_utils::ByteArray(vm, DAT_142ee1c40));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ByteArrayClass), 0)) ByteArrayClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229cf10
