// src/f4staging/f4blk_142290000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x14229d000
namespace f4m_14229d000 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580f98;
extern void (*DAT_146580f90)(uint64_t, void*, Object*, void*);

void FUN_14229d000(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580f90(DAT_146580f98 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229d000

// @f4 0x14229d020
namespace f4m_14229d020 {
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
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580d90)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d020
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 30, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580d90)(args.Result, args.a0);
}
}   // namespace f4m_14229d020

// @f4 0x14229d090
namespace f4m_14229d090 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_146580fa8;
extern void (*DAT_146580fa0)(uint64_t, void*, Object*, void*);

void FUN_14229d090(int32_t first, void* second, Object* object, void* value)
{
    DAT_146580fa0(DAT_146580fa8 + object->unknown010, value, object, value);
}
}   // namespace f4m_14229d090

// @f4 0x14229d0b0
namespace f4m_14229d0b0 {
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

namespace Classes { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_utils::ByteArray::*DAT_146580e50)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d0b0
template <>
void ThunkFunc1<Classes::fl_utils::ByteArray, 0, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Classes::fl_utils::ByteArray* obj = static_cast<Classes::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580e50)(args.Result, args.a0);
}
}   // namespace f4m_14229d0b0

// @f4 0x14229d2c0
namespace f4m_14229d2c0 {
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

struct ThunkInfo_14229d2c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229d2c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229d2c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14229d2c0 DAT_146580db0;

struct UnboxArg_14229d2c0 {
    VM_14229d2c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229d2c0(VM_14229d2c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d2c0
void FUN_14229d2c0(
    const void*,
    VM_14229d2c0& vm,
    const ThunkInfo_14229d2c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229d2c0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580db0.adj;
        DAT_146580db0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229d2c0

// @f4 0x14229d460
namespace f4m_14229d460 {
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

struct ThunkInfo_14229d460 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14229d460 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14229d460 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14229d460 DAT_146580dc0;

struct UnboxArg_14229d460 {
    VM_14229d460* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14229d460(VM_14229d460& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14229d460
void FUN_14229d460(
    const void*,
    VM_14229d460& vm,
    const ThunkInfo_14229d460& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14229d460 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580dc0.adj;
        DAT_146580dc0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14229d460

// @f4 0x14229d4f0
namespace f4m_14229d4f0 {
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
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580dd0)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d4f0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 34, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580dd0)(args.Result, args.a0);
}
}   // namespace f4m_14229d4f0

// @f4 0x14229d680
namespace f4m_14229d680 {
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
extern const ClassInfo DAT_142ee1370;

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
extern const void* const DAT_142ee2710[];
extern const void* const DAT_142ee2690[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_utils
{
class Proxy : public Traits
{
public:
    Proxy(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ee2690;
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

namespace fl_utils
{
class Proxy;
}
}

namespace ClassTraits
{
namespace fl_utils
{
class Proxy : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Proxy(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ee2710;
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
namespace fl_utils
{
// src: PC_PDB_2019 0x14229d680
Pickable<Traits> Proxy::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Proxy), 0)) Proxy(vm, DAT_142ee1370));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_utils::Proxy), 0)) InstanceTraits::fl_utils::Proxy(vm, DAT_142ee1370));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Class), 0)) Class(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14229d680

// @f4 0x14229d8a0
namespace f4m_14229d8a0 {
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
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580e00)(Value& result, long a0);

// src: PC_PDB_2019 0x14229d8a0
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 37, const Value, long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580e00)(args.Result, args.a0);
}
}   // namespace f4m_14229d8a0

// @f4 0x14229d910
namespace f4m_14229d910 {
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
class ByteArray : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580e10)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14229d910
template <>
void ThunkFunc1<Instances::fl_utils::ByteArray, 38, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580e10)(args.Result, args.a0);
}
}   // namespace f4m_14229d910

// @f4 0x14229dd30
namespace f4m_14229dd30 {
struct Value_14229dd30
{
    uint32_t flags;      
    uint32_t unk04;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
};

void FUN_14207db50(Value_14229dd30* value);
void FUN_14207dae0(Value_14229dd30* value);

Value_14229dd30* FUN_14229dd30(Value_14229dd30* dest, Value_14229dd30* src)
{
    dest->flags = src->flags;
    dest->unk08 = src->unk08;
    dest->unk10 = src->unk10;
    dest->unk18 = src->unk18;

    uint32_t flags = src->flags;
    if ((int)(flags & 0x1F) > 9)
    {
        uint32_t shifted = flags >> 9;
        if ((uint8_t)shifted & 1)
            FUN_14207db50(src);
        else
            FUN_14207dae0(src);
    }

    return dest;
}
}   // namespace f4m_14229dd30

