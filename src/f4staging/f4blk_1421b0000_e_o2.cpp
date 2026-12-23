// src/f4staging/f4blk_1421b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421be0d0
namespace f4m_1421be0d0 {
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

extern "C" void (Instances::fl_net::Socket::*DAT_14657e778)(long&);

// src: PC_PDB_2019 0x1421be0d0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 17, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*DAT_14657e778)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421be0d0

// @f4 0x1421be1b0
namespace f4m_1421be1b0 {
extern "C" int32_t DAT_14657e530;
extern "C" void (*DAT_14657e528)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1421be1b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e528(DAT_14657e530 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421be1b0

// @f4 0x1421be1d0
namespace f4m_1421be1d0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e540;
extern void (*DAT_14657e538)(uint64_t, void*, Object*, void*);

void FUN_1421be1d0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e538(DAT_14657e540 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421be1d0

// @f4 0x1421be1f0
namespace f4m_1421be1f0 {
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
extern int32_t DAT_14657e970;
extern void (*DAT_14657e968)(uint64_t target, void* context, uint32_t flag);

void FUN_1421be1f0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657e968(target + DAT_14657e970, context, flag);
}
}   // namespace f4m_1421be1f0

// @f4 0x1421be250
namespace f4m_1421be250 {
struct CheckResult
{
    uint8_t ok;
    CheckResult(bool v) : ok(v ? 1 : 0) {}
};

struct Value
{
    uint32_t flags;
    uint8_t pad4[0x4];
    void* bonus;
    void* value;
    void* extra;

    CheckResult FUN_142088350(unsigned long& out) const;
};

struct VM
{
    uint8_t pad0[0xa8];
    uint8_t exception;
};

struct Args
{
    VM* vm;
    Value* result;
    void* arg0;
    unsigned long arg1;
    uint8_t pad1c[0x4];
    unsigned long arg2;
};

extern char DAT_142ee1c10[];
extern int DAT_14657e790;
extern void (*DAT_14657e788)(void*, Value*, void*, unsigned long, unsigned long);

extern "C" void FUN_1420c6890(void*);
extern "C" void FUN_1420c6b30(void*);
void FUN_1420852c0(VM*, void*, Value*, const Value*);

void FUN_1421be250(void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc, const Value* argv)
{
    void* target = obj->value;
    Args args;
    args.vm = vm;
    args.result = result;
    args.arg0 = 0;
    if (argc > 0)
    {
        Value v;
        v.flags = 0;
        v.bonus = 0;
        FUN_1420852c0(vm, DAT_142ee1c10, &v, &argv[0]);
        args.arg0 = v.value;
        uint32_t flags = v.flags;
        if ((int)(flags & 0x1f) > 9)
        {
            uint32_t shifted = flags >> 9;
            if ((uint8_t)shifted & 1)
            {
                FUN_1420c6b30(&v);
            }
            else
            {
                FUN_1420c6890(&v);
            }
        }
    }
    args.arg1 = 0;
    if (vm->exception == 0 && argc > 1)
    {
        argv[1].FUN_142088350(args.arg1);
    }
    args.arg2 = 0;
    if (vm->exception == 0 && argc > 2)
    {
        argv[2].FUN_142088350(args.arg2);
    }
    if (vm->exception == 0)
    {
        DAT_14657e788((uint8_t*)target + (int64_t)DAT_14657e790, args.result, args.arg0, args.arg1, args.arg2);
    }
}
}   // namespace f4m_1421be250

// @f4 0x1421be5b0
namespace f4m_1421be5b0 {
extern "C" int32_t DAT_14657e550;
extern "C" void (*DAT_14657e548)(uint64_t, uint64_t, uint32_t, uint64_t);

struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

void FUN_1421be5b0(uint64_t first, uint64_t second, Object* object, uint64_t third, uint32_t fourth, uint64_t fifth)
{
    DAT_14657e548(DAT_14657e550 + object->unknown010, third, fourth, fifth);
}
}   // namespace f4m_1421be5b0

// @f4 0x1421be910
namespace f4m_1421be910 {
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
extern const ClassInfo DAT_142ec5fc0;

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
extern const void* const DAT_142ec72e0[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class FileFilter : public Traits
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
class FileFilter;
}
}

namespace ClassTraits
{
namespace fl_net
{
class FileFilter : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    FileFilter(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec72e0;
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

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421be910
Pickable<Traits> FileFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(FileFilter), 0)) FileFilter(vm, DAT_142ec5fc0));
    InstanceTraits::fl_net::FileFilter* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::FileFilter), 0)) InstanceTraits::fl_net::FileFilter;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ec5fc0) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421be910

// @f4 0x1421bebf0
namespace f4m_1421bebf0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e9a0;
extern void (*DAT_14657e998)(uint64_t, void*, Object*, void*);

void FUN_1421bebf0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e998(DAT_14657e9a0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bebf0

// @f4 0x1421bec10
namespace f4m_1421bec10 {
extern void (*DAT_14657e7b8)(void* self, long* out);
extern int DAT_14657e7c0;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo { char data[0x30]; };
class VM { public: char pad00[0xa8]; bool HandleException; };

class Value
{
public:
    void AssignUnsafe(long i) throw()
    {
        VU v;
        Flags = (Flags & 0xffffffe2) | 2;
        v.IValue = i;
        value = v;
    }

    union VU
    {
        long IValue;
        double NValue;
        void* VObj[2];
    };

    unsigned long Flags;
    void* Bonus;
    VU value;
};

namespace Instances { namespace fl_net { class Socket; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

struct UnboxArgV0_long
{
    UnboxArgV0_long(VM& v, Value& res) throw() : vm(&v), result(&res), r(0) {}
    VM* vm;
    Value* result;
    long r;
};

// src: PC_PDB_2019 0x1421bec10
template <>
void ThunkFunc0<Instances::fl_net::Socket, 21, long>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.value.VObj[0];
    UnboxArgV0_long a(vm, result);
    DAT_14657e7b8((char*)self + DAT_14657e7c0, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}

}}}
}   // namespace f4m_1421bec10
