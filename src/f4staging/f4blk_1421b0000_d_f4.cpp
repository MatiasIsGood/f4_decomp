// src/f4staging/f4blk_1421b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1421bd0c0
namespace f4m_1421bd0c0 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bd0c0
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

struct Machine_1421bd0c0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bd0c0* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bd0c0;
struct InstanceTraits_1421bd0c0;

extern const char DAT_142ec55f8;
extern const char DAT_142ec7340;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bd0c0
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

    ClassTraits_1421bd0c0(Machine_1421bd0c0* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec55f8);
        vtable = &DAT_142ec7340;
    }

    static void* operator new(size_t size, Heap_1421bd0c0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bd0c0*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bd0c0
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
struct Class_1421bd0c0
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

    Class_1421bd0c0(ClassTraits_1421bd0c0* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bd0c0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bd0c0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bd0c0
{
    ClassTraits_1421bd0c0* pointer;

    explicit TraitsPointer_1421bd0c0(ClassTraits_1421bd0c0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bd0c0 FUN_1421bd0c0(Machine_1421bd0c0* machine)
{
    Heap_1421bd0c0* heap = machine->heap;

    TraitsPointer_1421bd0c0 classTraits(new (heap) ClassTraits_1421bd0c0(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bd0c0), 0);
    InstanceTraits_1421bd0c0* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bd0c0*>(FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bd0c0*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec55f8)) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bd0c0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bd0c0

// @f4 0x1421bd210
namespace f4m_1421bd210 {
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
class __multiple_inheritance Socket;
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

// The method that ThunkFunc0<Socket, 9, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*DAT_14657e6f8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 9 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bd210
template <>
void ThunkFunc0<Instances::fl_net::Socket, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e6f8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bd210

// @f4 0x1421bd280
namespace f4m_1421bd280 {
// src: PC_PDB_2019 0x1421bd280
// Scaleform AS3 thunk for SharedObject method 13 (one String argument, result written straight into the result value):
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
class __multiple_inheritance SharedObject;
}
}

typedef void (Instances::fl_net::SharedObject::*SharedObjectMethod1421bd280)(Value& result, const ASString& a0);
extern SharedObjectMethod1421bd280 DAT_14657e628;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::SharedObject, 13, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::SharedObject* self = reinterpret_cast<Instances::fl_net::SharedObject*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e628)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd280

// @f4 0x1421bd560
namespace f4m_1421bd560 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value;

extern "C" {
    void FUN_1420c6890(Value* self);
}

struct ValueUnion {
    void* VObj;
    uint64_t Extra;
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
    static const Value& GetNull();
    CheckResult Convert2String(ASString& result) const;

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

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && value.VObj == 0;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_net {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class SharedObject : public BaseA, public BaseB {};
}
}

typedef void (Instances::fl_net::SharedObject::*SSMethod)(Value&, const ASString&, const Value&);

extern "C" {
    extern SSMethod DAT_14657e638;
}

struct DefArgs2 {
    ASString a1;
    Value a2;

    DefArgs2(const ASString& s1, const Value& s2) : a1(s1), a2(s2) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    ASString a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def1)
        : UnboxResult<R>(v, r), a1(def1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                a1.AssignNode(&a1.pNode->pManager->NullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    const Value& a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2& def)
        : UnboxArgV1<R, A1>(v, r, argc, argv, def.a1), a2(argc > 1 ? argv[1] : def.a2) {}
};

template <class T, int N, class R, class A1, class A2>
struct ThunkFunc2 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1421bd560
template <class T, int N, class R, class A1, class A2>
void ThunkFunc2<T, N, R, A1, A2>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.value.VObj);
    VM::StringMgrHolder* holder = vm.pHolder;
    DefArgs2 def(ASString(&holder->pStringManager->EmptyNode), Value(Value::GetNull()));
    UnboxArgV2<R, A1, A2> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*DAT_14657e638)(args.result, args.a1, args.a2);
    }
}

template void ThunkFunc2<Instances::fl_net::SharedObject, 14, const Value, const ASString&, const Value&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bd560

