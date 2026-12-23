// src/f4staging/f4blk_142150000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142156130
namespace f4m_142156130 {
// src: PC_PDB_2019 0x142156130
// Scaleform AS3 thunk for Math method 2 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142156130)(double& result, double a0);
extern MathMethod142156130 DAT_14657d980;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 2, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d980)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142156130

// @f4 0x142156210
namespace f4m_142156210 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_142156210
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_142156210
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142156210* heap;
};

struct ClassTraits_142156210;
struct InstanceTraits_142156210;
struct Class_142156210;

extern const char DAT_142ebc6a8;
extern const char DAT_142ec1120;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;

void FUN_142064560(ClassTraits_142156210* self, Machine_142156210* machine, const void* info);
void FUN_14205ef80(InstanceTraits_142156210* self, Machine_142156210* machine, const void* info);
void FUN_14205f840(Class_142156210* self, ClassTraits_142156210* classTraits);
void FUN_1420cfe40(ClassTraits_142156210* self, InstanceTraits_142156210* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142156210
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142156210(Machine_142156210* machine)
    {
        FUN_142064560(this, machine, &DAT_142ebc6a8);
        vtable = &DAT_142ec1120;
    }

    static void* operator new(size_t size, Heap_142156210* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156210*) {}
};

// Instance traits of this class.
struct InstanceTraits_142156210
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142156210(Machine_142156210* machine)
    {
        FUN_14205ef80(this, machine, &DAT_142ebc6a8);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_142156210* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156210*) {}
};

// The class object itself.
struct Class_142156210
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142156210(ClassTraits_142156210* classTraits)
    {
        FUN_14205f840(this, classTraits);
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_142156210* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156210*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142156210
{
    ClassTraits_142156210* pointer;

    explicit TraitsPointer_142156210(ClassTraits_142156210* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142156210 FUN_142156210(Machine_142156210* machine)
{
    Heap_142156210* heap = machine->heap;

    TraitsPointer_142156210 classTraits(new (heap) ClassTraits_142156210(machine));

    InstanceTraits_142156210* instanceTraits = new (heap) InstanceTraits_142156210(machine);
    FUN_1420cfe40(classTraits.pointer, instanceTraits);

    new (heap) Class_142156210(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142156210

// @f4 0x142156300
namespace f4m_142156300 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142156300
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_142156300
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142156300* heap;
};

struct ClassTraits_142156300;
struct InstanceTraits_142156300;
struct Class_142156300;

extern const char DAT_142ebdf40;
extern const char DAT_142ec0c90;
extern const char DAT_142ec0c10;
extern const char DAT_142ec0cf0;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142156300
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142156300(Machine_142156300* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdf40);
        vtable = &DAT_142ec0c90;
    }

    static void* operator new(size_t size, Heap_142156300* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156300*) {}
};

// Instance traits of this class.
struct InstanceTraits_142156300
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142156300(Machine_142156300* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebdf40);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_142156300* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156300*) {}
};

