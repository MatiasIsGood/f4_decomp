// src/f4staging/f4blk_1421b0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421bf030
namespace f4m_1421bf030 {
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
namespace fl_net {
class __multiple_inheritance URLRequest;
} // namespace fl_net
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

// The method that ThunkFunc0<URLRequest, 8, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::URLRequest::*DAT_14657e9b8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 8 of URLRequest on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bf030
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 8, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = static_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e9b8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bf030

// @f4 0x1421bf1f0
namespace f4m_1421bf1f0 {
// src: PC_PDB_2019 0x1421bf1f0
// Scaleform AS3 thunk for URLRequest method 9 (one String argument, result written straight into the result value):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer.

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

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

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
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421bf1f0)(Value& result, const ASString& a0);
extern URLRequestMethod1421bf1f0 DAT_14657e9c8;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
};

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_net::URLRequest, 9, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e9c8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bf1f0

// @f4 0x1421bf360
namespace f4m_1421bf360 {
struct ClassTraits_1421ba750;
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421ba750;
struct InstanceTraits_1421babd0;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf360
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

struct Machine_1421bf360
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf360* heap;
};

struct ClassTraits_1421bf360;
struct InstanceTraits_1421bf360;
struct Class_1421bf360;

extern const char DAT_142ec5ea0;
extern const char DAT_142ec8aa0;
extern const char DAT_142ec8a20;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bf360
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bf360(Machine_1421bf360* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec5ea0);
        vtable = &DAT_142ec8aa0;
    }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bf360
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bf360(Machine_1421bf360* machine)
    {
        FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec5ea0);
        vtable = &DAT_142ec8a20;
    }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bf360
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bf360(ClassTraits_1421bf360* classTraits) { FUN_14205f840(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bf360* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf360*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf360
{
    ClassTraits_1421bf360* pointer;

    explicit TraitsPointer_1421bf360(ClassTraits_1421bf360* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf360 FUN_1421bf360(Machine_1421bf360* machine)
{
    Heap_1421bf360* heap = machine->heap;

    TraitsPointer_1421bf360 classTraits(new (heap) ClassTraits_1421bf360(machine));

    InstanceTraits_1421bf360* instanceTraits = new (heap) InstanceTraits_1421bf360(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bf360(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf360

// @f4 0x1421bf440
namespace f4m_1421bf440 {
struct InstanceTraits_1421bec80;
struct Machine_1421babd0;
struct Machine_1421bec80;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf440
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

struct Machine_1421bf440
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf440* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bf440;
struct InstanceTraits_1421bf440;

extern const char DAT_142ec6680;
extern const char DAT_142ec75e0;
void FUN_142166e80(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
InstanceTraits_1421bec80* FUN_142166960(InstanceTraits_1421bec80*, Machine_1421bec80*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bf440
{
    const void* vtable;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits_1421bf440(Machine_1421bf440* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec6680);
        vtable = &DAT_142ec75e0;
    }

    static void* operator new(size_t size, Heap_1421bf440* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf440*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bf440
{
    const void* vtable;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bf440
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    Class_1421bf440(ClassTraits_1421bf440* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bf440* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf440*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf440
{
    ClassTraits_1421bf440* pointer;

    explicit TraitsPointer_1421bf440(ClassTraits_1421bf440* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf440 FUN_1421bf440(Machine_1421bf440* machine)
{
    Heap_1421bf440* heap = machine->heap;

    TraitsPointer_1421bf440 classTraits(new (heap) ClassTraits_1421bf440(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bf440), 0);
    InstanceTraits_1421bf440* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bf440*>(FUN_142166960(reinterpret_cast<InstanceTraits_1421bec80*>((InstanceTraits_1421bf440*)instanceMemory), reinterpret_cast<Machine_1421bec80*>(machine), &DAT_142ec6680)) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bf440(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf440

// @f4 0x1421bf520
namespace f4m_1421bf520 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bf520
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bf520
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bf520
    {
        Payload_1421bf520(bool flag) { asBool = flag; }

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
        payload = Payload_1421bf520(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bf520 payload;
};

struct ThunkInfo_1421bf520;

struct ObjectBase_1421bf520
{
    void* unk00;
};

struct ObjectInterface_1421bf520
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bf520 : ObjectBase_1421bf520, ObjectInterface_1421bf520
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bf520
{
    BoolResult_1421bf520(Machine_1421bf520& machine, Value_1421bf520& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bf520()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bf520& machine;
    Value_1421bf520& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bf520::* const DAT_14657e9d8)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bf520(const ThunkInfo_1421bf520&, Machine_1421bf520& machine, const Value_1421bf520& object,
                   Value_1421bf520& result, unsigned int, const Value_1421bf520*)
{
    Object_1421bf520* target = (Object_1421bf520*)object.GetObject();
    BoolResult_1421bf520 unboxed(machine, result);
    (target->*DAT_14657e9d8)(unboxed.value);
}
}   // namespace f4m_1421bf520

// @f4 0x1421bf600
namespace f4m_1421bf600 {
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421babd0;
struct Machine_1421babd0;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf600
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

struct Machine_1421bf600
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf600* heap;
};

struct ClassTraits_1421bf600;
struct InstanceTraits_1421bf600;
struct Class_1421bf600;

extern const char DAT_142ec5658;
extern const char DAT_142ec74c0;
extern const char DAT_142ec7440;
void FUN_142166e80(ClassTraits_1421babd0*, Machine_1421babd0*, const void*);
void FUN_142166ee0(InstanceTraits_1421babd0*, Machine_1421babd0*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bf600
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bf600(Machine_1421bf600* machine)
    {
        FUN_142166e80(reinterpret_cast<ClassTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec5658);
        vtable = &DAT_142ec74c0;
    }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bf600
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bf600(Machine_1421bf600* machine)
    {
        FUN_142166ee0(reinterpret_cast<InstanceTraits_1421babd0*>(this), reinterpret_cast<Machine_1421babd0*>(machine), &DAT_142ec5658);
        vtable = &DAT_142ec7440;
    }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bf600
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bf600(ClassTraits_1421bf600* classTraits) { FUN_14205f840(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bf600* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf600*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf600
{
    ClassTraits_1421bf600* pointer;

    explicit TraitsPointer_1421bf600(ClassTraits_1421bf600* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf600 FUN_1421bf600(Machine_1421bf600* machine)
{
    Heap_1421bf600* heap = machine->heap;

    TraitsPointer_1421bf600 classTraits(new (heap) ClassTraits_1421bf600(machine));

    InstanceTraits_1421bf600* instanceTraits = new (heap) InstanceTraits_1421bf600(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bf600(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf600

// @f4 0x1421bf6e0
namespace f4m_1421bf6e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;

namespace Instances {
namespace fl_net {
class __multiple_inheritance Socket;
} // namespace fl_net
} // namespace Instances

class StringManager;

// A script value; an object value holds the object in its first value word.
class Value {
public:
    enum KindType { kUndefined, kBoolean, kInt, kUInt, kNumber };
    enum { kKindMask = 0x1f };

    // The value words, viewed as one unsigned integer.
    struct ValueUnion {
        ValueUnion() {}
        explicit ValueUnion(uint32_t v) { VUInt = v; }

        union {
            void* first;
            uint32_t VUInt;
        };
        void* second;
    };

    void SetKindUnsafe(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetUInt32Unsafe(uint32_t v)
    {
        SetKindUnsafe(kUInt);
        value = ValueUnion(v);
    }
    void* GetObject() const { return value.first; }

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

class VM {
public:
    virtual ~VM();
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
    UnboxArgV0(VM& _vm, Value& _result) : vm(_vm), result(_result), r(0) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            result.SetUInt32Unsafe(r);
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

// The method that ThunkFunc0<Socket, 26, unsigned long> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*DAT_14657e808)(unsigned long& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 26 of Socket on the this-object and stores the number it returns.  src: PC_PDB_2019 0x1421bf6e0
template <>
void ThunkFunc0<Instances::fl_net::Socket, 26, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<unsigned long> args(vm, result);
    (obj->*DAT_14657e808)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bf6e0

// @f4 0x1421bf820
namespace f4m_1421bf820 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bf820
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bf820
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bf820
    {
        Payload_1421bf820(bool flag) { asBool = flag; }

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
        payload = Payload_1421bf820(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bf820 payload;
};

struct ThunkInfo_1421bf820;

struct ObjectBase_1421bf820
{
    void* unk00;
};

struct ObjectInterface_1421bf820
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bf820 : ObjectBase_1421bf820, ObjectInterface_1421bf820
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bf820
{
    BoolResult_1421bf820(Machine_1421bf820& machine, Value_1421bf820& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bf820()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bf820& machine;
    Value_1421bf820& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bf820::* const DAT_14657e9f8)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bf820(const ThunkInfo_1421bf820&, Machine_1421bf820& machine, const Value_1421bf820& object,
                   Value_1421bf820& result, unsigned int, const Value_1421bf820*)
{
    Object_1421bf820* target = (Object_1421bf820*)object.GetObject();
    BoolResult_1421bf820 unboxed(machine, result);
    (target->*DAT_14657e9f8)(unboxed.value);
}
}   // namespace f4m_1421bf820

// @f4 0x1421bf980
namespace f4m_1421bf980 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bf980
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

struct Machine_1421bf980
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bf980* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bf980;
struct InstanceTraits_1421bf980;

extern const char DAT_142ec68c0;
extern const char DAT_142ec7640;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bf980
{
    const void* vtable;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;

    ClassTraits_1421bf980(Machine_1421bf980* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec68c0);
        vtable = &DAT_142ec7640;
    }

    static void* operator new(size_t size, Heap_1421bf980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf980*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bf980
{
    const void* vtable;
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
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
};

// The class object: the base class, built by its out-of-line constructor.
struct Class_1421bf980
{
    const void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;

    Class_1421bf980(ClassTraits_1421bf980* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bf980* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bf980*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bf980
{
    ClassTraits_1421bf980* pointer;

    explicit TraitsPointer_1421bf980(ClassTraits_1421bf980* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bf980 FUN_1421bf980(Machine_1421bf980* machine)
{
    Heap_1421bf980* heap = machine->heap;

    TraitsPointer_1421bf980 classTraits(new (heap) ClassTraits_1421bf980(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bf980), 0);
    InstanceTraits_1421bf980* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bf980*>(FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bf980*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec68c0)) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bf980(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bf980

// @f4 0x1421bfa60
namespace f4m_1421bfa60 {
extern void (*DAT_14657e828)(void* self, void* out);
extern int DAT_14657e830;

namespace Scaleform {
namespace GFx {

class ASStringNode
{
public:
    void ReleaseNode() throw();
    char pad[0x18];
    unsigned int RefCount;   // 0x18
};

class ASString
{
public:
    ASString(ASStringNode* node) throw() : pNode(node) { ++pNode->RefCount; }
    ~ASString() throw()
    {
        ASStringNode* node = pNode;
        if (--node->RefCount == 0)
            node->ReleaseNode();
    }
    ASStringNode* pNode;
};

namespace AS3 {

struct BuiltinStrings
{
    char pad[0x40];
    ASStringNode node;
};

struct StringManager
{
    char pad[0x208];
    BuiltinStrings* builtins;
};

struct ThunkInfo
{
    char data[0x30];
};

class Value
{
public:
    void AssignUnsafe(const ASString& s) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

class VM
{
public:
    char pad0[0x10];
    StringManager* StringManagerRef;
    char pad[0xa8 - 0x18];
    bool HandleException;
};

namespace Instances { namespace fl_net { class Socket; } }

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_ASString
{
    UnboxArgV0_ASString(VM& v, Value& res) throw() : vm(&v), result(&res), r(&vm->StringManagerRef->builtins->node) {}
    VM* vm;
    Value* result;
    ASString r;
};

// src: PC_PDB_2019 0x1421bfa60
template <>
void ThunkFunc0<Instances::fl_net::Socket, 28, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV0_ASString a(vm, result);
    DAT_14657e828((char*)self + DAT_14657e830, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_1421bfa60

// @f4 0x1421bfd90
namespace f4m_1421bfd90 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl {
class Array;
} // namespace fl
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ebd460;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a Array object, coercing it to that type first.  src: PC_PDB_2019 0x1421bfd90
template <>
void Convert<Instances::fl::Array*, Value>(VM& vm, Instances::fl::Array*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ebd460, v, from);
    to = static_cast<Instances::fl::Array*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bfd90

// @f4 0x1421bfdf0
namespace f4m_1421bfdf0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

class VM;
struct TypeInfo;

namespace Instances {
namespace fl_net {
class NetConnection;
} // namespace fl_net
} // namespace Instances

// A script value: kind and flags, a bonus word, and the value proper.
class Value {
public:
    enum { kKindMask = 0x1f, kThunkFunction = 9, kWeakRef = 0x200 };

    Value() : Flags(0), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    int GetKind() const { return Flags & kKindMask; }
    bool IsRefCounted() const { return GetKind() > kThunkFunction; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value.first; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();  // ReleaseInternal

    struct ValueUnion {
        void* first;
        void* second;
    };

    uint32_t Flags;
    void* Bonus;
    ValueUnion value;
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& to, const Value& from);
} // namespace Impl

template <typename TO, typename FROM>
void Convert(VM& vm, TO& to, const FROM& from);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

// The type information of the target class.
extern const Scaleform::GFx::AS3::TypeInfo DAT_142ec4830;

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Converts a value to a NetConnection object, coercing it to that type first.  src: PC_PDB_2019 0x1421bfdf0
template <>
void Convert<Instances::fl_net::NetConnection*, Value>(VM& vm, Instances::fl_net::NetConnection*& to, const Value& from)
{
    Value v;
    Impl::CoerceInternal(vm, DAT_142ec4830, v, from);
    to = static_cast<Instances::fl_net::NetConnection*>(v.GetObject());
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bfdf0
