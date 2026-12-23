// src/f4staging/f4blk_1421b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1421bf0a0
namespace f4m_1421bf0a0 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657e7e0;
extern void (*DAT_14657e7d8)(uint64_t, void*, Object*, void*);

void FUN_1421bf0a0(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657e7d8(DAT_14657e7e0 + object->unknown010, value, object, value);
}
}   // namespace f4m_1421bf0a0

// @f4 0x1421bf0c0
namespace f4m_1421bf0c0 {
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
extern const ClassInfo DAT_142ec6620;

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
extern const void* const DAT_142ec9320[];
extern const void* const DAT_142ec9380[];
extern const char DAT_142ec6b8c[];
extern const char DAT_142ec7250[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class URLRequestMethod : public Traits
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
class URLRequestMethod;
}
}

namespace ClassTraits
{
namespace fl_net
{
class URLRequestMethod : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    URLRequestMethod(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec9320;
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
class URLRequestMethodClass : public Class
{
public:
    __declspec(nothrow) explicit URLRequestMethodClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ec9380;
        methodDelete = "DELETE";
        methodGet = DAT_142ec6b8c;
        methodHead = "HEAD";
        methodOptions = "OPTIONS";
        methodPost = "POST";
        methodPut = DAT_142ec7250;
    }

private:
    const char* methodDelete;
    const char* methodGet;
    const char* methodHead;
    const char* methodOptions;
    const char* methodPost;
    const char* methodPut;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf0c0
Pickable<Traits> URLRequestMethod::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(URLRequestMethod), 0)) URLRequestMethod(vm, DAT_142ec6620));
    InstanceTraits::fl_net::URLRequestMethod* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::URLRequestMethod), 0))
            InstanceTraits::fl_net::URLRequestMethod;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ec6620) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(URLRequestMethodClass), 0)) URLRequestMethodClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bf0c0

// @f4 0x1421bf2f0
namespace f4m_1421bf2f0 {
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

extern "C" void (Instances::fl_net::Socket::*DAT_14657e7e8)(long&);

// src: PC_PDB_2019 0x1421bf2f0
template<>
void ThunkFunc0<Instances::fl_net::Socket, 24, long>::Func(const ThunkInfo&, VM& vm,
    const Value& obj, Value& result, unsigned int, const Value*)
{
    ThunkResult<long> output(vm, result);
    Instances::fl_net::Socket* instance = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    (instance->*DAT_14657e7e8)(output.value);
    output.Commit();
}
}
}
}
}   // namespace f4m_1421bf2f0

// @f4 0x1421bf590
namespace f4m_1421bf590 {
// src: PC_PDB_2019 0x1421bf590 (AS3 ThunkFunc0<Instances::fl_net::<class>, <slot>, unsigned long>::Func)
// Thunk: call the native getter on the adjusted object, and unless the VM is in exception state store the
// returned unsigned value into the result Value.
extern int DAT_14657e800;
extern void (*DAT_14657e7f8)(void *object, unsigned int *value);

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
    void FUN_1421bf590(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const;
};
struct UnboxArgV0 {
    VM &vm;
    Value &result;
    unsigned int r;
    UnboxArgV0(VM &v, Value &res) : vm(v), result(res), r(0) {}
};
} } }
using namespace Scaleform::GFx::AS3;

void ThunkInfo::FUN_1421bf590(VM &vm, const Value &self, Value &result, unsigned int argc, const Value *argv) const
{
    UnboxArgV0 args(vm, result);
    DAT_14657e7f8(static_cast<char *>(self.value.Object) + DAT_14657e800, &args.r);
    if (!args.vm.HandleException)
        args.result.SetUInt32(args.r);
}
}   // namespace f4m_1421bf590

// @f4 0x1421bf750
namespace f4m_1421bf750 {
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
extern int32_t DAT_14657e9f0;
extern void (*DAT_14657e9e8)(uint64_t target, void* context, uint32_t flag);

void FUN_1421bf750(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657e9e8(target + DAT_14657e9f0, context, flag);
}
}   // namespace f4m_1421bf750

