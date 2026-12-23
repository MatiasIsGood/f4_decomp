// src/f4staging/f4blk_142150000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142158000
namespace f4m_142158000 {
// The script machine; only its pending-exception flag is used here.
struct Machine_142158000
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_142158000
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_142158000
    {
        Payload_142158000(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload_142158000(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_142158000 payload;
};

struct ThunkInfo_142158000;

struct ObjectBase_142158000
{
    void* unk00;
};

struct ObjectInterface_142158000
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_142158000 : ObjectBase_142158000, ObjectInterface_142158000
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_142158000
{
    BoolResult_142158000(Machine_142158000& machine, Value_142158000& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_142158000()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_142158000& machine;
    Value_142158000& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_142158000::* const DAT_14657dbd0)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_142158000(const ThunkInfo_142158000&, Machine_142158000& machine, const Value_142158000& object,
                   Value_142158000& result, unsigned int, const Value_142158000*)
{
    Object_142158000* target = (Object_142158000*)object.GetObject();
    BoolResult_142158000 unboxed(machine, result);
    (target->*DAT_14657dbd0)(unboxed.value);
}
}   // namespace f4m_142158000

// @f4 0x142158070
namespace f4m_142158070 {
namespace Scaleform { namespace GFx {

class ASStringManager;
struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    unsigned RefCount;

    void ReleaseNode();
};
class ASString {
    ASStringNode* pNode;
public:
    explicit ASString(ASStringNode* node) : pNode(node) { ++pNode->RefCount; }
    ~ASString()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
};
class ASStringManager {
public:
    ASStringNode* GetEmptyStringNode()
    {
        return reinterpret_cast<ASStringNode*>(reinterpret_cast<char*>(this) + 0x40);
    }
};

namespace AS3 {
struct ThunkInfo;
class Value;
class Object;
class Class {
public:
    Object& GetPrototype();
};
class Traits {
public:
    enum { traitsQName = 12 };
    unsigned GetTraitsType() const
    {
        return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this) + 0x78);
    }
    bool IsClassTraits() const
    {
        const uintptr_t flags = *reinterpret_cast<const uintptr_t*>(reinterpret_cast<const char*>(this) + 0x70);
        return static_cast<unsigned char>(flags >> 5) & 1;
    }
};
class StringManager {
    ASString Builtins[65];
    ASStringManager* pManager;
public:
    const ASString& GetEmptyString() const { return Builtins[0]; }
    ASStringManager& GetManager() const { return *pManager; }
};
class VM {
public:
    enum ErrorID { eIncompatibleObjectError = 1004 };
    class Error {
        ErrorID ID;
        ASString Message;
    public:
        Error(ErrorID id, VM& vm);
    };

    Class& FUN_1420a3360(); // Resolve the QName class.
    Traits& GetValueTraits(const Value& value) const;
    void ThrowUninitializedError(const Error& error);
    StringManager& GetStringManager() const
    {
        return **reinterpret_cast<StringManager* const*>(reinterpret_cast<const char*>(this) + 0x10);
    }
};
class Value {
    unsigned long Flags;
    uintptr_t Bonus;
    Object* pObject;
    uintptr_t Extra;
public:
    enum Kind { kObject = 12, kThunkFunction = 15 };
    bool IsObject() const
    {
        const unsigned kind = Flags & 0x1f;
        return kind >= kObject && kind <= kThunkFunction;
    }
    Object* GetObject() const { return pObject; }
    void Assign(const ASString& value);
};

namespace Instances { namespace fl {
class QName {
public:
    void AS3toString(ASString& result);
    static void toStringProto(const ThunkInfo&, VM& vm, const Value& self, Value& result,
                              unsigned argc, const Value* argv);
};

// src: reasoned from the registered QName method and sibling prototype helpers
void QName::toStringProto(const ThunkInfo&, VM& vm, const Value& self, Value& result, unsigned, const Value*)
{
    if (self.IsObject()) {
        const Object* object = self.GetObject();
        if (object == &vm.FUN_1420a3360().GetPrototype())
            return result.Assign(vm.GetStringManager().GetEmptyString());
    }
    const Traits& traits = vm.GetValueTraits(self);
    if (traits.GetTraitsType() == Traits::traitsQName && !traits.IsClassTraits()) {
        QName* qname = reinterpret_cast<QName*>(self.GetObject());
        ASString name(vm.GetStringManager().GetManager().GetEmptyStringNode());
        qname->AS3toString(name);
        result.Assign(name);
    } else {
        vm.ThrowUninitializedError(VM::Error(VM::eIncompatibleObjectError, vm));
    }
}

}}}}}
}   // namespace f4m_142158070

