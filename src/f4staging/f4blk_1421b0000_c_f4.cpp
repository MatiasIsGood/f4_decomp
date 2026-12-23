// src/f4staging/f4blk_1421b0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x1421bc0e0
namespace f4m_1421bc0e0 {
struct ClassTraits_1421ba750;
struct InstanceTraits_1421ba750;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bc0e0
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

struct Machine_1421bc0e0
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bc0e0* heap;
};

// The unit's base traits and class types, as its other functions name them.
struct ClassTraits_1421babd0;
struct InstanceTraits_1421babd0;
struct Class_1421babd0;

struct ClassTraits_1421bc0e0;
struct InstanceTraits_1421bc0e0;

extern const char DAT_142ec4bf0;
extern const char DAT_142ec94b0;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the event dispatcher traits with its own vtable.
struct ClassTraits_1421bc0e0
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

    ClassTraits_1421bc0e0(Machine_1421bc0e0* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec4bf0);
        vtable = &DAT_142ec94b0;
    }

    static void* operator new(size_t size, Heap_1421bc0e0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bc0e0*) {}
};

// Instance traits: the event dispatcher's, used as they are.
struct InstanceTraits_1421bc0e0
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
struct Class_1421bc0e0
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

    Class_1421bc0e0(ClassTraits_1421bc0e0* classTraits) { FUN_14205f840((Class_1421babd0*)this, (ClassTraits_1421babd0*)classTraits); }

    static void* operator new(size_t size, Heap_1421bc0e0* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bc0e0*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bc0e0
{
    ClassTraits_1421bc0e0* pointer;

    explicit TraitsPointer_1421bc0e0(ClassTraits_1421bc0e0* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bc0e0 FUN_1421bc0e0(Machine_1421bc0e0* machine)
{
    Heap_1421bc0e0* heap = machine->heap;

    TraitsPointer_1421bc0e0 classTraits(new (heap) ClassTraits_1421bc0e0(machine));

    void* instanceMemory = heap->unk50(sizeof(InstanceTraits_1421bc0e0), 0);
    InstanceTraits_1421bc0e0* instanceTraits = instanceMemory ? reinterpret_cast<InstanceTraits_1421bc0e0*>(FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>((InstanceTraits_1421bc0e0*)instanceMemory), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec4bf0)) : 0;
    FUN_1420cfe40((ClassTraits_1421babd0*)classTraits.pointer, (InstanceTraits_1421babd0*)instanceTraits);

    new (heap) Class_1421bc0e0(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bc0e0

// @f4 0x1421bc1c0
namespace f4m_1421bc1c0 {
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

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ec4860;
extern void* DAT_142ec77c0[];
extern void* DAT_142ec7740[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_net {
// The instance traits of NetConnection.
class NetConnection : public InstanceTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ec7740;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_net
} // namespace InstanceTraits

namespace Classes {
namespace fl_net {
// The class object of NetConnection.
class NetConnection : public Class {
public:
    NetConnection(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_net
} // namespace Classes

namespace ClassTraits {
namespace fl_net {
// The class traits of NetConnection.
class NetConnection : public ClassTraits::fl_events::EventDispatcher {
public:
    NetConnection(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ec77c0;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of NetConnection.  src: PC_PDB_2019 0x1421bc1c0
Pickable<Traits> NetConnection::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) NetConnection(vm, DAT_142ec4860));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_net::NetConnection(vm, DAT_142ec4860));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_net::NetConnection(*ctr.pV);
    return ctr;
}
} // namespace fl_net
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bc1c0

// @f4 0x1421bc3a0
namespace f4m_1421bc3a0 {
// src: PC_PDB_2019 0x1421bc3a0
// Scaleform AS3 thunk for Socket method 41 (one String argument, result written straight into the result value):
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
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod1421bc3a0)(Value& result, const ASString& a0);
extern SocketMethod1421bc3a0 DAT_14657e8f8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::Socket, 41, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e8f8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc3a0

// @f4 0x1421bc580
namespace f4m_1421bc580 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bc580
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bc580
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bc580
    {
        Payload_1421bc580(bool flag) { asBool = flag; }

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
        payload = Payload_1421bc580(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bc580 payload;
};

struct ThunkInfo_1421bc580;

struct ObjectBase_1421bc580
{
    void* unk00;
};

struct ObjectInterface_1421bc580
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bc580 : ObjectBase_1421bc580, ObjectInterface_1421bc580
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bc580
{
    BoolResult_1421bc580(Machine_1421bc580& machine, Value_1421bc580& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bc580()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bc580& machine;
    Value_1421bc580& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bc580::* const DAT_14657e688)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bc580(const ThunkInfo_1421bc580&, Machine_1421bc580& machine, const Value_1421bc580& object,
                   Value_1421bc580& result, unsigned int, const Value_1421bc580*)
{
    Object_1421bc580* target = (Object_1421bc580*)object.GetObject();
    BoolResult_1421bc580 unboxed(machine, result);
    (target->*DAT_14657e688)(unboxed.value);
}
}   // namespace f4m_1421bc580

// @f4 0x1421bc660
namespace f4m_1421bc660 {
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

// The method that ThunkFunc0<Socket, 3, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*DAT_14657e698)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 3 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bc660
template <>
void ThunkFunc0<Instances::fl_net::Socket, 3, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e698)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bc660

// @f4 0x1421bc740
namespace f4m_1421bc740 {
// src: PC_PDB_2019 0x1421bc740
// Scaleform AS3 thunk for NetConnection method 0 (a no-argument method returning a Object): unboxes the receiver, calls the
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
struct NetConnectionLink1421bc740
{
};

class NetConnection : public Object, public NetConnectionLink1421bc740
{
};
}
}

namespace Instances
{
namespace fl
{
class Object : public AS3::Object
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

typedef void (Instances::fl_net::NetConnection::*NetConnectionMethod1421bc740)(SPtr<Instances::fl::Object>& result);
extern NetConnectionMethod1421bc740 DAT_14657e468;   // the thunk's method pointer (code, this adjustment)

template <class T, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 0, SPtr<Instances::fl::Object> >::Func(const ThunkInfo& ti, VM& vm,
                                                                           const Value& _this, Value& result,
                                                                           unsigned int argc, const Value* argv)
{
    Instances::fl_net::NetConnection* obj = reinterpret_cast<Instances::fl_net::NetConnection*>(_this.GetObject());
    UnboxArgV0<SPtr<Instances::fl::Object> > args(vm, result);
    (obj->*DAT_14657e468)(args.r);
}
}
}
}
}   // namespace f4m_1421bc740

// @f4 0x1421bc810
namespace f4m_1421bc810 {
// src: PC_PDB_2019 0x1421bc810
// Scaleform AS3 thunk for Socket method 4 (one String argument, result written straight into the result value):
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
class __multiple_inheritance Socket;
}
}

typedef void (Instances::fl_net::Socket::*SocketMethod1421bc810)(Value& result, const ASString& a0);
extern SocketMethod1421bc810 DAT_14657e6a8;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc1<Instances::fl_net::Socket, 4, const Value, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_net::Socket* self = reinterpret_cast<Instances::fl_net::Socket*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<const Value, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_14657e6a8)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1421bc810

// @f4 0x1421bc930
namespace f4m_1421bc930 {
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

// The method that ThunkFunc0<Socket, 5, ASString> calls.
extern void (Scaleform::GFx::AS3::Instances::fl_net::Socket::*DAT_14657e6b8)(Scaleform::GFx::ASString& result);

namespace Scaleform {
namespace GFx {
namespace AS3 {

// Calls method 5 of Socket on the this-object and stores the string it returns.  src: PC_PDB_2019 0x1421bc930
template <>
void ThunkFunc0<Instances::fl_net::Socket, 5, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                         unsigned argc, const Value* argv)
{
    Instances::fl_net::Socket* obj = static_cast<Instances::fl_net::Socket*>(_this.GetObject());
    UnboxArgV0<ASString> args(vm, result);
    (obj->*DAT_14657e6b8)(args.r);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421bc930

// @f4 0x1421bc9a0
namespace f4m_1421bc9a0 {
namespace Scaleform
{
namespace GFx
{
namespace AS3
{
struct ThunkInfo;
class Object;
class Value;

extern "C" void FUN_1420c6890(Value* value);

namespace Instances
{
namespace fl_net
{
class __multiple_inheritance NetConnection;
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
    Value() {}

    Value(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    Value& operator=(const Value& other)
    {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
        return *this;
    }

    ~Value()
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                ReleaseWeakRef();
            else
                FUN_1420c6890(this);
        }
    }

    Object* GetObject() const { return value.VS.first.VObj; }

    static const Value& GetUndefined();

private:
    enum Kind { kKindMask = 0x1f, kLastPrimitive = 9 };

    void AddRef() const
    {
        const unsigned long flags = Flags;
        if (static_cast<int>(flags & kKindMask) > kLastPrimitive)
        {
            const unsigned char weak = static_cast<unsigned char>(flags >> 9);
            if (weak & 1)
                AddRefWeakRef();
            else
                AddRefInternal();
        }
    }

    void AddRefInternal() const;
    void AddRefWeakRef() const;
    void ReleaseWeakRef();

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
        uint64_t words[2];
    };

    unsigned long Flags;
    uint64_t Bonus;
    VU value;
};

template<class T, int N, class R, class A>
struct ThunkFunc1
{
    static void Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);
};

extern "C" void (Instances::fl_net::NetConnection::*DAT_14657e478)(Value&, const Value&);

// src: PC_PDB_2019 0x1421bc9a0
template<>
void ThunkFunc1<Instances::fl_net::NetConnection, 1, Value const, Value const&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result,
    unsigned int argc, const Value* argv)
{
    Instances::fl_net::NetConnection* instance = reinterpret_cast<Instances::fl_net::NetConnection*>(obj.GetObject());
    Value def_ags;
    {
        Value temp_value = Value::GetUndefined();
        def_ags = temp_value;
    }
    const Value* argument = argc > 0 ? argv : &def_ags;
    auto invoke = [&]() {
        if (!vm.IsException())
            (instance->*DAT_14657e478)(result, *argument);
    };
    invoke();
}
}
}
}
}   // namespace f4m_1421bc9a0

// @f4 0x1421bcb50
namespace f4m_1421bcb50 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_net
                {
                    class NetConnection;
                }
            }
        }
    }
}

// NetConnection's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ec4830;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            __forceinline void ReadArg(VM& vm, const Value& v, Instances::fl_net::NetConnection*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, DAT_142ec4830, r, v);
                to = static_cast<Instances::fl_net::NetConnection*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl_net
                {
                    class NetConnection;

                    // stand-in for the second base
                    class SharedObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class SharedObject : public fl_events::EventDispatcher, public SharedObjectBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// SharedObject's method 9 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_net::SharedObject, 9, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_net::NetConnection*, const Scaleform::GFx::ASString&>::TMethod DAT_14657e5f8;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::TMethod& ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::GetMethod()
            {
                return DAT_14657e5f8;
            }

            // src: PC_PDB_2019 0x1421bcb50
            template <>
            void ThunkFunc2<Instances::fl_net::SharedObject, 9, const Value, Instances::fl_net::NetConnection*, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_net::SharedObject* obj = static_cast<Instances::fl_net::SharedObject*>(_this.GetObject());
                DefArgs2<Instances::fl_net::NetConnection*, const ASString&> da(0, vm.GetStringManager().CreateConstString("null"));
                UnboxArgV2<const Value, Instances::fl_net::NetConnection*, const ASString&> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }
        }
    }
}
}   // namespace f4m_1421bcb50

