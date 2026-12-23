// src/f4staging/f4blk_1421b0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1421ba750
namespace f4m_1421ba750 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421ba750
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

struct Machine_1421ba750
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421ba750* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;

extern const char DAT_142ec43b0;
extern const char DAT_142ec9450;

void FUN_142216d90(ClassTraits_1421ba750* self, Machine_1421ba750* machine, const void* classInfo);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750* self, Machine_1421ba750* machine, const void* classInfo);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421ba750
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

    ClassTraits_1421ba750(Machine_1421ba750* machine)
    {
        FUN_142216d90(this, machine, &DAT_142ec43b0);
        vtable = &DAT_142ec9450;
    }

    static void* operator new(size_t size, Heap_1421ba750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421ba750*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421ba750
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
struct Class_1421ba750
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

    Class_1421ba750(ClassTraits_1421ba750* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421ba750* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421ba750*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421ba750
{
    ClassTraits_1421ba750* pointer;

    explicit TraitsPointer_1421ba750(ClassTraits_1421ba750* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421ba750 FUN_1421ba750(Machine_1421ba750* machine)
{
    Heap_1421ba750* heap = machine->heap;

    TraitsPointer_1421ba750 classTraits(new (heap) ClassTraits_1421ba750(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421ba750), 0);
    InstanceTraits_1421ba750* instanceTraits = instanceMemory ? FUN_142216df0((InstanceTraits_1421ba750*)instanceMemory, machine, &DAT_142ec43b0) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421ba750(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421ba750

// @f4 0x1421ba830
namespace f4m_1421ba830 {
// src: PC_PDB_2019 0x1421ba830
// Scaleform AS3 thunk for Socket method 29 (a uint argument, returning a String): the result starts as the empty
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
    CheckResult Convert2UInt32(unsigned long& result) const;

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
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod1421ba830)(ASString& result, unsigned long a0);
extern SocketMethod1421ba830 DAT_14657e838;   // the thunk's method pointer (code, this adjustment)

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
            argv[0].Convert2UInt32(a0);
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
void ThunkFunc1<Instances::fl_net::Socket, 29, ASString, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    UnboxArgV1<ASString, unsigned long> args(vm, result, argc, argv, DefArgs1<unsigned long>(0));
    if (!vm.IsException())
        (self->*DAT_14657e838)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421ba830

// @f4 0x1421ba8e0
namespace f4m_1421ba8e0 {
extern void (*DAT_14657ea18)(void* self, void* out);
extern int DAT_14657ea20;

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

namespace Instances { namespace fl_net { class URLRequest; } }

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

// src: PC_PDB_2019 0x1421ba8e0
template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 14, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    char* self = (char*)obj.object;
    UnboxArgV0_ASString a(vm, result);
    DAT_14657ea18(self + DAT_14657ea20, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_1421ba8e0

// @f4 0x1421ba9b0
namespace f4m_1421ba9b0 {
// src: PC_PDB_2019 0x1421ba9b0
// Scaleform AS3 thunk for URLRequest method 15 (one String argument, result written straight into the result value):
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

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421ba9b0)(Value& result, const ASString& a0);
extern URLRequestMethod1421ba9b0 DAT_14657ea28;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::URLRequest, 15, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657ea28)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421ba9b0

// @f4 0x1421baab0
namespace f4m_1421baab0 {
// src: PC_PDB_2019 0x1421baab0
// Scaleform AS3 thunk for URLRequest method 16 (a no-argument method returning a Array): unboxes the receiver, calls the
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
namespace fl_net
{
struct URLRequestLink1421baab0
{
};

class URLRequest : public Object, public URLRequestLink1421baab0
{
};
}
}

namespace Instances
{
namespace fl
{
class Array : public Object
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

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421baab0)(SPtr<Instances::fl::Array>& result);
extern URLRequestMethod1421baab0 DAT_14657ea38;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::URLRequest, 16, SPtr<Instances::fl::Array> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* obj = reinterpret_cast<Instances::fl_net::URLRequest*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Array> > args(vm, result);
    (obj->*DAT_14657ea38)(args.r);
}
}
}
}
}   // namespace f4m_1421baab0

// @f4 0x1421babd0
namespace f4m_1421babd0 {
// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421babd0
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

struct Machine_1421babd0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421babd0* heap;
};

struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

extern const char DAT_142ec6770;
extern const char DAT_142ec8c20;
extern const char DAT_142ec8ba0;

void FUN_142166e80(ClassTraits_1421babd0* self, Machine_1421babd0* machine, const void* classInfo);
void FUN_142166ee0(InstanceTraits_1421babd0* self, Machine_1421babd0* machine, const void* classInfo);
void FUN_14205f840(Class_1421babd0* self, ClassTraits_1421babd0* classTraits);
void FUN_1420cfe40(ClassTraits_1421babd0* self, InstanceTraits_1421babd0* instanceTraits);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421babd0
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421babd0(Machine_1421babd0* machine)
    {
        FUN_142166e80(this, machine, &DAT_142ec6770);
        vtable = &DAT_142ec8c20;
    }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421babd0
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421babd0(Machine_1421babd0* machine)
    {
        FUN_142166ee0(this, machine, &DAT_142ec6770);
        vtable = &DAT_142ec8ba0;
    }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421babd0
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421babd0(ClassTraits_1421babd0* classTraits) { FUN_14205f840(this, classTraits); }

    static void* operator new(size_t size, Heap_1421babd0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421babd0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421babd0
{
    ClassTraits_1421babd0* pointer;

    explicit TraitsPointer_1421babd0(ClassTraits_1421babd0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421babd0 FUN_1421babd0(Machine_1421babd0* machine)
{
    Heap_1421babd0* heap = machine->heap;

    TraitsPointer_1421babd0 classTraits(new (heap) ClassTraits_1421babd0(machine));

    InstanceTraits_1421babd0* instanceTraits = new (heap) InstanceTraits_1421babd0(machine);
    FUN_1420cfe40(classTraits.pointer, instanceTraits);

    new (heap) Class_1421babd0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421babd0

// @f4 0x1421bad90
namespace f4m_1421bad90 {
// src: PC_PDB_2019 0x1421bad90
// Scaleform AS3 thunk for URLVariables method 0 (one String argument, result written straight into the result value):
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
class __multiple_inheritance URLVariables;
}
}

typedef void (Instances::fl_net::URLVariables::*URLVariablesMethod1421bad90)(Value& result, const ASString& a0);
extern URLVariablesMethod1421bad90 DAT_14657eab8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::URLVariables, 0, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::URLVariables* self = reinterpret_cast<Instances::fl_net::URLVariables*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657eab8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bad90

// @f4 0x1421bae90
namespace f4m_1421bae90 {
// src: PC_PDB_2019 0x1421bae90
// Scaleform AS3 thunk for URLRequest method 17 (one Array argument, result written straight into the result value):
// coerces the argument to a Array (null when missing), then, unless the VM is handling an exception, calls the
// method through the thunk's member-function pointer.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;
class VM;
struct TypeInfo;

class Value
{
public:
    enum
    {
        kKindMask = 0x1f,
        kWeakRef = 0x200
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    enum KindType
    {
        kUndefined = 0
    };

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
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

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance URLRequest;
}
}
namespace Instances
{
namespace fl
{
class Array;
}
}

extern const TypeInfo DAT_142ebd460;   // the Array class's type info

typedef void (Instances::fl_net::URLRequest::*URLRequestMethod1421bae90)(const Value& result,
                                                             Instances::fl::Array* a0);
extern URLRequestMethod1421bae90 DAT_14657ea48;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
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

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, DAT_142ebd460, argv[0], a0);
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
void ThunkFunc1<Instances::fl_net::URLRequest, 17, const Value, Instances::fl::Array*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_net::URLRequest* self = reinterpret_cast<Instances::fl_net::URLRequest*>(obj.GetObject());
    UnboxArgV1<const Value, Instances::fl::Array*> args(
        vm, result, argc, argv, DefArgs1<Instances::fl::Array*>(0));
    if (!vm.IsException())
        (self->*DAT_14657ea48)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bae90
