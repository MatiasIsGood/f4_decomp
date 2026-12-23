// src/f4staging/f4blk_1421b0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421bd030
namespace f4m_1421bd030 {
// src: PC_PDB_2019 0x1421bd030
// Scaleform AS3 thunk for Socket method 8 (one uint argument, result written straight into the result value):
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_net
{
class __multiple_inheritance Socket;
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
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bd030)(Value& result, unsigned long a0);
extern SocketMethod1421bd030 DAT_14657e6e8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 8, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e6e8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd030

// @f4 0x1421bd0a0
namespace f4m_1421bd0a0 {
extern "C" int32_t DAT_14657e620;
extern "C" void (*DAT_14657e618)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1421bd0a0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e618(DAT_14657e620 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421bd0a0

// @f4 0x1421bd1a0
namespace f4m_1421bd1a0 {
// src: PC_PDB_2019 0x1421bd1a0
// Scaleform AS3 thunk for NetConnection method 4 (one uint argument, result written straight into the result value):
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_net
{
class __multiple_inheritance NetConnection;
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
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bd1a0)(Value& result, unsigned long a0);
extern NetConnectionMethod1421bd1a0 DAT_14657e4a8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 4, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e4a8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd1a0

// @f4 0x1421bd380
namespace f4m_1421bd380 {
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
extern const ClassInfo DAT_142ec56b8;
extern const void* const DAT_142ec80f0[];
extern const void* const DAT_142ec8150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142ec80f0;
    }
    static Pickable<SharedObjectFlushStatus> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_net {
class SharedObjectFlushStatus;
}}

namespace Classes { namespace fl_net {
class SharedObjectFlushStatus
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* FLUSHED;
    const char* PENDING;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SharedObjectFlushStatus(ClassTraits::fl_net::SharedObjectFlushStatus& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142ec8150;
        FLUSHED = "flushed";
        PENDING = "pending";
    }
};
}}

}}}

// src: PC_PDB_2019 0x1421bd380
Pickable<ClassTraits::fl_net::SharedObjectFlushStatus> ClassTraits::fl_net::SharedObjectFlushStatus::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SharedObjectFlushStatus> ctr(new (mh) SharedObjectFlushStatus(vm, DAT_142ec56b8));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_net::SharedObjectFlushStatus> itr(static_cast<InstanceTraits::fl_net::SharedObjectFlushStatus*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142ec56b8) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_net::SharedObjectFlushStatus> cl(new (mh) Classes::fl_net::SharedObjectFlushStatus(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1421bd380

// @f4 0x1421bd480
namespace f4m_1421bd480 {
// src: PC_PDB_2019 0x1421bd480 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e4c0;
extern void (*DAT_14657e4b8)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void FUN_1421bd480(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bd480(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e4b8(static_cast<char *>(self.value.Object) + DAT_14657e4c0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bd480

// @f4 0x1421bd4f0
namespace f4m_1421bd4f0 {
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
namespace fl_net
{
class __multiple_inheritance Socket;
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

extern "C" void (Instances::fl_net::Socket::*DAT_14657e708)(long&);

// src: PC_PDB_2019 0x1421bd4f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 10, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*DAT_14657e708)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bd4f0

// @f4 0x1421bd750
namespace f4m_1421bd750 {
// src: PC_PDB_2019 0x1421bd750
// Scaleform AS3 thunk for NetConnection method 6 (one uint argument, result written straight into the result value):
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_net
{
class __multiple_inheritance NetConnection;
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
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bd750)(Value& result, unsigned long a0);
extern NetConnectionMethod1421bd750 DAT_14657e4c8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::NetConnection, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e4c8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd750

// @f4 0x1421bd7c0
namespace f4m_1421bd7c0 {
// src: PC_PDB_2019 0x1421bd7c0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e720;
extern void (*DAT_14657e718)(void *object, unsigned int *value);

namespace Scaleform { namespace GFx { namespace AS3 {
struct ValueUnion {
    ValueUnion(unsigned int v) { VUInt = v; }
    union { unsigned int VUInt; void *Object; };
    void *second;
};
struct Value {
    unsigned int Flags; int pad; unsigned long long Bits; ValueUnion value;
    void SetUInt32(unsigned int v)
    {
        Flags = (Flags & ~0x1cu) | 3;
        value = ValueUnion(v);
    }
};
struct VM {
    char pad[0xa8];
    bool HandleException;
};
struct ThunkInfo {
    void FUN_1421bd7c0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bd7c0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e718(static_cast<char *>(self.value.Object) + DAT_14657e720, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bd7c0

// @f4 0x1421bd8a0
namespace f4m_1421bd8a0 {
// src: PC_PDB_2019 0x1421bd8a0
// Scaleform AS3 thunk for Socket method 12 (one uint argument, result written straight into the result value):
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
namespace fl_net
{
class __multiple_inheritance Socket;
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
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::Socket::*SocketMethod1421bd8a0)(Value& result, unsigned long a0);
extern SocketMethod1421bd8a0 DAT_14657e728;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::Socket, 12, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e728)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd8a0

// @f4 0x1421bda10
namespace f4m_1421bda10 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e740;
extern void (*DAT_14657e738)(uint64_t, void*, Object*, void*);

void FUN_1421bda10(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e738(DAT_14657e740 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bda10

// @f4 0x1421bda30
namespace f4m_1421bda30 {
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
extern const ClassInfo DAT_142ec4d10;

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
extern "C" void FUN_142216d90(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void FUN_142216df0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ec7fc0[];
extern const void* const DAT_142ec7f40[];
extern const void* const DAT_142ec8020[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class SharedObject : public Traits
{
public:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        FUN_142216df0(this, vm, info);
        VirtualTable = DAT_142ec7f40;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_net
{
class SharedObject : public Traits
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    SharedObject(VM& vm, const ClassInfo& info)
    {
        FUN_142216d90(this, vm, info);
        VirtualTable = DAT_142ec7fc0;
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
class SharedObjectClass : public Class
{
public:
    __declspec(nothrow) explicit SharedObjectClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec8020;
        field50 = 0;
    }

private:
    volatile unsigned __int64 field50;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bda30
Pickable<Traits> SharedObject::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(SharedObject), 0)) SharedObject(vm, DAT_142ec4d10));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::SharedObject), 0))
            InstanceTraits::fl_net::SharedObject(vm, DAT_142ec4d10));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(SharedObjectClass), 0)) SharedObjectClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bda30

// @f4 0x1421bddc0
namespace f4m_1421bddc0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e760;
extern void (*DAT_14657e758)(uint64_t, void*, Object*, void*);

void FUN_1421bddc0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e758(DAT_14657e760 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bddc0

// @f4 0x1421bde50
namespace f4m_1421bde50 {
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
extern int32_t DAT_14657e950;
extern void (*DAT_14657e948)(uint64_t target, void* context, uint32_t flag);

void FUN_1421bde50(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657e948(target + DAT_14657e950, context, flag);
}
}   // namespace f4m_1421bde50
