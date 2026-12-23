// src/f4staging/f4blk_142200000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x14220e050
namespace f4m_14220e050 {
extern "C" int32_t DAT_14657ecb8;
extern "C" void (*DAT_14657ecb0)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_14220e050(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657ecb0(DAT_14657ecb8 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_14220e050

// @f4 0x14220e070
namespace f4m_14220e070 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f0a8;
extern void (*DAT_14657f0a0)(uint64_t, void*, Object*, void*);

void FUN_14220e070(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f0a0(DAT_14657f0a8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220e070

// @f4 0x14220e100
namespace f4m_14220e100 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e100)

struct Heap_14220e100 {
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

struct VM_14220e100 {
    uint64_t f0[6];
    Heap_14220e100* MHeap;
};

struct Traits_14220e100 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220e100 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220e100 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220e100 {
    Traits_14220e100* p;
    Pickable_14220e100(Traits_14220e100* q) : p(q) {}
    Pickable_14220e100(const Pickable_14220e100& o) : p(o.p) {}
};

extern "C" void* DAT_142ecb500;
extern "C" void* DAT_142ed3f10;
extern "C" void* DAT_142ed3e90;
extern "C" void* DAT_142ed3f70;
extern "C" void* DAT_142ed4038;
extern "C" void FUN_142166e80(Traits_14220e100* t, VM_14220e100* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220e100* t, VM_14220e100* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220e100* t, InstTraits_14220e100* it);
extern "C" void FUN_14205f840(Ctor_14220e100* c, Traits_14220e100* t);

Pickable_14220e100 FUN_14220e100(VM_14220e100& vm) {
    Heap_14220e100* heap = vm.MHeap;
    Traits_14220e100* mem = static_cast<Traits_14220e100*>(heap->Alloc(0xd0, 0));
    Pickable_14220e100 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecb500), mem->vftable = &DAT_142ed3f10, mem) : nullptr);
    InstTraits_14220e100* mem2 = static_cast<InstTraits_14220e100*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecb500), mem2->vftable = &DAT_142ed3e90, mem2) : nullptr);
    Ctor_14220e100* mem3 = static_cast<Ctor_14220e100*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed3f70;
        mem3->name = &DAT_142ed4038;
    }
    return result;
}
}   // namespace f4m_14220e100

// @f4 0x14220e360
namespace f4m_14220e360 {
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

namespace Instances { namespace fl_events { 
class TouchEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::TouchEvent::*DAT_14657f820)(Value& result, long a0);

// src: PC_PDB_2019 0x14220e360
template <>
void ThunkFunc1<Instances::fl_events::TouchEvent, 29, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::TouchEvent* obj = static_cast<Instances::fl_events::TouchEvent*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657f820)(args.Result, args.a0);
}
}   // namespace f4m_14220e360

// @f4 0x14220e3d0
namespace f4m_14220e3d0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220e3d0)

struct Heap_14220e3d0 {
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

struct VM_14220e3d0 {
    uint64_t f0[6];
    Heap_14220e3d0* MHeap;
};

struct Traits_14220e3d0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220e3d0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220e3d0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220e3d0 {
    Traits_14220e3d0* p;
    Pickable_14220e3d0(Traits_14220e3d0* q) : p(q) {}
    Pickable_14220e3d0(const Pickable_14220e3d0& o) : p(o.p) {}
};

extern "C" void* DAT_142ecc658;
extern "C" void* DAT_142ed4190;
extern "C" void* DAT_142ed1320;
extern "C" void* DAT_142ed41f0;
extern "C" void* DAT_142ed42b8;
extern "C" void FUN_142166e80(Traits_14220e3d0* t, VM_14220e3d0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220e3d0* t, VM_14220e3d0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220e3d0* t, InstTraits_14220e3d0* it);
extern "C" void FUN_14205f840(Ctor_14220e3d0* c, Traits_14220e3d0* t);

Pickable_14220e3d0 FUN_14220e3d0(VM_14220e3d0& vm) {
    Heap_14220e3d0* heap = vm.MHeap;
    Traits_14220e3d0* mem = static_cast<Traits_14220e3d0*>(heap->Alloc(0xd0, 0));
    Pickable_14220e3d0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecc658), mem->vftable = &DAT_142ed4190, mem) : nullptr);
    InstTraits_14220e3d0* mem2 = static_cast<InstTraits_14220e3d0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecc658), mem2->vftable = &DAT_142ed1320, mem2) : nullptr);
    Ctor_14220e3d0* mem3 = static_cast<Ctor_14220e3d0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed41f0;
        mem3->name = &DAT_142ed42b8;
    }
    return result;
}
}   // namespace f4m_14220e3d0