// @f4 0x1421bcd50
namespace f4m_1421bcd50 {
struct ClassTraits_1421ba750;
struct ClassTraits_1421babd0;
struct Class_1421babd0;
struct InstanceTraits_1421ba750;
struct InstanceTraits_1421babd0;
struct Machine_1421ba750;

// Memory heap: allocation is the eleventh virtual function.
struct Heap_1421bcd50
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

struct Machine_1421bcd50
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    Heap_1421bcd50* heap;
};

struct ClassTraits_1421bcd50;
struct InstanceTraits_1421bcd50;
struct Class_1421bcd50;

extern const char DAT_142ec6800;
extern const char DAT_142ec87b0;
extern const char DAT_142ec8730;
void FUN_142216d90(ClassTraits_1421ba750*, Machine_1421ba750*, const void*);
InstanceTraits_1421ba750* FUN_142216df0(InstanceTraits_1421ba750*, Machine_1421ba750*, const void*);
void FUN_14205f840(Class_1421babd0*, ClassTraits_1421babd0*);
void FUN_1420cfe40(ClassTraits_1421babd0*, InstanceTraits_1421babd0*);

// Class traits of this class: the base traits with its own vtable.
struct ClassTraits_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0xc8];

    ClassTraits_1421bcd50(Machine_1421bcd50* machine)
    {
        FUN_142216d90(reinterpret_cast<ClassTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec6800);
        vtable = &DAT_142ec87b0;
    }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// Instance traits of this class.