// @f4 0x1421bf7b0
namespace f4m_1421bf7b0 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_net::Socket,27,unsigned long>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned integer into the result value. // src: PDB 1.10.155

// src: PDB 1.10.155
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PDB 1.10.155
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PDB 1.10.155
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PDB 1.10.155
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

extern void (*DAT_14657e818)(char* instance, unsigned long* result);
extern int DAT_14657e820;

void FUN_1421bf7b0(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<unsigned long> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_14657e820;
    args.Result = result;
    args.r = 0;
    DAT_14657e818(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        unsigned long nValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 3;
        returned.VS._1.VInt = nValue;
        pResult->value = returned;
    }
}
}   // namespace f4m_1421bf7b0

// @f4 0x1421bf890
namespace f4m_1421bf890 {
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
extern const ClassInfo DAT_142ec6860;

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
extern const void* const DAT_142ec7cc0[];
extern const void* const DAT_142ec7d20[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_net
{
class ObjectEncoding : public Traits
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
class ObjectEncoding;
}
}

namespace ClassTraits
{
namespace fl_net
{
class ObjectEncoding : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    ObjectEncoding(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ec7cc0;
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
class ObjectEncodingClass : public Class
{
public:
    __declspec(nothrow) explicit ObjectEncodingClass(ClassTraits::Traits& traits) : Class(traits)
    {
        f0 = 0;
        VirtualTable = DAT_142ec7d20;
        f1 = 3;
        f2 = 3;
    }

private:
    int f0;
    int f1;
    int f2;
};
}

namespace ClassTraits
{
namespace fl_net
{
// src: PC_PDB_2019 0x1421bf890
Pickable<Traits> ObjectEncoding::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(ObjectEncoding), 0)) ObjectEncoding(vm, DAT_142ec6860));
    InstanceTraits::fl_net::ObjectEncoding* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_net::ObjectEncoding), 0)) InstanceTraits::fl_net::ObjectEncoding;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ec6860) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(ObjectEncodingClass), 0)) ObjectEncodingClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1421bf890

// @f4 0x1421bfad0
namespace f4m_1421bfad0 {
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
extern int32_t DAT_14657ea10;
extern void (*DAT_14657ea08)(uint64_t target, void* context, uint32_t flag);

void FUN_1421bfad0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657ea08(target + DAT_14657ea10, context, flag);
}
}   // namespace f4m_1421bfad0