// The class object itself.
struct Class_142156300
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142156300(ClassTraits_142156300* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ec0cf0;
    }

    static void* operator new(size_t size, Heap_142156300* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156300*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142156300
{
    ClassTraits_142156300* pointer;

    explicit TraitsPointer_142156300(ClassTraits_142156300* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142156300 FUN_142156300(Machine_142156300* machine)
{
    Heap_142156300* heap = machine->heap;

    TraitsPointer_142156300 classTraits(new (heap) ClassTraits_142156300(machine));

    InstanceTraits_142156300* instanceTraits = new (heap) InstanceTraits_142156300(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_142156300(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142156300

// @f4 0x1421563f0
namespace f4m_1421563f0 {
namespace Scaleform {
namespace GFx {

// A node of the string table, shared by reference count.
class ASStringNode {
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    uint32_t RefCount;
};

// The string table; its empty string node is part of it.
class ASStringManager {
public:
    void* pAllocations[8];
    ASStringNode EmptyStringNode;
};

class ASString {
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl {
class __multiple_inheritance QName;
} // namespace fl
} // namespace Instances

// The script VM's string manager: the builtin strings, then the string table.
class StringManager {
public:
    ASStringNode* GetEmptyStringNode() const { return &pStringManager->EmptyStringNode; }

    void* builtins[0x41];
    ASStringManager* pStringManager;
};

// A script value; an object value holds the object in its first value word.
class Value {
public:
    void AssignUnsafe(const ASString& v);
    void* GetObject() const { return value.first; }

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
    StringManager& GetStringManager() const { return StringManagerRef; }
    bool IsException() const { return HandleException; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    void* OpStack[4];
    void* RegisterFile[5];
    void* ScopeStack[4];
    bool HandleException;
};

// Holds the result of a method with no arguments until it is converted back into the result value.
template <typename R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(vm.GetStringManager().GetEmptyStringNode()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.AssignUnsafe(r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <typename T, size_t N, typename R>
struct ThunkFunc0 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The method that ThunkFunc0<QName, 0, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl::QName::*DAT_14657e1d0)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 0 of QName on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421563f0
template <>
void ThunkFunc0<Instances::fl::QName, 0, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl::QName* obj = static_cast<Instances::fl::QName*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e1d0)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421563f0

// @f4 0x142156500
namespace f4m_142156500 {
// src: PC_PDB_2019 0x142156500
// Scaleform AS3 thunk for Math method 3 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142156500)(double& result, double a0);
extern MathMethod142156500 DAT_14657d990;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 3, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d990)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142156500

// @f4 0x1421566e0
namespace f4m_1421566e0 {
// src: Scaleform GFx 4.3.28, GFx/AS3/Obj/AS3_Obj_int.cpp:194 (int_::toExponentialProto), CoerceValue inlined
// src: PC_PDB_2019 0x1421566e0
namespace Scaleform { namespace GFx {
class ASStringNode
{
public:
    void ReleaseNode();
    char pad0[0x18];
    unsigned RefCount;
    void Release() { unsigned n = --RefCount; if (n == 0) ReleaseNode(); }
};
namespace AS3 {
class ASString
{
public:
    ASString() : pNode(0) {}
    ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};
class CheckResult
{
public:
    operator bool() const { return Result; }
    bool Result;
};
struct ThunkInfo { };
class VM;
class Value
{
public:
    enum KindType { kUndefined = 0, kBoolean, kInt, kUInt, kNumber, kThunk, kMethodInd, kVTableInd, kInstanceTraits, kClassTraits, kString };
    enum { kindMask = 0x1F, weakRefMask = 0x200 };
    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value() { Release(); }
    CheckResult Convert2Int32(long& result) const;
    KindType GetKind() const { return static_cast<KindType>(Flags & kindMask); }
    bool IsRefCounted() const { return GetKind() > kClassTraits; }
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
    void SetKind(KindType v) { Flags = (Flags & ~kindMask) | static_cast<unsigned>(v); }
    void SetSInt32(int v)
    {
        Release();
        SetKind(kInt);
        value = v;
    }
private:
    void ReleaseWeakRef();
    void ReleaseInternal();
public:
    unsigned Flags;
    void* Bonus;
    union VU
    {
        VU() {}
        VU(long v) { VS._1 = v; }
        double VNumber;
        struct { long _1; void* _2; } VS;
    };
    VU value;
};
class IntTraits;
class VM
{
public:
    IntTraits& GetClassTraitsSInt() { return *TraitsInt; }
    char pad[512];
    IntTraits* TraitsInt;
    char pad2[200];
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void FUN_1420d8800(const Error& e);
};
class IntTraits
{
public:
    bool CoerceValue(const Value& value, Value& result) const;
};
inline bool IntTraits::CoerceValue(const Value& value, Value& result) const
{
    long r;
    if (value.Convert2Int32(r))
    {
        result.SetSInt32(r);
        return true;
    }
    return false;
}
namespace InstanceTraits { namespace fl {
class int_
{
public:
    static void AS3toExponential(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};
void int_::toExponentialProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Value coerced_this;
    if (!vm.GetClassTraitsSInt().CoerceValue(_this, coerced_this))
        return vm.FUN_1420d8800(VM::Error(VM::eCheckTypeFailedError, vm));
    AS3toExponential(ti, vm, coerced_this, result, argc, argv);
}
}}
}}}
}   // namespace f4m_1421566e0

// @f4 0x142156810
#pragma push_macro("SF_INLINE")
namespace f4m_142156810 {
// Scaleform GFx AS3: uint.prototype.toFixed thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        long VInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Int32(long& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetSInt32(long v)
    {
        Release();
        SetKind(kInt);
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class int_
{
public:
    static void AS3toFixed(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceInt(const Value& v, Value& result)
{
    long r;
    if (!v.Convert2Int32(r))
        return false;
    result.SetSInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142156810
void int_::toFixedProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toFixed(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142156810
#pragma pop_macro("SF_INLINE")

// @f4 0x142156940
namespace f4m_142156940 {
// src: PC_PDB_2019 0x142156940
// Scaleform AS3 thunk for Math method 4 (two Number arguments, returns a Number): unboxes the arguments (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142156940)(double& result, double a0, double a1);
extern MathMethod142156940 DAT_14657d9a0;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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
            argv[0].Convert2Number(a0);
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
            argv[1].Convert2Number(a1);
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
void ThunkFunc2<Classes::fl::Math, 4, double, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV2<double, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d9a0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142156940

// @f4 0x142156a70
#pragma push_macro("SF_INLINE")
namespace f4m_142156a70 {
// Scaleform GFx AS3: uint.prototype.toPrecision thunk.
// Q14: Scaleform's SF_INLINE is __forceinline under MSVC (SF_Types.h).
#define SF_INLINE __forceinline

namespace Scaleform {

typedef unsigned long UInt32;

namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode();
    void* pData;
    void* pManager;
    void* pNextAlloc;
    int RefCount;
    SF_INLINE void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASString
{
public:
    SF_INLINE ~ASString() { pNode->Release(); }
    ASStringNode* pNode;
};

namespace AS3 {

class CheckResult
{
public:
    CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
private:
    bool Result;
};

class VM;

class Value
{
public:
    typedef double Number;
    enum KindType { kInt = 2 };
    enum { kKindMask = 0x1f, kWeakRef = 0x200 };

    union VU
    {
        long VInt;
        Number VNumber;
        struct { void* V1; void* V2; };
    };

    Value() : Flags(0) { Bonus.pWeakProxy = 0; }
    SF_INLINE ~Value() { Release(); }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    void SetKind(KindType k) { Flags = (Flags & ~kKindMask) | k; }

    CheckResult Convert2Int32(long& result) const;

    SF_INLINE void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }

    SF_INLINE void SetSInt32(long v)
    {
        Release();
        SetKind(kInt);
        VU tmp;
        tmp.VInt = v;
        value = tmp;
    }

private:
    void ReleaseInternal();
    void ReleaseWeakRef();

    unsigned int Flags;
    union { void* pWeakProxy; } Bonus;
    VU value;
};

struct ThunkInfo;

class VM
{
public:
    enum ErrorID { eCheckTypeFailedError = 1034 };
    class Error
    {
    public:
        Error(ErrorID id, VM& vm);
        int ID;
        ASString Message;
    };
    void ThrowUninitializedError(const Error& e);
};

namespace InstanceTraits { namespace fl {

class int_
{
public:
    static void AS3toPrecision(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
    static void toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

static SF_INLINE bool CoerceInt(const Value& v, Value& result)
{
    long r;
    if (!v.Convert2Int32(r))
        return false;
    result.SetSInt32(r);
    return true;
}

// src: PC_PDB_2019 0x142156a70
void int_::toPrecisionProto(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    VM& rvm = vm;
    Value coerced_this;
    if (!CoerceInt(_this, coerced_this))
        return rvm.ThrowUninitializedError(VM::Error(VM::eCheckTypeFailedError, rvm));
    AS3toPrecision(ti, vm, coerced_this, result, argc, argv);
}

} } } } } // namespace Scaleform::GFx::AS3::InstanceTraits::fl
}   // namespace f4m_142156a70
#pragma pop_macro("SF_INLINE")

// @f4 0x142156ba0
namespace f4m_142156ba0 {
// src: PC_PDB_2019 0x142156ba0
// Scaleform AS3 thunk for QName method 2 (a no-argument method returning a QName): unboxes the receiver, calls the
// method through the thunk's member-function pointer into the unboxed result and, unless the VM is handling an
// exception, boxes the returned object into the result value; then drops the returned pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
template <int Stat>
class RefCountBaseGC
{
public:
    void AddRef()
    {
        ++RefCount;
        RefCount &= 0x8fbfffff;
    }
    void Release()
    {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

private:
    void ReleaseInternal() const;

    uint8_t unk00[0x20];
    unsigned RefCount;
};

class Object : public RefCountBaseGC<328>
{
};

namespace Instances
{
namespace fl
{
struct QNameTraitsLink142156ba0
{
};

class QName : public Object, public QNameTraitsLink142156ba0
{
};
}
}

// An AS3 strong pointer: bit 0 set marks a pointer that holds no reference.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    template <class U>
    SPtr(const SPtr<U>& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
        {
            if ((uintptr_t)pObject & 1)
                pObject = (T*)((uintptr_t)pObject - 1);
            else
                pObject->Release();
        }
    }

    T* pObject;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(Object* apObject);

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

template <class T>
inline void BoxArgV(Value& arResult, const SPtr<T>& arValue)
{
    Value& rResult = arResult;
    SPtr<Object> value(arValue);
    rResult.AssignUnsafe(value.pObject);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

struct ThunkInfo;

typedef void (Instances::fl::QName::*QNameMethod142156ba0)(SPtr<Instances::fl::QName>& result);
extern QNameMethod142156ba0 DAT_14657e1f0;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl::QName, 2, SPtr<Instances::fl::QName> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl::QName* obj = reinterpret_cast<Instances::fl::QName*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::QName> > args(vm, result);
    (obj->*DAT_14657e1f0)(args.r);
}
}
}
}
}   // namespace f4m_142156ba0

// @f4 0x142156c50
namespace f4m_142156c50 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142156c50
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void* unk50(size_t size, const void* info);
};

struct Machine_142156c50
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142156c50* heap;
};

struct ClassTraits_142156c50;
struct InstanceTraits_142156c50;
struct Class_142156c50;

extern const char DAT_142ebc7a0;
extern const char DAT_142ec1180;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142156c50
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142156c50(Machine_142156c50* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebc7a0);
        vtable = &DAT_142ec1180;
    }

    static void* operator new(size_t size, Heap_142156c50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156c50*) {}
};

// Instance traits of this class.
struct InstanceTraits_142156c50
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142156c50(Machine_142156c50* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebc7a0);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_142156c50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156c50*) {}
};

// The class object itself.
struct Class_142156c50
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142156c50(ClassTraits_142156c50* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_142156c50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142156c50*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142156c50
{
    ClassTraits_142156c50* pointer;

    explicit TraitsPointer_142156c50(ClassTraits_142156c50* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142156c50 FUN_142156c50(Machine_142156c50* machine)
{
    Heap_142156c50* heap = machine->heap;

    TraitsPointer_142156c50 classTraits(new (heap) ClassTraits_142156c50(machine));

    InstanceTraits_142156c50* instanceTraits = new (heap) InstanceTraits_142156c50(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_142156c50(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142156c50

// @f4 0x142156d40
namespace f4m_142156d40 {
// src: PC_PDB_2019 0x142156d40
// Scaleform AS3 thunk for Math method 5 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142156d40)(double& result, double a0);
extern MathMethod142156d40 DAT_14657d9b0;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 5, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d9b0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142156d40

// @f4 0x142156e20
namespace f4m_142156e20 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace InstanceTraits {
class CTraits : public InstanceTraits::Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebd550;
extern void* DAT_142ec0220[];
extern void* DAT_142ec01a0[];
extern void* DAT_142ec0280[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of int_.
class int_ : public InstanceTraits::CTraits {
public:
    int_(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec01a0;
        traitsType = 2;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of int_.
class int_ : public Class {
public:
    int_(ClassTraits::Traits& traits) : Class(traits), MIN_VALUE(-2147483647 - 1), MAX_VALUE(2147483647)
    {
        vtable = DAT_142ec0280;
    }

    const int32_t MIN_VALUE;
    const int32_t MAX_VALUE;
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of int_.
class int_ : public ClassTraits::Traits {
public:
    int_(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec0220;
        traitsType = 2;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of int_.  src: PC_PDB_2019 0x142156e20
Pickable<Traits> int_::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) int_(vm, DAT_142ebd550));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::int_(vm, DAT_142ebd550));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::int_(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142156e20

// @f4 0x142156f90
namespace f4m_142156f90 {
// src: PC_PDB_2019 0x142156f90
// Scaleform AS3 thunk for Math method 6 (one Number argument, returns a Number): unboxes the argument (+Infinity
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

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
namespace Classes
{
namespace fl
{
class __multiple_inheritance Math;
}
}

typedef void (Classes::fl::Math::*MathMethod142156f90)(double& result, double a0);
extern MathMethod142156f90 DAT_14657d9c0;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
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

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Classes::fl::Math, 6, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657d9c0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142156f90
