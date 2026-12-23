// src/f4staging/f4blk_1422a0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422a7250
namespace f4m_1422a7250 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Classes::fl_system::IME,2,bool>::Func
// Unboxes no arguments, calls the native method at its thunk offset and
// stores the returned bool into the result value. // src: PC_PDB_2019 0x1422a7250

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

struct ThunkInfo;

// src: PC_PDB_2019 0x1422a7250
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PC_PDB_2019 0x1422a7250
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PC_PDB_2019 0x1422a7250
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PC_PDB_2019 0x1422a7250
class Value
{
public:
    unsigned long Flags;   // +0x00
    unsigned int m_pad04;  // +0x04
    void* m_pad08;         // +0x08
    VU value;              // +0x10
};

// src: PC_PDB_2019 0x1422a7250
class VM
{
public:
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PC_PDB_2019 0x1422a7250
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

namespace Classes
{
namespace fl_system
{
class IME;
}
}

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& __formal, VM& vm, const Value& obj, Value& result, unsigned int args,
                     const Value* argValues);
};

extern void (*DAT_1465811c0)(char* instance, bool* result);
extern int DAT_1465811c8;

template <>
void ThunkFunc0<Classes::fl_system::IME, 2, bool>::Func(const ThunkInfo& __formal, VM& vm, const Value& obj,
                                                       Value& result, unsigned int args, const Value* argValues)
{
    UnboxArgV0<bool> callArgs;

    callArgs.Vm = &vm;
    char* instance = (char*)obj.value.VS._1.VStr + DAT_1465811c8;
    callArgs.Result = &result;
    callArgs.r = false;
    DAT_1465811c0(instance, &callArgs.r);
    if (!callArgs.Vm->HandleException)
    {
        bool bValue = callArgs.r;
        VU returned;
        Value* pResult = callArgs.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}

}
}
}
}   // namespace f4m_1422a7250

// @f4 0x1422a72c0
namespace f4m_1422a72c0 {
extern uint8_t DAT_142ee2ab0[];
extern void* DAT_142ee3fa0[];
extern void* DAT_142ee4000[];

namespace Scaleform {

template <class T>
class Pickable {
public:
    Pickable(T* p) : pV(p) {}
    T* pV;
};

class MemoryHeap {
public:
    virtual void pad0();
    virtual void pad1();
    virtual void pad2();
    virtual void pad3();
    virtual void pad4();
    virtual void pad5();
    virtual void pad6();
    virtual void pad7();
    virtual void pad8();
    virtual void pad9();
    virtual void* Alloc(size_t size, const void* info = 0);
};

namespace GFx {
namespace AS3 {

class VM {
public:
    uint8_t pad00[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits {
class Traits {};
}

namespace ClassTraits {
class Traits {
public:
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};

namespace fl_system {
class Capabilities : public Traits {
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);
};
}
}

}
}
}

extern void FUN_142166e80(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void* FUN_142166ee0(void* obj, Scaleform::GFx::AS3::VM& vm, const void* ci);
extern void FUN_14205f840(void* obj, Scaleform::GFx::AS3::ClassTraits::Traits& t);

// src: PC_PDB_2019 0x1422a72c0
Scaleform::Pickable<Scaleform::GFx::AS3::ClassTraits::Traits>
Scaleform::GFx::AS3::ClassTraits::fl_system::Capabilities::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;

    Traits* ct = static_cast<Traits*>(mh->Alloc(0xd0, 0));
    if (ct) {
        FUN_142166e80(ct, vm, DAT_142ee2ab0);
        *reinterpret_cast<void**>(ct) = DAT_142ee3fa0;
    } else {
        ct = 0;
    }
    Pickable<Traits> ctr(ct);

    void* itMem = mh->Alloc(0xf0, 0);
    InstanceTraits::Traits* it = itMem ? static_cast<InstanceTraits::Traits*>(FUN_142166ee0(itMem, vm, DAT_142ee2ab0)) : 0;
    ctr.pV->SetInstanceTraits(Pickable<InstanceTraits::Traits>(it));

    void* clsMem = mh->Alloc(0x50, 0);
    if (clsMem) {
        FUN_14205f840(clsMem, *ctr.pV);
        *reinterpret_cast<void**>(clsMem) = DAT_142ee4000;
    }

    return ctr;
}
}   // namespace f4m_1422a72c0

// @f4 0x1422a73b0
namespace f4m_1422a73b0 {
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
extern int32_t DAT_1465811d8;
extern void (*DAT_1465811d0)(uint64_t target, void* context, uint32_t flag);

void FUN_1422a73b0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465811d0(target + DAT_1465811d8, context, flag);
}
}   // namespace f4m_1422a73b0

