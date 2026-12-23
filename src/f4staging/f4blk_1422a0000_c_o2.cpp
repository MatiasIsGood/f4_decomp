// src/f4staging/f4blk_1422a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x1422ac040
namespace f4m_1422ac040 {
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
extern int32_t DAT_1465812a8;
extern void (*DAT_1465812a0)(uint64_t target, void* context, uint32_t flag);

void FUN_1422ac040(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_1465812a0(target + DAT_1465812a8, context, flag);
}
}   // namespace f4m_1422ac040

// @f4 0x1422ac180
namespace f4m_1422ac180 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    Object2* m30; // +0x30
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf6();
    virtual void vf5();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual Object4* vf10(int, int32_t);
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
    uint8_t pad8[0x70];
    uint32_t m78; // +0x78
    uint8_t pad7c[0x54];
    void* md0; // +0xd0
};

extern unsigned char DAT_142ee5270[];
extern unsigned char DAT_142ee6140[];
void* FUN_142166e80(Object4*, Object*, void*);

void* FUN_1422ac180(Object3* apArg1, Object* apArg2)
{
    Object4* __restrict result = (Object4*)(apArg2->m30->vf10(0xd8, 0));
    if (result)
    {
        FUN_142166e80(result, apArg2, DAT_142ee5270);
        apArg1->m0 = result;
        result->m0 = DAT_142ee6140;
        result->md0 = 0;
        result->m78 = 0xb;
        return apArg1;
    }
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1422ac180

// @f4 0x1422ac210
namespace f4m_1422ac210 {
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
extern const ClassInfo DAT_142ee53b0;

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
extern const void* const DAT_142ee5ca0[];
extern const void* const DAT_142ee5c20[];
extern const void* const DAT_142ee5d00[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_double : public Traits
{
public:
    Vector_double(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee5c20;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_double : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_double(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee5ca0;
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
class Vector_doubleClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_doubleClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5d00;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac210
Pickable<Traits> Vector_double::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_double), 0)) Vector_double(vm, DAT_142ee53b0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_double), 0))
            InstanceTraits::fl_vec::Vector_double(vm, DAT_142ee53b0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_doubleClass), 0)) Vector_doubleClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac210

// @f4 0x1422ac370
namespace f4m_1422ac370 {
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
extern const ClassInfo DAT_142ee5410;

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
extern const void* const DAT_142ee5a30[];
extern const void* const DAT_142ee59b0[];
extern const void* const DAT_142ee5a90[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_uint : public Traits
{
public:
    Vector_uint(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee59b0;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_uint : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_uint(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee5a30;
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
class Vector_uintClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_uintClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5a90;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac370
Pickable<Traits> Vector_uint::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_uint), 0)) Vector_uint(vm, DAT_142ee5410));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_uint), 0))
            InstanceTraits::fl_vec::Vector_uint(vm, DAT_142ee5410));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_uintClass), 0)) Vector_uintClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac370

// @f4 0x1422ac460
namespace f4m_1422ac460 {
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
extern const ClassInfo DAT_142ee5348;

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
extern const void* const DAT_142ee54d0[];
extern const void* const DAT_142ee5530[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector : public Traits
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

namespace fl_vec
{
class Vector;
}
}

namespace ClassTraits
{
namespace fl_vec
{
class Vector : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee54d0;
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
class VectorClass : public Class
{
public:
    __declspec(nothrow) explicit VectorClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5530;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac460
Pickable<Traits> Vector::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector), 0)) Vector(vm, DAT_142ee5348));
    InstanceTraits::fl_vec::Vector* instance =
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector), 0)) InstanceTraits::fl_vec::Vector;
    Pickable<InstanceTraits::Traits> instanceTraits(
        instance ? FUN_142166ee0(instance, vm, DAT_142ee5348) : 0);
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(VectorClass), 0)) VectorClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac460

// @f4 0x1422ac550
namespace f4m_1422ac550 {
namespace Scaleform { namespace GFx { namespace AS3 {

class VM { public: char pad00[0xa8]; bool HandleException; };

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    bool Result;
};

class Value
{
public:
    CheckResult Convert2UInt32(unsigned long& v) const;
    unsigned long Flags;        // 0x00
    void* Bonus;                // 0x08
    void* object;               // 0x10
    void* extra;                // 0x18
};

struct ThunkInfo { char pad[0x30]; };

class BaseA { public: virtual ~BaseA(); };
class BaseB { public: virtual ~BaseB(); };

namespace Instances { namespace fl_vec {
class Vector_int : public BaseA, public BaseB
{
public:
    void Dummy(const Value& result, unsigned long a0);
};
}}

extern void (Instances::fl_vec::Vector_int::*DAT_146581400)(const Value& result, unsigned long a0);

template <class T, unsigned long N, class R, class A0> struct ThunkFunc1;

template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& v, Value& r) : vm(v), result(r), a0(0) {}
    VM& vm;
    Value& result;
    A0 a0;
};

template <>
struct ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>
{
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1422ac550
void ThunkFunc1<Instances::fl_vec::Vector_int, 1, const Value, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_vec::Vector_int* self = (Instances::fl_vec::Vector_int*)obj.object;
    UnboxArgV1<unsigned long> args(vm, result);
    if (argc > 0)
        argv[0].Convert2UInt32(args.a0);
    if (!vm.HandleException)
        (self->*DAT_146581400)(args.result, args.a0);
}

}}}
}   // namespace f4m_1422ac550

