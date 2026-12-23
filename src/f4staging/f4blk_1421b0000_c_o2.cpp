// src/f4staging/f4blk_1421b0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421bc2a0
namespace f4m_1421bc2a0 {
// src: PC_PDB_2019 0x1421bc2a0
// Scaleform AS3 thunk for SharedObject method 4 (one Number argument, result written straight into the result value):
// unboxes the receiver and the argument (+Infinity when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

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
    CheckResult Convert2Number(double& result) const;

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
class __multiple_inheritance SharedObject;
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
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

struct ThunkInfo;

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bc2a0)(Value& result, double a0);
extern SharedObjectMethod1421bc2a0 DAT_14657e598;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 4, const Value, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657e598)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc2a0

// @f4 0x1421bc330
namespace f4m_1421bc330 {
// src: PC_PDB_2019 0x1421bc330 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e670;
extern void (*DAT_14657e668)(void *object, unsigned int *value);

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
    void FUN_1421bc330(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bc330(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e668(static_cast<char *>(self.value.Object) + DAT_14657e670, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc330

// @f4 0x1421bc4a0
namespace f4m_1421bc4a0 {
// src: PC_PDB_2019 0x1421bc4a0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e5b0;
extern void (*DAT_14657e5a8)(void *object, unsigned int *value);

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
    void FUN_1421bc4a0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bc4a0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e5a8(static_cast<char *>(self.value.Object) + DAT_14657e5b0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc4a0

// @f4 0x1421bc510
namespace f4m_1421bc510 {
// src: PC_PDB_2019 0x1421bc510 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e680;
extern void (*DAT_14657e678)(void *object, unsigned int *value);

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
    void FUN_1421bc510(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bc510(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e678(static_cast<char *>(self.value.Object) + DAT_14657e680, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc510

// @f4 0x1421bc5f0
namespace f4m_1421bc5f0 {
// src: PC_PDB_2019 0x1421bc5f0
// Scaleform AS3 thunk for SharedObject method 6 (one uint argument, result written straight into the result value):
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
class __multiple_inheritance SharedObject;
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

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bc5f0)(Value& result, unsigned long a0);
extern SharedObjectMethod1421bc5f0 DAT_14657e5b8;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::SharedObject, 6, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                   Value& result, unsigned int argc,
                                                                   const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    UnboxArgV1<const Value, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e5b8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc5f0

// @f4 0x1421bc6d0
namespace f4m_1421bc6d0 {
// src: PC_PDB_2019 0x1421bc6d0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e5d0;
extern void (*DAT_14657e5c8)(void *object, unsigned int *value);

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
    void FUN_1421bc6d0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bc6d0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e5c8(static_cast<char *>(self.value.Object) + DAT_14657e5d0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bc6d0

// @f4 0x1421bc7f0
namespace f4m_1421bc7f0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e5e0;
extern void (*DAT_14657e5d8)(uint64_t, void*, Object*, void*);

void FUN_1421bc7f0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e5d8(DAT_14657e5e0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bc7f0

// @f4 0x1421bc910
namespace f4m_1421bc910 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e5f0;
extern void (*DAT_14657e5e8)(uint64_t, void*, Object*, void*);

void FUN_1421bc910(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e5e8(DAT_14657e5f0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bc910

// @f4 0x1421bcae0
namespace f4m_1421bcae0 {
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

extern "C" void (Instances::fl_net::Socket::*DAT_14657e6c8)(long&);

// src: PC_PDB_2019 0x1421bcae0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 6, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*DAT_14657e6c8)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bcae0

// @f4 0x1421bcc40
namespace f4m_1421bcc40 {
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
extern const ClassInfo DAT_142ec5550;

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
extern const void* const DAT_142ec8ce0[];
extern const void* const DAT_142ec8d40[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLLoaderDataFormat : public Traits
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

namespace fl_net
{
class URLLoaderDataFormat;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLLoaderDataFormat : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLLoaderDataFormat(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec8ce0;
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
class URLLoaderDataFormatClass : public Class
{
public:
    __declspec(nothrow) explicit URLLoaderDataFormatClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec8d40;
        binary = "binary";
        text = "text";
        variables = "variables";
    }

private:
    const char* binary;
    const char* text;
    const char* variables;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bcc40
Pickable<Traits> URLLoaderDataFormat::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLLoaderDataFormat), 0)) URLLoaderDataFormat(vm, DAT_142ec5550));
    InstanceTraits::fl_net::URLLoaderDataFormat* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLLoaderDataFormat), 0))
            InstanceTraits::fl_net::URLLoaderDataFormat;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ec5550) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLLoaderDataFormatClass), 0)) URLLoaderDataFormatClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bcc40

// @f4 0x1421bcea0
namespace f4m_1421bcea0 {
// src: PC_PDB_2019 0x1421bcea0 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e6e0;
extern void (*DAT_14657e6d8)(void *object, unsigned int *value);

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
    void FUN_1421bcea0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bcea0(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e6d8(static_cast<char *>(self.value.Object) + DAT_14657e6e0, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bcea0