// @f4 0x1421bd830
namespace f4m_1421bd830 {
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
class __multiple_inheritance NetConnection;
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

// The method that ThunkFunc0<NetConnection, 7, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::NetConnection::*DAT_14657e4d8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 7 of NetConnection on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bd830
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 7, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = static_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e4d8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bd830

// @f4 0x1421bd910
namespace f4m_1421bd910 {
// src: PC_PDB_2019 0x1421bd910
// Scaleform AS3 thunk for NetConnection method 8 (one String argument, result written straight into the result value):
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
class __multiple_inheritance NetConnection;
}
}

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bd910)(Value& result, const ASString& a0);
extern NetConnectionMethod1421bd910 DAT_14657e4e8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::NetConnection, 8, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::NetConnection* self = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e4e8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bd910

// @f4 0x1421bdb20
namespace f4m_1421bdb20 {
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
class __multiple_inheritance NetConnection;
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

// The method that ThunkFunc0<NetConnection, 9, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::NetConnection::*DAT_14657e4f8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 9 of NetConnection on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bdb20
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 9, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = static_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e4f8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bdb20

// @f4 0x1421bdb90
namespace f4m_1421bdb90 {
struct ASStringNode_1421bdb90;
extern void FUN_1421aca00(ASStringNode_1421bdb90* node);
struct CheckResult_1421bdb90 { bool result; };
struct Value_1421bdb90;
struct ASString_1421bdb90;
extern CheckResult_1421bdb90* FUN_142087060(const Value_1421bdb90* val, CheckResult_1421bdb90* cr, uint32_t& out);
extern CheckResult_1421bdb90* FUN_142087920(const Value_1421bdb90* val, CheckResult_1421bdb90* cr, ASString_1421bdb90& out);

struct ASStringManager_1421bdb90;
struct ASStringNode_1421bdb90 {
    uint64_t unk00;
    ASStringManager_1421bdb90* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_1421bdb90 {
    uint8_t unk00[0x40];
    ASStringNode_1421bdb90 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_1421bdb90 nullNode;
};

struct ASString_1421bdb90 {
    ASStringNode_1421bdb90* pNode;