struct InstanceTraits_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0xe8];

    InstanceTraits_1421bcd50(Machine_1421bcd50* machine)
    {
        FUN_142216df0(reinterpret_cast<InstanceTraits_1421ba750*>(this), reinterpret_cast<Machine_1421ba750*>(machine), &DAT_142ec6800);
        vtable = &DAT_142ec8730;
    }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// The class object itself, built by its out-of-line constructor.
struct Class_1421bcd50
{
    const void* vtable;
    uint8_t unk08[0x48];

    Class_1421bcd50(ClassTraits_1421bcd50* classTraits) { FUN_14205f840(reinterpret_cast<Class_1421babd0*>(this), reinterpret_cast<ClassTraits_1421babd0*>(classTraits)); }

    static void* operator new(size_t size, Heap_1421bcd50* heap) { return heap->unk50(size, 0); }
    static void operator delete(void*, Heap_1421bcd50*) {}
};

// Owning pointer handed back to the caller.
struct TraitsPointer_1421bcd50
{
    ClassTraits_1421bcd50* pointer;

    explicit TraitsPointer_1421bcd50(ClassTraits_1421bcd50* object) : pointer(object) {}
};

// Builds the class traits, attaches its instance traits and creates the class object.
TraitsPointer_1421bcd50 FUN_1421bcd50(Machine_1421bcd50* machine)
{
    Heap_1421bcd50* heap = machine->heap;

    TraitsPointer_1421bcd50 classTraits(new (heap) ClassTraits_1421bcd50(machine));

    InstanceTraits_1421bcd50* instanceTraits = new (heap) InstanceTraits_1421bcd50(machine);
    FUN_1420cfe40(reinterpret_cast<ClassTraits_1421babd0*>(classTraits.pointer), reinterpret_cast<InstanceTraits_1421babd0*>(instanceTraits));

    new (heap) Class_1421bcd50(classTraits.pointer);
    return classTraits;
}
}   // namespace f4m_1421bcd50