// @f4 0x14220e4c0
namespace f4m_14220e4c0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657ecd8;
extern void (*DAT_14657ecd0)(uint64_t, void*, Object*, void*);

void FUN_14220e4c0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657ecd0(DAT_14657ecd8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220e4c0

// @f4 0x14220e590
namespace f4m_14220e590 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657ece8;
extern void (*DAT_14657ece0)(uint64_t, void*, Object*, void*);

void FUN_14220e590(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657ece0(DAT_14657ece8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220e590

// @f4 0x14220e5b0
namespace f4m_14220e5b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
struct ThunkInfo;
class VM;
class Value;
template <class C, int M, class R> struct ThunkFunc0;
template <class T> class SPtr;
namespace Instances {
namespace fl_events {
class IMEEvent;
class Event;
}
}
}
}
}

// ActionScript value: type flags followed by a 16-byte payload. // src: PDB 1.10.155
struct AS3Value
{
    char pad00[0x10];
    void* pObject; // +0x10
    char pad18[0x08];
};

// The virtual machine sets HandleException while a script exception is pending. // src: PDB 1.10.155
struct AS3VM
{
    char pad00[0xa8];
    unsigned char HandleException; // +0xa8
};

// Garbage-collected object: the low bits of RefCount are the reference count. // src: PDB 1.10.155
struct GcObject
{
    char pad00[0x20];
    volatile unsigned int RefCount; // +0x20
};

// Storage the method thunk writes its result into. // src: PDB 1.10.155
struct UnboxArgV0
{
    AS3VM* Vm;        // +0x00
    AS3Value* Result; // +0x08
    GcObject* r;      // +0x10
};

extern "C" {
extern void FUN_142081560(AS3Value* result, GcObject* object); // src: PDB 1.10.155 Value::AssignUnsafe
extern void FUN_1420c6790(GcObject* object); // src: PDB 1.10.155 RefCountBaseGC<328>::ReleaseInternal

extern void (*DAT_14657ef20)(void* instance, GcObject** outObject); // src: PDB 1.10.155
extern int DAT_14657ef28; // src: PDB 1.10.155
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
template <>
struct ThunkFunc0<Instances::fl_events::IMEEvent, 0, SPtr<Instances::fl_events::Event> >
{
    static void Func(const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
                     unsigned int argc, const Value* argv); // src: PC_PDB_2019 0x14220e5b0
};
}
}
}

void Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_events::IMEEvent, 0,
     Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_events::Event> >::Func(
     const ThunkInfo& formal, VM& vm, const Value& obj, Value& result,
     unsigned int argc, const Value* argv)
{
    UnboxArgV0 args;
    args.Vm = (AS3VM*)&vm;
    args.Result = (AS3Value*)&result;
    args.r = nullptr;

    DAT_14657ef20((char*)((const AS3Value*)&obj)->pObject + DAT_14657ef28, &args.r);

    if (!args.Vm->HandleException)
    {
        AS3Value* out = args.Result;
        GcObject* pObject = args.r;
        if (pObject != nullptr)
        {
            ++pObject->RefCount;
            pObject->RefCount &= 0x8FBFFFFF;
        }
        FUN_142081560(out, pObject);
        if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
        {
            unsigned int refCount = pObject->RefCount;
            if ((refCount & 0x3FFFFF) != 0)
            {
                pObject->RefCount = refCount - 1;
                FUN_1420c6790(pObject);
            }
        }
    }

    GcObject* pStored = args.r;
    if (pStored != nullptr && ((uintptr_t)pStored & 1) == 0)
    {
        unsigned int refCount = pStored->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pStored->RefCount = refCount - 1;
            FUN_1420c6790(pStored);
        }
    }
}
}   // namespace f4m_14220e5b0

// @f4 0x14220e780
namespace f4m_14220e780 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap_20e780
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
    MemoryHeap_20e780* MHeap;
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
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142ecc6e8;
extern const void* const DAT_142ed3c20[];
extern const void* const DAT_142ed0840[];
extern const void* const DAT_142ed3c80[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142ed3c20;
    }
    static Pickable<HTTPStatusEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142ed0840;
    }
};
}}

namespace Classes { namespace fl_events {
class HTTPStatusEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* httpResponseStatus;
    const char* httpStatus;