// @f4 0x14229dd90
namespace f4m_14229dd90 {
void FUN_1420be0d0(void*);

void* FUN_14229dd90(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14229dd90

// @f4 0x14229ddb0
namespace f4m_14229ddb0 {
void FUN_1420be0d0(void*);

void* FUN_14229ddb0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddb0

// @f4 0x14229ddd0
namespace f4m_14229ddd0 {
void FUN_1420be0d0(void*);

void* FUN_14229ddd0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddd0

// @f4 0x14229ddf0
namespace f4m_14229ddf0 {
void FUN_1420be0d0(void*);

void* FUN_14229ddf0(void* apArg1)
{
    FUN_1420be0d0(apArg1);
    return apArg1;
}
}   // namespace f4m_14229ddf0

// @f4 0x14229de10
namespace f4m_14229de10 {
struct Value_14229dd30;

struct Object_14229de10;

struct Variant_14229de10 {
    int32_t bits;        
    uint64_t value;      
    uint64_t extra1;     
    uint64_t extra2;     
};
void FUN_14207db50(Value_14229dd30*);
void FUN_14207dae0(Value_14229dd30*);
void FUN_1420c6b30(void*);
void FUN_1420c6890(void*);
bool FUN_1420d6340(Object_14229de10* object, Variant_14229de10* value);

static inline void ReleaseSource_14229de10(Variant_14229de10* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_14207db50((Value_14229dd30*)value);
        else
            FUN_14207dae0((Value_14229dd30*)value);
    }
}

static inline void ReleaseLocal_14229de10(Variant_14229de10* value)
{
    int bitsCopy = value->bits;
    if ((bitsCopy & 0x1f) > 9) {
        if ((uint8_t)((uint32_t)bitsCopy >> 9) & 1)
            FUN_1420c6b30((void*)value);
        else
            FUN_1420c6890((void*)value);
    }
}

bool FUN_14229de10(Object_14229de10* object, Variant_14229de10* value)
{
    Variant_14229de10 local;
    local.value = value->value;
    local.bits = value->bits;
    local.extra1 = value->extra1;
    local.extra2 = value->extra2;
    ReleaseSource_14229de10(value);
    bool result = FUN_1420d6340(object, &local);
    ReleaseLocal_14229de10(&local);
    return result;
}
}   // namespace f4m_14229de10

// @f4 0x14229ded0
namespace f4m_14229ded0 {
struct S { bool f; };
uint32_t FUN_142074ea0(S* p);

uint32_t FUN_14229ded0(void* unused)
{
    S s = S();
    return FUN_142074ea0(&s);
}
}   // namespace f4m_14229ded0

// @f4 0x14229def0
namespace f4m_14229def0 {
struct NodeRef
{
    void* m_p;
};

struct SmallFlag
{
    char m_value;
};

unsigned __int64 FUN_142074ea0(void* pThis, const void* pData);

unsigned __int64 FUN_14229def0(void* pThis, const NodeRef& data)
{
    char temp[1] = {};
    return FUN_142074ea0(&temp, data.m_p);
}
}   // namespace f4m_14229def0

// @f4 0x14229df10
namespace f4m_14229df10 {
namespace Scaleform { namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        bool state;
    };
    uint32_t Flags;
    uint32_t pad04;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
};
}}}

uint64_t FUN_142074ea0(Scaleform::GFx::AS3::Value::HashFunctor* functor, const Scaleform::GFx::AS3::Value* key);

namespace Scaleform {

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeAltHashF
    {
        template <class T>
        uint64_t operator()(const T& data) const;
    };
    C First;
    U Second;
};

// src: PC_PDB_2019 0x14229df10
template <>
template <>
uint64_t HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor>::NodeAltHashF::operator()<GFx::AS3::Value>(const GFx::AS3::Value& data) const
{
    GFx::AS3::Value::HashFunctor hash = GFx::AS3::Value::HashFunctor();
    return FUN_142074ea0(&hash, &data);
}

}
}   // namespace f4m_14229df10

// @f4 0x14229df30
namespace f4m_14229df30 {
// src: PC_PDB_2019 0x14229df30
// Scaleform HashSetBase<HashNode<AS3::Value, AS3::Value>>::Add: hashes the node's key and adds the node.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct HashFunctor
    {
        unsigned __int64 FUN_142074ea0(const Value& v) const;   // the value hash (not bound to its name)
        unsigned __int64 operator()(const Value& v) const { return FUN_142074ea0(v); }
    };

    uint8_t data[0x20];
};
}
}

typedef GFx::AS3::Value AS3Value;