// @f4 0x1421bce30
namespace f4m_1421bce30 {
// The script machine; only its pending-exception flag is used here.
struct Machine_1421bce30
{
    bool IsException() const { return handleException; }

    uint8_t unk00[0xa8];
    bool handleException;
};

// A tagged script value: the low five flag bits hold the kind.
struct Value_1421bce30
{
    enum { kKindMask = 0x1f, kBoolean = 1 };

    struct Payload_1421bce30
    {
        Payload_1421bce30(bool flag) { asBool = flag; }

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
        payload = Payload_1421bce30(flag);
    }

    unsigned int flags;
    void* bonus;
    Payload_1421bce30 payload;
};

struct ThunkInfo_1421bce30;

struct ObjectBase_1421bce30
{
    void* unk00;
};

struct ObjectInterface_1421bce30
{
    void* unk00;
};

// The script object whose getter the thunk forwards to.
struct Object_1421bce30 : ObjectBase_1421bce30, ObjectInterface_1421bce30
{
};

// Holds the getter's boolean result and stores it into the script value on exit,
// unless the call raised a script exception.
struct BoolResult_1421bce30
{
    BoolResult_1421bce30(Machine_1421bce30& machine, Value_1421bce30& result)
        : machine(machine), result(result), value(false)
    {
    }

    ~BoolResult_1421bce30()
    {
        if (!machine.IsException())
            result.SetBoolUnsafe(value);
    }

    Machine_1421bce30& machine;
    Value_1421bce30& result;
    bool value;
};

// The getter this thunk is bound to.
extern void (Object_1421bce30::* const DAT_14657e488)(bool&);

// Calls the bound boolean getter on the script object and returns its result as a script value.
void FUN_1421bce30(const ThunkInfo_1421bce30&, Machine_1421bce30& machine, const Value_1421bce30& object,
                   Value_1421bce30& result, unsigned int, const Value_1421bce30*)
{
    Object_1421bce30* target = (Object_1421bce30*)object.GetObject();
    BoolResult_1421bce30 unboxed(machine, result);
    (target->*DAT_14657e488)(unboxed.value);
}
}   // namespace f4m_1421bce30

// @f4 0x1421bcf10
namespace f4m_1421bcf10 {
// src: PC_PDB_2019 0x1421bcf10 (Scaleform/GFx/AS3/Obj/Net/AS3_Obj_Net_All.cpp)
// ThunkFunc1<fl_net::SharedObject, 11, ASString, long>::Func: unboxes the int argument (default 0) and calls the
// native method, which returns a string; the string goes into the result unless the VM is raising an exception.

namespace Scaleform { namespace GFx {

// src: Scaleform SDK (ASStringNode, reduced)
class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode() throw();