    __forceinline ASString_1421bdb90(ASStringNode_1421bdb90* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_1421bdb90(const ASString_1421bdb90& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_1421bdb90() {
        ASStringNode_1421bdb90* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_1421bdb90* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_1421bdb90* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_1421bdb90 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_1421bdb90 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421bdb90 value;

};

struct StringMgrHolder_1421bdb90 {
    uint8_t unk00[0x208];
    ASStringManager_1421bdb90* stringMgr;
};
struct VM_1421bdb90 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_1421bdb90* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_1421bdb90 { uint64_t a; };
struct BaseB_1421bdb90 { uint64_t b; };
struct Target_1421bdb90 : BaseA_1421bdb90, BaseB_1421bdb90 {};

typedef void (Target_1421bdb90::*MethodPtr_1421bdb90)(Value_1421bdb90&, const ASString_1421bdb90&, uint32_t);
extern MethodPtr_1421bdb90 DAT_14657e748;

struct UnboxBase_1421bdb90 {
    VM_1421bdb90* vm;
    Value_1421bdb90* result;

    __forceinline UnboxBase_1421bdb90(VM_1421bdb90& v, Value_1421bdb90& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_1421bdb90 : UnboxBase_1421bdb90 {
    ASString_1421bdb90 a1;

    __forceinline UnboxArgV1_1421bdb90(VM_1421bdb90& v, Value_1421bdb90& res, uint32_t argc, const Value_1421bdb90* argv, const ASString_1421bdb90& d1)
        : UnboxBase_1421bdb90(v, res), a1(d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_1421bdb90 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_1421bdb90 : UnboxArgV1_1421bdb90 {
    uint32_t a2;

    __forceinline UnboxArgV2_1421bdb90(VM_1421bdb90& v, Value_1421bdb90& res, uint32_t argc, const Value_1421bdb90* argv, const ASString_1421bdb90& d1, uint32_t d2)
        : UnboxArgV1_1421bdb90(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1421bdb90 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1421bdb90 {};

struct ThunkFunc2_1421bdb90 {
    static void FUN_1421bdb90(const ThunkInfo_1421bdb90& ti, VM_1421bdb90& vm, const Value_1421bdb90& _this, Value_1421bdb90& result, uint32_t argc, const Value_1421bdb90* argv);
};

// src: PC_PDB_2019 0x1421bdb90
void ThunkFunc2_1421bdb90::FUN_1421bdb90(const ThunkInfo_1421bdb90& ti, VM_1421bdb90& vm, const Value_1421bdb90& _this, Value_1421bdb90& result, uint32_t argc, const Value_1421bdb90* argv) {
    Target_1421bdb90* obj = (Target_1421bdb90*)_this.value.vptr.p1;
    ASString_1421bdb90 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV2_1421bdb90 args(vm, result, argc, argv, def1, 0u);
    if (!vm.handleException) {
        (obj->*DAT_14657e748)(*args.result, args.a1, args.a2);
    }
}
}   // namespace f4m_1421bdb90

// @f4 0x1421bdce0
namespace f4m_1421bdce0 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bdce0
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bdce0
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bdce0
    {
        Payload_1421bdce0(bool flag) { asBool = flag; }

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
        payload = Payload_1421bdce0(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bdce0 payload;
};

struct ThunkInfo_1421bdce0;

struct ObjectBase_1421bdce0
{
    void* unk00;
};

struct ObjectInterface_1421bdce0
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bdce0 : ObjectBase_1421bdce0, ObjectInterface_1421bdce0
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bdce0
{
    BoolResult_1421bdce0(Machine_1421bdce0& machine, Value_1421bdce0& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bdce0()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bdce0& machine;
    Value_1421bdce0& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bdce0::* const DAT_14657e508)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bdce0(const ThunkInfo_1421bdce0&, Machine_1421bdce0& machine, const Value_1421bdce0& object,
                   Value_1421bdce0& result, unsigned int, const Value_1421bdce0*)
{
    Object_1421bdce0* target = (Object_1421bdce0*)object.GetObject();
    BoolResult_1421bdce0 unboxed(machine, result);
    (target->*DAT_14657e508)(unboxed.value);
}
}   // namespace f4m_1421bdce0

// @f4 0x1421bdd50
namespace f4m_1421bdd50 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bdd50
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bdd50
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bdd50
    {
        Payload_1421bdd50(bool flag) { asBool = flag; }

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
        payload = Payload_1421bdd50(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bdd50 payload;
};

struct ThunkInfo_1421bdd50;

struct ObjectBase_1421bdd50
{
    void* unk00;
};

struct ObjectInterface_1421bdd50
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bdd50 : ObjectBase_1421bdd50, ObjectInterface_1421bdd50
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bdd50
{
    BoolResult_1421bdd50(Machine_1421bdd50& machine, Value_1421bdd50& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bdd50()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bdd50& machine;
    Value_1421bdd50& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bdd50::* const DAT_14657e938)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bdd50(const ThunkInfo_1421bdd50&, Machine_1421bdd50& machine, const Value_1421bdd50& object,
                   Value_1421bdd50& result, unsigned int, const Value_1421bdd50*)
{
    Object_1421bdd50* target = (Object_1421bdd50*)object.GetObject();
    BoolResult_1421bdd50 unboxed(machine, result);
    (target->*DAT_14657e938)(unboxed.value);
}
}   // namespace f4m_1421bdd50

// @f4 0x1421bdde0
namespace f4m_1421bdde0 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bdde0
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bdde0
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bdde0
    {
        Payload_1421bdde0(bool flag) { asBool = flag; }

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
        payload = Payload_1421bdde0(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bdde0 payload;
};

struct ThunkInfo_1421bdde0;

struct ObjectBase_1421bdde0
{
    void* unk00;
};

struct ObjectInterface_1421bdde0
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bdde0 : ObjectBase_1421bdde0, ObjectInterface_1421bdde0
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bdde0
{
    BoolResult_1421bdde0(Machine_1421bdde0& machine, Value_1421bdde0& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bdde0()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bdde0& machine;
    Value_1421bdde0& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bdde0::* const DAT_14657e768)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bdde0(const ThunkInfo_1421bdde0&, Machine_1421bdde0& machine, const Value_1421bdde0& object,
                   Value_1421bdde0& result, unsigned int, const Value_1421bdde0*)
{
    Object_1421bdde0* target = (Object_1421bdde0*)object.GetObject();
    BoolResult_1421bdde0 unboxed(machine, result);
    (target->*DAT_14657e768)(unboxed.value);
}
}   // namespace f4m_1421bdde0

// @f4 0x1421bdeb0
namespace f4m_1421bdeb0 {
namespace Scaleform {
namespace GFx {
class ASStringManager;
struct ASStringNode {
  const char *pData;
  ASStringManager *pManager;
  ASStringNode *pLower;
  unsigned RefCount;
  void ReleaseNode();
  void Release() {
    if (!--RefCount)
      ReleaseNode();
  }
};
class ASStringManager {
public:
  char stringTable[0x40];
  ASStringNode empty;
  char builtinState[0x68 - 0x40 - sizeof(ASStringNode)];
  ASStringNode nullString;
};
class ASString {
public:
  ASStringNode *pNode;
  ASString(ASStringNode &node) : pNode(&node) { ++node.RefCount; }
  ASString(const ASString &s) : pNode(s.pNode) { ++pNode->RefCount; }
  ~ASString() { pNode->Release(); }
  void SetNull() {
    ASStringNode *next = &pNode->pManager->nullString;
    ++next->RefCount;
    pNode->Release();
    pNode = next;
  }
};
namespace AS3 {
class CheckResult {
  bool Result;

public:
  CheckResult(bool r) : Result(r) {}
};
struct ThunkInfo;
struct StringManager {
  char builtins[0x208];
  ASStringManager *manager;
};
class VM {
public:
  char operations[16];
  StringManager *strings;
  char runtime[0x90];
  bool exception;
};
extern void FUN_1420c6890(void *);
class Value {
public:
  unsigned Flags;
  void *Bonus;
  void *V1;
  void *V2;
  static const Value &GetNull();

private:
  void AddRefWeakRef() const;
  void AddRefInternal() const;
  void ReleaseWeakRef();

public:
  CheckResult Convert2String(ASString &) const;
  bool Convert2Boolean() const;
  int kind() const { return Flags & 31; }
  void AddRef() const {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        AddRefWeakRef();
      else
        AddRefInternal();
    }
  }
  Value(const Value &v) : Flags(v.Flags), Bonus(v.Bonus), V1(v.V1), V2(v.V2) {
    v.AddRef();
  }
  ~Value() {
    if (kind() > 9) {
      if (static_cast<unsigned char>(Flags >> 9) & 1)
        ReleaseWeakRef();
      else
        FUN_1420c6890(this);
    }
  }
  bool IsNull() const {
    int k = Flags & 31;
    return ((k >= 12 && k <= 15) || k == 10) && !V1;
  }
};
namespace Instances {
namespace fl_net {
class __multiple_inheritance NetConnection;
}
} // namespace Instances
using Instances::fl_net::NetConnection;
struct DefaultArgs {
  ASString name;
  bool mustConnect;
  Value command;
  DefaultArgs(const ASString &s, bool b, const Value &v)
      : name(s), mustConnect(b), command(v) {}
};
struct Args {
  VM &vm;
  Value &result;
  ASString name;
  bool mustConnect;
  const Value *command;
  Args(VM &vm, Value &result, const DefaultArgs &d, unsigned argc,
       const Value *argv)
      : vm(vm), result(result), name(d.name) {
    if (argc > 0) {
      if (argv[0].IsNull())
        name.SetNull();
      else
        argv[0].Convert2String(name);
    }
    mustConnect = d.mustConnect;
    if (!vm.exception && argc > 1)
      mustConnect = argv[1].Convert2Boolean();
    command = argc > 2 ? argv + 2 : &d.command;
  }
};
template <class C, int Id, class R, class A, class B, class D>
class ThunkFunc3 {
public:
  static void Func(const ThunkInfo &, VM &, const Value &, Value &, unsigned,
                   const Value *);
};
extern void (NetConnection::*DAT_14657e518)(const Value &, const ASString &,
                                            bool, const Value &);
// src: PC_PDB_2019 0x1421bdeb0
template <>
void ThunkFunc3<NetConnection, 11, const Value, const ASString &, bool,
                const Value &>::Func(const ThunkInfo &, VM &vm,
                                     const Value &obj, Value &result,
                                     unsigned argc, const Value *argv) {
  NetConnection *self = static_cast<NetConnection *>(obj.V1);
  StringManager &strings = *vm.strings;
  DefaultArgs def_ags(ASString(strings.manager->empty), false,
                      Value(Value::GetNull()));
  Args args(vm, result, def_ags, argc, argv);
  if (!vm.exception)
    (self->*DAT_14657e518)(args.result, args.name, args.mustConnect,
                           *args.command);
}
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bdeb0