template <class T, int SID>
struct AllocatorLH
{
};

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;

        unsigned __int64 GetHash() const { return HashF()(*pFirst); }
    };

    struct NodeHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return data.GetHash();
        }
    };

    struct NodeAltHashF
    {
        template <class K>
        unsigned __int64 operator()(const K& data) const
        {
            return HashF()(data);
        }
    };

    unsigned __int64 GetHash() const { return HashF()(First); }

    C First;
    U Second;
};

template <class C, class HashF>
class HashsetCachedEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF>
class HashsetCachedNodeEntry
{
public:
    __int64 NextInChain;
    unsigned __int64 HashValue;
    C Value;
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    struct TableType
    {
        unsigned __int64 EntryCount;
        unsigned __int64 SizeMask;
    };

    template <class CRef>
    void Add(void* pmemAddr, const CRef& key);

private:
    template <class K>
    __int64 findIndexAlt(const K& key) const;

    template <class K>
    __int64 findIndexCore(const K& key, unsigned __int64 hashValue) const;

    template <class CRef>
    void add(void* pmemAddr, const CRef& key, unsigned __int64 hashValue);

    TableType* pTable;
};

typedef HashNode<AS3Value, AS3Value, AS3Value::HashFunctor> ValueNode;
typedef HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> NodeEntry;

template <>
template <>
void HashSetBase<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF, AllocatorLH<AS3Value, 2>, NodeEntry>::Add<ValueNode>(
    void* pmemAddr, const ValueNode& key)
{
    const unsigned __int64 hashValue = ValueNode::NodeHashF()(key);
    add(pmemAddr, key, hashValue);
}
}
}   // namespace f4m_14229df30

// @f4 0x14229df80
namespace f4m_14229df80 {
namespace Scaleform {

namespace GFx { namespace AS3 {
class Value
{
public:
    struct HashFunctor
    {
        char state;
        uint64_t FUN_142074ea0(const Value& v) const throw();
    };
    char data[0x20];
};
}}

template <class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
        template <class R> uint64_t operator()(const R& data) const
        {
            GFx::AS3::Value::HashFunctor h = GFx::AS3::Value::HashFunctor();
            return h.FUN_142074ea0(*data.pFirst);
        }
    };
    struct NodeAltHashF {};
    struct NodeRef
    {
        const C* pFirst;
        const U* pSecond;
    };
};

template <class T, int Id>
struct AllocatorLH {};

template <class T, class HashF>
class HashsetCachedNodeEntry {};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet;

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSetBase
{
public:
    void* pTable;

private:
    friend class HashSet<C, HashF, AltHashF, Allocator, Entry>;
    template <class K>
    void add(void* pheapAddr, const K& key, uint64_t hashValue);
};

template <class C, class HashF, class AltHashF, class Allocator, class Entry>
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
public:
    template <class K>
    void Add(const K& key);
};

typedef HashNode<GFx::AS3::Value, GFx::AS3::Value, GFx::AS3::Value::HashFunctor> ValueNode;
typedef HashSet<ValueNode, ValueNode::NodeHashF, ValueNode::NodeAltHashF,
    AllocatorLH<GFx::AS3::Value, 2>, HashsetCachedNodeEntry<ValueNode, ValueNode::NodeHashF> > ValueHashSet;

// src: PC_PDB_2019 0x14229df80
template <>
template <>
void ValueHashSet::Add<ValueNode::NodeRef>(const ValueNode::NodeRef& key)
{
    uint64_t hashValue = ValueNode::NodeHashF()(key);
    this->add(this, key, hashValue);
}

}
}   // namespace f4m_14229df80

// @f4 0x14229dfc0
namespace f4m_14229dfc0 {
struct Value_14229dfc0
{
    char data[0x20];
};

struct HashFunctor_14229dfc0
{
    
    uint64_t FUN_142074ea0(const Value_14229dfc0& v) const throw();
};

struct NodeRef_14229dfc0
{
    const Value_14229dfc0* pFirst;
    const Value_14229dfc0* pSecond;
};

struct NodeHashF_14229dfc0
{
    uint64_t operator()(const NodeRef_14229dfc0& data) const
    {
        return HashFunctor_14229dfc0().FUN_142074ea0(*data.pFirst);
    }
};

class HashSet_14229dfc0
{
public:
    void FUN_14229eb70(void* pmemAddr, const NodeRef_14229dfc0& key, uint64_t hashValue) throw();   // add
    void FUN_14229dfc0(void* pmemAddr, const NodeRef_14229dfc0& key);                        // Add
    void* pTable;
};

void HashSet_14229dfc0::FUN_14229dfc0(void* pmemAddr, const NodeRef_14229dfc0& key)
{
    uint64_t hashValue = NodeHashF_14229dfc0()(key);
    FUN_14229eb70(pmemAddr, key, hashValue);
}
}   // namespace f4m_14229dfc0