// @f4 0x1421bfb30
namespace f4m_1421bfb30 {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

void FUN_142081560(Object*, void*);

void* FUN_1421bfb30(Object* apArg1, Object2* apArg2)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    FUN_142081560(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1421bfb30

// @f4 0x1421bfb60
namespace f4m_1421bfb60 {
void FUN_1420be0d0(void*);

void* FUN_1421bfb60(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfb60

// @f4 0x1421bfb80
namespace f4m_1421bfb80 {
void FUN_1420be0d0(void*);

void* FUN_1421bfb80(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfb80

// @f4 0x1421bfba0
namespace f4m_1421bfba0 {
void FUN_1420be0d0(void*);

void* FUN_1421bfba0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfba0

// @f4 0x1421bfbc0
namespace f4m_1421bfbc0 {
void FUN_1420be0d0(void*);

void* FUN_1421bfbc0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfbc0

// @f4 0x1421bfbe0
namespace f4m_1421bfbe0 {
void FUN_1420be0d0(void*);

void* FUN_1421bfbe0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfbe0

// @f4 0x1421bfc00
namespace f4m_1421bfc00 {
void FUN_1420be0d0(void*);

void* FUN_1421bfc00(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfc00

// @f4 0x1421bfc20
namespace f4m_1421bfc20 {
void FUN_1420be0d0(void*);

void* FUN_1421bfc20(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1421bfc20

// @f4 0x1421bfe50
namespace f4m_1421bfe50 {
struct Object;

struct Object
{
    unsigned char m0; // +0x0
};

unsigned char FUN_142086f10(void*, void*, void*);

void FUN_1421bfe50(void* apArg1, Object* apArg2, void* apArg3)
{
    apArg2->m0 = FUN_142086f10(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1421bfe50

// @f4 0x1421bfe70
namespace f4m_1421bfe70 {
extern void FUN_142081560(uint64_t, uint64_t);
extern void FUN_1420c6790(uint64_t);

void FUN_1421bfe70(uint64_t argument1,uint64_t *argument2)
{
  uint64_t value1;

  value1 = *argument2;
  if (value1 != 0) {
    *(uint32_t *)(value1 + 0x20) = *(int *)(value1 + 0x20) + 1U & 0x8fbfffff;
  }
  FUN_142081560((uint64_t)(argument1), (uint64_t)(value1));
  if (((value1 == 0) || ((value1 & 1) != 0)) || ((*(uint32_t *)(value1 + 0x20) & 0x3fffff) == 0)) {
    return;
  }
  *(uint32_t *)(value1 + 0x20) = *(uint32_t *)(value1 + 0x20) - 1;
  FUN_1420c6790((uint64_t)(value1));
  return;
}
}   // namespace f4m_1421bfe70

// @f4 0x1421bffa0
namespace f4m_1421bffa0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Scaleform::MsgFormat::FormatD1<int>  // src: PDB 1.10.155

extern unsigned __int64 DAT_146577eb0;

extern "C" bool FUN_1421b8b90(void* self);  // Scaleform::MsgFormat::NextFormatter  // src: PDB 1.10.155
extern "C" void* FUN_1421b5570(void* buffer, void* self, int value);  // Scaleform::LongFormatter::LongFormatter  // src: PDB 1.10.155
extern "C" void FUN_1421b69a0(void* self, void* formatter, bool bind);  // Scaleform::MsgFormat::Bind  // src: PDB 1.10.155

struct MemoryHeapVTable
{
    char reserved[0x48];
    void* (*Alloc)(void* self, unsigned __int64 size, unsigned __int64 alignment, const void* info);
};

struct MemoryHeap_1421bffa0
{
    MemoryHeapVTable* vtable;
};

struct StackMemPool
{
    MemoryHeap_1421bffa0* pHeap;
    char Buff[0x200];
    char* BuffPtr;
    unsigned __int64 BuffSize;
};

struct MsgFormat
{
    void* vtable;
    unsigned char EscapeChar;
    unsigned char FirstArgNum;
    unsigned char pad0A[0x1D6];
    StackMemPool MemPool;
};

// Scaleform::MsgFormat::FormatD1<unsigned int> in the 2019 PC symbols; placeholder name kept (template: Scaleform::MsgFormat::FormatD1<unsigned int>)
extern "C" void FUN_1421bffa0(MsgFormat* self, int* value)
{
    if (FUN_1421b8b90(self))
    {
        StackMemPool* pool = &self->MemPool;
        while (true)
        {
            char* buffer;
            if (pool->BuffSize >= 0x60)
            {
                buffer = pool->BuffPtr;
                pool->BuffPtr = (char*)((((unsigned __int64)buffer + 0x5F) & ~7ull) + 8);
                unsigned __int64 used = (unsigned __int64)pool->BuffPtr - (unsigned __int64)pool - 8;
                pool->BuffSize = (used < 0x200) ? (0x200 - used) : 0;
            }
            else
            {
                if (pool->pHeap != nullptr)
                    buffer = (char*)((MemoryHeapVTable*)pool->pHeap->vtable)->Alloc(pool->pHeap, 0x60, 8, nullptr);
                else
                    buffer = (char*)((MemoryHeapVTable*)((MemoryHeap_1421bffa0*)DAT_146577eb0)->vtable)->Alloc((MemoryHeap_1421bffa0*)DAT_146577eb0, 0x60, 8, nullptr);
            }

            FUN_1421b69a0(self, buffer ? FUN_1421b5570(buffer, self, *value) : nullptr, true);
            if (!FUN_1421b8b90(self))
                break;
        }
    }

    ++self->FirstArgNum;
}
}   // namespace f4m_1421bffa0