    static void* operator new(size_t size, MemoryHeap_20e780* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap_20e780*) throw() {}
    HTTPStatusEvent(ClassTraits::fl_events::HTTPStatusEvent& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142ed3c80;
        httpResponseStatus = "httpResponseStatus";
        httpStatus = "httpStatus";
    }
};
}}

}}}

// src: PC_PDB_2019 0x14220e780
Pickable<ClassTraits::fl_events::HTTPStatusEvent> ClassTraits::fl_events::HTTPStatusEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap_20e780* mh = vm.MHeap;
    Pickable<HTTPStatusEvent> ctr(new (mh) HTTPStatusEvent(vm, DAT_142ecc6e8));
    Pickable<InstanceTraits::fl_events::HTTPStatusEvent> itr(new (mh) InstanceTraits::fl_events::HTTPStatusEvent(vm, DAT_142ecc6e8));
    FUN_1420cfe40(ctr.pV, itr.pV);
    new (mh) Classes::fl_events::HTTPStatusEvent(*ctr.pV);
    return ctr;
}
}   // namespace f4m_14220e780

// @f4 0x14220e880
namespace f4m_14220e880 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657ecf8;
extern void (*DAT_14657ecf0)(uint64_t, void*, Object*, void*);

void FUN_14220e880(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657ecf0(DAT_14657ecf8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220e880

// @f4 0x14220e910
namespace f4m_14220e910 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f858;
extern void (*DAT_14657f850)(uint64_t, void*, Object*, void*);

void FUN_14220e910(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f850(DAT_14657f858 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220e910

// @f4 0x14220ea10
namespace f4m_14220ea10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657f3b8;
extern void (*DAT_14657f3b0)(uint64_t, void*, Object*, void*);

void FUN_14220ea10(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657f3b0(DAT_14657f3b8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14220ea10

// @f4 0x14220eaa0
namespace f4m_14220eaa0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eaa0)

struct Heap_14220eaa0 {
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

struct VM_14220eaa0 {
    uint64_t f0[6];
    Heap_14220eaa0* MHeap;
};

struct Traits_14220eaa0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eaa0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eaa0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eaa0 {
    Traits_14220eaa0* p;
    Pickable_14220eaa0(Traits_14220eaa0* q) : p(q) {}
    Pickable_14220eaa0(const Pickable_14220eaa0& o) : p(o.p) {}
};

extern "C" void* DAT_142ecc5f8;
extern "C" void* DAT_142ed1610;
extern "C" void* DAT_142ed1590;
extern "C" void* DAT_142ed1670;
extern "C" void* DAT_142ed1738;
extern "C" void FUN_142166e80(Traits_14220eaa0* t, VM_14220eaa0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220eaa0* t, VM_14220eaa0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220eaa0* t, InstTraits_14220eaa0* it);
extern "C" void FUN_14205f840(Ctor_14220eaa0* c, Traits_14220eaa0* t);

Pickable_14220eaa0 FUN_14220eaa0(VM_14220eaa0& vm) {
    Heap_14220eaa0* heap = vm.MHeap;
    Traits_14220eaa0* mem = static_cast<Traits_14220eaa0*>(heap->Alloc(0xd0, 0));
    Pickable_14220eaa0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecc5f8), mem->vftable = &DAT_142ed1610, mem) : nullptr);
    InstTraits_14220eaa0* mem2 = static_cast<InstTraits_14220eaa0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecc5f8), mem2->vftable = &DAT_142ed1590, mem2) : nullptr);
    Ctor_14220eaa0* mem3 = static_cast<Ctor_14220eaa0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed1670;
        mem3->name = &DAT_142ed1738;
    }
    return result;
}
}   // namespace f4m_14220eaa0

// @f4 0x14220eb90
namespace f4m_14220eb90 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eb90)