// @f4 0x1422a7480
namespace f4m_1422a7480 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_1465811e8;
extern void (*DAT_1465811e0)(uint64_t, void*, Object*, void*);

void FUN_1422a7480(int32_t first, void* second, Object* object, void* value)
{
    DAT_1465811e0(DAT_1465811e8 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a7480

// @f4 0x1422a7610
namespace f4m_1422a7610 {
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
extern const ClassInfo DAT_142ee29f0;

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
extern const void* const DAT_142ee3e70[];
extern const void* const DAT_142ee3df0[];
extern const void* const DAT_142ee3ed0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_system
{
class ApplicationDomain : public Traits
{
public:
    ApplicationDomain(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ee3df0;
    }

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

namespace fl_system
{
class ApplicationDomain;
}
}

namespace ClassTraits
{
namespace fl_system
{
class ApplicationDomain : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ApplicationDomain(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee3e70;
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
class ApplicationDomainClass : public Class
{
public:
    __declspec(nothrow) explicit ApplicationDomainClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee3ed0;
    }
};
}

namespace ClassTraits
{
namespace fl_system
{
// src: PC_PDB_2019 0x1422a7610
Pickable<Traits> ApplicationDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ApplicationDomain), 0)) ApplicationDomain(vm, DAT_142ee29f0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_system::ApplicationDomain), 0))
            InstanceTraits::fl_system::ApplicationDomain(vm, DAT_142ee29f0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ApplicationDomainClass), 0)) ApplicationDomainClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422a7610

// @f4 0x1422a77e0
namespace f4m_1422a77e0 {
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
extern const ClassInfo DAT_142ee31a0;
extern const void* const DAT_142ee5000[];
extern const void* const DAT_142ee5060[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142ee5000;
    }
    static Pickable<System> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_system {
class System;
}}

namespace Classes { namespace fl_system {
class System
{
public:
    const void* const* vtable;
    char pad08[0x48];
    bool value;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    System(ClassTraits::fl_system::System& traits)
    {
        FUN_14205f840(this, &traits);
        value = false;
        vtable = DAT_142ee5060;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422a77e0
Pickable<ClassTraits::fl_system::System> ClassTraits::fl_system::System::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<System> ctr(new (mh) System(vm, DAT_142ee31a0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_system::System> itr(static_cast<InstanceTraits::fl_system::System*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142ee31a0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_system::System> cl(new (mh) Classes::fl_system::System(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1422a77e0

// @f4 0x1422a7da0
namespace f4m_1422a7da0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146581218;
extern void (*DAT_146581210)(uint64_t, void*, Object*, void*);

void FUN_1422a7da0(int32_t first, void* second, Object* object, void* value)
{
    DAT_146581210(DAT_146581218 + object->unknown010, value, object, value);
}
}   // namespace f4m_1422a7da0

// @f4 0x1422a7f10
namespace f4m_1422a7f10 {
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

namespace Classes { namespace fl_system { 
class System : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_system::System::*DAT_146581230)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422a7f10
template <>
void ThunkFunc1<Classes::fl_system::System, 2, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_system::System* obj = static_cast<Classes::fl_system::System*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146581230)(args.Result, args.a0);
}
}   // namespace f4m_1422a7f10

// @f4 0x1422a7ff0
namespace f4m_1422a7ff0 {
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
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142ee3470;
extern const void* const DAT_142ee4a10[];
extern const void* const DAT_142ee4990[];
extern const void* const DAT_142ee4a70[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142ee4a10;
    }
    static Pickable<SecurityDomain> MakeClassTraits(VM& vm);
};
}}
namespace InstanceTraits { namespace fl_system {
class SecurityDomain
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SecurityDomain(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142ee4990;
    }
};
}}
}}}

// src: PC_PDB_2019 0x1422a7ff0
Pickable<ClassTraits::fl_system::SecurityDomain> ClassTraits::fl_system::SecurityDomain::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SecurityDomain> ctr(new (mh) SecurityDomain(vm, DAT_142ee3470));
    Pickable<InstanceTraits::fl_system::SecurityDomain> itr(new (mh) InstanceTraits::fl_system::SecurityDomain(vm, DAT_142ee3470));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
    {
        FUN_14205f840(cl, ctr.pV);
        *reinterpret_cast<const void**>(cl) = DAT_142ee4a70;
    }
    return ctr;
}
}   // namespace f4m_1422a7ff0