// @f4 0x142158170
namespace f4m_142158170 {
// src: PC_PDB_2019 0x142158170
// Scaleform AS3 thunk for Math method 13 (one Number argument, returns a Number): unboxes the argument (+Infinity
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

typedef void (Classes::fl::Math::*MathMethod142158170)(double& result, double a0);
extern MathMethod142158170 DAT_14657da30;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Classes::fl::Math, 13, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV1<double, double> args(vm, result, argc, argv, DefArgs1<double>(NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657da30)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142158170

// @f4 0x142158250
namespace f4m_142158250 {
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

enum TraitsType { Traits_String = 5 };

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x70];
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {
public:
    uint8_t instanceTraitsData[0x70];
};

class CTraits : public Traits {
public:
    CTraits(VM& vm, const ClassInfo& ci);
};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);

    uint8_t classTraitsData[0x50];
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebd010;
extern void* DAT_142ec0730[];
extern void* DAT_142ec06b0[];
extern void* DAT_142ec0790[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of String.
class String : public CTraits {
public:
    String(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec06b0;
        traitsType = Traits_String;
    }
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of String.
class String : public Class {
public:
    String(ClassTraits::Traits& traits) : Class(traits) { vtable = DAT_142ec0790; }
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
class Object : public Traits {
public:
    Object(VM& vm, const ClassInfo& ci) : Traits(vm, ci) {}
};

// The class traits of String.
class String : public Object {
public:
    String(VM& vm, const ClassInfo& ci) : Object(vm, ci)
    {
        vtable = DAT_142ec0730;
        traitsType = Traits_String;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);
};

// Creates the class traits, instance traits and class object of String.  src: PC_PDB_2019 0x142158250
Pickable<Traits> String::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) String(vm, DAT_142ebd010));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::String(vm, DAT_142ebd010));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::String(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142158250

// @f4 0x142158350
namespace f4m_142158350 {
// The script machine; only its pending-exception flag is used here.
struct Machine_142158350
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_142158350
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_142158350
    {
        Payload_142158350(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload_142158350(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_142158350 payload;
};

struct ThunkInfo_142158350;

struct ObjectBase_142158350
{
    void* unk00;
};

struct ObjectInterface_142158350
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_142158350 : ObjectBase_142158350, ObjectInterface_142158350
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_142158350
{
    BoolResult_142158350(Machine_142158350& machine, Value_142158350& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_142158350()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_142158350& machine;
    Value_142158350& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_142158350::* const DAT_14657dbe0)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_142158350(const ThunkInfo_142158350&, Machine_142158350& machine, const Value_142158350& object,
                   Value_142158350& result, unsigned int, const Value_142158350*)
{
    Object_142158350* target = (Object_142158350*)object.GetObject();
    BoolResult_142158350 unboxed(machine, result);
    (target->*DAT_14657dbe0)(unboxed.value);
}
}   // namespace f4m_142158350

// @f4 0x1421583c0
namespace f4m_1421583c0 {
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
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebd490;
extern void* DAT_142ebfa10[];
extern void* DAT_142ebf990[];
extern void* DAT_142ebfa70[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of Array.
class Array : public InstanceTraits::CTraits {
public:
    Array(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        traitsFlags |= 1;
        vtable = DAT_142ebf990;
        traitsType = 7;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of Array.
class Array : public Class {
public:
    Array(ClassTraits::Traits& traits) : Class(traits), CASEINSENSITIVE(1), DESCENDING(2), UNIQUESORT(4), RETURNINDEXEDARRAY(8), NUMERIC(0x10)
    {
        vtable = DAT_142ebfa70;
    }

    const uint32_t CASEINSENSITIVE;
    const uint32_t DESCENDING;
    const uint32_t UNIQUESORT;
    const uint32_t RETURNINDEXEDARRAY;
    const uint32_t NUMERIC;

    uint8_t classData[0x4];
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of Array.
class Array : public ClassTraits::Traits {
public:
    Array(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ebfa10;
        traitsType = 7;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Array.  src: PC_PDB_2019 0x1421583c0
Pickable<Traits> Array::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Array(vm, DAT_142ebd490));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::Array(vm, DAT_142ebd490));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::Array(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421583c0

// @f4 0x1421584e0
namespace f4m_1421584e0 {
// src: PC_PDB_2019 0x1421584e0
// Scaleform AS3 thunk for Math method 14 (Number and Number arguments, returns a Number): unboxes the arguments (defaults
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

typedef void (Classes::fl::Math::*MathMethod1421584e0)(double& result, double a0, double a1);
extern MathMethod1421584e0 DAT_14657da40;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Classes::fl::Math, 14, double, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Classes::fl::Math* self = reinterpret_cast<Classes::fl::Math*>(obj.GetObject());
    UnboxArgV2<double, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_14657da40)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1421584e0

// @f4 0x142158610
namespace f4m_142158610 {
// The script machine; only its pending-exception flag is used here.
struct Machine_142158610
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_142158610
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_142158610
    {
        Payload_142158610(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload_142158610(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_142158610 payload;
};

struct ThunkInfo_142158610;

struct ObjectBase_142158610
{
    void* unk00;
};

struct ObjectInterface_142158610
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_142158610 : ObjectBase_142158610, ObjectInterface_142158610
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_142158610
{
    BoolResult_142158610(Machine_142158610& machine, Value_142158610& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_142158610()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_142158610& machine;
    Value_142158610& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_142158610::* const DAT_14657dbf0)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_142158610(const ThunkInfo_142158610&, Machine_142158610& machine, const Value_142158610& object,
                   Value_142158610& result, unsigned int, const Value_142158610*)
{
    Object_142158610* target = (Object_142158610*)object.GetObject();
    BoolResult_142158610 unboxed(machine, result);
    (target->*DAT_14657dbf0)(unboxed.value);
}
}   // namespace f4m_142158610

// @f4 0x142158680
namespace f4m_142158680 {
// src: PC_PDB_2019 0x142158680
// Scaleform AS3 thunk for Error method 0 (a int argument, returning a String): the result starts as the empty
// string and the argument as 0 (converted when given); unless the VM is handling an exception the method is called
// through the thunk's member-function pointer and, again unless it is, the string is assigned to the result value.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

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
    void AssignUnsafe(const ASString& v);
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Classes
{
namespace fl
{
class __multiple_inheritance Error;
}
}

typedef void (Classes::fl::Error::*ErrorMethod142158680)(ASString& result, long a0);
extern ErrorMethod142158680 DAT_14657d480;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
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
void ThunkFunc1<Classes::fl::Error, 0, ASString, long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Classes::fl::Error* self = reinterpret_cast<Classes::fl::Error*>(obj.GetObject());
    UnboxArgV1<ASString, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_14657d480)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_142158680

// @f4 0x142158750
namespace f4m_142158750 {
// src: PC_PDB_2019 0x142158750 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots, enum values)
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            class VM;
            class WeakProxy;
            class Object;
            struct ThunkInfo;

            template <int Id> class RefCountBaseGC;

            // src: PDB 1.10.155 (slots, member, IsRefCntZero, Decrement, Release, ReleaseInternal)
            template <>
            class RefCountBaseGC<328>
            {
            public:
                virtual void unknown000();
                virtual ~RefCountBaseGC();
                virtual void unknown010();

                bool IsRefCntZero() const { return (RefCount & 0x3fffff) == 0; }
                unsigned int Decrement() const { return --RefCount; }

                void Release() const
                {
                    if (IsRefCntZero())
                    {
                        return;
                    }
                    Decrement();
                    ReleaseInternal();
                }

                uint8_t unknown008[0x18];
                mutable unsigned long RefCount;

            private:
                void ReleaseInternal() const;
            };

            class GASRefCountBase : public RefCountBaseGC<328>
            {
            };

            // src: PDB 1.10.155 (member, destructor, Release)
            template <class T>
            class SPtr
            {
            public:
                ~SPtr() { Release(); }

                // a pointer with its lowest bit set is not counted
                void Release()
                {
                    if (pObject)
                    {
                        if (reinterpret_cast<unsigned __int64>(pObject) & 1)
                        {
                            pObject = reinterpret_cast<T*>(reinterpret_cast<unsigned __int64>(pObject) - 1);
                        }
                        else
                        {
                            pObject->Release();
                        }
                    }
                }

                T* pObject;
            };

            // src: PDB 1.10.155 (members, KindType, kind tests, GetObject, SetBool, release helpers)
            class Value
            {
            public:
                enum KindType
                {
                    kClassTraits = 9,
                    kNamespace = 11,
                    kThunkClosure = 0x10
                };

                union Extra
                {
                    WeakProxy* pWeakProxy;
                    uint8_t unknown000[0x8];
                };

                ~Value() { Release(); }

                KindType GetKind() const { return KindType(Flags & 0x1f); }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }
                bool IsRefCounted() const { return GetKind() > kClassTraits; }
                static bool IsObject(KindType kind) { return kind > kNamespace && kind < kThunkClosure; }
                bool IsObject() const { return IsObject(GetKind()); }

                Object* GetObject() const { return VObj; }
                void SetBool(bool v);

                void Release()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                        {
                            ReleaseWeakRef();
                        }
                        else
                        {
                            FUN_1420c6890();
                        }
                    }
                }

                void FUN_1420c6890();   // Value::ReleaseInternal (src: PDB 1.10.155)

                unsigned long Flags;
                Extra Bonus;
                Object* VObj;
                uint8_t unknown018[0x8];

            private:
                void ReleaseWeakRef();
            };

            namespace Abc
            {
                // src: PDB 1.10.155 (enum value)
                enum MultinameKind
                {
                    MN_QName = 0
                };
            }

            // src: PDB 1.10.155 (members, constructor)
            class Multiname
            {
            public:
                Multiname(VM& vm, const Value& v);

                Abc::MultinameKind Kind;
                SPtr<GASRefCountBase> Obj;
                Value Name;
            };

            // src: PDB 1.10.155 (base, slots)
            class Object : public GASRefCountBase
            {
            public:
                virtual void unknown018();
                virtual void unknown020();
                virtual void unknownVirtual028();
                virtual bool HasProperty(const Multiname& prop_name, bool check_prototype);

                uint8_t unknown028[0x18];
            };

            // src: PDB 1.10.155 (IsXMLListObject)
            bool IsXMLListObject(Object* obj);
            inline bool IsXMLListObject(const Value& v) { return v.IsObject() && IsXMLListObject(v.GetObject()); }

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (base, AS3hasOwnProperty)
                    class Object : public AS3::Object
                    {
                    public:
                        static void AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                      const Value* argv);
                    };

                    // src: PDB 1.10.155 (base, AS3hasOwnProperty)
                    class XMLList : public Object
                    {
                    public:
                        static void AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                      const Value* argv);
                    };

                    void XMLList::AS3hasOwnProperty(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                                                    const Value* argv)
                    {
                        // a property of the list itself answers true; otherwise the object's own answer
                        if (argc > 0 && IsXMLListObject(_this))
                        {
                            XMLList* xmlList = static_cast<XMLList*>(_this.GetObject());
                            Multiname prop_name(vm, argv[0]);

                            // the prototype is not searched
                            const bool found = xmlList->HasProperty(prop_name, false);

                            if (found)
                            {
                                result.SetBool(found);
                                return;
                            }
                        }

                        Object::AS3hasOwnProperty(ti, vm, _this, result, argc, argv);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_142158750

// @f4 0x142158950
namespace f4m_142158950 {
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
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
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

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ebca48;
extern void* DAT_142ec1b90[];
extern void* DAT_142ec1b10[];
extern void* DAT_142ec1bf0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl {
// The instance traits of XML.
class XML : public InstanceTraits::CTraits {
public:
    XML(VM& vm, const ClassInfo& ci) : CTraits(vm, ci)
    {
        vtable = DAT_142ec1b10;
        traitsType = 13;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl
} // namespace InstanceTraits

namespace Classes {
namespace fl {
// The class object of XML.
class XML : public Class {
public:
    XML(ClassTraits::Traits& traits) : Class(traits), ignoreComments(true), ignoreProcessingInstructions(true), ignoreWhitespace(true), prettyPrinting(true), prettyIndent(2)
    {
        vtable = DAT_142ec1bf0;
    }

    const bool ignoreComments;
    const bool ignoreProcessingInstructions;
    const bool ignoreWhitespace;
    const bool prettyPrinting;
    const int32_t prettyIndent;
};
} // namespace fl
} // namespace Classes

namespace ClassTraits {
namespace fl {
// The class traits of XML.
class XML : public ClassTraits::Traits {
public:
    XML(VM& vm, const ClassInfo& ci) : Traits(vm, ci)
    {
        vtable = DAT_142ec1b90;
        traitsType = 13;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of XML.  src: PC_PDB_2019 0x142158950
Pickable<Traits> XML::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) XML(vm, DAT_142ebca48));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl::XML(vm, DAT_142ebca48));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl::XML(*ctr.pV);
    return ctr;
}
} // namespace fl
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142158950

// @f4 0x142158a50
namespace f4m_142158a50 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();
}

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    union {
        double VNumber;
        void* VObj;
    };
    double Extra;
};

class Value {
private:
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t Bonus;
    ValueUnion value;

    void AddRefInternal() const;
    static const Value& GetUndefined();

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        uint32_t f = other.Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value() {
        uint32_t f = Flags;
        if (static_cast<int>(f & 0x1fu) > 9) {
            if (static_cast<uint8_t>(f >> 9) & 1u) {
                ReleaseWeakRef();
            } else {
                FUN_1420c6890(this);
            }
        }
    }

    void AssignUnsafe(double v) {
        ValueUnion vu;
        vu.VNumber = v;
        Flags = (Flags & 0xffffffe4u) | 4u;
        value = vu;
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Classes {
namespace fl {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class Date : public BaseA, public BaseB {};
}
}

typedef void (Classes::fl::Date::*DateMethod)(double&, const Value&);

extern "C" {
    extern DateMethod DAT_14657d940;
}

struct DefArgs1 {
    Value a1;
    DefArgs1(Value v1) : a1(v1) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    double res;

    UnboxResult(VM& v, Value& r) : vm(v), result(r), res(NumberUtil::POSITIVE_INFINITY()) {}
    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafe(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    const Value& a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs1& def)
        : UnboxResult<R>(v, r), a1(argc > 0 ? argv[0] : def.a1) {}
};

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x142158a50
template <class T, int N, class R, class A1>
void ThunkFunc1<T, N, R, A1>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    DefArgs1 def(Value::GetUndefined());
    UnboxArgV1<R, A1> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*DAT_14657d940)(args.res, args.a1);
    }
}

template void ThunkFunc1<Classes::fl::Date, 0, double, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142158a50

// @f4 0x142158d00
namespace f4m_142158d00 {
// The script machine; only its pending-exception flag is used here.
struct Machine_142158d00
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_142158d00
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_142158d00
    {
        Payload_142158d00(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload_142158d00(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_142158d00 payload;
};

struct ThunkInfo_142158d00;

struct ObjectBase_142158d00
{
    void* unk00;
};

struct ObjectInterface_142158d00
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_142158d00 : ObjectBase_142158d00, ObjectInterface_142158d00
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_142158d00
{
    BoolResult_142158d00(Machine_142158d00& machine, Value_142158d00& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_142158d00()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_142158d00& machine;
    Value_142158d00& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_142158d00::* const DAT_14657dc20)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_142158d00(const ThunkInfo_142158d00&, Machine_142158d00& machine, const Value_142158d00& object,
                   Value_142158d00& result, unsigned int, const Value_142158d00*)
{
    Object_142158d00* target = (Object_142158d00*)object.GetObject();
    BoolResult_142158d00 unboxed(machine, result);
    (target->*DAT_14657dc20)(unboxed.value);
}
}   // namespace f4m_142158d00

// @f4 0x142158d70
namespace f4m_142158d70 {
struct ClassTraits_142156210;
struct Class_142156210;
struct InstanceTraits_142156210;
struct Machine_142156210;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_142158d70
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

struct Machine_142158d70
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_142158d70* heap;
};

struct ClassTraits_142158d70;
struct InstanceTraits_142158d70;
struct Class_142158d70;

extern const char DAT_142ebcd98;
extern const char DAT_142ec0dc0;
extern const char DAT_142ec0c10;
extern const char DAT_142ebe990;
void FUN_142064560(ClassTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205ef80(InstanceTraits_142156210*, Machine_142156210*, const void*);
void FUN_14205f840(Class_142156210*, ClassTraits_142156210*);
void FUN_1420cfe40(ClassTraits_142156210*, InstanceTraits_142156210*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_142158d70
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_142158d70(Machine_142158d70* machine)
    {
        FUN_142064560(reinterpret_cast<ClassTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebcd98);
        vtable = &DAT_142ec0dc0;
    }

    static void* operator new(size_t size, Heap_142158d70* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142158d70*) {}
};

// Instance traits of this class.
struct InstanceTraits_142158d70
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_142158d70(Machine_142158d70* machine)
    {
        FUN_14205ef80(reinterpret_cast<InstanceTraits_142156210*>(this), reinterpret_cast<Machine_142156210*>(machine), &DAT_142ebcd98);
        vtable = &DAT_142ec0c10;
    }

    static void* operator new(size_t size, Heap_142158d70* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142158d70*) {}
};

// The class object itself.
struct Class_142158d70
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_142158d70(ClassTraits_142158d70* classTraits)
    {
        FUN_14205f840(reinterpret_cast<Class_142156210*>(this), reinterpret_cast<ClassTraits_142156210*>(classTraits));
        vtable = &DAT_142ebe990;
    }

    static void* operator new(size_t size, Heap_142158d70* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_142158d70*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_142158d70
{
    ClassTraits_142158d70* pointer;

    explicit TraitsPointer_142158d70(ClassTraits_142158d70* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_142158d70 FUN_142158d70(Machine_142158d70* machine)
{
    Heap_142158d70* heap = machine->heap;

    TraitsPointer_142158d70 classTraits(new (heap) ClassTraits_142158d70(machine));

    InstanceTraits_142158d70* instanceTraits = new (heap) InstanceTraits_142158d70(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_142156210*>(classTraits.pointer), reinterpret_cast<InstanceTraits_142156210*>(instanceTraits));

    new (heap) Class_142158d70(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_142158d70

// @f4 0x142158e60
namespace f4m_142158e60 {
// The script machine; only its pending-exception flag is used here.
struct Machine_142158e60
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_142158e60
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_142158e60
    {
        Payload_142158e60(bool flag) { asBool = flag; }

        union
        {
            bool asBool;
            void* asObject;
        };
        void* second;
    };

    void* GetObject() const { return payload.asObject; }

    // Replaces a value that holds no counted reference with a boolean.
    void SetBoolUnsafe(bool flag)
    {
        flags = (flags & ~(unsigned int)kKindMask) | kBoolean;
        payload = Payload_142158e60(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_142158e60 payload;
};

struct ThunkInfo_142158e60;

struct ObjectBase_142158e60
{
    void* unk00;
};

struct ObjectInterface_142158e60
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_142158e60 : ObjectBase_142158e60, ObjectInterface_142158e60
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_142158e60
{
    BoolResult_142158e60(Machine_142158e60& machine, Value_142158e60& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_142158e60()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_142158e60& machine;
    Value_142158e60& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_142158e60::* const DAT_14657dc30)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_142158e60(const ThunkInfo_142158e60&, Machine_142158e60& machine, const Value_142158e60& object,
                   Value_142158e60& result, unsigned int, const Value_142158e60*)
{
    Object_142158e60* target = (Object_142158e60*)object.GetObject();
    BoolResult_142158e60 unboxed(machine, result);
    (target->*DAT_14657dc30)(unboxed.value);
}
}   // namespace f4m_142158e60