struct Heap_14220eb90 {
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

struct VM_14220eb90 {
    uint64_t f0[6];
    Heap_14220eb90* MHeap;
};

struct Traits_14220eb90 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eb90 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eb90 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eb90 {
    Traits_14220eb90* p;
    Pickable_14220eb90(Traits_14220eb90* q) : p(q) {}
    Pickable_14220eb90(const Pickable_14220eb90& o) : p(o.p) {}
};

extern "C" void* DAT_142ecd000;
extern "C" void* DAT_142ed0eb0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed0f10;
extern "C" void* DAT_142ed0fd8;
extern "C" void FUN_142166e80(Traits_14220eb90* t, VM_14220eb90* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220eb90* t, VM_14220eb90* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220eb90* t, InstTraits_14220eb90* it);
extern "C" void FUN_14205f840(Ctor_14220eb90* c, Traits_14220eb90* t);

Pickable_14220eb90 FUN_14220eb90(VM_14220eb90& vm) {
    Heap_14220eb90* heap = vm.MHeap;
    Traits_14220eb90* mem = static_cast<Traits_14220eb90*>(heap->Alloc(0xd0, 0));
    Pickable_14220eb90 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecd000), mem->vftable = &DAT_142ed0eb0, mem) : nullptr);
    InstTraits_14220eb90* mem2 = static_cast<InstTraits_14220eb90*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecd000), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_14220eb90* mem3 = static_cast<Ctor_14220eb90*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed0f10;
        mem3->name = &DAT_142ed0fd8;
    }
    return result;
}
}   // namespace f4m_14220eb90

// @f4 0x14220ec80
namespace f4m_14220ec80 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220ec80)

struct Heap_14220ec80 {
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

struct VM_14220ec80 {
    uint64_t f0[6];
    Heap_14220ec80* MHeap;
};

struct Traits_14220ec80 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220ec80 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220ec80 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220ec80 {
    Traits_14220ec80* p;
    Pickable_14220ec80(Traits_14220ec80* q) : p(q) {}
    Pickable_14220ec80(const Pickable_14220ec80& o) : p(o.p) {}
};

extern "C" void* DAT_142ecc3d0;
extern "C" void* DAT_142ed0b30;
extern "C" void* DAT_142ed0ab0;
extern "C" void* DAT_142ed0b90;
extern "C" void* DAT_142eaf21c;
extern "C" void FUN_142166e80(Traits_14220ec80* t, VM_14220ec80* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220ec80* t, VM_14220ec80* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220ec80* t, InstTraits_14220ec80* it);
extern "C" void FUN_14205f840(Ctor_14220ec80* c, Traits_14220ec80* t);

Pickable_14220ec80 FUN_14220ec80(VM_14220ec80& vm) {
    Heap_14220ec80* heap = vm.MHeap;
    Traits_14220ec80* mem = static_cast<Traits_14220ec80*>(heap->Alloc(0xd0, 0));
    Pickable_14220ec80 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecc3d0), mem->vftable = &DAT_142ed0b30, mem) : nullptr);
    InstTraits_14220ec80* mem2 = static_cast<InstTraits_14220ec80*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecc3d0), mem2->vftable = &DAT_142ed0ab0, mem2) : nullptr);
    Ctor_14220ec80* mem3 = static_cast<Ctor_14220ec80*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed0b90;
        mem3->name = &DAT_142eaf21c;
    }
    return result;
}
}   // namespace f4m_14220ec80

// @f4 0x14220eee0
namespace f4m_14220eee0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220eee0)

struct Heap_14220eee0 {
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

struct VM_14220eee0 {
    uint64_t f0[6];
    Heap_14220eee0* MHeap;
};

struct Traits_14220eee0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220eee0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220eee0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220eee0 {
    Traits_14220eee0* p;
    Pickable_14220eee0(Traits_14220eee0* q) : p(q) {}
    Pickable_14220eee0(const Pickable_14220eee0& o) : p(o.p) {}
};

extern "C" void* DAT_142ecc550;
extern "C" void* DAT_142ed3270;
extern "C" void* DAT_142ed31f0;
extern "C" void* DAT_142ed32d0;
extern "C" void* DAT_142ed38f0;
extern "C" void FUN_142166e80(Traits_14220eee0* t, VM_14220eee0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220eee0* t, VM_14220eee0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220eee0* t, InstTraits_14220eee0* it);
extern "C" void FUN_14205f840(Ctor_14220eee0* c, Traits_14220eee0* t);

Pickable_14220eee0 FUN_14220eee0(VM_14220eee0& vm) {
    Heap_14220eee0* heap = vm.MHeap;
    Traits_14220eee0* mem = static_cast<Traits_14220eee0*>(heap->Alloc(0xd0, 0));
    Pickable_14220eee0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecc550), mem->vftable = &DAT_142ed3270, mem) : nullptr);
    InstTraits_14220eee0* mem2 = static_cast<InstTraits_14220eee0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecc550), mem2->vftable = &DAT_142ed31f0, mem2) : nullptr);
    Ctor_14220eee0* mem3 = static_cast<Ctor_14220eee0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed32d0;
        mem3->name = &DAT_142ed38f0;
    }
    return result;
}
}   // namespace f4m_14220eee0