// @f4 0x1422ac5c0
namespace f4m_1422ac5c0 {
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
extern int32_t DAT_146581418;
extern void (*DAT_146581410)(uint64_t target, void* context, uint32_t flag);

void FUN_1422ac5c0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146581410(target + DAT_146581418, context, flag);
}
}   // namespace f4m_1422ac5c0

// @f4 0x1422ac620
namespace f4m_1422ac620 {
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
extern const ClassInfo DAT_142ee5470;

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
extern const void* const DAT_142ee57c0[];
extern const void* const DAT_142ee5740[];
extern const void* const DAT_142ee5820[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_vec
{
class Vector_int : public Traits
{
public:
    Vector_int(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        flags |= 1;
        VirtualTable = DAT_142ee5740;
    }

private:
    char TraitState[0x68];
    unsigned __int64 flags;
    char TraitState2[0x78];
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

namespace fl_vec
{
class Vector_int : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Vector_int(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee57c0;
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
class Vector_intClass : public Class
{
public:
    __declspec(nothrow) explicit Vector_intClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ee5820;
    }
};
}

namespace ClassTraits
{
namespace fl_vec
{
// src: PC_PDB_2019 0x1422ac620
Pickable<Traits> Vector_int::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Vector_int), 0)) Vector_int(vm, DAT_142ee5470));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_vec::Vector_int), 0))
            InstanceTraits::fl_vec::Vector_int(vm, DAT_142ee5470));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Vector_intClass), 0)) Vector_intClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422ac620

// @f4 0x1422ac860
namespace f4m_1422ac860 {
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

namespace Instances { namespace fl_vec { 
class Vector_uint : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_vec::Vector_uint::*DAT_146581570)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x1422ac860
template <>
void ThunkFunc1<Instances::fl_vec::Vector_uint, 1, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_vec::Vector_uint* obj = static_cast<Instances::fl_vec::Vector_uint*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146581570)(args.Result, args.a0);
}
}   // namespace f4m_1422ac860

// @f4 0x1422ac8d0
namespace f4m_1422ac8d0 {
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
extern int32_t DAT_146581588;
extern void (*DAT_146581580)(uint64_t target, void* context, uint32_t flag);

void FUN_1422ac8d0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_146581580(target + DAT_146581588, context, flag);
}
}   // namespace f4m_1422ac8d0

// @f4 0x1422ac9d0
namespace f4m_1422ac9d0 {
namespace Scaleform
{
    template<class C>
    class Ptr
    {
    public:
        C* GetPtr() const { return pObject; }

        C* pObject;
    };
}

namespace Scaleform { namespace GFx
{
    class ASStringManager;

    class ASStringNode
    {
    public:
        void AddRef() { RefCount++; }
        void Release()
        {
            if (--RefCount == 0)
                ReleaseNode();
        }

        void ReleaseNode();

        const char*      pData;
        ASStringManager* pManager;
        ASStringNode*    pNextAlloc;
        uint32_t         RefCount;
        uint32_t         HashFlags;
        uint32_t         Size;
    };

    class ASStringManager
    {
    public:
        ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }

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
        ASStringNode EmptyStringNode;
    };

    class ASConstString
    {
    public:
        ASStringManager* GetManager() const { return pNode->pManager; }

    protected:
        void AssignNode(ASStringNode* pnode) const
        {
            pnode->AddRef();
            pNode->Release();
            pNode = pnode;
        }

        mutable ASStringNode* pNode;
    };

    class ASString : public ASConstString
    {
    public:
        void operator=(const ASString& src) { AssignNode(src.pNode); }

        // A null node assigns the empty string.
        // src: PC_PDB_2019 0x1422ac9d0
        template<class T>
        void operator=(const T& str)
        {
            if (str.GetPtr())
                AssignNode(str.GetPtr());
            else
                AssignNode(GetManager()->GetEmptyStringNode());
        }
    };
} }

namespace Scaleform { namespace GFx
{
    template void ASString::operator=(const Ptr<ASStringNode>& str);
} }
}   // namespace f4m_1422ac9d0

// @f4 0x1422aca10
namespace f4m_1422aca10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_1422aca10(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422aca10

// @f4 0x1422aca30
namespace f4m_1422aca30 {
void FUN_1420be0d0(void*);

void* FUN_1422aca30(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422aca30

// @f4 0x1422aca50
namespace f4m_1422aca50 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_1422aca50(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422aca50

// @f4 0x1422aca70
namespace f4m_1422aca70 {
void FUN_1420be0d0(void*);

void* FUN_1422aca70(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422aca70

// @f4 0x1422aca90
namespace f4m_1422aca90 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_1422aca90(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422aca90

// @f4 0x1422acab0
namespace f4m_1422acab0 {
void FUN_1420be0d0(void*);

void* FUN_1422acab0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acab0

// @f4 0x1422acad0
namespace f4m_1422acad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_1422acad0(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422acad0

// @f4 0x1422acaf0
namespace f4m_1422acaf0 {
void FUN_1420be0d0(void*);

void* FUN_1422acaf0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acaf0

// @f4 0x1422acb10
namespace f4m_1422acb10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

void FUN_1420812d0(void*, void*);

void* FUN_1422acb10(void* apArg1, Object* apArg2)
{
    FUN_1420812d0(apArg1, apArg2->m0);
    return apArg1;
}
}   // namespace f4m_1422acb10

// @f4 0x1422acb30
namespace f4m_1422acb30 {
void FUN_1420be0d0(void*);

void* FUN_1422acb30(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_1422acb30