    const char* pData;          // 00
    void* pManager;             // 08
    ASStringNode* pNextAlloc;   // 10
    unsigned int RefCount;      // 18
};

// src: Scaleform SDK (ASString, reduced)
class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

// src: Scaleform SDK (ASStringManager, reduced to the empty string node)
class ASStringManager
{
public:
    void* pHeap;                    // 00
    void* pStringNodePages;         // 08
    void* pFreeStringNodes;         // 10
    void* pFreeTextBuffers;         // 18
    void* pTextBufferPages;         // 20
    void* pFileOpener;              // 28
    const char* pEmptyString;       // 30
    void* pLog;                     // 38
    ASStringNode EmptyStringNode;   // 40
};

namespace AS3 {

// src: Scaleform SDK (StringManager, reduced)
class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    ASString Builtins[65];              // 000 (the builtin strings)
    ASStringManager* pStringManager;    // 208
};

// src: Scaleform SDK (CheckResult)
class CheckResult
{
public:
    CheckResult(bool r = true) : Result(r) {}

    bool Result;
};

// src: Scaleform SDK (AS3::Value, reduced)
class Value
{
public:
    void* GetObject() const { return pObject; }
    CheckResult Convert2Int32(long& result) const throw();
    void AssignUnsafe(const ASString& v) throw();

    unsigned int Flags;     // 00
    void* pWeakProxy;       // 08
    void* pObject;          // 10
    void* pExtra;           // 18
};

// src: PC_PDB_2019 (Scaleform::GFx::AS3::VM, reduced)
class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return StringManagerRef; }

    void* pVTable;                      // 00
    bool Initialized;                   // 08
    bool InDestructor;                  // 09
    bool LoadingAbcFile;                // 0a
    StringManager& StringManagerRef;    // 10
    void* GC;                           // 18
    void* UI;                           // 20
    int InInitializer;                  // 28
    void* MHeap;                        // 30
    void* XMLSupport_;                  // 38
    char OpStackRegistersScope[0x68];   // 40
    bool HandleException;               // a8
};

struct ThunkInfo;

// src: Scaleform SDK (DefArgs1<T1>)
template <class T1>
struct DefArgs1
{
    DefArgs1(T1 a1) : _1(a1) {}

    T1 _1;
};

// src: Scaleform SDK (UnboxArgV0<R>: the result holder)
template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r(this->vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& vm;           // 00
    Value& Result;    // 08
    R r;              // 10
};

// src: Scaleform SDK (UnboxArgV1<R, T1>)
template <class R, class T1>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<T1>& da) :
        UnboxArgV0<R>(vm, result),
        _1(da._1)
    {
        if (argc > 0)
            argv[0].Convert2Int32(_1);
    }

    T1 _1;            // 18
};

namespace Instances { namespace fl_net { class __multiple_inheritance SharedObject; } }

// the native method this thunk calls (SharedObject method #11)
extern void (Instances::fl_net::SharedObject::*const DAT_14657e608)(ASString&, long);

// src: Scaleform SDK (ThunkFunc1<T, N, R, A0>)
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    typedef void (T::*TMethod)(R&, A0);

    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);

};

template <class T, size_t N, class R, class A0>
void ThunkFunc1<T, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* _this = static_cast<T*>(obj.GetObject());
    UnboxArgV1<R, A0> args(vm, result, argc, argv, DefArgs1<A0>(0));
    if (!vm.IsException())
        (_this->*DAT_14657e608)(args.r, args._1);
}

template void ThunkFunc1<Instances::fl_net::SharedObject, 11, ASString, long>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned, const Value*);

} } }
}   // namespace f4m_1421bcf10

// @f4 0x1421bcfc0
namespace f4m_1421bcfc0 {
extern void (*DAT_14657e498)(void* self, void* out);
extern int DAT_14657e4a0;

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

namespace Instances { namespace fl_net { class NetConnection; } }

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

// src: PC_PDB_2019 0x1421bcfc0
template <>
void ThunkFunc0<Instances::fl_net::NetConnection, 3, ASString>::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    void* self = obj.object;
    UnboxArgV0_ASString a(vm, result);
    DAT_14657e498((char*)self + DAT_14657e4a0, &a.r);
    if (!a.vm->HandleException)
        a.result->AssignUnsafe(a.r);
}
}   // namespace f4m_1421bcfc0
